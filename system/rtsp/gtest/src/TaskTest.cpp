#include <gtest/gtest.h>
#define private public
#define protected public
#include "Buffer.h"
#include "EventScheduler.h"
#include "ThreadPool.h"
#include "UsageEnvironment.h"
#include "SocketsOps.h"
#include <string>
#include <thread>
#include <chrono>
#include <atomic>

class MockEventScheduler : public EventScheduler
{
};

TEST(UsageEnvironmentTest, CreateNewTest)
{
    MockEventScheduler scheduler;
    ThreadPool *threadPool = ThreadPool::createNew(2);
    UsageEnvironment *env = UsageEnvironment::createNew(&scheduler, threadPool);
    EXPECT_NE(env, nullptr);
    delete env;
}

TEST(UsageEnvironmentTest, SchedulerTest)
{
    MockEventScheduler scheduler;
    ThreadPool *threadPool = ThreadPool::createNew(2);
    UsageEnvironment env(&scheduler, threadPool);
    EXPECT_EQ(env.scheduler(), &scheduler);
}

TEST(UsageEnvironmentTest, ThreadPoolTest)
{
    MockEventScheduler scheduler;
    ThreadPool *threadPool = ThreadPool::createNew(2);
    UsageEnvironment env(&scheduler, threadPool);
    EXPECT_EQ(env.threadPool(), threadPool);
}

TEST(ThreadPoolTest, CreateNewTest) 
{
    int numThreads = 4;
    ThreadPool* threadPool = ThreadPool::createNew(numThreads);
    EXPECT_NE(threadPool, nullptr);
    delete threadPool;
}

class MockTimerEvent : public TimerEvent {
public:
    MockTimerEvent(void * arg) : TimerEvent(arg){}
    void handleTimeout()override {
        called = true;
        count++;
    }
    bool called = false;
    int count = 0;
};

TEST(DelayQueueTest, TaskIsTriggeredWhenDue) {
    DelayQueue queue;
    MockTimerEvent event(nullptr);
    ScheduledTask task{&event, 1}; 
    task.setOnceFlag(true);
    queue.addTask(task);
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
    queue.handleAlarm();
    EXPECT_TRUE(event.called);
}

TEST(DelayQueueTest, RemovedTaskIsNotTriggered) {
    DelayQueue queue;
    MockTimerEvent event(nullptr);
    ScheduledTask task{&event, 0}; 
    task.setOnceFlag(true);
    TaskToken token = task.getTaskToken();
    queue.addTask(task);
    queue.removeTask(token);
    queue.handleAlarm();
    EXPECT_FALSE(event.called);
}

TEST(DelayQueueTest, EmptyQueueReturnsNegativeOne) {
    DelayQueue queue;
    struct timeval timeout = queue.timeToNextAlarm();
    EXPECT_EQ(timeout.tv_sec, -1);
}

TEST(DelayQueueTest, PeriodicTaskReschedules) {
    DelayQueue queue;
    MockTimerEvent event(nullptr);
    ScheduledTask task(&event,10); // 延迟 10ms，周期 10ms
    task.setOnceFlag(true);
    queue.addTask(task);

    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    queue.handleAlarm();
    EXPECT_EQ(event.count, 1);

    queue.addTask(task);
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    queue.handleAlarm();
    EXPECT_EQ(event.count, 2);
}

TEST(DelayQueueTest, HandleMultipleTasks) {
    DelayQueue queue;
    MockTimerEvent event1(nullptr), event2(nullptr);
    ScheduledTask task1(&event1, 50); // delay 50ms
    ScheduledTask task2(&event2, 30); // delay 30ms
    task1.setOnceFlag(true);
    task2.setOnceFlag(true);
    queue.addTask(task1);
    queue.addTask(task2);

    std::this_thread::sleep_for(std::chrono::milliseconds(60));
    queue.handleAlarm();

    EXPECT_TRUE(event1.called);
    EXPECT_TRUE(event2.called);
}

TEST(DelayQueueTest, TimeToNextAlarmAccuracy) {
    DelayQueue queue;
    MockTimerEvent event(nullptr);
    ScheduledTask task(&event,100); 
    task.setOnceFlag(true);
    queue.addTask(task);

    struct timeval timeout = queue.timeToNextAlarm();
    EXPECT_GE(timeout.tv_sec, 0);
    EXPECT_GE(timeout.tv_usec, 0);

    long totalUs = timeout.tv_sec * 1000000 + timeout.tv_usec;
    EXPECT_NEAR(totalUs, 100000, 50000); 
}

TEST(ThreadPoolTest, AddTaskTest) {
    int numThreads = 4;
    ThreadPool* threadPool = ThreadPool::createNew(numThreads);
    static std::atomic<bool> AddTaskTest_flag(false);
    auto func = [](void * arg){AddTaskTest_flag = true;};
    ThreadPool::Task task;
    task.setTaskCallback(func, nullptr);
    EXPECT_NE(threadPool, nullptr);
    try {
        threadPool->addTask(task);
    }
    catch (...){
        FAIL() << "Failed to add task to thread pool";
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    EXPECT_TRUE(AddTaskTest_flag);
    delete threadPool;
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}