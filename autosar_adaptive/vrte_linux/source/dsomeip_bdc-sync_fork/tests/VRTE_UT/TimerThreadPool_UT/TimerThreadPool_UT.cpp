#include "gtest/gtest.h"

#define private public
#include "timer_thread_impl.h"
#include "timer_thread_pool.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class TimerThreadPoolSetMaxSizeTest : public ::testing::TestWithParam<std::tuple<int, bool>>
{
protected:
    virtual void SetUp() override
    {
        m_timer_pool = std::make_shared<timer_thread_pool>();
    }
    virtual void TearDown() override
    {
        m_timer_pool.reset();
    }
    std::shared_ptr<timer_thread_pool> m_timer_pool;
    const size_t expected_pool_size{1000}, default_pool_size{150};
};

///
/// @brief Tests the behavior of timer_thread_pool::set_max_size()
///
/// Expected:
/// - Default value of m_pool_size is 0
/// - Correct values are stored in m_pool_size
///
TEST_P(TimerThreadPoolSetMaxSizeTest, SetMaxSize)
{
    bool size_set{false};
    int index;
    std::tie(index, size_set) = GetParam();

    EXPECT_EQ(0, m_timer_pool->m_pool_size);

    m_timer_pool->set_max_size(expected_pool_size);
    if (size_set)
    {
        m_timer_pool->set_max_size(default_pool_size);
    }

    EXPECT_EQ(expected_pool_size, m_timer_pool->m_pool_size);
}

///
/// @brief Tests the behavior of timer_thread_pool::set_max_size() when:
///
/// 1. m_pool_size is not set
/// 2. m_pool_size is set
///
/// Test parameters:
/// - index      Index used for accessing the testcase_str for test type printing
/// - size_set   True if m_pool_size is set, otherwise False
///
INSTANTIATE_TEST_SUITE_P(SetMaxSizeTest,
                         TimerThreadPoolSetMaxSizeTest,
                         ::testing::Values(std::make_tuple(0, false), std::make_tuple(1, true)),
                         [](const ::testing::TestParamInfo<TimerThreadPoolSetMaxSizeTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("MaxSizeNotSet");
                             testcase_str.push_back("MaxSizeAlreadySet");
                             return testcase_str[std::get<0>(info.param)];
                         });

class TimerThreadPoolStopTest : public ::testing::TestWithParam<std::tuple<int, bool>>
{
protected:
    virtual void SetUp() override
    {
        m_timer_pool = std::make_shared<timer_thread_pool>();
    }
    virtual void TearDown() override
    {
        m_timer_pool.reset();
    }
    std::shared_ptr<timer_thread_pool> m_timer_pool;
};

///
/// @brief Tests the behavior of timer_thread_pool::stop()
///
/// Expected:
/// - m_timer_thread_pool is empty
/// - Size stored in m_pool_size is 0
///
TEST_P(TimerThreadPoolStopTest, Stop)
{
    bool empty_pool{false};
    int index;
    std::tie(index, empty_pool) = GetParam();
    std::weak_ptr<timer_thread_impl> timer_ptr;

    if (!empty_pool)
    {
        auto itr  = m_timer_pool->m_timer_thread_pool.emplace(m_timer_pool->m_timer_thread_pool.end(),
                                                             std::make_shared<timer_thread_impl>(
                                                                 thread_state::E_IN_USE));
        timer_ptr = *itr;
    }
    m_timer_pool->stop();

    EXPECT_TRUE(m_timer_pool->m_timer_thread_pool.empty());
    EXPECT_EQ(0, m_timer_pool->m_pool_size);
}

///
/// @brief Tests the behavior of timer_thread_pool::stop() when:
///
/// 1. m_timer_thread_pool is not empty
/// 2. m_timer_thread_pool is empty
///
/// Test parameters:
/// - index        Index used for accessing the testcase_str for test type printing
/// - empty_pool   True if m_timer_thread_pool is empty, otherwise False
///
INSTANTIATE_TEST_SUITE_P(StopTest,
                         TimerThreadPoolStopTest,
                         ::testing::Values(std::make_tuple(0, false), std::make_tuple(1, true)),
                         [](const ::testing::TestParamInfo<TimerThreadPoolSetMaxSizeTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("TimerPoolIsNotEmpty");
                             testcase_str.push_back("TimerPoolIsEmpty");
                             return testcase_str[std::get<0>(info.param)];
                         });

class TimerThreadPoolGetTimerThreadTest : public ::testing::TestWithParam<std::tuple<int, size_t, bool>>
{
protected:
    virtual void SetUp() override
    {
        m_timer_pool = std::make_shared<timer_thread_pool>();
    }
    virtual void TearDown() override
    {
        m_timer_pool->m_timer_thread_pool.clear();
        m_timer_pool.reset();
    }
    std::shared_ptr<timer_thread_pool> m_timer_pool;

public:
    static const size_t size_zero{0}, size_one{1}, size_two{2};
};

