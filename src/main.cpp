#include<iostream>
#include<thread>
#include<chrono>
#include "LRUCache.h"

using namespace std;

int main(){
    LRUCache cache(3);

    cache.put(1,100);
    cache.put(2,200);

    cache.put(3,300, 5);

    cache.display();

    cout << "Get 1: " << cache.get(1) << endl;

    cout << "Waiting for 6 seconds..." << endl;

    this_thread::sleep_for(chrono::seconds(6));

    cout << "Get 3: " << cache.get(3) << endl;

    cache.display();

    return 0;
}