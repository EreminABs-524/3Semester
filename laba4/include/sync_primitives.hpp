#pragma once

#include <atomic>
#include <condition_variable>
#include <mutex>

class Semaphore {
    int count_;
    std::mutex m_;
    std::condition_variable cv_;

public:
    explicit Semaphore(int initial = 1);

    void acquire();
    void release();
};

class SemaphoreLock {
    Semaphore sem_;

public:
    explicit SemaphoreLock(int initial = 1);

    void lock();
    void unlock();
};

class Barrier {
    int total_;
    int count_;
    int generation_;
    std::mutex m_;
    std::condition_variable cv_;

public:
    explicit Barrier(int total);

    void wait();
};

class SpinLock {
    std::atomic_flag flag_ = ATOMIC_FLAG_INIT;

public:
    void lock();
    void unlock();
};

class SpinWaitLock {
    std::atomic<bool> locked_{false};

public:
    void lock();
    void unlock();
};

class Monitor {
    std::mutex m_;
    std::condition_variable cv_;

public:
    void lock();
    void unlock();

    void wait(std::unique_lock<std::mutex>& lk);
    void notify_one();
    void notify_all();
};