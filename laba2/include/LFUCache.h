#pragma once

struct LFUNode {
    int key, val, freq;
    LFUNode *prev, *next;
    LFUNode(int k, int v);
};

struct FreqList {
    LFUNode *head, *tail;
    int size;
    FreqList();
    void add(LFUNode* n);
    void remove(LFUNode* n);
};

class LFUCache {
private:
    int cap, minFreq, size; // <--- Добавлено поле size
    LFUNode** nodeMap;
    FreqList* freqMap;
    void updateFreq(LFUNode* node);
public:
    LFUCache(int c);
    ~LFUCache();
    LFUCache(const LFUCache&) = delete;
    LFUCache& operator=(const LFUCache&) = delete;

    int get(int key);
    void put(int key, int value);
};