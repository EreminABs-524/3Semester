#include "../include/HashTable.h"
#include <algorithm>

using namespace std;

BloomFilter::BloomFilter() : bits(0) {}

int BloomFilter::hash(const string& key) const {
    unsigned int h = 0; 
    for (char c : key) h = h * 31 + c; 
    return h % 32; // Используем 32-битный массив
}

void BloomFilter::add(const string& key) { 
    bits |= (1u << hash(key)); 
}

bool BloomFilter::mightContain(const string& key) const { 
    return (bits & (1u << hash(key))) != 0; 
}

ChainNode::ChainNode(const string& k, const string& v) : key(k), value(v), next(nullptr) {}

HashTableChaining::HashTableChaining() : capacity(16), size(0), collisions(0), maxChainLength(0) {
    table = new ChainNode*[capacity];
    for (int i = 0; i < capacity; i++) {
        table[i] = nullptr;
    }
}

HashTableChaining::~HashTableChaining() {
    for (int i = 0; i < capacity; i++) {
        ChainNode* cur = table[i];
        while (cur) {
            ChainNode* temp = cur;
            cur = cur->next;
            delete temp;
        }
    }
    delete[] table;
}

int HashTableChaining::getHash(const string& key) const {
    unsigned int h = 0; 
    for (char c : key) h = h * 31 + c; 
    return h % capacity;
}

void HashTableChaining::insert(const string& key, const string& value) {
    bloom.add(key);
    int idx = getHash(key);
    
    ChainNode* cur = table[idx];
    int current_chain_len = 0;

    while (cur) {
        if (cur->key == key) {
            cur->value = value;
            return;
        }
        cur = cur->next;
        current_chain_len++;
    }
    
    // Если в корзине уже были элементы, это коллизия
    if (current_chain_len > 0) {
        collisions++;
    }
    
    // Обновляем максимальную длину цепочки
    if (current_chain_len + 1 > maxChainLength) {
        maxChainLength = current_chain_len + 1;
    }

    // Вставляем в начало списка
    ChainNode* node = new ChainNode(key, value);
    node->next = table[idx]; 
    table[idx] = node; 
    size++;
}

string HashTableChaining::get(const string& key) const {
    int idx = getHash(key);
    ChainNode* cur = table[idx];
    
    while (cur) {
        if (cur->key == key) return cur->value;
        cur = cur->next;
    }
    return "NOT_FOUND";
}

bool HashTableChaining::remove(const string& key) {
    int idx = getHash(key);
    ChainNode* cur = table[idx];
    ChainNode* prev = nullptr;
    
    while (cur) {
        if (cur->key == key) {
            if (prev) {
                prev->next = cur->next;
            } else {
                table[idx] = cur->next;
            }
            delete cur;
            size--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

HashTableCuckoo::HashTableCuckoo() : evictions(0) {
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

int HashTableCuckoo::hash1(const string& key) const {
    unsigned int h = 0; 
    for (char c : key) h = h * 31 + c; 
    return h % CAP;
}

int HashTableCuckoo::hash2(const string& key) const {
    unsigned int h = 0; 
    for (char c : key) h = h * 31 + c; 
    return (h * 3 + 1) % CAP;
}

void HashTableCuckoo::insert(const string& key, const string& value, string& log) {
    bloom.add(key);
    CuckooEntry curr = {key, value};
    
    for (int i = 0; i < 20; i++) {
        int idx1 = hash1(curr.key);
        
        if (!occ1[idx1]) { 
            table1[idx1] = curr; 
            occ1[idx1] = true; 
            log += "  Placed '" + curr.key + "' in Table 1 at index " + to_string(idx1) + ".\n";
            return; 
        }
        log += "  Table 1 index " + to_string(idx1) + " is occupied by '" + table1[idx1].key + "'. Evicting it.\n";
        swap(curr, table1[idx1]);
        evictions++; 
        
        int idx2 = hash2(curr.key);

        if (!occ2[idx2]) { 
            table2[idx2] = curr; 
            occ2[idx2] = true; 
            log += "  Placed evicted '" + curr.key + "' in Table 2 at index " + to_string(idx2) + ".\n";
            return; 
        }
    
        log += "  Table 2 index " + to_string(idx2) + " is occupied by '" + table2[idx2].key + "'. Evicting it.\n";
        swap(curr, table2[idx2]);
        evictions++;
    }
    log += "  Cycle detected! Could not insert '" + key + "'.\n";
}

string HashTableCuckoo::get(const string& key) const {
    int idx1 = hash1(key);
    if (occ1[idx1] && table1[idx1].key == key) return table1[idx1].value;
    
    int idx2 = hash2(key);
    if (occ2[idx2] && table2[idx2].key == key) return table2[idx2].value;
    
    return "NOT_FOUND";
}

bool HashTableCuckoo::remove(const string& key) {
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