#include "../include/HashTable.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <fstream>
#include <sstream>
// BloomFilter
BloomFilter::BloomFilter() : bits(0) {}

int BloomFilter::hash(const std::string& key) const {
    unsigned int h = 0;
    for (char c : key) h = h * 31 + c;
    return h % 32;
}

void BloomFilter::add(const std::string& key) {
    bits |= (1u << hash(key));
}

bool BloomFilter::mightContain(const std::string& key) const {
    return (bits & (1u << hash(key))) != 0;
}

unsigned int BloomFilter::getBits() const { return bits; }

// HashTableChaining
ChainNode::ChainNode(const std::string& k, const std::string& v)
    : key(k), value(v), next(nullptr) {}

HashTableChaining::HashTableChaining() : capacity(16), size(0) {
    table = new ChainNode*[capacity];
    for (int i = 0; i < capacity; ++i) table[i] = nullptr;
}

HashTableChaining::~HashTableChaining() {
    for (int i = 0; i < capacity; ++i) {
        ChainNode* cur = table[i];
        while (cur) {
            ChainNode* t = cur;
            cur = cur->next;
            delete t;
        }
    }
    delete[] table;
}

int HashTableChaining::hash(const std::string& key) const {
    unsigned int h = 0;
    for (char c : key) h = h * 31 + c;
    return h % capacity;
}

void HashTableChaining::insert(const std::string& key, const std::string& value) {
    bloom.add(key);
    int idx = hash(key);
    ChainNode* cur = table[idx];
    while (cur) {
        if (cur->key == key) { cur->value = value; return; }
        cur = cur->next;
    }
    ChainNode* node = new ChainNode(key, value);
    node->next = table[idx];
    table[idx] = node;
    size++;
}

std::string HashTableChaining::get(const std::string& key) const {
    if (!bloom.mightContain(key)) return "NOT_FOUND";
    int idx = hash(key);
    ChainNode* cur = table[idx];
    while (cur) {
        if (cur->key == key) return cur->value;
        cur = cur->next;
    }
    return "NOT_FOUND";
}

