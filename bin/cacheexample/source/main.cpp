#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include <syncstream>
#include <cache/LRUCache.hpp>
#include <threading/ThreadPoolManager.hpp>

void worker(LRUCache<int, std::string>& cache, int id) {
    // Simulate work
    cache.put(id, "Value-" + std::to_string(id));
    
    auto val = cache.get(id);
    if (val) {
        // Safe printing with osyncstream (C++20) to prevent garbled output
        std::osyncstream(std::cout) << "Thread " << id 
                                    << " retrieved: " << *val << "\n";
    }
}

int main() {
    
    LRUCache<int, std::string> cache(3);

    const unsigned int num_threads = 10;
    ThreadPoolManager pool(num_threads);
    std::vector<std::future<void>> results;
    results.reserve(num_threads);
    
    // Launch 10 threads interacting with the cache concurrently
    for (int i = 0; i < num_threads; ++i) {
        results.emplace_back(pool.enqueue(worker, std::ref(cache), i));
    }

    for(auto& result : results) {
        result.get(); // Wait for all tasks to complete
    }
    
    std::cout << "Final Cache Size: " << cache.size() << "\n"; // Should be 3
    return 0;
}