///
/// @brief Tests the behavior of timer_thread_pool::get_timer_thread()
///
/// Expected:
/// - Returned pointer is not expired when thread is available otherwise expired
/// - m_timer_thread_pool size will match the set pool size
///
TEST_P(TimerThreadPoolGetTimerThreadTest, GetTimerThread)
{
    bool empty_pool{false};
    int index;
    size_t max_size{size_zero};
    std::tie(index, max_size, empty_pool) = GetParam();
    ara::core::Vector<thread_state> thread_states{thread_state::E_IN_USE, thread_state::E_AVAILABLE};
    m_timer_pool->set_max_size(max_size);

    if (!empty_pool)
    {
        for (size_t itr = 0; itr < max_size; itr++)
        {
            m_timer_pool->m_timer_thread_pool.emplace(m_timer_pool->m_timer_thread_pool.end(),
                                                      std::make_shared<timer_thread_impl>(thread_states[itr]));
        }
    }
    auto timer_ptr = m_timer_pool->get_timer_thread();

    // if m_pool_size is equal to 0
    // or if all available threads are in use
    if ((max_size == size_zero) || ((max_size == size_one) && (!empty_pool)))
    {
        EXPECT_TRUE(timer_ptr.expired());
    }
    // if there is an available thread
    else
    {
        EXPECT_FALSE(timer_ptr.expired());
    }

    EXPECT_EQ(max_size, m_timer_pool->m_timer_thread_pool.size());
}

///
/// @brief Tests the behavior of timer_thread_pool::get_timer_thread() when:
///
/// 1. pool size = 0
/// 2. pool size = 1 + m_timer_thread_pool is empty
/// 3. pool size = 1 + m_timer_thread_pool is not empty with 1 timer in use
/// 4. pool size = 2 + m_timer_thread_pool is not empty with 1 timer available
///
/// Test parameters:
/// - index        Index used for accessing the testcase_str for test type printing
/// - max_size     Value stored in m_pool_size
/// - empty_pool   True if m_timer_thread_pool is empty, otherwise False
///
INSTANTIATE_TEST_SUITE_P(GetTimerThreadTest,
                         TimerThreadPoolGetTimerThreadTest,
                         ::testing::Values(std::make_tuple(0, TimerThreadPoolGetTimerThreadTest::size_zero, true),
                                           std::make_tuple(1, TimerThreadPoolGetTimerThreadTest::size_one, true),
                                           std::make_tuple(2, TimerThreadPoolGetTimerThreadTest::size_one, false),
                                           std::make_tuple(3, TimerThreadPoolGetTimerThreadTest::size_two, false)),
                         [](const ::testing::TestParamInfo<TimerThreadPoolGetTimerThreadTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("TimerPoolIsEmpty");
                             testcase_str.push_back("TimerPoolIsEmptyPoolSizeSet");
                             testcase_str.push_back("TimerPoolIsNotEmptyTimerInUse");
                             testcase_str.push_back("TimerPoolIsNotEmptyTimerAvailable");
                             return testcase_str[std::get<0>(info.param)];
                         });

class TimerThreadPoolReleaseTimerThreadParameterizedTest
    : public ::testing::TestWithParam<std::tuple<int, thread_state>>
{
protected:
    virtual void SetUp() override
    {
        m_timer_pool = std::make_shared<timer_thread_pool>();
        m_timer_pool->set_max_size(1);
    }
    virtual void TearDown() override
    {
        m_timer_pool->stop();
        m_timer_pool.reset();
    }
    std::shared_ptr<timer_thread_pool> m_timer_pool;
};

///
/// @brief Tests the behavior of timer_thread_pool::release_timer_thread()
///
/// Expected:
/// - thread state is not changed
/// - reset_timer_thread() is called
///
TEST_P(TimerThreadPoolReleaseTimerThreadParameterizedTest, ReleaseTimerThread)
{
    thread_state state;
    int index;
    std::tie(index, state) = GetParam();
    std::weak_ptr<timer_thread_impl> timer_ptr;
    auto itr  = m_timer_pool->m_timer_thread_pool.emplace(m_timer_pool->m_timer_thread_pool.end(),
                                                         std::make_shared<timer_thread_impl>(state));
    timer_ptr = *itr;
    m_timer_pool->release_timer_thread(timer_ptr);
    EXPECT_EQ(state, timer_ptr.lock()->m_state.load(std::memory_order_acquire));
    EXPECT_TRUE(timer_ptr.lock()->m_restart.load(std::memory_order_acquire));
}

///
/// @brief Tests the behavior of timer_thread_pool::release_timer_thread() when:
///
/// 1. timer instance is not expired + state is E_IN_USE and not running
/// 2. timer instance is not expired + state is E_AVAILABLE
///
/// Test parameters:
/// - index              Index used for accessing the testcase_str for test type printing
/// - state              State of the thread
///
INSTANTIATE_TEST_SUITE_P(
    ReleaseTimerThreadTest,
    TimerThreadPoolReleaseTimerThreadParameterizedTest,
    ::testing::Values(std::make_tuple(0, thread_state::E_IN_USE), std::make_tuple(1, thread_state::E_AVAILABLE)),
    [](const ::testing::TestParamInfo<TimerThreadPoolReleaseTimerThreadParameterizedTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("TimerInstanceIsInUseAndNotRunning");
        testcase_str.push_back("TimerInstanceIsAvailable");
        return testcase_str[std::get<0>(info.param)];
    });

class TimerThreadPoolReleaseTimerThreadTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_timer_pool = std::make_shared<timer_thread_pool>();
        m_timer_pool->set_max_size(1);
    }
    virtual void TearDown() override
    {
        m_timer_pool->stop();
        m_timer_pool.reset();
    }
    std::shared_ptr<timer_thread_pool> m_timer_pool;
};

///
/// @brief Tests the behavior of timer_thread_pool::release_timer_thread()
/// when thread state is E_IN_USE and timer is running
///
/// Expected:
/// - thread state is updated to E_FOR_RETURN
/// - reset_timer_thread() is not called
///
TEST_F(TimerThreadPoolReleaseTimerThreadTest, TimerInstanceIsInUseAndRunning)
{
    std::weak_ptr<timer_thread_impl> timer_ptr;
    auto itr  = m_timer_pool->m_timer_thread_pool.emplace(m_timer_pool->m_timer_thread_pool.end(),
                                                         std::make_shared<timer_thread_impl>(thread_state::E_IN_USE));
    timer_ptr = *itr;
    timer_ptr.lock()->m_running.store(true, std::memory_order_release);
    m_timer_pool->release_timer_thread(timer_ptr);
    EXPECT_EQ(thread_state::E_FOR_RETURN, timer_ptr.lock()->m_state.load(std::memory_order_acquire));
    EXPECT_FALSE(timer_ptr.lock()->m_restart.load(std::memory_order_acquire));
}

///
/// @brief Tests the behavior of timer_thread_pool::release_timer_thread()
/// when thread state is E_FOR_RETURN
///
/// Expected:
/// - thread state is not changed
/// - reset_timer_thread() is not called
///
TEST_F(TimerThreadPoolReleaseTimerThreadTest, TimerInstanceIsForReturn)
{
    std::weak_ptr<timer_thread_impl> timer_ptr;
    auto itr  = m_timer_pool->m_timer_thread_pool.emplace(m_timer_pool->m_timer_thread_pool.end(),
                                                         std::make_shared<timer_thread_impl>(
                                                             thread_state::E_FOR_RETURN));
    timer_ptr = *itr;
    m_timer_pool->release_timer_thread(timer_ptr);
    EXPECT_EQ(thread_state::E_FOR_RETURN, timer_ptr.lock()->m_state.load(std::memory_order_acquire));
    EXPECT_FALSE(timer_ptr.lock()->m_restart.load(std::memory_order_acquire));
}

///
/// @brief Tests the behavior of timer_thread_pool::release_timer_thread()
/// when thread state is invalid
///
/// Expected:
/// - thread state is not changed
/// - reset_timer_thread() is not called
///
TEST_F(TimerThreadPoolReleaseTimerThreadTest, TimerInstanceWithInvalidState)
{
    std::weak_ptr<timer_thread_impl> timer_ptr;
    auto itr  = m_timer_pool->m_timer_thread_pool.emplace(m_timer_pool->m_timer_thread_pool.end(),
                                                         std::make_shared<timer_thread_impl>(thread_state(0xFF)));
    timer_ptr = *itr;
    timer_ptr.lock()->m_running.store(true, std::memory_order_release);
    m_timer_pool->release_timer_thread(timer_ptr);
    EXPECT_EQ(thread_state(0xFF), timer_ptr.lock()->m_state.load(std::memory_order_acquire));

    timer_ptr.lock()->m_running.store(false, std::memory_order_release);
    m_timer_pool->release_timer_thread(timer_ptr);
    EXPECT_FALSE(timer_ptr.lock()->m_restart.load(std::memory_order_acquire));
}

///
/// @brief Tests the behavior of timer_thread_pool::release_timer_thread()
/// when timer thread pool is empty
///
/// Expected:
/// - timer thread pool will remain empty
///
TEST_F(TimerThreadPoolReleaseTimerThreadTest, TimerPoolIsEmpty)
{
    std::weak_ptr<timer_thread_impl> timer_ptr;
    m_timer_pool->release_timer_thread(timer_ptr);
    EXPECT_TRUE(m_timer_pool->m_timer_thread_pool.empty());
}

///
/// @brief Tests the behavior of timer_thread_pool::release_timer_thread()
/// when timer instance is expired
///
/// Expected:
/// - No exception is thrown
///
TEST_F(TimerThreadPoolReleaseTimerThreadTest, TimerInstanceExpired)
{
    std::weak_ptr<timer_thread_impl> timer_ptr;
    auto itr  = m_timer_pool->m_timer_thread_pool.emplace(m_timer_pool->m_timer_thread_pool.end(),
                                                         std::make_shared<timer_thread_impl>(thread_state::E_IN_USE));
    timer_ptr = *itr;
    timer_ptr.reset();
    EXPECT_NO_THROW(m_timer_pool->release_timer_thread(timer_ptr));
}
} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara