#include<iostream>
#include<thread>
#include<chrono>
#include "LRUCache.h"

using namespace std;

void insertData(LRUCache& cache){
    cache.put(1,100);
    cache.put(2,200);
    cache.put(3,300);
}

void readData(LRUCache& cache){
    cout << "Get 1: " << cache.get(1) << endl;
    cout << "Get 2: " << cache.get(2) << endl;
}

int main(){
    LRUCache cache(5);

    thread t1(insertData, ref(cache));
    thread t2(readData, ref(cache));
    
    t1.join();
    t2.join();

    cache.display();

    return 0;
}