#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include <unordered_map>
#include <iostream>


// Doubly Linked List + Hash Map -> O(1) get/put
class LRUCache {
public:
    explicit LRUCache(int capacity);
    ~LRUCache();

    int get(int key);                 // returns value or -1 if not found
    void put(int key, int value);     // insert/update key with value
    void clear();                     // clear all entries
    void display() const;             // print cache state from MRU -> LRU
    int size() const;                 // current number of items
    int getCapacity() const;          // capacity

private:
    struct Node {
        int key;
        int value;
        Node* prev;
        Node* next;
        Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity_;
    int count_;
    std::unordered_map<int, Node*> map_;
    Node* head_;  // dummy head (most recently used next to head)
    Node* tail_;  // dummy tail (least recently used before tail)

    void addToFront(Node* node);
    void removeNode(Node* node);
    void moveToFront(Node* node);
    Node* removeLRU(); // removes tail->prev and returns it
    void freeAll();
};

#endif 