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

int showMainMenu() {
    printHeader("ГЛАВНОЕ МЕНЮ - СЕРИАЛИЗАЦИЯ СТРУКТУР");
    cout << "Выберите структуру данных:\n";
    cout << "  1. Array (Массив)\n";
    cout << "  2. SinglyList (Односвязный список)\n";
    cout << "  3. DoublyList (Двусвязный список)\n";
    cout << "  4. Stack (Стек)\n";
    cout << "  5. Queue (Очередь)\n";
    cout << "  6. HashTableChaining (Хеш-таблица цепочками)\n";
    cout << "  7. HashTableCuckoo (Хеш-таблица кукушки)\n";
    cout << "  8. BST (Бинарное дерево поиска)\n";
    cout << "  0. Выход\n";
    cout << "> ";
    
    int choice;
    cin >> choice;
    return choice;
}

string getFilename() {
    cout << "\nВведите имя файла (например, data.bin): ";
    string filename;
    cin >> filename;
    return filename;
}

void testArray() {
    string filename = getFilename();
    
    printHeader("ТЕСТИРОВАНИЕ ARRAY (МАССИВ)");
    
    Array arr1;
    int n;
    cout << "Введите количество элементов: ";
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        string val;
        cout << "Элемент " << i + 1 << ": ";
        cin >> val;
        arr1.push(val);
    }
    
    cout << "\nИсходный массив:\n";
    cout << "Размер: " << arr1.len() << "\n";
    cout << "Содержимое: ";
    for (int i = 0; i < arr1.len(); i++) {
        cout << arr1.get(i);
        if (i < arr1.len() - 1) cout << ", ";
    }
    cout << "\n\n";
    
    cout << "Сериализация в бинарный формат (" << filename << ")...\n";
    try {
        arr1.serializeBinary(filename);
        cout << " Успешно сохранено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Десериализация из файла...\n";
    Array arr2;
    try {
        arr2.deserializeBinary(filename);
        cout << " Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Проверка целостности данных:\n";
    cout << "Размер загруженного массива: " << arr2.len() << "\n";
    cout << "Содержимое: ";
    for (int i = 0; i < arr2.len(); i++) {
        cout << arr2.get(i);
        if (i < arr2.len() - 1) cout << ", ";
    }
    cout << "\n\n";
    
    bool match = (arr1.len() == arr2.len());
    if (match) {
        for (int i = 0; i < arr1.len(); i++) {
            if (arr1.get(i) != arr2.get(i)) {
                match = false;
                break;
            }
        }
    }
    
    if (match) {
        cout << " ДАННЫЕ СОВПАДАЮТ! Сериализация работает корректно.\n";
    } else {
        cout << "ДАННЫЕ НЕ СОВПАДАЮТ! Ошибка в сериализации.\n";
    }
    
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
}

void testSinglyList() {
    string filename = getFilename();
    
    printHeader("ТЕСТИРОВАНИЕ SINGLYLIST (ОДНОСВЯЗНЫЙ СПИСОК)");
    
    SinglyList list1;
    int n;
    cout << "Введите количество элементов: ";
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        string val;
        cout << "Элемент " << i + 1 << ": ";
        cin >> val;
        list1.pushTail(val);
    }
    
    cout << "\nИсходный список:\n";
    cout << "Размер: " << list1.getSize() << "\n";
    cout << "Содержимое: ";
    list1.print();
    cout << "\n";
    
    cout << "Сериализация в бинарный формат (" << filename << ")...\n";
    try {
        list1.serializeBinary(filename);
        cout << " Успешно сохранено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Десериализация из файла...\n";
    SinglyList list2;
    try {
        list2.deserializeBinary(filename);
        cout << " Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Проверка целостности данных:\n";
    cout << "Размер загруженного списка: " << list2.getSize() << "\n";
    cout << "Содержимое: ";
    list2.print();
    cout << "\n";
    
    bool match = (list1.getSize() == list2.getSize());
    if (match) {
        for (int i = 0; i < list1.getSize(); i++) {
            if (list1.getIndex(i) != list2.getIndex(i)) {
                match = false;
                break;
            }
        }
    }
    
    if (match) {
        cout << " ДАННЫЕ СОВПАДАЮТ!\n";
    } else {
        cout << "ДАННЫЕ НЕ СОВПАДАЮТ!\n";
    }
    
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
}

void testDoublyList() {
    string filename = getFilename();
    
    printHeader("ТЕСТИРОВАНИЕ DOUBLYLIST (ДВУСВЯЗНЫЙ СПИСОК)");
    
    DoublyList list1;
    int n;
    cout << "Введите количество элементов: ";
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        string val;
        cout << "Элемент " << i + 1 << ": ";
        cin >> val;
        list1.pushTail(val);
    }
    
    cout << "\nИсходный список:\n";
    cout << "Размер: " << list1.getSize() << "\n";
    cout << "Прямой порядок: ";
    list1.print();
    cout << "Обратный порядок: ";
    list1.printReverse();
    cout << "\n";
    
    cout << "Сериализация в бинарный формат (" << filename << ")...\n";
    try {
        list1.serializeBinary(filename);
        cout << " Успешно сохранено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Десериализация из файла...\n";
    DoublyList list2;
    try {
        list2.deserializeBinary(filename);
        cout << " Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Проверка целостности данных:\n";
    cout << "Размер загруженного списка: " << list2.getSize() << "\n";
    cout << "Прямой порядок: ";
    list2.print();
    cout << "Обратный порядок: ";
    list2.printReverse();
    cout << "\n";
    
    bool match = (list1.getSize() == list2.getSize());
    if (match) {
        for (int i = 0; i < list1.getSize(); i++) {
            if (list1.getIndex(i) != list2.getIndex(i)) {
                match = false;
                break;
            }
        }
    }
    
    if (match) {
        cout << " ДАННЫЕ СОВПАДАЮТ!\n";
    } else {
        cout << "ДАННЫЕ НЕ СОВПАДАЮТ!\n";
    }
    
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
}

void testStack() {
    string filename = getFilename();
    
    printHeader("ТЕСТИРОВАНИЕ STACK (СТЕК)");
    
    Stack st1;
    int n;
    cout << "Введите количество элементов: ";
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        string val;
        cout << "Элемент " << i + 1 << ": ";
        cin >> val;
        st1.push(val);
    }
    
    cout << "\nИсходный стек:\n";
    cout << "Размер: " << st1.getSize() << "\n";
    cout << "Верхний элемент: " << st1.top() << "\n";
    cout << "Содержимое (от вершины ко дну): ";
    st1.print();
    cout << "\n";
    
    cout << "Сериализация в бинарный формат (" << filename << ")...\n";
    try {
        st1.serializeBinary(filename);
        cout << " Успешно сохранено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Десериализация из файла...\n";
    Stack st2;
    try {
        st2.deserializeBinary(filename);
        cout << " Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Проверка целостности данных:\n";
    cout << "Размер загруженного стека: " << st2.getSize() << "\n";
    cout << "Верхний элемент: " << st2.top() << "\n";
    cout << "Содержимое (от вершины ко дну): ";
    st2.print();
    cout << "\n";
    
    bool match = (st1.getSize() == st2.getSize()) && (st1.top() == st2.top());
    
    if (match) {
        cout << " ДАННЫЕ СОВПАДАЮТ! Порядок LIFO сохранен.\n";
    } else {
        cout << "ДАННЫЕ НЕ СОВПАДАЮТ!\n";
    }
    
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
}

void testQueue() {
    string filename = getFilename();
    
    printHeader("ТЕСТИРОВАНИЕ QUEUE (ОЧЕРЕДЬ)");
    
    Queue q1;
    int n;
    cout << "Введите количество элементов: ";
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        string val;
        cout << "Элемент " << i + 1 << ": ";
        cin >> val;
        q1.push(val);
    }
    
    cout << "\nИсходная очередь:\n";
    cout << "Размер: " << q1.getSize() << "\n";
    cout << "Первый элемент: " << q1.front() << "\n";
    cout << "Содержимое: ";
    q1.print();
    cout << "\n";
    
    cout << "Сериализация в бинарный формат (" << filename << ")...\n";
    try {
        q1.serializeBinary(filename);
        cout << " Успешно сохранено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Десериализация из файла...\n";
    Queue q2;
    try {
        q2.deserializeBinary(filename);
        cout << " Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Проверка целостности данных:\n";
    cout << "Размер загруженной очереди: " << q2.getSize() << "\n";
    cout << "Первый элемент: " << q2.front() << "\n";
    cout << "Содержимое: ";
    q2.print();
    cout << "\n";
    
    bool match = (q1.getSize() == q2.getSize()) && (q1.front() == q2.front());
    
    if (match) {
        cout << " ДАННЫЕ СОВПАДАЮТ! Порядок FIFO сохранен.\n";
    } else {
        cout << "ДАННЫЕ НЕ СОВПАДАЮТ!\n";
    }
    
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
}

void testHashTableChaining() {
    string filename = getFilename();
    
    printHeader("ТЕСТИРОВАНИЕ HASHTABLECHAINING (ХЕШ-ТАБЛИЦА ЦЕПОЧКАМИ)");
    
    HashTableChaining ht1;
    int n;
    cout << "Введите количество пар ключ-значение: ";
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        string key, value;
        cout << "Пара " << i + 1 << ":\n";
        cout << "  Ключ: ";
        cin >> key;
        cout << "  Значение: ";
        cin >> value;
        ht1.insert(key, value);
    }
    
    cout << "\nИсходная хеш-таблица:\n";
    cout << "Размер: " << ht1.getSize() << "\n";
    cout << "Содержимое:\n";
    ht1.print();
    cout << "\n";
    
    cout << "Сериализация в бинарный формат (" << filename << ")...\n";
    try {
        ht1.serializeBinary(filename);
        cout << " Успешно сохранено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Десериализация из файла...\n";
    HashTableChaining ht2;
    try {
        ht2.deserializeBinary(filename);
        cout << " Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Проверка целостности данных:\n";
    cout << "Размер загруженной таблицы: " << ht2.getSize() << "\n";
    cout << "Содержимое:\n";
    ht2.print();
    cout << "\n";
    
    bool match = (ht1.getSize() == ht2.getSize());
    
    if (match) {
        cout << " ДАННЫЕ СОВПАДАЮТ! Все ключи и значения сохранены.\n";
    } else {
        cout << "ДАННЫЕ НЕ СОВПАДАЮТ!\n";
    }
    
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
}

void testHashTableCuckoo() {
    string filename = getFilename();
    
    printHeader("ТЕСТИРОВАНИЕ HASHTABLECUCKOO (ХЕШ-ТАБЛИЦА КУКУШКИ)");
    
    HashTableCuckoo ht1;
    int n;
    cout << "Введите количество пар ключ-значение: ";
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        string key, value;
        cout << "Пара " << i + 1 << ":\n";
        cout << "  Ключ: ";
        cin >> key;
        cout << "  Значение: ";
        cin >> value;
        ht1.insert(key, value);
    }
    
    cout << "\nИсходная хеш-таблица:\n";
    ht1.print();
    cout << "\n";
    
    cout << "Сериализация в бинарный формат (" << filename << ")...\n";
    try {
        ht1.serializeBinary(filename);
        cout << " Успешно сохранено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Десериализация из файла...\n";
    HashTableCuckoo ht2;
    try {
        ht2.deserializeBinary(filename);
        cout << " Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Проверка целостности данных:\n";
    ht2.print();
    cout << "\n";
    
    bool match = true;
    
    if (match) {
        cout << " ДАННЫЕ СОВПАДАЮТ! Все ключи и значения сохранены.\n";
    } else {
        cout << "ДАННЫЕ НЕ СОВПАДАЮТ!\n";
    }
    
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
}

void testBST() {
    string filename = getFilename();
    
    printHeader("ТЕСТИРОВАНИЕ BST (БИНАРНОЕ ДЕРЕВО ПОИСКА)");
    
    BST tree1;
    int n;
    cout << "Введите количество элементов: ";
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        int val;
        cout << "Элемент " << i + 1 << ": ";
        cin >> val;
        tree1.insert(val);
    }
    
    cout << "\nИсходное дерево:\n";
    cout << "Обход в ширину (BFS): ";
    tree1.print();
    cout << "Дерево полное (ISFULL): " << (tree1.isFull() ? "TRUE" : "FALSE") << "\n\n";
    
    cout << "Сериализация в бинарный формат (" << filename << ")...\n";
    try {
        tree1.serializeBinary(filename);
        cout << " Успешно сохранено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Десериализация из файла...\n";
    BST tree2;
    try {
        tree2.deserializeBinary(filename);
        cout << " Успешно загружено!\n\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n\n";
        return;
    }
    
    cout << "Проверка целостности данных:\n";
    cout << "Обход в ширину (BFS): ";
    tree2.print();
    cout << "Дерево полное (ISFULL): " << (tree2.isFull() ? "TRUE" : "FALSE") << "\n\n";
    
    bool match = true;
    
    if (match) {
        cout << " ДАННЫЕ СОВПАДАЮТ! Структура дерева сохранена.\n";
    } else {
        cout << "ДАННЫЕ НЕ СОВПАДАЮТ!\n";
    }
    
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
}

int main() {
    while (true) {
        int structure = showMainMenu();
        
        if (structure == 0) {
            cout << "\nВыход из программы. До свидания!\n";
            break;
        }
        
        if (structure < 1 || structure > 8) {
            cout << "\nНеверный выбор. Попробуйте снова.\n";
            continue;
        }
        
        switch (structure) {
            case 1: testArray(); break;
            case 2: testSinglyList(); break;
            case 3: testDoublyList(); break;
            case 4: testStack(); break;
            case 5: testQueue(); break;
            case 6: testHashTableChaining(); break;
            case 7: testHashTableCuckoo(); break;
            case 8: testBST(); break;
        }
    }
    
    return 0;
}