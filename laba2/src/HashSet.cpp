#include "../include/HashSet.h"

SetNode::SetNode(const std::string& v) : val(v), next(nullptr) {}

HashSet::HashSet() : capacity(16), size(0) {
    buckets = new SetNode*[capacity];
    for (int i = 0; i < capacity; i++) buckets[i] = nullptr;
}
HashSet::~HashSet() {
    for (int i = 0; i < capacity; i++) {
        SetNode* cur = buckets[i];
        while (cur) { SetNode* t = cur; cur = cur->next; delete t; }
    }
    delete[] buckets;
}
unsigned int HashSet::hash(const std::string& str) const {
    unsigned int h = 0; 
    for (char c : str) h = h * 31 + c; 
    return h % capacity;
}
void HashSet::resize() {
    int old_cap = capacity; SetNode** old = buckets;
    capacity *= 2; buckets = new SetNode*[capacity];
    for (int i = 0; i < capacity; i++) buckets[i] = nullptr;
    size = 0;
    for (int i = 0; i < old_cap; i++) {
        SetNode* cur = old[i];
        while (cur) { add(cur->val); SetNode* t = cur; cur = cur->next; delete t; }
    }
    delete[] old;
}
void HashSet::add(const std::string& val) {
    if (contains(val)) return;
    if (size >= capacity) resize();
    unsigned int idx = hash(val);
    SetNode* node = new SetNode(val); 
    node->next = buckets[idx]; 
    buckets[idx] = node; size++;
}
bool HashSet::remove(const std::string& val) {
    unsigned int idx = hash(val); 
    SetNode* cur = buckets[idx]; 
    SetNode* prev = nullptr;
    while (cur) {
        if (cur->val == val) {
            if (prev) prev->next = cur->next; 
            else buckets[idx] = cur->next;
            delete cur; size--; 
            return true;
        }
        prev = cur; 
        cur = cur->next;
    }
    return false;
}
bool HashSet::contains(const std::string& val) const {
    unsigned int idx = hash(val); 
    SetNode* cur = buckets[idx];
    while (cur) { 
        if (cur->val == val) {
            return true; 
        }
    }
    return false;
}
std::string* HashSet::toArray(int& out_size) const {
    out_size = size; 
    if (size == 0) return nullptr;
    std::string* arr = new std::string[size]; 
    int k = 0;
    for (int i = 0; i < capacity; i++) {
        SetNode* cur = buckets[i];
        while (cur) { arr[k++] = cur->val; cur = cur->next; }
    }
    return arr;
}
void HashSet::save(std::ostream& os) const {
    os << size;
    for (int i = 0; i < capacity; i++) {
        SetNode* cur = buckets[i];
        while (cur) { os << " " << cur->val; cur = cur->next; }
    }
}
void HashSet::load(std::istream& is, int n) {
    for (int i = 0; i < capacity; i++) {
        SetNode* cur = buckets[i];
        while (cur) { SetNode* t = cur; cur = cur->next; delete t; }
        buckets[i] = nullptr;
    }
    size = 0; for (int i = 0; i < n; i++) { std::string s; is >> s; add(s); }
}