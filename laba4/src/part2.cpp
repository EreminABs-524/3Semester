#include "part2.hpp"

#include "stopwatch.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <vector>

using namespace std;

struct Date {
    int day;
    int month;
    int year;

    bool operator==(const Date& other) const {
        return day == other.day &&
               month == other.month &&
               year == other.year;
    }
};

static bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static bool isValidDate(const Date& d) {
    if (d.year < 1) return false;
    if (d.month < 1 || d.month > 12) return false;
    if (d.day < 1) return false;

    int daysInMonth[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (isLeapYear(d.year)) {
        daysInMonth[1] = 29;
    }

    return d.day <= daysInMonth[d.month - 1];
}

static vector<Date> generateDates(int n) {
    mt19937 rng(2025);
    uniform_int_distribution<int> dayDist(1, 35);
    uniform_int_distribution<int> monthDist(1, 13);
    uniform_int_distribution<int> yearDist(1900, 2100);

    vector<Date> data;
    data.reserve(n);

    for (int i = 0; i < n; ++i) {
        data.push_back({
            dayDist(rng),
            monthDist(rng),
            yearDist(rng)
        });
    }

    return data;
}

static vector<Date> findInvalidSequential(const vector<Date>& data) {
    vector<Date> result;

    for (const auto& d : data) {
        if (!isValidDate(d)) {
            result.push_back(d);
        }
    }

    return result;
}

static vector<Date> findInvalidParallel(const vector<Date>& data, int threads) {
    const int n = static_cast<int>(data.size());
    const int T = max(1, min(threads, n));

    vector<vector<Date>> localResults(T);
    vector<thread> workers;

    const int chunk = (n + T - 1) / T;

    for (int t = 0; t < T; ++t) {
        workers.emplace_back([&, t] {
            int begin = t * chunk;
            int end = min(n, begin + chunk);

            for (int i = begin; i < end; ++i) {
                if (!isValidDate(data[i])) {
                    localResults[t].push_back(data[i]);
                }
            }
        });
    }

    for (auto& th : workers) {
        th.join();
    }

    vector<Date> result;
    size_t total = 0;

    for (const auto& v : localResults) {
        total += v.size();
    }

    result.reserve(total);

    for (const auto& v : localResults) {
        result.insert(result.end(), v.begin(), v.end());
    }

    return result;
}

static void printDates(const vector<Date>& dates, const string& title) {
    cout << title << " (count = " << dates.size() << "):\n";

    for (const auto& d : dates) {
        cout << setfill('0')
             << setw(2) << d.day << "."
             << setw(2) << d.month << "."
             << setw(4) << d.year
             << setfill(' ') << "\n";
    }
}

void runPart2() {
    const int N = 100;
    const int threads = 4;

    vector<Date> data = generateDates(N);

    StopWatch sw1;
    vector<Date> seqInvalid = findInvalidSequential(data);
    double seqTime = sw1.elapsedMs();

    StopWatch sw2;
    vector<Date> parInvalid = findInvalidParallel(data, threads);
    double parTime = sw2.elapsedMs();

    printDates(parInvalid, "Invalid dates");

    cout << "N = " << N << ", threads = " << threads << "\n";
    cout << fixed << setprecision(3);
    cout << "Sequential time: " << seqTime << " ms, invalid = "
         << seqInvalid.size() << "\n";
    cout << "Parallel time:   " << parTime << " ms, invalid = "
         << parInvalid.size() << "\n";

    double speedup = (parTime > 0.0) ? seqTime / parTime : 0.0;
    cout << "Speedup: " << speedup << "\n";

    bool equalResults =
        seqInvalid.size() == parInvalid.size() &&
        equal(seqInvalid.begin(), seqInvalid.end(), parInvalid.begin());

    cout << "Results equal: " << (equalResults ? "yes" : "no") << "\n";

    
}