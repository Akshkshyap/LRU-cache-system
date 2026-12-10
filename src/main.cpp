#include<iostream>
#include<thread>
#include<chrono>
#include "LRUCache.h"

using namespace std;

int main(){
    LRUCache cache(3);

    cache.put(1,100, 3);
    cache.put(2,200);
    cache.put(3,300);

    cout << "Initial cache:" << endl;
    cache.display();

    cout << "Waiting for 4 seconds..." << endl;

    this_thread::sleep_for(chrono::seconds(4));

    cache.put(4, 400);

    cout << "Cache after cleanup:" << endl;
    cache.display();

    return 0;
}