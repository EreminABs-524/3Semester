#pragma once
#include <string>
#include <fstream>

class Array {
private:
    std::string* data;
    int size;
    int capacity;
    void resize(int new_capacity);

public:
    Array();
    ~Array();
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;
    Array(Array&& other) noexcept;
    Array& operator=(Array&& other) noexcept;

    void push(const std::string& val);
    void insert(int idx, const std::string& val);
    bool del(int idx);
    std::string get(int idx) const;
    int len() const;
    bool replace(int idx, const std::string& val);
    void print() const;

    // Сериализация
    void serializeText(const std::string& filename) const;
    void deserializeText(const std::string& filename);
    void serializeBinary(const std::string& filename) const;
    void deserializeBinary(const std::string& filename);
};