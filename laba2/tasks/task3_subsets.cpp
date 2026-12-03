#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include "../include/HashSet.h"
using namespace std;

int main() {
    ifstream in("set.data"); 
    HashSet mySet; 
    string line; 
    bool found = false;
    while (getline(in, line)) {
        istringstream iss(line); 
        string t, n; int sz;
        iss >> t >> n >> sz;
        if (t == "SET" && n == "my_set") { 
            mySet.load(iss, sz); 
            found = true; 
            break; 
        }
    }
    if (!found) return 1;
    int sz = 0; 
    string* arr = mySet.toArray(sz);
    int total = 0; 
    int* nums = new int[sz];
    for (int i = 0; i < sz; i++) { 
        nums[i] = stoi(arr[i]); 
        total += nums[i]; 
    }
    delete[] arr;
    int target = total / 2; 
    bool* dp = new bool[target + 1]{false}; 
    dp[0] = true;
    for (int i = 0; i < sz; i++)
        for (int j = target; j >= nums[i]; j--)
            if (dp[j - nums[i]]) dp[j] = true;
    int sum1 = 0; 
    for (int i = target; i >= 0; i--) if (dp[i]) { 
        sum1 = i; 
        break; 
    }
    bool* used = new bool[sz]{false}; 
    int curr = sum1;
    for (int i = sz - 1; i >= 0; i--) {
        if (curr >= nums[i] && dp[curr - nums[i]]) { 
            used[i] = true; 
            curr -= nums[i]; 
        }
    }
    cout << "Sub1: "; 
    for (int i = 0; i < sz; i++) if (used[i]) cout << nums[i] << " ";
    cout << "\nSub2: "; 
    for (int i = 0; i < sz; i++) if (!used[i]) cout << nums[i] << " ";
    cout << "\nDiff: " << abs(sum1 - (total - sum1)) << "\n";
    delete[] nums; 
    delete[] dp; 
    delete[] used;
    return 0;
}