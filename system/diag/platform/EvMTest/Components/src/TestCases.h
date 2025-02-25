/* PRQA S 1-9999 EOF # test process, do not include any feature */
#ifndef _TEST_CASES_H_
#define _TEST_CASES_H_  /*PRQA S 5003 ++*/

#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include <atomic>
#include <vector>
#include <memory>
#include <thread>
#include <functional>



using TaskHandler = std::function<void()>;
class Task
{
public:
    Task(uint32_t interval, TaskHandler hook);
    const uint32_t mInterval;
    const TaskHandler mRunable;
};

class TaskThread
{
public:
    TaskThread(bool once);
    TaskThread(const TaskThread& rhs);
    TaskThread& operator=(const TaskThread& rhs);
    TaskThread(TaskThread&& rhs);
    TaskThread& operator=(TaskThread&& rhs);
    void addTask(Task task);
    void runTask();
    ~TaskThread();
private:
    static void run(void *arg);
    // std::atomic_bool mbRunTasks;
    bool mbRunTasks;
    std::chrono::time_point<std::chrono::steady_clock> mStart;
    bool mbOnce;
    std::thread *mpThread;
    size_t mTaskIndex;
    std::vector<Task> mTasks;
};

// class TestCases
// {
// public:
//     TestCases(TestCase _case, uint32_t interval);
// private:
//     TaskThread mTaskThread;
// };

#endif  //_TEST_CASES_H_
