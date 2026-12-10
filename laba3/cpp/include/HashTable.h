#pragma once
#include <string>

class BloomFilter {
private:
    unsigned int bits;
    int hash(const std::string& key) const;
public:
    BloomFilter();
    void add(const std::string& key);
    bool mightContain(const std::string& key) const;
    unsigned int getBits() const;
};

struct ChainNode {
    std::string key;
    std::string value;
    ChainNode* next;
    ChainNode(const std::string& k, const std::string& v);
};

class HashTableChaining {
private:
    ChainNode** table;
    int capacity;
    int size;
    BloomFilter bloom;
    int hash(const std::string& key) const;

public:
    HashTableChaining();
    ~HashTableChaining();
    HashTableChaining(const HashTableChaining&) = delete;
    HashTableChaining& operator=(const HashTableChaining&) = delete;

    void insert(const std::string& key, const std::string& value);
    std::string get(const std::string& key) const;
    bool remove(const std::string& key);
    int getSize() const;
    void print() const;

    void serializeText(const std::string& filename) const;
    void deserializeText(const std::string& filename);
    void serializeBinary(const std::string& filename) const;
    void deserializeBinary(const std::string& filename);
};

struct CuckooEntry {
    std::string key;
    std::string value;
};

class HashTableCuckoo {
private:
    CuckooEntry* table1;
    CuckooEntry* table2;
    bool* occ1;
    bool* occ2;
    static const int CAP = 11;
    BloomFilter bloom;
    int hash1(const std::string& key) const;
    int hash2(const std::string& key) const;

public:
    HashTableCuckoo();
    ~HashTableCuckoo();
    HashTableCuckoo(const HashTableCuckoo&) = delete;
    HashTableCuckoo& operator=(const HashTableCuckoo&) = delete;

    void insert(const std::string& key, const std::string& value);
    std::string get(const std::string& key) const;
    bool remove(const std::string& key);
    void print() const;

    void serializeText(const std::string& filename) const;
    void deserializeText(const std::string& filename);
    void serializeBinary(const std::string& filename) const;
    void deserializeBinary(const std::string& filename);
};