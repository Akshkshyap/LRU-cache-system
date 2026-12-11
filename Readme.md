# LRU Cache System

A thread-safe, in-memory Least Recently Used (LRU) Cache System implemented in C++. The system supports Time To Live (TTL), expiration cleanup, efficient cache eviction, and concurrent access using mutex-based synchronization.

## Features

- **LRU Eviction:** Removes the least recently used entry when the cache reaches its maximum capacity.
- **Efficient Lookup:** Uses an unordered map for average O(1) key lookup.
- **Time To Live (TTL):** Supports time-based expiration of cache entries using the `ctime` library.
- **Expiration Cleanup:** Removes expired entries during retrieval and before new insertions.
- **Thread Safety:** Supports concurrent access using mutex and lock_guard.
- **Memory Management:** Uses dynamic memory allocation and destructors for proper resource cleanup.
- **Customizable Capacity:** Allows users to define the maximum cache size.

## Technologies Used

- C++17
- Standard Template Library (STL)
- HashMap (unordered_map)
- Doubly Linked List
- Multithreading
- Mutex and Synchronization
- Git and GitHub

## Project Structure

```text
LRU-cache-system/
├── src/
│   ├── main.cpp
│   ├── Node.h
│   ├── LRUCache.h
│   └── LRUCache.cpp
├── README.md
└── .gitignore
```

## System Architecture

```text
       Multiple Threads
              |
            Mutex
              |
          LRU Cache
              |
     ---------------------
     |                   |
  HashMap        Doubly Linked List
     |                   |
 Key Lookup       LRU Management
                         |
                   TTL Expiration
```

The HashMap stores keys and their corresponding node pointers, while the Doubly Linked List maintains the order of recently accessed entries.

```text
Head <-> MRU <-> Node <-> Node <-> LRU <-> Tail
```

The most recently used entry is placed near the head, while the least recently used entry is placed near the tail.

## Supported Operations

| Operation | Description |
|---|---|
| get(key) | Retrieves a value and updates its LRU position |
| put(key, value) | Inserts or updates a cache entry |
| put(key, value, ttl) | Inserts an entry with an expiration time in seconds |
| display() | Displays the current cache contents |
| cleanupExpired() | Internally removes expired entries |

## Time and Space Complexity

| Operation | Time Complexity |
|---|---|
| Key Lookup | O(1) average |
| get() | O(1) average |
| put() | O(n) |
| LRU Eviction | O(1) average |
| Expiration Cleanup | O(n) average |
| display() | O(n) |

**Space Complexity:** O(n), where n is the number of cache entries.

The put operation includes expiration cleanup, which requires traversing the cache.

## Installation and Execution

### Clone the Repository

```bash
git clone https://github.com/Akshkshyap/LRU-cache-system.git
cd LRU-cache-system
```

### Compile the Program

```bash
g++ -std=c++17 src/main.cpp src/LRUCache.cpp -o cache -pthread
```

### Run the Program

```bash
./cache
```

## Example Usage

```cpp
LRUCache cache(3);

cache.put(1, 100);
cache.put(2, 200);
cache.put(3, 300);

cache.get(1);

cache.put(4, 400);

cache.display();
```

### Expected Output

```text
Cache state: (4,400) (1,100) (3,300)
```

Key 2 is removed because it is the least recently used entry.

## TTL Example

```cpp
cache.put(5, 500, 3);
```

Key 5 expires after approximately 3 seconds. An attempt to retrieve the expired entry returns -1 and removes it from the cache.

## Thread Safety

The cache uses std::mutex and std::lock_guard to synchronize access to shared data structures.

Multiple threads can safely perform cache operations without corrupting the HashMap or Doubly Linked List.

## Current Limitations

- Uses a single mutex for synchronization.
- Expiration cleanup is triggered by cache operations rather than a background thread.
- Cache data is stored in memory and is not persistent.

## Learning Outcomes

- Data Structures and Algorithms
- Object-Oriented Programming
- Dynamic Memory Management
- Multithreading and Concurrency
- Thread Synchronization
- Cache Management
- Version Control

## Author

**Aksh Kashyap**