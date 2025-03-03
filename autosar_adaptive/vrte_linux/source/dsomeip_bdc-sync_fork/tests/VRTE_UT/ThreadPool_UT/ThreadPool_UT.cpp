#include "gtest/gtest.h"

#define private public
#include "thread_pool.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class ThreadPoolTest : public ::testing::Test
{
public:
    static void cbk_function()
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

protected:
    virtual void SetUp() override
    {
    }
    virtual void TearDown() override
    {
    }
};

///
/// @brief Tests the behavior of get_thread() when max size is set to 0
///
/// Expected:
/// - get_thread() returns an expired thread
///
TEST_F(ThreadPoolTest, GetThreadMaxIsZero)
{
    std::weak_ptr<ara::com::someip::thread_impl> thread_ptr;

    thread_pool thr_pool;
    thr_pool.set_max_size(0, 0);

    thread_ptr = thr_pool.get_thread();

    EXPECT_TRUE(thread_ptr.expired());
    EXPECT_NO_THROW(thr_pool.stop());
}

///
/// @brief Tests the behavior of get_thread() when max size is set to non-zero
/// and the pool size will exceed the max size
///
/// Expected:
/// - get_thread() returns active threads except for the last one
///
TEST_F(ThreadPoolTest, GetThreadMaxReached)
{
    // Test Parameters
    const size_t target_pool_size{5};
    const size_t max_thread_pool_size{5};

    std::weak_ptr<ara::com::someip::thread_impl> thread_ptr[target_pool_size];

    thread_pool thr_pool;
    thr_pool.set_max_size(max_thread_pool_size);

    for (size_t itr = 0; itr < target_pool_size; itr++)
    {
        thread_ptr[itr] = thr_pool.get_thread();
        EXPECT_FALSE(thread_ptr[itr].expired());
    }

    auto ptr = thr_pool.get_thread();

    EXPECT_TRUE(ptr.expired());
    EXPECT_NO_THROW(thr_pool.stop());
}

///
/// @brief Tests the behavior of get_thread() when thread state is E_AVAILABLE
///
/// Expected:
/// - thread_ptr1 address is the same to thread_ptr2 address
///
TEST_F(ThreadPoolTest, GetThreadStateAvailable)
{
    // Test Parameters
    const size_t max_thread_pool_size{1};
    const std::function<void(void)> cbk_func = cbk_function;

    thread_pool thr_pool;
    thr_pool.set_max_size(max_thread_pool_size);

    std::shared_ptr<ara::com::someip::thread_impl> thread_ptr1{thr_pool.get_thread()};
    thread_ptr1->run(cbk_func);

    while (thread_ptr1->m_state.load(std::memory_order_acquire) != thread_state::E_AVAILABLE)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    std::shared_ptr<ara::com::someip::thread_impl> thread_ptr2{thr_pool.get_thread()};

    EXPECT_EQ(thread_ptr1, thread_ptr2);
    EXPECT_NO_THROW(thr_pool.stop());
}

///
/// @brief Tests the behavior of get_dispatcher() when max size is set to 0
///
/// Expected:
/// - get_dispatcher() returns an expired thread
///
TEST_F(ThreadPoolTest, GetDispatcherMaxIsZero)
{
    std::weak_ptr<ara::com::someip::thread_impl> dispatcher_ptr;

    thread_pool thr_pool;
    thr_pool.set_max_size(0, 0);

    dispatcher_ptr = thr_pool.get_dispatcher();

    EXPECT_TRUE(dispatcher_ptr.expired());
    EXPECT_NO_THROW(thr_pool.stop());
}

///
/// @brief Tests the behavior of get_dispatcher() when max size is set to non-zero
/// and the pool size will exceed the max size
///
/// Expected:
/// - get_dispatcher() returns active threads
///
TEST_F(ThreadPoolTest, GetDispatcherMaxReached)
{
    // Test Parameters
    const size_t target_pool_size{5};
    const size_t max_dispatch_pool_size{5};
    const std::function<void(void)> cbk_func = cbk_function;

    std::weak_ptr<ara::com::someip::thread_impl> dispatcher_ptr[target_pool_size];

    thread_pool thr_pool;
    thr_pool.set_max_size(0, max_dispatch_pool_size);

    for (size_t itr = 0; itr < target_pool_size; itr++)
    {
        dispatcher_ptr[itr] = thr_pool.get_dispatcher();
        EXPECT_FALSE(dispatcher_ptr[itr].expired());
    }

    dispatcher_ptr[0].lock()->run(cbk_func);
    auto ptr = thr_pool.get_dispatcher();

    EXPECT_FALSE(ptr.expired());
    EXPECT_NO_THROW(thr_pool.stop());
}

