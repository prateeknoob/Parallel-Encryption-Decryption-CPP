#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <memory>
#include "Task.hpp"

class ProcessManagement
{
private:
    std::vector<std::thread> workers;  // all thread
    std::queue<std::string> taskQueue; // pending task
    std::mutex queueMutex;             // protects queue
    std::condition_variable condition; // wakeup/sleep threads
    bool stop;                         // shutdown flag

public:
    ProcessManagement(int numThreads = 4);
    bool submitToQueue(std::unique_ptr<Task> task);
    ~ProcessManagement();
};