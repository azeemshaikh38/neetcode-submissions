class LRUCache {
public:
    LRUCache(int capacity) : capacity_(capacity) {}
    
    int get(int key) {
        auto it = lru_map_.find(key);
        if (it == lru_map_.end()) {
            return -1;
        }
        int value = std::get<1>(it->second);
        lru_.splice(lru_.begin(), lru_, std::get<0>(it->second));
        lru_map_[key] = std::pair<std::list<int>::iterator, int>(lru_.begin(), value);
        return value;
    }
    
    void put(int key, int value) {
        auto it = lru_map_.find(key);
        if (it != lru_map_.end()) {
            // Cache hit.
            lru_.splice(lru_.begin(), lru_, std::get<0>(it->second));
        } else {
            lru_.push_front(key);
        }
        lru_map_[key] = std::pair<std::list<int>::iterator, int>(lru_.begin(), value);
        if (lru_.size() > capacity_) {
            int victim = lru_.back();
            lru_.pop_back();
            lru_map_.erase(victim);
        }
    }

private:
    int capacity_;
    std::list<int> lru_;
    std::map<int, std::pair<std::list<int>::iterator, int>> lru_map_;
};
