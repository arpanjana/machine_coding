// Round 1: Thread-safe LRU Cache. See README.md in this folder for the problem.
#include <cstddef>
#include <iostream>
#include <optional>

template <typename K, typename V>
class LRUCache {
public:
    explicit LRUCache(size_t capacity) {
        // TODO
    }

    std::optional<V> get(const K& key) {
        // TODO
        return std::nullopt;
    }

    void put(const K& key, const V& value) {
        // TODO
    }

    size_t size() const {
        // TODO
        return 0;
    }
};

// Your own experiments. The judge ignores this main().
int main() {
    LRUCache<int, int> cache(2);
    cache.put(1, 1);
    std::cout << cache.get(1).value_or(-1) << "\n";
    return 0;
}
