#include "part1.hpp"

#include "stopwatch.hpp"
#include "sync_primitives.hpp"

#include <iomanip>
#include <iostream>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <vector>

using namespace std;

struct RunResult {
    string name;
    double ms;
    long long finalIdx;
    long long expected;
    bool ok;
};

static char randomAscii(mt19937& rng) {
    uniform_int_distribution<int> dist(32, 126);
    return static_cast<char>(dist(rng));
}

static RunResult runUnsafe(int threads, int charsPerThread) {
    const int total = threads * charsPerThread;
    string shared(total, '\0');
    int idx = 0;

    StopWatch sw;
    vector<thread> th;

    for (int t = 0; t < threads; ++t) {
        th.emplace_back([&, t] {
            mt19937 rng(1000 + t);

            for (int i = 0; i < charsPerThread; ++i) {
                char c = randomAscii(rng);
                int pos = idx++; // data race
                if (pos >= 0 && pos < total) {
                    shared[pos] = c;
                }
            }
        });
    }

    for (auto& x : th) {
        x.join();
    }

    double ms = sw.elapsedMs();
    return {"Unsafe (data race)", ms, idx, total, idx == total};
}

template <class Lock>
static RunResult runProtected(int threads, int charsPerThread,
                              Lock& lock, const string& name) {
    const int total = threads * charsPerThread;
    string shared(total, '\0');
    int idx = 0;

    StopWatch sw;
    vector<thread> th;

    for (int t = 0; t < threads; ++t) {
        th.emplace_back([&, t] {
            mt19937 rng(2000 + t);

            for (int i = 0; i < charsPerThread; ++i) {
                char c = randomAscii(rng);

                lock.lock();
                int pos = idx++;
                if (pos >= 0 && pos < total) {
                    shared[pos] = c;
                }
                lock.unlock();
            }
        });
    }

    for (auto& x : th) {
        x.join();
    }

    double ms = sw.elapsedMs();
    return {name, ms, idx, total, idx == total};
}

static RunResult runBarrier(int threads, int charsPerThread) {
    Barrier barrier(threads);

    StopWatch sw;
    vector<thread> th;

    for (int t = 0; t < threads; ++t) {
        th.emplace_back([&, t] {
            mt19937 rng(3000 + t);

            for (int i = 0; i < charsPerThread; ++i) {
                char c = randomAscii(rng);
                (void)c;
                barrier.wait();
            }
        });
    }

    for (auto& x : th) {
        x.join();
    }

    double ms = sw.elapsedMs();
    return {"Barrier (phase sync, no critical section)", ms, 0, 0, true};
}

void runPart1() {
    cout << "\nЧасть 1. Гонка и примитивы синхронизации\n";

    const int threads = 8;
    const int charsPerThread = 10000;

    vector<RunResult> results;

    results.push_back(runUnsafe(threads, charsPerThread));

    mutex mtx;
    SemaphoreLock sem(1);
    SpinLock spinLock;
    SpinWaitLock spinWait;
    Monitor monitor;

    results.push_back(runProtected(threads, charsPerThread, mtx, "Mutex"));
    results.push_back(runProtected(threads, charsPerThread, sem, "Semaphore"));
    results.push_back(runProtected(threads, charsPerThread, spinLock, "SpinLock"));
    results.push_back(runProtected(threads, charsPerThread, spinWait, "SpinWait"));
    results.push_back(runProtected(threads, charsPerThread, monitor, "Monitor"));
    results.push_back(runBarrier(threads, charsPerThread));

    cout << left << setw(44) << "Примитив"
         << right << setw(12) << "ms"
         << setw(12) << "idx"
         << setw(12) << "expected"
         << setw(8) << "OK" << "\n";

    for (const auto& r : results) {
        cout << left << setw(44) << r.name
             << right << fixed << setprecision(3)
             << setw(12) << r.ms
             << setw(12) << r.finalIdx
             << setw(12) << r.expected
             << setw(8) << (r.ok ? "yes" : "no") << "\n";
    }
}