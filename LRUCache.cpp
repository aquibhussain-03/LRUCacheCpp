#include "LRUCache.h"

LRUCache::LRUCache(int capacity)
    : capacity_(capacity), count_(0), head_(nullptr), tail_(nullptr) {
    head_ = new Node(-1, -1); // dummy head
    tail_ = new Node(-1, -1); // dummy tail
    head_->next = tail_;
    tail_->prev = head_;
}

LRUCache::~LRUCache() {
    freeAll();
}

void LRUCache::freeAll() {
    Node* cur = head_;
    while (cur) {
        Node* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head_ = nullptr;
    tail_ = nullptr;
    map_.clear();
    count_ = 0;
}

int LRUCache::get(int key) {
    auto it = map_.find(key);
    if (it == map_.end()) {
        return -1;
    }
    Node* node = it->second;
    moveToFront(node);
    return node->value;
}

void LRUCache::put(int key, int value) {
    auto it = map_.find(key);
    if (it != map_.end()) {
        // update existing
        Node* node = it->second;
        node->value = value;
        moveToFront(node);
        return;
    }

    // new key
    Node* node = new Node(key, value);
    map_[key] = node;
    addToFront(node);
    ++count_;

    if (count_ > capacity_) {
        Node* lru = removeLRU();
        if (lru) {
            map_.erase(lru->key);
            delete lru;
            --count_;
        }
    }
}

void LRUCache::clear() {
    // free all nodes except dummies, but easiest is freeAll and recreate dummies
    freeAll();
    head_ = new Node(-1, -1);
    tail_ = new Node(-1, -1);
    head_->next = tail_;
    tail_->prev = head_;
}

void LRUCache::display() const {
    std::cout << "[MRU] ";
    Node* cur = head_->next;
    while (cur && cur != tail_) {
        std::cout << "(" << cur->key << ":" << cur->value << ") ";
        cur = cur->next;
    }
    std::cout << "[LRU]\n";
}

int LRUCache::size() const {
    return count_;
}

int LRUCache::getCapacity() const {
    return capacity_;
}

void LRUCache::addToFront(Node* node) {
    node->next = head_->next;
    node->prev = head_;
    head_->next->prev = node;
    head_->next = node;
}

void LRUCache::removeNode(Node* node) {
    Node* p = node->prev;
    Node* n = node->next;
    if (p) p->next = n;
    if (n) n->prev = p;
    node->prev = nullptr;
    node->next = nullptr;
}

void LRUCache::moveToFront(Node* node) {
    removeNode(node);
    addToFront(node);
}

LRUCache::Node* LRUCache::removeLRU() {
    if (tail_->prev == head_) return nullptr;
    Node* lru = tail_->prev;
    removeNode(lru);
    return lru;
}