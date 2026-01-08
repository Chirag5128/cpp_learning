#include <threading/ThreadPoolManager.hpp>

// --- Constructor ---
ThreadPoolManager::ThreadPoolManager(size_t threads) 
    : stop(false) 
{
    for(size_t i = 0; i < threads; ++i) {
        // Launch thread and pass the member function 'worker_loop'
        // 'this' is required because it's a member function
        workers.emplace_back(&ThreadPoolManager::worker_loop, this);
    }
}

// --- Destructor ---
ThreadPoolManager::~ThreadPoolManager() {
    {
        std::unique_lock<std::mutex> lock(queue_mutex);
        stop = true;
    }
    
    // Wake up all threads so they can check the 'stop' flag
    condition.notify_all();
    
    for(std::thread &worker: workers) {
        if (worker.joinable())
            worker.join();
    }
}

// --- Worker Loop Logic ---
void ThreadPoolManager::worker_loop() {
    while(true) {
        std::function<void()> task;

        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            
            // Wait until stop is requested OR queue has tasks
            condition.wait(lock, [this]{ 
                return this->stop || !this->tasks.empty(); 
            });
            
            // Exit condition: Stop flag is true AND queue is empty
            if(this->stop && this->tasks.empty())
                return;
            
            task = std::move(this->tasks.front());
            this->tasks.pop();
        } 
        
        // Execute task outside the lock
        task();
    }
}