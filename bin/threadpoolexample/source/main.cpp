#include <threading/ThreadPoolManager.hpp>
#include <iostream>

// Simulate a heavy calculation (e.g., pricing an option path)
double heavy_calc(int id) {
    std::this_thread::sleep_for(std::chrono::milliseconds(200)); 
    return id * id; // Return a dummy calculation
}

int main() {
    // Create a pool with 4 worker threads
    ThreadPoolManager pool(4);
    
    // Store futures to retrieve results later
    std::vector<std::future<double>> results;

    std::cout << "Enqueuing tasks...\n";

    for(int i = 0; i < 8; ++i) {
        results.emplace_back(
            pool.enqueue(heavy_calc, i)
        );
    }

    std::cout << "Doing other work in main thread...\n";

    // Retrieve results
    double total = 0;
    for(auto && result : results) {
        // .get() blocks until the specific task is done
        total += result.get(); 
    }

    std::cout << "Total Sum: " << total << std::endl;
    
    return 0;
}