#pragma once
#include <string>
#include <iostream>

using namespace std;

struct SetNode {
    std::string val;
    SetNode* next;
    SetNode(const std::string& v);
};

class HashSet {
private:
    SetNode** buckets;
    int capacity, size;
    void resize();
    unsigned int hash(const std::string& str) const;
public:
    HashSet();
    ~HashSet();
    HashSet(const HashSet&) = delete;
    HashSet& operator=(const HashSet&) = delete;

    void add(const std::string& val);
    bool remove(const std::string& val);
    bool contains(const std::string& val) const;
    int getSize() const { return size; }
    
    std::string* toArray(int& out_size) const;
    void save(std::ostream& os) const;
    void load(std::istream& is, int n);
};

struct SetWrapper {
    string name;
    HashSet* set;
    SetWrapper* next;
    SetWrapper(const string& n, HashSet* s) : name(n), set(s), next(nullptr) {}
};