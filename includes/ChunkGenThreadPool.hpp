// C++ Program to demonstrate thread pooling
// Based on https://www.geeksforgeeks.org/cpp/thread-pool-in-cpp/

#include <condition_variable>
#include <functional>
#include <utility>
#include <mutex>
#include <queue>
#include <thread>
using namespace std;

// Class that represents a simple thread pool
class ChunkGenThreadPool {
public:
    ChunkGenThreadPool(size_t n = std::thread::hardware_concurrency())
    {
        for (size_t i = 0; i < n; ++i) {
            _threads.emplace_back([this] {
                while (true) {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(_queue_mutex);
                        _cv.wait(lock, [this] { return !_tasks.empty() || _stop; });
                        if (_stop && _tasks.empty())
                            return;
                        task = std::move(_tasks.front());
                        _tasks.pop();
                    }
                    task();
                }
            });
        }
    }

    bool busy() {
        bool poolbusy;
        {
            std::unique_lock<std::mutex> lock(_queue_mutex);
            poolbusy = !_tasks.empty();
        }
        return poolbusy;
    }


    ~ChunkGenThreadPool()
    {
        { std::lock_guard<std::mutex> lock(_queue_mutex); _stop = true; }
        _cv.notify_all();
        for (auto& t : _threads) t.join();
    }

    void enqueue(std::function<void()> task)
    {
        {
        	std::lock_guard<std::mutex> lock(_queue_mutex);
         	_tasks.emplace(std::move(task));\
        }
        _cv.notify_one();
    }

private:
    std::vector<std::thread>           _threads;
    std::queue<std::function<void()>>  _tasks;
    std::mutex                         _queue_mutex;
    std::condition_variable            _cv;
    bool                               _stop = false;
};
