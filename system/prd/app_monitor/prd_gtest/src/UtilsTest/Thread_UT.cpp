#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "utils/Thread.hpp"
#include "function_replacement/Thread.hpp"
#include <pthread.h>

namespace prd
{
namespace testing
{
class UTILS_Thread : public ::testing::Test, public utils::IThread
{
public:
    UTILS_Thread() {}

    ~UTILS_Thread() noexcept override
    {
    }  
    utils::Thread thread;

    void routine() {}
};

class UTILS_ThreadDontExecute : public ::testing::Test, public utils::IThread
{
public:

    UTILS_ThreadDontExecute() {}

    ~UTILS_ThreadDontExecute() noexcept override
    {
    }  
    utils::Thread thread;

    void routine() {
        ASSERT_FALSE(false) << "Executed thread, but shouldn't have";
    }
};

class UTILS_ThreadCancelling : public ::testing::Test, public utils::IThread
{
public:
    UTILS_ThreadCancelling() {}

    ~UTILS_ThreadCancelling() noexcept override
    {
    } 
    utils::Thread thread;

    void routine()
    {
        while (true)
        {
            sched_yield();
            pthread_testcancel();
        }
    }
};

TEST_F(UTILS_Thread, CreateThread)
{
    bool rv = true;

    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, true);

    rv = thread.join();
    ASSERT_EQ(rv, true);
}

TEST_F(UTILS_Thread, CreateThread_Two_Threads)
{
    bool rv = true;

    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, true);

    // thread_created flag will be true
    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, false);

    rv = thread.join();
    ASSERT_EQ(rv, true);
}

TEST_F(UTILS_Thread, Join_WO_Thread)
{
    bool rv = true;

    // Calling thread.join() without creating thread
    rv = thread.join();
    ASSERT_EQ(rv, false);
}

TEST_F(UTILS_Thread, Join_Multiple_Threads)
{
    static constexpr uint32_t nrOfThreads = 16;
    utils::Thread threadArray[nrOfThreads];
    //bool result = false;

    // Create threads
    for (auto& t : threadArray)
    {
        t.create(*this, "some thread");
        //result = t.create(*this, "some thread");
        //ASSERT_EQ(result, true);
    }

    // Create threads
    for (auto& t : threadArray)
    {
        t.join();
        //result = t.join();
        //ASSERT_EQ(result, true);
    }
}

TEST_F(UTILS_Thread, Reuse_Thread)
{
    bool rv = true;
    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, true);

    rv = thread.join();
    ASSERT_EQ(rv, true);

    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, true);

    rv = thread.join();
    ASSERT_EQ(rv, true);

    rv = thread.create(*this, "some thread");
    ASSERT_EQ(rv, true);

    rv = thread.join();
    ASSERT_EQ(rv, true);
}

TEST_F(UTILS_Thread, FailCreatingThread)
{
    ASSERT_EQ(true, thread.create(*this, "some thread"));

    ASSERT_NE(true, thread.create(*this, "some thread"));

    ASSERT_NE(true, thread.create(*this, nullptr));

    ASSERT_NE(true, thread.create(*this, "some thread"));

    ASSERT_EQ(true, thread.join());

    ASSERT_NE(true, thread.cancel());

    ASSERT_NE(true, thread.join());

    ASSERT_NE(true, thread.cancel());
}

TEST_F(UTILS_ThreadCancelling, ThreadCancelling)
{
    ASSERT_EQ(true, thread.create(*this, "some manual cancel thread"));
    ASSERT_EQ(true, thread.cancel());
    ASSERT_EQ(true, thread.join());

    // Test its auto cancellation.
    ASSERT_EQ(true, thread.create(*this, "some auto cancel thread"));
}

TEST_F(UTILS_ThreadDontExecute, DontExecuteThreadIfNullptrIsProvided)
{
    ASSERT_OK(thread.create(*this, "some thread"));
    ASSERT_OK(thread.join());
}

TEST_F(UTILS_Thread, createNoName)
{
    EXPECT_EQ(false, thread.create(*this, nullptr));
}

TEST_F(UTILS_Thread, createAttrInitFailed)
{
    FailThreadAttrInitIn(1);
    EXPECT_EQ(false, thread.create(*this, "some thread"));
}

TEST_F(UTILS_Thread, createThreadCreateFailed)
{
    FailThreadCreateIn(1);
    EXPECT_EQ(false, thread.create(*this, "some thread"));
}

TEST_F(UTILS_Thread, cancelThreadCancelFailed)
{
    ASSERT_EQ(true, thread.create(*this, "some thread"));

    FailThreadJoinIn(1);
    ASSERT_NE(true, thread.join());

    FailThreadCancelIn(1);
    ASSERT_NE(true, thread.cancel());

    ASSERT_EQ(true, thread.join());

    ASSERT_NE(true, thread.cancel());

}

} // namespace testing
} // namespace prd
