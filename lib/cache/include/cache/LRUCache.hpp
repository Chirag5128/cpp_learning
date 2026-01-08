#include <list>
#include <unordered_map>
#include <mutex>
#include <optional>
#include <concepts>
#include <stdexcept>
#include <utility>

// C++20 Concept to ensure Key is hashable
template<typename T>
concept Hashable = requires(T a) {
    { std::hash<T>{}(a) } -> std::convertible_to<std::size_t>;
};

template <Hashable Key, typename Value>
class LRUCache {
public:
    using KeyValuePair = std::pair<Key, Value>;
    using ListIterator = typename std::list<KeyValuePair>::iterator;

    explicit LRUCache(size_t capacity) : capacity_(capacity) {
        if (capacity_ == 0) {
            throw std::invalid_argument("Capacity must be greater than 0");
        }
    }

    // Disable copying to prevent threading issues and accidental deep copies
    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;

    // Put: Insert or Update value
    void put(const Key& key, const Value& value) {
        std::lock_guard<std::mutex> lock(mutex_);

        auto it = cache_map_.find(key);
        if (it != cache_map_.end()) {
            // Key exists: Update value and move to front
            it->second->second = value;
            cache_list_.splice(cache_list_.begin(), cache_list_, it->second);
        } else {
            // Key does not exist
            if (cache_map_.size() == capacity_) {
                evict();
            }
            // Insert new item at front
            cache_list_.emplace_front(key, value);
            cache_map_[key] = cache_list_.begin();
        }
    }

    // Get: Retrieve value and update LRU position
    // Returns std::optional to handle "not found" gracefully
    [[nodiscard]] std::optional<Value> get(const Key& key) {
        std::lock_guard<std::mutex> lock(mutex_);

        auto it = cache_map_.find(key);
        if (it == cache_map_.end()) {
            return std::nullopt;
        }

        // Found: Move accessed item to the front (Most Recently Used)
        // splice is O(1) and does not invalidate iterators
        cache_list_.splice(cache_list_.begin(), cache_list_, it->second);
        
        return it->second->second;
    }

    // Peek: Retrieve value WITHOUT updating LRU position
    // Useful for debugging or non-intrusive checks
    [[nodiscard]] std::optional<Value> peek(const Key& key) const {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto it = cache_map_.find(key);
        if (it == cache_map_.end()) {
            return std::nullopt;
        }
        return it->second->second;
    }

    // Thread-safe size check
    [[nodiscard]] size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return cache_map_.size();
    }

private:
    void evict() {
        // Remove the last element (Least Recently Used)
        auto last = cache_list_.end();
        last--; // Points to the actual last element

        cache_map_.erase(last->first); // Remove from map using Key stored in list
        cache_list_.pop_back();        // Remove from list
    }

    const size_t capacity_;
    
    // Mutable mutex allows locking in 'const' methods like peek() and size()
    mutable std::mutex mutex_; 
    
    // List stores the actual data {Key, Value} ordered by recency
    std::list<KeyValuePair> cache_list_;
    
    // Map stores {Key -> Iterator to List Node} for O(1) access
    std::unordered_map<Key, ListIterator> cache_map_;
};