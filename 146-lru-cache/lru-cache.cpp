#include <list>
#include <unordered_map>

class LRUCache {
private:
    int cap;
    // Stores {key, value} pairs in order of usage: front = most recent, back = least recent
    std::list<std::pair<int, int>> cache;
    // Maps key -> iterator pointing to its node in the doubly linked list
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> map;

public:
    LRUCache(int capacity) : cap(capacity) {}

    int get(int key) {
        auto it = map.find(key);
        if (it == map.end()) {
            return -1;
        }
        // Move accessed node to the front of the list in O(1) time
        cache.splice(cache.begin(), cache, it->second);
        return it->second->second;
    }

    void put(int key, int value) {
        auto it = map.find(key);
        if (it != map.end()) {
            // Key exists: update value and move to front
            it->second->second = value;
            cache.splice(cache.begin(), cache, it->second);
            return;
        }

        // Cache is full: evict the least recently used item (at the back)
        if (cache.size() == cap) {
            int lruKey = cache.back().first;
            map.erase(lruKey);
            cache.pop_back();
        }

        // Insert new item at the front and store its iterator in the map
        cache.emplace_front(key, value);
        map[key] = cache.begin();
    }
};
