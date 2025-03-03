#include "gtest/gtest.h"

#define private public
#include "thread_impl.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class ThreadImplTest : public ::testing::Test
{
protected:
    std::condition_variable m_available_cv;
    virtual void SetUp() override
    {
    }
    virtual void TearDown() override
    {
    }
};

///
/// @brief Tests that thread_impl::init() and thread_impl::run() executes
/// correctly when an instance of thread_impl is created
///
/// Expected:
/// - Callback is invoked, is_executed is equal to true
/// - Callback is set to nullptr
/// - Running flag is set to false
///
TEST_F(ThreadImplTest, RunNormalProcessing)
{
    // Test Parameters
    bool is_executed = false;

    auto thread_impl_ptr = std::make_shared<ara::com::someip::thread_impl>(ara::com::someip::thread_state::E_IN_USE);

    thread_impl_ptr->init();
    thread_impl_ptr->run([&is_executed]() { is_executed = true; });

    while (thread_impl_ptr->m_state != thread_state::E_AVAILABLE)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    EXPECT_TRUE(is_executed);
    EXPECT_EQ(thread_impl_ptr->m_cbk, nullptr);
    EXPECT_FALSE(thread_impl_ptr->m_running);
}

///
/// @brief Tests that thread_impl::init(std::condition_variable) and
/// thread_impl::run() executes correctly when an instance of thread_impl is
/// created
///
/// Expected:
/// - Callback is invoked, is_executed is equal to true
/// - Callback is set to nullptr
/// - Running flag is set to false
///
TEST_F(ThreadImplTest, RunWithConditionVariable)
{
    // Test Parameters
    bool is_executed = false;

    auto thread_impl_ptr = std::make_shared<ara::com::someip::thread_impl>(ara::com::someip::thread_state::E_IN_USE);

    thread_impl_ptr->init(m_available_cv);
    thread_impl_ptr->run([&is_executed]() { is_executed = true; });

    while (thread_impl_ptr->m_state != thread_state::E_AVAILABLE)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    EXPECT_TRUE(is_executed);
    EXPECT_EQ(thread_impl_ptr->m_cbk, nullptr);
    EXPECT_FALSE(thread_impl_ptr->m_running);
}

////
/// @brief Tests that thread_impl::run() executes
/// correctly when m_running is true
///
/// Expected:
/// - callback was not modified
///
TEST_F(ThreadImplTest, RunAlreadyRunning)
{
    // Test Parameters
    auto thread_impl_ptr = std::make_shared<ara::com::someip::thread_impl>(ara::com::someip::thread_state::E_AVAILABLE);

    // Set thread to running and set initial callback
    thread_impl_ptr->m_running = true;

    // Execute test
    thread_impl_ptr->run([&]() {});

    // Confirm that callback was not modified
    EXPECT_EQ(thread_impl_ptr->m_cbk, nullptr);

    // Set m_running to false to destroy the instance
    thread_impl_ptr->m_running = false;
}

///
/// @brief Tests that thread_impl::stop() stops the execution of thread instance
///     and set state as available
///
/// Expected:
/// - State is set to thread_state::E_AVAILABLE
/// - Execution of instance is stopped (thread_impl_ptr::m_instance is already joined)
///
TEST_F(ThreadImplTest, StopReleaseInUseThread)
{
    // Create thread instance with in-use/running state.
    auto thread_impl_ptr = std::make_shared<ara::com::someip::thread_impl>(ara::com::someip::thread_state::E_IN_USE);
    thread_impl_ptr->m_running = true;

    // Call init after setting of state and running flags
    thread_impl_ptr->init();

    thread_impl_ptr->stop();

    // Check if state is set as available
    EXPECT_EQ(thread_impl_ptr->m_state, ara::com::someip::thread_state::E_AVAILABLE);
    // Check if instance execution is already stopped
    EXPECT_FALSE(thread_impl_ptr->m_instance->joinable());
}

///
/// @brief Tests that thread_impl::stop() stops the execution of thread instance
///     and set state as available
///
/// Expected:
/// - State is set to thread_state::E_AVAILABLE
/// - Execution of instance is stopped (thread_impl_ptr::m_instance is already joined)
///
TEST_F(ThreadImplTest, StopReleaseInUseThreadWithConditionVariable)
{
    // Create thread instance with in-use/running state.
    auto thread_impl_ptr = std::make_shared<ara::com::someip::thread_impl>(ara::com::someip::thread_state::E_IN_USE);
    thread_impl_ptr->m_running = true;

    // Call init after setting of state and running flags
    thread_impl_ptr->init(m_available_cv);

    thread_impl_ptr->stop();

    // Check if state is set as available
    EXPECT_EQ(thread_impl_ptr->m_state, ara::com::someip::thread_state::E_AVAILABLE);
    // Check if instance execution is already stopped
    EXPECT_FALSE(thread_impl_ptr->m_instance->joinable());
}

///
/// @brief Tests that the thread_impl::init() executes correctly when the thread
/// pointer is deleted
///
/// Expected:
/// - thread_impl_ptr use count becomes 0
///
TEST_F(ThreadImplTest, InitDeleteThreadPointer)
{
    auto thread_impl_ptr = std::make_shared<ara::com::someip::thread_impl>(ara::com::someip::thread_state::E_AVAILABLE);

    thread_impl_ptr->init();
    thread_impl_ptr.reset();

    EXPECT_EQ(thread_impl_ptr.use_count(), 0);
}

///
/// @brief Tests that the thread_impl::init(std::condition_variable) executes
/// correctly when the thread pointer is deleted
///
/// Expected:
/// - thread_impl_ptr use count becomes 0
///
TEST_F(ThreadImplTest, InitWithConditionVariableDeleteThreadPointer)
{
    auto thread_impl_ptr = std::make_shared<ara::com::someip::thread_impl>(ara::com::someip::thread_state::E_AVAILABLE);

    thread_impl_ptr->init(m_available_cv);
    thread_impl_ptr.reset();

    EXPECT_EQ(thread_impl_ptr.use_count(), 0);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
