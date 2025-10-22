//
// Created by 10704 on 2025/10/19.
//

#pragma once
#ifndef NET_SIMULATION_TOOL_H
#define NET_SIMULATION_TOOL_H

// 包含各种模块的计算类及实现方法，提供对外接口


// 工具类中管理各个模块的接口，并将相应的表项值对外暴露
class Tool
{
};


#include <iostream>
#include <vector>
#include <cmath>
#include <limits>
// 包含各种模块的计算类及实现方法，提供对外接口

using namespace std;

// === 全局常量 ===
const double LIGHT_SPEED = 3e8;           // 光速 (m/s)
const double BOLTZMANN = 1.38e-23;        // 波尔兹曼常数
const double TEMP = 290.0;                // 噪声温度 (K)
const double NOISE_FIGURE_dB = 10.0;      // 噪声系数 (dB)
const double BANDWIDTH_HZ = 20e6;         // 系统带宽 (Hz)
const double AVG_PACKET_SIZE_BITS = 1500 * 8.0; // 【新增】平均包长 (1500 字节 * 8 = 12000 比特)

// === 损耗和功率计算函数 (保持不变) ===
// 天气损耗
double weather_loss(double distance_km, double rain_intensity_mmph) {
    const double rain_coeff = 0.02; // 简化经验系数
    return rain_coeff * distance_km * rain_intensity_mmph;
}

// 路径损耗公式
double path_loss(double distance_km, double freq_GHz, double rain_intensity_mmph) {
    double fspl = 20 * log10(distance_km) + 20 * log10(freq_GHz) + 92.44; // 自由空间损耗
    double rain = weather_loss(distance_km, rain_intensity_mmph);           // 天气损耗
    return fspl + rain; // 总损耗 dB
}

// 接收功率计算
double recv_power(double Pt_dBm, double Gt_dB, double Gr_dB, double L_dB) {
    return Pt_dBm + Gt_dB + Gr_dB - L_dB;
}

// 计算噪声功率
double noise_power_dBm(double bandwidth_Hz) {
    double noise_dBm = 10 * log10(BOLTZMANN * TEMP * bandwidth_Hz) + 30; // 转为 dBm
    noise_dBm += NOISE_FIGURE_dB;
    return noise_dBm;
}

// 计算 SINR (仅信号+噪声)
double calc_sinr_dB(double Pr_dBm, double N_dBm) {
    return Pr_dBm - N_dBm;
}

// 香农容量 (Mbps)
double shannon_capacity(double sinr_dB, double bandwidth_Hz) {
    double sinr_linear = pow(10.0, sinr_dB / 10.0);
    double capacity_bps = bandwidth_Hz * log2(1.0 + sinr_linear);
    return capacity_bps / 1e6; // Mbps
}


// === 排队论计算函数 (已修改) ===

// 【修改】M/M/1 平均总时延 (ms)
// 输入: lambda/mu 单位 Mbps, L_pkg_bits 单位 bits
// 输出: 总时延 (W = Wq + Es) 单位 ms
double mm1_total_delay(double lambda_Mbps, double mu_Mbps, double L_pkg_bits) {
    if (L_pkg_bits <= 0) return numeric_limits<double>::infinity();

    // 1. 将流量速率 (Mbps) 转换为 包到达率和包服务率 (包/秒)
    // 转换因子: 1e6 (bit/s/Mb) / L_pkg_bits (bit/pkg) = pkg/s/Mb
    double conversion_factor = 1e6 / L_pkg_bits;

    double lambda_pkg_s = lambda_Mbps * conversion_factor; // λ (pkg/s)
    double mu_pkg_s = mu_Mbps * conversion_factor;         // μ (pkg/s)

    // 2. 检查系统稳定性 (利用率 ρ = λ / μ)
    if (lambda_pkg_s >= mu_pkg_s) {
        return numeric_limits<double>::infinity(); // 系统不稳定
    }

    // 3. 计算 M/M/1 平均总时延 W = 1 / (μ - λ) (秒)
    double delay_s = 1.0 / (mu_pkg_s - lambda_pkg_s);

    // 4. 返回毫秒
    return delay_s * 1e3; // ms
}

