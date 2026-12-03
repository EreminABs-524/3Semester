#include <iostream>
#include <sstream>
#include <string>
#include "../include/Array.h"

using namespace std;

int main() {
    Array arr;
    int target;
    string line;

    // Запрашиваем целевую сумму
    cout << "Input target sum: ";
    if (!(cin >> target)) return 1;
    cin.ignore(); // Очищаем буфер потока после ввода числа, чтобы getline работал корректно

    // Запрашиваем массив
    cout << "Input elemets of array (example, 4 -7 1 5 -4 0 -3 2 4 1):\n";
    getline(cin, line);
    istringstream iss(line);

    int num;
    while (iss >> num) {
        arr.push(to_string(num));
    }

    if (arr.len() == 0) {
        cout << "Array is empty!\n";
        return 0;
    }

    // Поиск подмассивов
    cout << "\nSubarray with sum " << target << ":\n";
    bool found = false;

    for (int i = 0; i < arr.len(); i++) {
        int sum = 0;
        for (int j = i; j < arr.len(); j++) {
            sum += stoi(arr.get(j));
            if (sum == target) {
                found = true;
                cout << "[";
                for (int k = i; k <= j; k++) {
                    cout << arr.get(k) << (k < j ? ", " : "");
                }
                cout << "]\n";
            }
        }
    }

    if (!found) {
        cout << "Subarray without any sum.\n";
    }

    return 0;
}