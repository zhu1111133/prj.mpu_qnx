#include "ThreadPool.h"
#include <stdio.h>

ThreadPool* ThreadPool::createNew(int num)
{
    return new ThreadPool(num);
}

ThreadPool::ThreadPool(int num)
    : mThreads(num)
    , mQuit(false)
{
    createThreads();
}

ThreadPool::~ThreadPool()
{
    cancelThreads();
}

void ThreadPool::addTask(ThreadPool::Task& task)
{
    std::unique_lock<std::mutex> lock(mMutex);
    mTaskQueue.push(task);
    mCondition.notify_one();
}

void ThreadPool::handleTask()
{
    while (!mQuit)
    {
        Task task;
        {
            std::unique_lock<std::mutex> lock(mMutex);
            mCondition.wait(lock, [this] { return mQuit || !mTaskQueue.empty(); });
            if (mQuit == true){
                break;
            }
            if (mTaskQueue.empty()){
                continue;
            }
            task = std::move(mTaskQueue.front());
            mTaskQueue.pop();
        }
        task.handle();
    }
}

void ThreadPool::createThreads()
{
    std::unique_lock<std::mutex> lock(mMutex);

    for (auto& thread : mThreads)
    {
        thread.start(this);
    }
}

void ThreadPool::cancelThreads()
{
    {
        std::unique_lock<std::mutex> lock(mMutex);
        mQuit = true;
        mCondition.notify_all();
    }

    for (auto& thread : mThreads)
    {
        thread.join();
    }
    mThreads.clear();
}

void ThreadPool::MThread::run(void* arg)
{
    ThreadPool* threadPool = reinterpret_cast<ThreadPool*>(arg);
    threadPool->handleTask();
}
