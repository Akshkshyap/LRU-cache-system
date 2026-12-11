#include "LRUCache.h"
#include<iostream>

using namespace std;

LRUCache::LRUCache(int cap){
    capacity = cap;

    head = new Node(-1, -1);
    tail = new Node(-1, -1);

    head->next = tail;
    tail->prev = head;
}

LRUCache::~LRUCache(){ //add destructor
    Node* curr = head;
    
    while(curr != nullptr){
        Node* temp = curr;
        curr = curr->next;

        delete temp;
    }
}

void LRUCache::addNode(Node* newNode){
    Node* temp = head->next;
    
    head->next = newNode;
    newNode->prev = head;

    newNode->next = temp;
    temp->prev = newNode;
}

void LRUCache::deleteNode(Node* node){
    Node* prevNode = node->prev;
    Node* nextNode = node->next;

    prevNode->next = nextNode;
    nextNode->prev = prevNode;
}

bool LRUCache::isExpired(Node* node){
    if(node->expiryTime == -1){
        return false;
    }
    
    return time(0) >= node->expiryTime;
}

void LRUCache::cleanupExpired(){
    Node* curr = head->next;

    while(curr != tail){
        Node* nextNode = curr->next;

        if(isExpired(curr)){

            deleteNode(curr);
            cache.erase(curr->key);
            delete curr;
        }
        
        curr = nextNode;
    }
}

int LRUCache::get(int key){

    lock_guard<mutex> lock(mtx);

    if(cache.find(key) == cache.end()){
        return -1;
    }

    Node* node = cache[key];

    if(isExpired(node)){
        deleteNode(node);
        cache.erase(key);
        delete node;
        return -1;
    }

    deleteNode(node);

    addNode(node);

    return node->value;
}

void LRUCache::put(int key, int value, int tt1){

    lock_guard<mutex> lock(mtx);

    if(capacity <= 0){
        return;
    }

    cleanupExpired();

    if(cache.find(key) != cache.end()){
        Node* node = cache[key];
        node->value = value;

        if(tt1 == -1){
            node->expiryTime = -1;
        }
        else{
            node->expiryTime = time(0) + tt1;
        }

        deleteNode(node);
        addNode(node);
        return;
    }

    if(cache.size() == capacity){
        Node* lru = tail->prev;
        deleteNode(lru);
        cache.erase(lru->key);
        delete lru;
    }
    
    Node* newNode = new Node(key, value);
    addNode(newNode);
    cache[key] = newNode;
}

void LRUCache::display(){
    lock_guard<mutex> lock(mtx);
    
    Node* temp = head->next;
    cout << "Cache state: ";
    while(temp != tail){
        cout << "(" << temp->key << "," << temp->value << ") ";
        temp = temp->next;
    }
    cout << endl;
}