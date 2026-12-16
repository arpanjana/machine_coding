# Round 1: Thread-safe LRU Cache

**Time limit:** 45 minutes · **Language:** C++17

## Problem
Design and implement a **Least Recently Used (LRU) cache** with a fixed capacity.

## Required API (do not change the names or signatures; the hidden tests use them)
```cpp
template <typename K, typename V>
class LRUCache {
public:
    explicit LRUCache(size_t capacity);
    std::optional<V> get(const K& key);      // value if present; marks key as most recently used
    void put(const K& key, const V& value);  // insert or update; evicts the LRU entry if needed
    size_t size() const;                     // number of entries currently stored
};
```

## Requirements
1. `get` and `put` run in **O(1)** average time.
2. When the cache is full and a **new** key is inserted, evict the **least recently used** key.
3. `get` on a present key makes it the most recently used. `get` on a missing key returns `std::nullopt`.
4. `put` on an **existing** key updates its value and makes it the most recently used. It never evicts.
5. A cache with **capacity 0** stores nothing: `put` is a no-op and `get` always returns `std::nullopt`.
6. `K` is hashable (`std::hash<K>`) and equality-comparable. `V` is copyable but **not necessarily
   default-constructible**.
7. Every public method must be **safe to call from several threads at the same time**.
8. No memory leaks and no undefined behaviour.

## How to submit (for a retry)
Write your code in `solution.cpp` in this folder. You may keep a `main()` for your own testing;
the judge renames it, so it does not get in the way. Then tell Claude "submit".
