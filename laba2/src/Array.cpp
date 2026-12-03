#include "../include/Array.h"

Array::Array() : data(nullptr), size(0), capacity(0) {}
Array::~Array() { delete[] data; }

void Array::resize(int new_cap) {
    std::string* n = new std::string[new_cap];
    for (int i = 0; i < size; i++) n[i] = data[i];
    delete[] data; data = n; capacity = new_cap;
}

void Array::push(const std::string& val) {
    if (size >= capacity) resize(capacity == 0 ? 1 : capacity * 2);
    data[size++] = val;
}

int Array::len() const { return size; }

std::string Array::get(int idx) const {
    return (idx >= 0 && idx < size) ? data[idx] : "";
}