#include "../include/Array.h"
#include <iostream>
#include <stdexcept>

Array::Array() : data(nullptr), size(0), capacity(0) {}

Array::~Array() {
    delete[] data;
}

Array::Array(Array&& other) noexcept
    : data(other.data), size(other.size), capacity(other.capacity) {
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
}

Array& Array::operator=(Array&& other) noexcept {
    if (this != &other) {
        delete[] data;
        data = other.data;
        size = other.size;
        capacity = other.capacity;
        other.data = nullptr;
        other.size = 0;
        other.capacity = 0;
    }
    return *this;
}

void Array::resize(int new_capacity) {
    std::string* new_data = new std::string[new_capacity];
    for (int i = 0; i < size; ++i) {
        new_data[i] = data[i];
    }
    delete[] data;
    data = new_data;
    capacity = new_capacity;
}

void Array::push(const std::string& val) {
    if (size >= capacity) {
        resize(capacity == 0 ? 1 : capacity * 2);
    }
    data[size++] = val;
}

void Array::insert(int idx, const std::string& val) {
    if (idx < 0 || idx > size) return;
    if (size >= capacity) {
        resize(capacity == 0 ? 1 : capacity * 2);
    }
    for (int i = size; i > idx; --i) {
        data[i] = data[i - 1];
    }
    data[idx] = val;
    size++;
}

bool Array::del(int idx) {
    if (idx < 0 || idx >= size) return false;
    for (int i = idx; i < size - 1; ++i) {
        data[i] = data[i + 1];
    }
    size--;
    return true;
}

std::string Array::get(int idx) const {
    if (idx < 0 || idx >= size) return "ERROR";
    return data[idx];
}

int Array::len() const { return size; }

bool Array::replace(int idx, const std::string& val) {
    if (idx < 0 || idx >= size) return false;
    data[idx] = val;
    return true;
}

void Array::print() const {
    for (int i = 0; i < size; ++i) {
        std::cout << data[i] << " ";
    }
    std::cout << "\n";
}

// Текстовая сериализация
void Array::serializeText(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Cannot open file");
    out << size << "\n";
    for (int i = 0; i < size; ++i) {
        out << data[i] << "\n";
    }
    out.close();
}

void Array::deserializeText(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) throw std::runtime_error("Cannot open file");
    delete[] data;
    int n;
    in >> n;
    capacity = n;
    size = n;
    data = new std::string[capacity];
    for (int i = 0; i < n; ++i) {
        in >> data[i];
    }
    in.close();
}

// Бинарная сериализация
void Array::serializeBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    out.write(reinterpret_cast<const char*>(&size), sizeof(int));
    for (int i = 0; i < size; ++i) {
        int len = data[i].length();
        out.write(reinterpret_cast<const char*>(&len), sizeof(int));
        out.write(data[i].c_str(), len);
    }
    out.close();
}

void Array::deserializeBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    delete[] data;
    int n;
    in.read(reinterpret_cast<char*>(&n), sizeof(int));
    capacity = n;
    size = n;
    data = new std::string[capacity];
    for (int i = 0; i < n; ++i) {
        int len;
        in.read(reinterpret_cast<char*>(&len), sizeof(int));
        char* buffer = new char[len];
        in.read(buffer, len);
        data[i] = std::string(buffer, len);
        delete[] buffer;
    }
    in.close();
}