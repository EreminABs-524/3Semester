#pragma once
#include <string>

class Array {
private:
    std::string* data;
    int size;
    int capacity;
    void resize(int new_cap);
public:
    Array();
    ~Array();
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    void push(const std::string& val);
    int len() const;
    std::string get(int idx) const;
};