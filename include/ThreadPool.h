//
// Created by 10704 on 2025/10/21.
//

#ifndef NET_SIMULATION_THREADPOOL_H
#define NET_SIMULATION_THREADPOOL_H



#include <cstdio>
#include <pthread.h>
#include <list>
#include "../include/Locker.h"
#include <exception>

// 线程池， 定义成模板类->模板复用，模板参数T是任务类
template<typename T>
class threadpool {
public:
    threadpool(int thread_number = 8, int max_requests = 10000);
    ~threadpool();
    bool append(T* request);

private:
    static void* worker(void* arg); // 静态成员函数
    void run();

private:

    int m_thread_number;    // 线程数量 默认8个
    int m_max_requests;     // 请求队列中最多允许的，等待处理的数量 默认10000
    pthread_t* m_threads;   // 线程池数组
    std::list<T*> m_workqueue;  // 请求队列
    locker m_queuelocker;   // 互斥锁
    sem m_queuestat;    // 信号量->判断是否有任务需要处理
    bool m_stop;        // 是否结束线程
};

template<typename T>
threadpool<T>::threadpool(int thread_number, int max_requests):
    m_thread_number(thread_number), m_max_requests(max_requests),
    m_stop(false), m_threads(NULL) {

    if(thread_number <= 0 || max_requests <= 0) {
        throw std::exception();
    }

    m_threads = new pthread_t[m_thread_number];
    if(!m_threads) {
        throw std::exception();
    }

    // 创建thread_number个线程并设置为线程脱离
    for (int i = 0; i < thread_number; i++) {
        printf("create the %dth thread\n", i);

        if(pthread_create(m_threads + i, NULL, worker, this) != 0) {
            delete[] m_threads;
            throw std::exception();
        }

        // 线程脱离
        // 效果：
        // 当该线程结束时，它占用的系统资源（如栈空间、线程控制块）会自动回收；
        // 主线程 不能再用 pthread_join()去等待它；
        // 避免“僵尸线程”的产生
        if(pthread_detach(m_threads[i])) {
            delete[] m_threads;
            throw std::exception();
        }
    }
}

template<typename T>
threadpool<T>::~threadpool() {
    delete[] m_threads;
    m_stop = true;
}

// 添加任务
template<typename T>
bool threadpool<T>::append(T* request) {

    m_queuelocker.lock();

    if(m_workqueue.size() > m_max_requests) {
        m_queuelocker.unlock();
        return false;
    }

    m_workqueue.push_back(request);
    m_queuelocker.unlock();
    m_queuestat.post();

    return true;
}

// 线程运行函数
template<typename T>
void* threadpool<T>::worker(void* arg) {
    threadpool* pool = (threadpool*) arg;
    pool->run();
    return pool;
}

// 线程运行
template<typename T>
void threadpool<T>::run() {
    while(!m_stop) {
        m_queuestat.wait();
        m_queuelocker.lock();
        if(m_workqueue.empty()) {
            m_queuelocker.unlock();
            continue;
        }

        T* request = m_workqueue.front();
        m_workqueue.pop_front();
        m_queuelocker.unlock();

        if(!request) {
            continue;
        }

        request->process();
    }
}



#endif //NET_SIMULATION_THREADPOOL_H