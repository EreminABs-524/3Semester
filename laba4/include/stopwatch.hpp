#pragma once

#include <chrono>

class StopWatch {
    std::chrono::steady_clock::time_point start_;

public:
    StopWatch() : start_(std::chrono::steady_clock::now()) {}

    void reset() {
        start_ = std::chrono::steady_clock::now();
    }

    double elapsedMs() const {
        auto now = std::chrono::steady_clock::now();
        return std::chrono::duration<double, std::milli>(now - start_).count();
    }
};