#ifndef NODE_H
#define NODE_H
#include <ctime>

class Node{
public: 
    int key;
    int value;

    Node *prev;
    Node *next;

    time_t expiryTime;

    Node(int k, int v, int tt1 = -1){
        key = k;
        value = v;
        prev = next = nullptr;

        if(tt1 > 0){
            expiryTime = time(0) + tt1;
        }
        else{
            expiryTime = -1;
        }
    }
};

#endif