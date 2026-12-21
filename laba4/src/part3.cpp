#include "part3.hpp"

#include <iostream>
#include <utility>
#include <vector>

using namespace std;

class Banker {
    int n_;
    int m_;
    vector<vector<int>> allocation_;
    vector<vector<int>> maximum_;
    vector<vector<int>> need_;
    vector<int> available_;

public:
    Banker(vector<vector<int>> allocation,
           vector<vector<int>> maximum,
           vector<int> available)
        : n_(static_cast<int>(allocation.size())),
          m_(static_cast<int>(available.size())),
          allocation_(move(allocation)),
          maximum_(move(maximum)),
          available_(move(available)) {

        need_.assign(n_, vector<int>(m_, 0));

        for (int i = 0; i < n_; ++i) {
            for (int j = 0; j < m_; ++j) {
                need_[i][j] = maximum_[i][j] - allocation_[i][j];
            }
        }
    }

    void printState() const {
        cout << "Available: ";
        for (int x : available_) {
            cout << x << " ";
        }
        cout << "\n";

        cout << "PID  Allocation | Max | Need\n";

        for (int i = 0; i < n_; ++i) {
            cout << "P" << i << "   ";

            for (int j = 0; j < m_; ++j) {
                cout << allocation_[i][j] << " ";
            }

            cout << "| ";

            for (int j = 0; j < m_; ++j) {
                cout << maximum_[i][j] << " ";
            }

            cout << "| ";

            for (int j = 0; j < m_; ++j) {
                cout << need_[i][j] << " ";
            }

            cout << "\n";
        }
    }

    bool isSafe(vector<int>& seq) const {
        vector<int> work = available_;
        vector<bool> finish(n_, false);
        seq.clear();

        for (int step = 0; step < n_; ++step) {
            bool found = false;

            for (int i = 0; i < n_; ++i) {
                if (finish[i]) continue;

                bool canRun = true;

                for (int j = 0; j < m_; ++j) {
                    if (need_[i][j] > work[j]) {
                        canRun = false;
                        break;
                    }
                }

                if (canRun) {
                    for (int j = 0; j < m_; ++j) {
                        work[j] += allocation_[i][j];
                    }

                    finish[i] = true;
                    seq.push_back(i);
                    found = true;
                    break;
                }
            }

            if (!found) {
                break;
            }
        }

        return static_cast<int>(seq.size()) == n_;
    }

    bool request(int pid, const vector<int>& req) {
        for (int j = 0; j < m_; ++j) {
            if (req[j] > need_[pid][j]) {
                return false;
            }
        }

        for (int j = 0; j < m_; ++j) {
            if (req[j] > available_[j]) {
                return false;
            }
        }

        for (int j = 0; j < m_; ++j) {
            available_[j] -= req[j];
            allocation_[pid][j] += req[j];
            need_[pid][j] -= req[j];
        }

        vector<int> seq;

        if (isSafe(seq)) {
            return true;
        }

        for (int j = 0; j < m_; ++j) {
            available_[j] += req[j];
            allocation_[pid][j] -= req[j];
            need_[pid][j] += req[j];
        }

        return false;
    }
};

void runPart3() {
    cout << "\nЧасть 3. Алгоритм банкира, вариант 1\n";

    vector<vector<int>> allocation = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 2},
        {2, 1, 1},
        {0, 0, 2}
    };

    vector<vector<int>> maximum = {
        {7, 5, 3},
        {3, 2, 2},
        {9, 0, 2},
        {2, 2, 2},
        {4, 3, 3}
    };

    vector<int> available = {3, 3, 2};

    Banker banker(allocation, maximum, available);

    cout << "Initial state:\n";
    banker.printState();

    vector<int> seq;

    bool safe = banker.isSafe(seq);
    cout << "\nSafe state: " << (safe ? "yes" : "no") << "\n";

    if (safe) {
        cout << "Safe sequence: ";
        for (int p : seq) {
            cout << "P" << p << " ";
        }
        cout << "\n";
    }

    vector<int> req1 = {1, 0, 2};
    bool granted1 = banker.request(1, req1);

    cout << "\nRequest P1(1,0,2): "
         << (granted1 ? "granted" : "denied") << "\n";

    if (granted1) {
        banker.isSafe(seq);
        cout << "Safe sequence after P1 request: ";
        for (int p : seq) {
            cout << "P" << p << " ";
        }
        cout << "\n";
    }

    vector<int> req2 = {3, 3, 0};
    bool granted2 = banker.request(4, req2);

    cout << "\nRequest P4(3,3,0): "
         << (granted2 ? "granted" : "denied") << "\n";

    cout << "\nFinal state:\n";
    banker.printState();
}