#include "sync_primitives.hpp"

#include <thread>

Semaphore::Semaphore(int initial) : count_(initial) {}

void Semaphore::acquire() {
    std::unique_lock<std::mutex> lk(m_);
    cv_.wait(lk, [&] { return count_ > 0; });
    --count_;
}

void Semaphore::release() {
    std::lock_guard<std::mutex> lk(m_);
    ++count_;
    cv_.notify_one();
}

SemaphoreLock::SemaphoreLock(int initial) : sem_(initial) {}

void SemaphoreLock::lock() {
    sem_.acquire();
}

void SemaphoreLock::unlock() {
    sem_.release();
}

Barrier::Barrier(int total)
    : total_(total), count_(0), generation_(0) {}

void Barrier::wait() {
    std::unique_lock<std::mutex> lk(m_);
    int gen = generation_;

    if (++count_ == total_) {
        count_ = 0;
        ++generation_;
        cv_.notify_all();
    } else {
        cv_.wait(lk, [&] { return gen != generation_; });
    }
}

void SpinLock::lock() {
    while (flag_.test_and_set(std::memory_order_acquire)) {
        // активное ожидание
    }
}

void SpinLock::unlock() {
    flag_.clear(std::memory_order_release);
}

void SpinWaitLock::lock() {
    while (locked_.exchange(true, std::memory_order_acquire)) {
        while (locked_.load(std::memory_order_relaxed)) {
            std::this_thread::yield();
        }
    }
}

void SpinWaitLock::unlock() {
    locked_.store(false, std::memory_order_release);
}

void Monitor::lock() {
    m_.lock();
}

void Monitor::unlock() {
    m_.unlock();
}

void Monitor::wait(std::unique_lock<std::mutex>& lk) {
    cv_.wait(lk);
}

void Monitor::notify_one() {
    cv_.notify_one();
}

void Monitor::notify_all() {
    cv_.notify_all();
}