///
/// @brief Tests the behavior of get_dispatcher() when max size is set to non-zero
/// and the pool size will exceed the max size
///
/// Expected:
/// - get_dispatcher() returns active threads except for the last one
///
TEST_F(ThreadPoolTest, GetDispatcherMaxReachedStopped)
{
    // Test Parameters
    const size_t target_pool_size{5};
    const size_t max_dispatch_pool_size{5};

    std::weak_ptr<ara::com::someip::thread_impl> dispatcher_ptr[target_pool_size];

    thread_pool thr_pool;
    thr_pool.set_max_size(0, max_dispatch_pool_size);

    for (size_t itr = 0; itr < target_pool_size; itr++)
    {
        dispatcher_ptr[itr] = thr_pool.get_dispatcher();
        EXPECT_FALSE(dispatcher_ptr[itr].expired());
    }

    std::thread stop_thread([&thr_pool]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        EXPECT_NO_THROW(thr_pool.stop());
    });

    auto ptr = thr_pool.get_dispatcher();
    EXPECT_TRUE(ptr.expired());

    stop_thread.join();
}

///
/// @brief Tests the behavior of get_dispatcher() when thread state is E_AVAILABLE
///
/// Expected:
/// - dispatcher_ptr1 address is the same to dispatcher_ptr2 address
///
TEST_F(ThreadPoolTest, GetDispatcherStateAvailable)
{
    // Test Parameters
    const size_t max_dispatch_pool_size{1};
    const std::function<void(void)> cbk_func = cbk_function;

    thread_pool thr_pool;
    thr_pool.set_max_size(0, max_dispatch_pool_size);

    std::shared_ptr<ara::com::someip::thread_impl> dispatcher_ptr1{thr_pool.get_dispatcher()};
    dispatcher_ptr1->run(cbk_func);

    while (dispatcher_ptr1->m_state.load(std::memory_order_acquire) != thread_state::E_AVAILABLE)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    std::shared_ptr<ara::com::someip::thread_impl> dispatcher_ptr2{thr_pool.get_dispatcher()};

    EXPECT_EQ(dispatcher_ptr1, dispatcher_ptr2);
    EXPECT_NO_THROW(thr_pool.stop());
}

///
/// @brief Tests the behavior of stop() when both pools are not empty
///
/// Expected:
/// - m_thread_pool becomes empty
/// - m_dispatcher_pool becomes empty
///
TEST_F(ThreadPoolTest, StopNonEmptyPool)
{
    // Test Parameters
    const size_t target_pool_size{2};
    const size_t max_thread_pool_size{2};
    const size_t max_dispatch_pool_size{2};

    std::weak_ptr<ara::com::someip::thread_impl> thread_ptr[target_pool_size];
    std::weak_ptr<ara::com::someip::thread_impl> dispatcher_ptr[target_pool_size];

    thread_pool thr_pool;
    thr_pool.set_max_size(max_thread_pool_size, max_dispatch_pool_size);

    for (size_t itr = 0; itr < target_pool_size; itr++)
    {
        thread_ptr[itr] = thr_pool.get_thread();
        EXPECT_FALSE(thread_ptr[itr].expired());

        dispatcher_ptr[itr] = thr_pool.get_dispatcher();
        EXPECT_FALSE(dispatcher_ptr[itr].expired());
    }

    EXPECT_NO_THROW(thr_pool.stop());
    EXPECT_TRUE(thr_pool.m_thread_pool.empty());
    EXPECT_TRUE(thr_pool.m_dispatcher_pool.empty());
}

//
/// @brief Tests the behavior of set_max_size() when size is set to 0
///
/// Expected:
/// - m_thread_pool_size is not changed
/// - m_dispatcher_pool_size is not changed
///
TEST_F(ThreadPoolTest, SetMaxSizeToZero)
{
    // Test Parameters
    const size_t max_thread_pool_size{2};
    const size_t max_dispatch_pool_size{2};

    thread_pool thr_pool;
    thr_pool.m_thread_pool_size     = max_thread_pool_size;
    thr_pool.m_dispatcher_pool_size = max_dispatch_pool_size;

    thr_pool.set_max_size(0, 0);

    EXPECT_EQ(thr_pool.m_thread_pool_size, max_thread_pool_size);
    EXPECT_EQ(thr_pool.m_dispatcher_pool_size, max_dispatch_pool_size);
}

//
/// @brief Tests the behavior of set_max_size() when thread and dispatcher pool size has already been set
///
/// Expected:
/// - m_thread_pool_size is not changed
/// - m_dispatcher_pool_size is not changed
///
TEST_F(ThreadPoolTest, SetMaxSizeAlreadySet)
{
    // Test Parameters
    const size_t max_thread_pool_size{2};
    const size_t max_dispatch_pool_size{2};

    thread_pool thr_pool;
    thr_pool.m_thread_pool_size     = max_thread_pool_size;
    thr_pool.m_dispatcher_pool_size = max_dispatch_pool_size;

    thr_pool.set_max_size(5, 5);

    EXPECT_EQ(thr_pool.m_thread_pool_size, max_thread_pool_size);
    EXPECT_EQ(thr_pool.m_dispatcher_pool_size, max_dispatch_pool_size);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
