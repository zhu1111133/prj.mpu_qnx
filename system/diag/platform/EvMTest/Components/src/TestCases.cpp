/* PRQA S 1-9999 EOF # test process, do not include any feature */
#include "TestCases.h"
#include <chrono>
#include "DiagLog.h"
Task::Task(uint32_t interval, TaskHandler hook):
mInterval(interval),
mRunable(hook)
{

}

TaskThread::TaskThread(bool once):
mbRunTasks(false),
mStart(std::chrono::steady_clock::now()),
mbOnce(once),
mpThread(nullptr),
mTaskIndex(0),
mTasks()
{
    mTasks.clear();
}

TaskThread::TaskThread(const TaskThread& rhs)
{
    mbRunTasks = rhs.mbRunTasks;
    mStart = rhs.mStart;
    mbOnce = rhs.mbOnce;
    mpThread = rhs.mpThread;
    mTaskIndex = rhs.mTaskIndex;
}

TaskThread& TaskThread::operator=(const TaskThread& rhs)
{
    mbRunTasks = rhs.mbRunTasks;
    mStart = rhs.mStart;
    mbOnce = rhs.mbOnce;
    mpThread = rhs.mpThread;
    mTaskIndex = rhs.mTaskIndex;
    return *this;
}

TaskThread::TaskThread(TaskThread&& rhs)
{
    mbRunTasks = rhs.mbRunTasks;
    mStart = rhs.mStart;
    mbOnce = rhs.mbOnce;
    mpThread = rhs.mpThread;
    mTaskIndex = rhs.mTaskIndex;
}

TaskThread& TaskThread::operator=(TaskThread&& rhs)
{
    mbRunTasks = rhs.mbRunTasks;
    mStart = rhs.mStart;
    mbOnce = rhs.mbOnce;
    mpThread = rhs.mpThread;
    mTaskIndex = rhs.mTaskIndex;
    return *this;
}

void TaskThread::addTask(Task task)
{
    if(mbRunTasks)
    {
        DIAG_LOG_I << " tasks are running can not add tasks" ;
    }
    else
    {
        mTasks.push_back(task);
    }
}
void TaskThread::runTask()
{
    if(mbRunTasks)
    {
        DIAG_LOG_I << " tasks are running can not run tasks" ;
    }
    else
    {
        mStart = std::chrono::steady_clock::now();
        mbRunTasks = true;
        mpThread = new std::thread(run, this);
    }
}

TaskThread::~TaskThread()
{
    mbRunTasks = false;
    if(nullptr != mpThread)
    {
        mpThread->join();
        delete mpThread;
        mpThread = nullptr;
    }
}

void TaskThread::run(void *arg)
{
    TaskThread* self = static_cast<TaskThread *>(arg);

    while (self->mbRunTasks)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));

        if(self->mTasks.empty())
        {
            continue;
        }

        auto task = self->mTasks[self->mTaskIndex];
        auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - self->mStart);
        uint32_t interval = static_cast<uint32_t>(diff.count());
        if(interval >= task.mInterval)
        {
            // std::cout << "interval: " << interval << " mInterval:" << task.mInterval << std::endl;
            if(task.mRunable)
            {
                task.mRunable();
            }
            self->mStart = std::chrono::steady_clock::now();    // reset timer
            self->mTaskIndex++;
        }

        if(self->mTaskIndex == self->mTasks.size())
        {
            if(self->mbOnce)
            {
                break;
            }
            else
            {
                self->mTaskIndex = 0;
            }
        }

    }
}
