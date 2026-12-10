#include <iostream>
#include <chrono>
#include <string>
#include "../include/Array.h"
#include "../include/SinglyList.h"
#include "../include/DoublyList.h"
#include "../include/Stack.h"
#include "../include/Queue.h"
#include "../include/HashTable.h"
#include "../include/BST.h"

int main() {
    const int N = 10000;

    std::cout << "Запуск бенчмарков (N = " << N << " элементов)..." << std::endl;
    std::cout << "---------------------------------------------------" << std::endl;
    std::cout << std::endl;

    // Array::push_back
    {
        Array arr;
        auto start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            arr.push(std::to_string(i));
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        std::cout << "Array::push_back:\t\t" << us << " мкс" << std::endl;
    }

    // ForwardList::push_back (SinglyList)
    {
        SinglyList list;
        auto start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            list.pushTail(std::to_string(i));
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        std::cout << "ForwardList::push_back:\t" << us << " мкс" << std::endl;
    }

    // DoublyList::push_back
    {
        DoublyList list;
        auto start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            list.pushTail(std::to_string(i));
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        std::cout << "DoublyList::push_back:\t" << us << " мкс" << std::endl;
    }

    // Stack::push
    {
        Stack st;
        auto start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            st.push(std::to_string(i));
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        std::cout << "Stack::push:\t\t" << us << " мкс" << std::endl;
    }

    // Queue::push
    {
        Queue q;
        auto start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            q.push(std::to_string(i));
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        std::cout << "Queue::push:\t\t" << us << " мкс" << std::endl;
    }

    // HashTable::insert
    {
        HashTableChaining ht;
        auto start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            ht.insert("key_" + std::to_string(i), "val_" + std::to_string(i));
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        std::cout << "HashTable::insert:\t" << us << " мкс" << std::endl;
    }

    // BST::insert
    {
        BST tree;
        auto start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            tree.insert(i);
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        std::cout << "BST::insert:\t\t" << us << " мкс" << std::endl;
    }

    std::cout << std::endl;
    std::cout << "---------------------------------------------------" << std::endl;
    std::cout << "Бенчмарк завершён!" << std::endl;

    return 0;
}