bool HashTableChaining::remove(const std::string& key) {
    int idx = hash(key);
    ChainNode* cur = table[idx];
    ChainNode* prev = nullptr;
    while (cur) {
        if (cur->key == key) {
            if (prev) prev->next = cur->next;
            else table[idx] = cur->next;
            delete cur;
            size--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

int HashTableChaining::getSize() const { return size; }

void HashTableChaining::print() const {
    for (int i = 0; i < capacity; ++i) {
        if (table[i]) {
            std::cout << "[" << i << "]: ";
            ChainNode* cur = table[i];
            while (cur) {
                std::cout << "(" << cur->key << ":" << cur->value << ") -> ";
                cur = cur->next;
            }
            std::cout << "NULL\n";
        }
    }
}

void HashTableChaining::serializeText(const std::string& filename) const {
    std::ofstream out(filename);
    out << size << "\n";
    for (int i = 0; i < capacity; ++i) {
        ChainNode* cur = table[i];
        while (cur) {
            out << cur->key << " " << cur->value << "\n";
            cur = cur->next;
        }
    }
    out.close();
}

void HashTableChaining::deserializeText(const std::string& filename) {
    std::ifstream in(filename);
    for (int i = 0; i < capacity; ++i) {
        ChainNode* cur = table[i];
        while (cur) { ChainNode* t = cur; cur = cur->next; delete t; }
        table[i] = nullptr;
    }
    size = 0;
    int n; in >> n;
    for (int i = 0; i < n; ++i) {
        std::string k, v; in >> k >> v;
        insert(k, v);
    }
    in.close();
}

void HashTableChaining::serializeBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    out.write(reinterpret_cast<const char*>(&size), sizeof(int));
    for (int i = 0; i < capacity; ++i) {
        ChainNode* cur = table[i];
        while (cur) {
            int klen = cur->key.length();
            int vlen = cur->value.length();
            out.write(reinterpret_cast<const char*>(&klen), sizeof(int));
            out.write(cur->key.c_str(), klen);
            out.write(reinterpret_cast<const char*>(&vlen), sizeof(int));
            out.write(cur->value.c_str(), vlen);
            cur = cur->next;
        }
    }
    out.close();
}

void HashTableChaining::deserializeBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    for (int i = 0; i < capacity; ++i) {
        ChainNode* cur = table[i];
        while (cur) { ChainNode* t = cur; cur = cur->next; delete t; }
        table[i] = nullptr;
    }
    size = 0;
    int n; in.read(reinterpret_cast<char*>(&n), sizeof(int));
    for (int i = 0; i < n; ++i) {
        int klen, vlen;
        in.read(reinterpret_cast<char*>(&klen), sizeof(int));
        char* kbuf = new char[klen]; in.read(kbuf, klen);
        in.read(reinterpret_cast<char*>(&vlen), sizeof(int));
        char* vbuf = new char[vlen]; in.read(vbuf, vlen);
        insert(std::string(kbuf, klen), std::string(vbuf, vlen));
        delete[] kbuf; delete[] vbuf;
    }
    in.close();
}

// HashTableCuckoo
HashTableCuckoo::HashTableCuckoo() {
    table1 = new CuckooEntry[CAP];
    table2 = new CuckooEntry[CAP];
    occ1 = new bool[CAP]{false};
    occ2 = new bool[CAP]{false};
}

HashTableCuckoo::~HashTableCuckoo() {
    delete[] table1;
    delete[] table2;
    delete[] occ1;
    delete[] occ2;
}

int HashTableCuckoo::hash1(const std::string& key) const {
    unsigned int h = 0;
    for (char c : key) h = h * 31 + c;
    return h % CAP;
}

int HashTableCuckoo::hash2(const std::string& key) const {
    unsigned int h = 0;
    for (char c : key) h = h * 31 + c;
    return (h * 3 + 1) % CAP;
}

void HashTableCuckoo::insert(const std::string& key, const std::string& value) {
    bloom.add(key);
    CuckooEntry curr = {key, value};
    for (int i = 0; i < 20; ++i) {
        int idx1 = hash1(curr.key);
        if (!occ1[idx1]) {
            table1[idx1] = curr;
            occ1[idx1] = true;
            return;
        }
        std::swap(curr, table1[idx1]);
        int idx2 = hash2(curr.key);
        if (!occ2[idx2]) {
            table2[idx2] = curr;
            occ2[idx2] = true;
            return;
        }
        std::swap(curr, table2[idx2]);
    }
}

std::string HashTableCuckoo::get(const std::string& key) const {
    if (!bloom.mightContain(key)) return "NOT_FOUND";
    int idx1 = hash1(key);
    if (occ1[idx1] && table1[idx1].key == key) return table1[idx1].value;
    int idx2 = hash2(key);
    if (occ2[idx2] && table2[idx2].key == key) return table2[idx2].value;
    return "NOT_FOUND";
}

bool HashTableCuckoo::remove(const std::string& key) {
    int idx1 = hash1(key);
    if (occ1[idx1] && table1[idx1].key == key) {
        occ1[idx1] = false;
        return true;
    }
    int idx2 = hash2(key);
    if (occ2[idx2] && table2[idx2].key == key) {
        occ2[idx2] = false;
        return true;
    }
    return false;
}

void HashTableCuckoo::print() const {
    std::cout << "Table 1:\n";
    for (int i = 0; i < CAP; ++i) {
        if (occ1[i]) std::cout << "  [" << i << "]: " << table1[i].key << " -> " << table1[i].value << "\n";
    }
    std::cout << "Table 2:\n";
    for (int i = 0; i < CAP; ++i) {
        if (occ2[i]) std::cout << "  [" << i << "]: " << table2[i].key << " -> " << table2[i].value << "\n";
    }
}

void HashTableCuckoo::serializeText(const std::string& filename) const {
    std::ofstream out(filename);
    for (int i = 0; i < CAP; ++i) {
        if (occ1[i]) out << "1 " << table1[i].key << " " << table1[i].value << "\n";
        if (occ2[i]) out << "2 " << table2[i].key << " " << table2[i].value << "\n";
    }
    out.close();
}

void HashTableCuckoo::deserializeText(const std::string& filename) {
    std::ifstream in(filename);
    for (int i = 0; i < CAP; ++i) { occ1[i] = false; occ2[i] = false; }
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        int tbl; std::string k, v;
        std::istringstream iss(line);
        iss >> tbl >> k >> v;
        insert(k, v);
    }
    in.close();
}

void HashTableCuckoo::serializeBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    int count = 0;
    for (int i = 0; i < CAP; ++i) {
        if (occ1[i]) count++;
        if (occ2[i]) count++;
    }
    out.write(reinterpret_cast<const char*>(&count), sizeof(int));
    for (int i = 0; i < CAP; ++i) {
        if (occ1[i]) {
            char tbl = 1;
            out.write(&tbl, 1);
            int klen = table1[i].key.length();
            int vlen = table1[i].value.length();
            out.write(reinterpret_cast<const char*>(&klen), sizeof(int));
            out.write(table1[i].key.c_str(), klen);
            out.write(reinterpret_cast<const char*>(&vlen), sizeof(int));
            out.write(table1[i].value.c_str(), vlen);
        }
        if (occ2[i]) {
            char tbl = 2;
            out.write(&tbl, 1);
            int klen = table2[i].key.length();
            int vlen = table2[i].value.length();
            out.write(reinterpret_cast<const char*>(&klen), sizeof(int));
            out.write(table2[i].key.c_str(), klen);
            out.write(reinterpret_cast<const char*>(&vlen), sizeof(int));
            out.write(table2[i].value.c_str(), vlen);
        }
    }
    out.close();
}

void HashTableCuckoo::deserializeBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    for (int i = 0; i < CAP; ++i) { occ1[i] = false; occ2[i] = false; }
    int count; in.read(reinterpret_cast<char*>(&count), sizeof(int));
    for (int i = 0; i < count; ++i) {
        char tbl; in.read(&tbl, 1);
        int klen, vlen;
        in.read(reinterpret_cast<char*>(&klen), sizeof(int));
        char* kbuf = new char[klen]; in.read(kbuf, klen);
        in.read(reinterpret_cast<char*>(&vlen), sizeof(int));
        char* vbuf = new char[vlen]; in.read(vbuf, vlen);
        insert(std::string(kbuf, klen), std::string(vbuf, vlen));
        delete[] kbuf; delete[] vbuf;
    }
    in.close();
}