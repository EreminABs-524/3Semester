#include "../include/Stack.h"
#include <fstream>
StNode::StNode(const std::string& v) : val(v), next(nullptr) {}

Stack::Stack() : head(nullptr), sz(0) {}

Stack::~Stack() {
    while (head) {
        StNode* t = head;
        head = head->next;
        delete t;
    }
}

void Stack::push(const std::string& val) {
    StNode* node = new StNode(val);
    node->next = head;
    head = node;
    sz++;
}

std::string Stack::pop() {
    if (!head) return "EMPTY";
    StNode* t = head;
    std::string v = head->val;
    head = head->next;
    delete t;
    sz--;
    return v;
}

std::string Stack::top() const {
    return head ? head->val : "EMPTY";
}

bool Stack::empty() const { return head == nullptr; }
int Stack::getSize() const { return sz; }

void Stack::print() const {
    for (StNode* cur = head; cur; cur = cur->next) {
        std::cout << cur->val << " ";
    }
    std::cout << "\n";
}

void Stack::serializeText(const std::string& filename) const {
    std::ofstream out(filename);
    out << sz << "\n";
    for (StNode* cur = head; cur; cur = cur->next) out << cur->val << "\n";
    out.close();
}

void Stack::deserializeText(const std::string& filename) {
    std::ifstream in(filename);
    while (head) { StNode* t = head; head = head->next; delete t; }
    sz = 0;
    int n; in >> n;
    std::string* temp = new std::string[n];
    for (int i = 0; i < n; ++i) in >> temp[i];
    for (int i = n - 1; i >= 0; --i) push(temp[i]);
    delete[] temp;
    in.close();
}

void Stack::serializeBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    out.write(reinterpret_cast<const char*>(&sz), sizeof(int));
    for (StNode* cur = head; cur; cur = cur->next) {
        int len = cur->val.length();
        out.write(reinterpret_cast<const char*>(&len), sizeof(int));
        out.write(cur->val.c_str(), len);
    }
    out.close();
}

void Stack::deserializeBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    while (head) { StNode* t = head; head = head->next; delete t; }
    sz = 0;
    int n; in.read(reinterpret_cast<char*>(&n), sizeof(int));
    std::string* temp = new std::string[n];
    for (int i = 0; i < n; ++i) {
        int len; in.read(reinterpret_cast<char*>(&len), sizeof(int));
        char* buf = new char[len]; in.read(buf, len);
        temp[i] = std::string(buf, len);
        delete[] buf;
    }
    for (int i = n - 1; i >= 0; --i) push(temp[i]);
    delete[] temp;
    in.close();
}