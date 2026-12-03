#include <iostream>
#include <string>
#include "../include/LFUCache.h"

using namespace std;

int main() {
    int capacity, q;
    
    // 1. Читаем емкость и количество запросов
    cout << "cap = ";
    cin >> capacity;
    cout << ", Q = ";
    cin >> q;
    
    LFUCache cache(capacity);
    string cmd;
    int x, y;
    bool first_out = true;

    cout << "Queries = ";
    
    // 2. Читаем запросы
    for (int i = 0; i < q; ++i) {
        cin >> cmd;
        if (cmd == "SET") {
            cin >> x >> y;
            cache.put(x, y);
        } else if (cmd == "GET") {
            cin >> x;
            int res = cache.get(x);
            
            // Выводим результаты GET через пробел
            if (!first_out) cout << " ";
            cout << res;
            first_out = false;
        }
    }
    
    cout << "." << endl;
    return 0;
}