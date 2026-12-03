#pragma once
#include <string>

class BloomFilter {
    unsigned int bits;
    int hash(const std::string& key) const;
public:
    BloomFilter();
    void add(const std::string& key);
    bool mightContain(const std::string& key) const;
    unsigned int getBits() const { return bits; }
    int getHash(const std::string& key) const { return hash(key); }
};

// --- Метод цепочек ---
struct ChainNode {
    std::string key;
    std::string value;
    ChainNode* next;
    ChainNode(const std::string& k, const std::string& v);
};

class HashTableChaining {
    ChainNode** table;
    int capacity, size;
    BloomFilter bloom;
    int hash(const std::string& key) const;
public:
    int collisions = 0; // Счетчик коллизий
    int maxChainLength = 0; // Максимальная длина цепочки
    
    HashTableChaining();
    ~HashTableChaining();
    HashTableChaining(const HashTableChaining&) = delete;
    HashTableChaining& operator=(const HashTableChaining&) = delete;
    
    void insert(const std::string& key, const std::string& value);
    std::string get(const std::string& key) const;
    bool remove(const std::string& key);
    
    int getHash(const std::string& key) const;
    int getCapacity() const { return capacity; }
    ChainNode* getBucket(int idx) const { return table[idx]; }
    bool bloomCheck(const std::string& key) const { return bloom.mightContain(key); }
    unsigned int getBloomBits() const { return bloom.getBits(); }
    int getBloomHash(const std::string& key) const { return bloom.getHash(key); }
};

// --- Хеширование кукушки ---
struct CuckooEntry {
    std::string key;
    std::string value;
};

class HashTableCuckoo {
    CuckooEntry* table1;
    CuckooEntry* table2;
    bool* occ1;
    bool* occ2;
    static const int CAP = 11;
    BloomFilter bloom;
    int hash1(const std::string& key) const;
    int hash2(const std::string& key) const;
public:
    int evictions = 0; // Счетчик вытеснений
    
    HashTableCuckoo();
    ~HashTableCuckoo();
    HashTableCuckoo(const HashTableCuckoo&) = delete;
    HashTableCuckoo& operator=(const HashTableCuckoo&) = delete;
    
    void insert(const std::string& key, const std::string& value, std::string& log);
    std::string get(const std::string& key) const;
    bool remove(const std::string& key);
    
    int getHash1(const std::string& key) const { return hash1(key); }
    int getHash2(const std::string& key) const { return hash2(key); }
    bool bloomCheck(const std::string& key) const { return bloom.mightContain(key); }
    unsigned int getBloomBits() const { return bloom.getBits(); }
    int getBloomHash(const std::string& key) const { return bloom.getHash(key); }
    
    int getCap() const { return CAP; }
    CuckooEntry getEntry1(int idx) const { return table1[idx]; }
    CuckooEntry getEntry2(int idx) const { return table2[idx]; }
    bool isOcc1(int idx) const { return occ1[idx]; }
    bool isOcc2(int idx) const { return occ2[idx]; }
};