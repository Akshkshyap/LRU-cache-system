#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include<unordered_map>
#include <mutex>
#include "Node.h"

using namespace std;

class LRUCache{
private:
    int capacity;

    unordered_map<int, Node*> cache; //(key, node)

    Node* head;
    Node* tail;

    mutex mtx;
    
    void addNode(Node* node);
    void deleteNode(Node* node);
    bool isExpired(Node* node);
    void cleanupExpired();

public:
    LRUCache(int cap);

    ~LRUCache();
    
    int get(int key);

    void put(int key, int value, int tt1 = -1);

    void display();
};

#endif