// 【修改】丢包率估计 (基于 M/M/1/K 队列溢出模型，使用包速率)
double packet_loss(double lambda_Mbps, double mu_Mbps, double L_pkg_bits) {
    if (L_pkg_bits <= 0) return 1.0;

    double conversion_factor = 1e6 / L_pkg_bits;
    double lambda_pkg_s = lambda_Mbps * conversion_factor;
    double mu_pkg_s = mu_Mbps * conversion_factor;

    if (lambda_pkg_s >= mu_pkg_s) return 1.0;

    double rho = lambda_pkg_s / mu_pkg_s;

    // M/M/1/K (有限队列) 的丢包率公式 Pi_loss = ρ^K * (1-ρ) / (1-ρ^(K+1))
    // 原代码使用简化模型，这里保持原代码的结构，但使用正确单位下的 ρ
    // K = 10 (队列长度)
    const int K = 10;
    double pi_loss = pow(rho, K) * (1.0 - rho) / (1.0 - pow(rho, K + 1));

    return pi_loss;
}


// === 主计算函数 (已修改) ===

void compute_network_metrics(
    const vector<vector<double>>& node_pos, // 节点坐标 [x,y] (km)
    double freq_GHz, double Pt_dBm,
    double traffic_lambda, // 单位：Mbps
    double rain_intensity
) {
    int n = node_pos.size();
    vector<vector<double>> capacity(n, vector<double>(n, 0.0));
    vector<vector<double>> delay(n, vector<double>(n, 0.0));
    vector<vector<double>> loss(n, vector<double>(n, 0.0));

    // 新增：传播时延矩阵（ms）
    vector<vector<double>> prop_delay(n, vector<double>(n, 0.0));

    double N_dBm = noise_power_dBm(BANDWIDTH_HZ);

    // 引入平均包长
    double L_pkg_bits = AVG_PACKET_SIZE_BITS;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;

            // 1. 计算距离和传播时延
            double dx = node_pos[i][0] - node_pos[j][0];
            double dy = node_pos[i][1] - node_pos[j][1];
            double d_km = sqrt(dx * dx + dy * dy);
            double d_m = d_km * 1e3; // 距离转为米 (m)

            // 传播时延 (秒) = 距离 (m) / 光速 (m/s)
            double D_prop_s = d_m / LIGHT_SPEED;
            prop_delay[i][j] = D_prop_s * 1e3; // 存储 ms

            // 2. 计算容量 (Mbps)
            double L_dB = path_loss(d_km, freq_GHz, rain_intensity);
            double Pr_dBm = recv_power(Pt_dBm, 0.0, 0.0, L_dB); // 假设天线增益为 0
            double sinr_dB = calc_sinr_dB(Pr_dBm, N_dBm);
            double cap_Mbps = shannon_capacity(sinr_dB, BANDWIDTH_HZ);

            // 3. 计算排队论指标
            double lambda_Mbps = traffic_lambda; // 业务到达速率 (Mbps)
            double mu_Mbps = cap_Mbps;           // 服务速率近似为容量 (Mbps)

            // 【注意】mm1_total_delay 计算的是排队时延 + 传输时延 (W)
            double D_queue_trans_ms = mm1_total_delay(lambda_Mbps, mu_Mbps, L_pkg_bits);

            // 4. 计算总时延 (传播时延 + 排队与传输时延)
            // 传输时延 Es (服务时间) 已经包含在 D_queue_trans_ms 中
            double D_total_ms = prop_delay[i][j] + D_queue_trans_ms;

            capacity[i][j] = cap_Mbps;
            delay[i][j] = D_total_ms;
            loss[i][j] = packet_loss(lambda_Mbps, mu_Mbps, L_pkg_bits);
        }
    }

    // === 输出结果 (新增传播时延输出) ===
    cout << "容量矩阵 (Mbps):\n";
    for (auto& row : capacity) {
        for (auto c : row) cout << c << "\t";
        cout << "\n";
    }

    cout << "\n传播时延矩阵 (ms):\n";
    for (auto& row : prop_delay) {
        for (auto d : row) cout << d << "\t";
        cout << "\n";
    }

    cout << "\n总平均时延矩阵 (ms) [传播 + 排队与传输]:\n";
    for (auto& row : delay) {
        for (auto d : row) cout << d << "\t";
        cout << "\n";
    }

    cout << "\n丢包率矩阵:\n";
    for (auto& row : loss) {
        for (auto l : row) cout << l << "\t";
        cout << "\n";
    }
}
// 定义各种计算模块类



#endif //NET_SIMULATION_TOOL_H