#include <iostream>
#include "../include/BST.h"
using namespace std;

int main() {
    BST tree; 
    int val;
    cout << "Input sequence (0 - end):\n";
    while (cin >> val && val != 0) {
        int d = tree.insert(val);
        if (d != -1) cout << d << " ";
    }
    cout << "\n"; 
    return 0;
}