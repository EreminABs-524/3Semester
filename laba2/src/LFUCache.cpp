#include "../include/LFUCache.h"

LFUNode::LFUNode(int k, int v) : key(k), val(v), freq(1), prev(nullptr), next(nullptr) {}
FreqList::FreqList() : head(nullptr), tail(nullptr), size(0) {}

void FreqList::add(LFUNode* n) {
    if (!head) head = tail = n;
    else { tail->next = n; n->prev = tail; tail = n; }
    size++;
}
void FreqList::remove(LFUNode* n) {
    if (n->prev) n->prev->next = n->next; else head = n->next;
    if (n->next) n->next->prev = n->prev; else tail = n->prev;
    n->prev = n->next = nullptr; size--;
}

LFUCache::LFUCache(int c) : cap(c), minFreq(0), size(0) { // <--- size(0)
    nodeMap = new LFUNode*[10000]{nullptr};
    freqMap = new FreqList[10000];
}
LFUCache::~LFUCache() {
    for (int i = 0; i < 10000; i++) {
        if (nodeMap[i]) delete nodeMap[i];
    }
    delete[] nodeMap; delete[] freqMap;
}
void LFUCache::updateFreq(LFUNode* node) {
    freqMap[node->freq].remove(node);
    if (freqMap[node->freq].size == 0 && minFreq == node->freq) minFreq++;
    node->freq++; freqMap[node->freq].add(node);
}
int LFUCache::get(int key) {
    if (key >= 10000 || !nodeMap[key]) return -1;
    updateFreq(nodeMap[key]); return nodeMap[key]->val;
}
void LFUCache::put(int key, int value) {
    if (cap <= 0) return;
    if (get(key) != -1) { nodeMap[key]->val = value; return; }
    
    if (size >= cap) {
        if (freqMap[minFreq].head) {
            LFUNode* ev = freqMap[minFreq].head;
            nodeMap[ev->key] = nullptr; 
            freqMap[minFreq].remove(ev); 
            delete ev;
            size--;
        }
    }
    
    LFUNode* n = new LFUNode(key, value);
    nodeMap[key] = n; 
    freqMap[1].add(n); 
    minFreq = 1;
    size++;
}