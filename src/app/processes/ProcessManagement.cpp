#include "ProcessManagement.hpp"
#include <iostream>
#include <thread>
#include <vector>
#include <queue>
#include <condition_variable>
#include "../encryptDecrypt/Cryption.hpp"

using namespace std;

// implements a thread pool and task queue
ProcessManagement::ProcessManagement(int numThreads)
{
    stop = false;

    // Create worker threads
    for (int i = 0; i < numThreads; i++)
    {
        workers.emplace_back([this]() { // create a thread and place it in workers vector
            while (true)
            {
                string taskStr;
                {
                    unique_lock<mutex> lock(queueMutex);   // one thread at a time to access the queue
                    condition.wait(lock, [this]() {        // thread sleeps but wakes up when notified
                        return stop || !taskQueue.empty(); // wakeup if stop is true or taskqueue is not empty
                    });

                    if (stop && taskQueue.empty())
                        return;

                    taskStr = move(taskQueue.front());
                    taskQueue.pop();
                }
                cout << "Processing task..." << endl;
                executeCryption(taskStr); // calls encryption function
            }
        });
    }
}

// takes a task and adds it to the queue, acquired lock then notifies one worker thread
bool ProcessManagement::submitToQueue(unique_ptr<Task> task)
{
    {
        unique_lock<mutex> lock(queueMutex);
        taskQueue.push(task->toString());
    }
    condition.notify_one();
    return true;
}

ProcessManagement::~ProcessManagement()
{
    {
        unique_lock<mutex> lock(queueMutex);
        stop = true; // tells thread no more work coming
    }
    condition.notify_all(); // all sleeping threads can exit now

    for (thread &worker : workers)
    {
        if (worker.joinable()) // checks if thread is valid and not already joined
            worker.join();     // waits for thread to finish before proceeding
    }
}