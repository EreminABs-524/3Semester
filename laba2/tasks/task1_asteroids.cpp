#include <iostream>
#include <sstream>
#include <string>
#include "../include/Stack.h"
using namespace std;

int main() {
    Stack st; 
    string token;
    string line;

    cout << "Input asteroids (example, 30R 10L 25L):\n";
    getline(cin, line);
    istringstream iss(line);

    while (iss >> token) {
        int sz = stoi(token.substr(0, token.size() - 1));
        char dir = token.back();
        bool destroyed = false;
        
        while (!st.empty()) {
            string top_str = st.top();
            int top_sz = stoi(top_str.substr(0, top_str.size() - 1));
            char top_dir = top_str.back();
            
            if (top_dir == 'R' && dir == 'L') {
                if (top_sz > sz) {
                    st.pop();
                    st.push(to_string(top_sz - sz) + "R");
                    destroyed = true; break;
                } else if (top_sz < sz) {
                    st.pop();
                    sz = sz - top_sz;
                } else {
                    st.pop(); destroyed = true; break;
                }
            } else break;
        }
        if (!destroyed) st.push(to_string(sz) + string(1, dir));
    }

    Stack res;
    while(!st.empty()) res.push(st.pop());
    
    cout << "Result: [";
    while(!res.empty()) {
        string s = res.pop();
        cout << "('" << s.substr(0, s.size()-1) << "', '" << s.back() << "')";
        if(!res.empty()) cout << ", ";
    }
    cout << "]\n";
    return 0;
}