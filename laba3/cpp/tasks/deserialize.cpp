#include <iostream>
#include <fstream>
#include <string>
#include "../include/Array.h"
#include "../include/SinglyList.h"
#include "../include/DoublyList.h"
#include "../include/Stack.h"
#include "../include/Queue.h"
#include "../include/HashTable.h"
#include "../include/BST.h"

using namespace std;

void printHeader(const string& title) {

    cout << "  " << title << "\n";
}

string getFilename() {
    cout << "Введите имя бинарного файла: ";
    string filename;
    cin >> filename;
    return filename;
}

void deserializeArray() {
    printHeader("ДЕСЕРИАЛИЗАЦИЯ ARRAY (МАССИВ)");
    string filename = getFilename();
    // Проверка существования файла
    ifstream check(filename, ios::binary);
    if (!check) {
        cout << "Ошибка: файл '" << filename << "' не найден!\n";
        return;
    }
    check.close();

    Array arr;
    try {
        arr.deserializeBinary(filename);
        cout << "Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка десериализации: " << e.what() << "\n";
        return;
    }

    cout << "--- Содержимое массива ---\n";
    cout << "Размер: " << arr.len() << "\n";
    cout << "Элементы: ";
    for (int i = 0; i < arr.len(); i++) {
        cout << arr.get(i);
        if (i < arr.len() - 1) cout << ", ";
    }
    cout << "\n";
}

void deserializeSinglyList() {
    string filename = getFilename();
    printHeader("ДЕСЕРИАЛИЗАЦИЯ SINGLYLIST (ОДНОСВЯЗНЫЙ СПИСОК)");

    ifstream check(filename, ios::binary);
    if (!check) {
        cout << "Ошибка: файл '" << filename << "' не найден!\n";
        return;
    }
    check.close();

    SinglyList list;
    try {
        list.deserializeBinary(filename);
        cout << "Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка десериализации: " << e.what() << "\n";
        return;
    }

    cout << "--- Содержимое списка ---\n";
    cout << "Размер: " << list.getSize() << "\n";
    cout << "Элементы: ";
    list.print();
}

void deserializeDoublyList() {
    string filename = getFilename();
    printHeader("ДЕСЕРИАЛИЗАЦИЯ DOUBLYLIST (ДВУСВЯЗНЫЙ СПИСОК)");

    ifstream check(filename, ios::binary);
    if (!check) {
        cout << "Ошибка: файл '" << filename << "' не найден!\n";
        return;
    }
    check.close();

    DoublyList list;
    try {
        list.deserializeBinary(filename);
        cout << "Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка десериализации: " << e.what() << "\n";
        return;
    }

    cout << "--- Содержимое списка ---\n";
    cout << "Размер: " << list.getSize() << "\n";
    cout << "Прямой порядок: ";
    list.print();
    cout << "Обратный порядок: ";
    list.printReverse();
}

void deserializeStack() {
    string filename = getFilename();
    printHeader("ДЕСЕРИАЛИЗАЦИЯ STACK (СТЕК)");

    ifstream check(filename, ios::binary);
    if (!check) {
        cout << "Ошибка: файл '" << filename << "' не найден!\n";
        return;
    }
    check.close();

    Stack st;
    try {
        st.deserializeBinary(filename);
        cout << "Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка десериализации: " << e.what() << "\n";
        return;
    }

    cout << "--- Содержимое стека ---\n";
    cout << "Размер: " << st.getSize() << "\n";
    cout << "Верхний элемент: " << st.top() << "\n";
    cout << "Элементы (от вершины ко дну): ";
    st.print();
}

void deserializeQueue() {
    string filename = getFilename();
    printHeader("ДЕСЕРИАЛИЗАЦИЯ QUEUE (ОЧЕРЕДЬ)");

    ifstream check(filename, ios::binary);
    if (!check) {
        cout << "Ошибка: файл '" << filename << "' не найден!\n";
        return;
    }
    check.close();

    Queue q;
    try {
        q.deserializeBinary(filename);
        cout << "Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка десериализации: " << e.what() << "\n";
        return;
    }

    cout << "--- Содержимое очереди ---\n";
    cout << "Размер: " << q.getSize() << "\n";
    cout << "Первый элемент: " << q.front() << "\n";
    cout << "Элементы: ";
    q.print();
}

void deserializeHashTableChaining() {
    string filename = getFilename();
    printHeader("ДЕСЕРИАЛИЗАЦИЯ HASHTABLECHAINING (ХЕШ-ТАБЛИЦА ЦЕПОЧКАМИ)");

    ifstream check(filename, ios::binary);
    if (!check) {
        cout << "Ошибка: файл '" << filename << "' не найден!\n";
        return;
    }
    check.close();

    HashTableChaining ht;
    try {
        ht.deserializeBinary(filename);
        cout << "Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка десериализации: " << e.what() << "\n";
        return;
    }

    cout << "--- Содержимое хеш-таблицы ---\n";
    cout << "Размер: " << ht.getSize() << "\n";
    ht.print();
}

void deserializeHashTableCuckoo() {
    string filename = getFilename();
    printHeader("ДЕСЕРИАЛИЗАЦИЯ HASHTABLECUCKOO (ХЕШ-ТАБЛИЦА КУКУШКИ)");

    ifstream check(filename, ios::binary);
    if (!check) {
        cout << "Ошибка: файл '" << filename << "' не найден!\n";
        return;
    }
    check.close();

    HashTableCuckoo ht;
    try {
        ht.deserializeBinary(filename);
        cout << "Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка десериализации: " << e.what() << "\n";
        return;
    }

    cout << "--- Содержимое хеш-таблицы ---\n";
    ht.print();
}

void deserializeBST() {
    string filename = getFilename();
    printHeader("ДЕСЕРИАЛИЗАЦИЯ BST (БИНАРНОЕ ДЕРЕВО ПОИСКА)");

    ifstream check(filename, ios::binary);
    if (!check) {
        cout << "Ошибка: файл '" << filename << "' не найден!\n";
        return;
    }
    check.close();

    BST tree;
    try {
        tree.deserializeBinary(filename);
        cout << "Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка десериализации: " << e.what() << "\n";
        return;
    }

    cout << "--- Содержимое дерева ---\n";
    cout << "Обход в ширину (BFS): ";
    tree.print();
    cout << "Дерево полное (ISFULL): " << (tree.isFull() ? "TRUE" : "FALSE") << "\n";
}

int main(int argc, char* argv[]) {
    string filename;

    // Если файл передан как аргумент командной строки
    if (argc > 1) {
        filename = argv[1];
        cout << "Файл из аргумента: " << filename << "\n";
    } else {
        printHeader("ДЕСЕРИАЛИЗАЦИЯ БИНАРНОГО ФАЙЛА");
    }

    cout << "\nВыберите тип структуры:\n";
    cout << "  1. Array (Массив)\n";
    cout << "  2. SinglyList (Односвязный список)\n";
    cout << "  3. DoublyList (Двусвязный список)\n";
    cout << "  4. Stack (Стек)\n";
    cout << "  5. Queue (Очередь)\n";
    cout << "> ";

    int choice;
    cin >> choice;

    switch (choice) {
        case 1: deserializeArray(); break;
        case 2: deserializeSinglyList(); break;
        case 3: deserializeDoublyList(); break;
        case 4: deserializeStack(); break;
        case 5: deserializeQueue(); break;
        default:
            cout << "Неверный выбор. Допустимые значения: 1-8\n";
            return 1;
    }

    return 0;
}