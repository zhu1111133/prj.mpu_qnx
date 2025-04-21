#pragma once
#include <queue>
#include <vector>

#include "Thread.h"
#include <mutex>
#include <condition_variable>
#include "logger.h"

class ThreadPool
{
public:
    class Task
    {
    public:
        typedef void (*TaskCallback)(void*);
        Task(){};

        void setTaskCallback(TaskCallback cb, void* arg)
        {
            mTaskCallback = cb;
            mArg          = arg;
        }

        virtual void handle()
        {
            if (mTaskCallback)
            {
                mTaskCallback(mArg);
            }
        }

        Task& operator=(const Task& task)
        {
            this->mTaskCallback = task.mTaskCallback;
            this->mArg          = task.mArg;
            return *this;
        }

    private:
        void (*mTaskCallback)(void*);
        void* mArg;
    };

    static ThreadPool* createNew(int num);

    ThreadPool(int num);
    ~ThreadPool();

    void addTask(Task& task);

private:
    class MThread : public Thread
    {
    protected:
        virtual void run(void* arg);
    };

    void createThreads();
    void cancelThreads();
    void handleTask();

private:
    std::queue<Task>        mTaskQueue;
    std::condition_variable mCondition;
    std::mutex              mMutex;
    std::vector<MThread>    mThreads;
    bool                    mQuit;
};
