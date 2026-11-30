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
    ChunkGenThreadPool() { start(_size); };
    ChunkGenThreadPool(size_t n) { start(n); };

    void start(int n)
    {
        for (size_t i = 0; i < n; ++i) {
            _threads.emplace_back([this] {
                while (true) {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(_queue_mutex);
                        _cv.wait(lock, [this] { return !_tasks.empty() || _stop; });
                        if (_stop)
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

    void restart()
    {
        {
            std::lock_guard<std::mutex> lock(_queue_mutex);
            std::queue<std::function<void()>> empty;
            std::swap(_tasks, empty);
            _stop = true;
        }
        _cv.notify_all();
        for (auto& t : _threads) t.join();
        _threads.clear();
        _stop = false;
        start(_size);
    }

    void stop()
    {
        {
            std::lock_guard<std::mutex> lock(_queue_mutex);
            std::queue<std::function<void()>> empty;
            std::swap(_tasks, empty);
            _stop = true;
        }
        _cv.notify_all();
        for (auto& t : _threads)
            if (t.joinable()) t.join();
        _threads.clear();
    }

    ~ChunkGenThreadPool()
    {
        stop();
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
    int                                _size = std::thread::hardware_concurrency();
};
