#include "gtest/gtest.h"

#define private public
#include "timer_thread_impl.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{

class TimerThreadImplSetterGetterTest : public ::testing::Test
{
public:
    virtual void SetUp()
    {
        timer_thread_impl_ptr = std::make_shared<timer_thread_impl>(thread_state::E_AVAILABLE);
    }
    virtual void TearDown()
    {
        timer_thread_impl_ptr.reset();
    }
    std::shared_ptr<timer_thread_impl> timer_thread_impl_ptr;
};

///
/// @brief Tests that the member variables initialized in the initializer list of timer_thread_impl constructor is correct
///
/// Expected:
/// - timer_thread_impl_ptr->m_is_success is equal to FALSE
/// - timer_thread_impl_ptr->m_state is equal to E_AVAILABLE
/// - timer_thread_impl_ptr->m_cbk is equal to nullptr
/// - timer_thread_impl_ptr->m_destroy is equal to FALSE
/// - timer_thread_impl_ptr->m_is_periodic is equal to FALSE
/// - timer_thread_impl_ptr->m_running is equal to FALSE
/// - timer_thread_impl_ptr->m_stop is equal to FALSE
/// - timer_thread_impl_ptr->m_restart is equal to FALSE
/// - timer_thread_impl_ptr->m_interval is equal to 0 microseconds
/// - timer_thread_impl_ptr->m_start_pt is equal to 0
///
TEST_F(TimerThreadImplSetterGetterTest, GetConstructorInitValues)
{
    EXPECT_EQ(false, timer_thread_impl_ptr->m_is_success);
    EXPECT_EQ(thread_state::E_AVAILABLE, timer_thread_impl_ptr->m_state);
    EXPECT_EQ(nullptr, timer_thread_impl_ptr->m_cbk);
    EXPECT_EQ(false, timer_thread_impl_ptr->m_destroy);
    EXPECT_EQ(false, timer_thread_impl_ptr->m_is_periodic);
    EXPECT_EQ(false, timer_thread_impl_ptr->m_running);
    EXPECT_EQ(false, timer_thread_impl_ptr->m_stop);
    EXPECT_EQ(false, timer_thread_impl_ptr->m_restart);
    EXPECT_EQ(std::chrono::microseconds(0), timer_thread_impl_ptr->m_interval);
    EXPECT_EQ(0, timer_thread_impl_ptr->m_start_pt);
}

///
/// @brief Tests that callback set using set_callback is invoked when return value of get_callback is called
///
/// Expected:
/// - timer_thread_impl_ptr->set_callback does not throw exception
/// - timer_thread_impl_ptr->get_callback is not equal to nullptr
/// - is_cbk_invoked is equal to TRUE
///
TEST_F(TimerThreadImplSetterGetterTest, SetGetCallback)
{
    bool is_cbk_invoked{false};
    EXPECT_NO_THROW(timer_thread_impl_ptr->set_callback([&is_cbk_invoked]() { is_cbk_invoked = true; }));

    auto execute_cbk = timer_thread_impl_ptr->get_callback();
    ASSERT_NE(nullptr, execute_cbk);
    execute_cbk();

    EXPECT_TRUE(is_cbk_invoked);
}

///
/// @brief Tests that set_timer does not overwrite current value of timer_thread_impl_ptr->m_interval if the timer
/// interval passed as parameter is less than or equal to zero
///
/// Expected:
/// - timer_thread_impl_ptr->set_timer does not throw exception
/// - timer_thread_impl_ptr->set_timer with zero_microseconds does not overwrite current m_interval value
/// - timer_thread_impl_ptr->set_timer with negative_timer_milliseconds does not overwrite current m_interval value
/// - timer_thread_impl_ptr->set_timer with negative_timer_seconds does not overwrite current m_interval value
///
TEST_F(TimerThreadImplSetterGetterTest, SetTimerIntervalLessThanOrEqualToZero)
{
    const std::chrono::microseconds timer_interval_microseconds{3000};
    timer_thread_impl_ptr->m_interval = timer_interval_microseconds;

    const std::chrono::microseconds zero_microseconds{0};
    const std::chrono::milliseconds negative_timer_milliseconds{-9000};
    const std::chrono::seconds negative_timer_seconds{-18};

    EXPECT_NO_THROW(timer_thread_impl_ptr->set_timer(zero_microseconds));
    EXPECT_EQ(timer_interval_microseconds, timer_thread_impl_ptr->get_timer_interval());

    EXPECT_NO_THROW(timer_thread_impl_ptr->set_timer(negative_timer_milliseconds));
    EXPECT_EQ(timer_interval_microseconds, timer_thread_impl_ptr->get_timer_interval());

    EXPECT_NO_THROW(timer_thread_impl_ptr->set_timer(negative_timer_seconds));
    EXPECT_EQ(timer_interval_microseconds, timer_thread_impl_ptr->get_timer_interval());
}

///
/// @brief Tests that set_timer sets the value of timer_thread_impl_ptr->m_interval if the timer interval passed as
/// parameter is greater than zero
///
/// Expected:
/// - timer_thread_impl_ptr->set_timer with timer_interval_microseconds overwrites current m_interval value
/// - timer_thread_impl_ptr->set_timer with timer_interval_milliseconds overwrites current m_interval value
/// - timer_thread_impl_ptr->set_timer with timer_interval_seconds overwrites current m_interval value
///
TEST_F(TimerThreadImplSetterGetterTest, SetTimerIntervalGreaterThanZero)
{
    const std::chrono::microseconds timer_interval_microseconds{3000};
    const std::chrono::milliseconds timer_interval_milliseconds{900};
    const std::chrono::seconds timer_interval_seconds{2};

    timer_thread_impl_ptr->set_timer(timer_interval_microseconds);
    EXPECT_EQ(timer_interval_microseconds, timer_thread_impl_ptr->get_timer_interval());

    timer_thread_impl_ptr->set_timer(timer_interval_milliseconds);
    EXPECT_EQ(std::chrono::duration_cast<std::chrono::microseconds>(timer_interval_milliseconds),
              timer_thread_impl_ptr->get_timer_interval());

    timer_thread_impl_ptr->set_timer(timer_interval_seconds);
    EXPECT_EQ(std::chrono::duration_cast<std::chrono::microseconds>(timer_interval_seconds),
              timer_thread_impl_ptr->get_timer_interval());
}

///
/// @brief Tests that set_timer sets timer_thread_impl_ptr->m_is_periodic when is_periodic parameter is set to true
///
/// Expected:
/// - timer_thread_impl_ptr->m_is_periodic is equal to TRUE
///
TEST_F(TimerThreadImplSetterGetterTest, SetTimerIntervalPeriodic)
{
    const std::chrono::microseconds timer_interval_microseconds{3000};

    EXPECT_NO_THROW(timer_thread_impl_ptr->set_timer(timer_interval_microseconds, true));

    EXPECT_TRUE(timer_thread_impl_ptr->m_is_periodic);
}

class TimerThreadImplTimerTest : public ::testing::Test
{
public:
    virtual void SetUp()
    {
        is_cbk_invoked        = false;
        timer_callback        = [&]() { is_cbk_invoked = true; };
        timer_thread_impl_ptr = std::make_shared<timer_thread_impl>(thread_state::E_AVAILABLE);
        timer_thread_impl_ptr->init();
    }
    virtual void TearDown()
    {
        timer_thread_impl_ptr.reset();
    }
    std::shared_ptr<timer_thread_impl> timer_thread_impl_ptr;
    std::function<void(void)> timer_callback;
    bool is_cbk_invoked;
};

///
/// @brief Tests that start_timer correctly sets it parameter values when m_running is equal to FALSE
///
/// Expected:
/// - timer_thread_impl_ptr->start_timer does not throw exception
/// - timer_thread_impl_ptr->is_running is equal to TRUE
/// - timer_thread_impl_ptr->m_cbk is not equal to nullptr
/// - timer_thread_impl_ptr->m_stop is equal to FALSE
/// - timer_thread_impl_ptr->m_restart is equal to FALSE
/// - timer_thread_impl_ptr->get_remaining_time returns non-zero value when m_running is equal to TRUE
///
TEST_F(TimerThreadImplTimerTest, StartTimerNotRunning)
{
    const std::chrono::seconds timer_interval{5};

    timer_thread_impl_ptr->set_timer(timer_interval);
    EXPECT_NO_THROW(timer_thread_impl_ptr->start_timer(timer_callback));

    EXPECT_TRUE(timer_thread_impl_ptr->is_running());
    EXPECT_NE(nullptr, timer_thread_impl_ptr->m_cbk);
    EXPECT_FALSE(timer_thread_impl_ptr->m_stop);
    EXPECT_FALSE(timer_thread_impl_ptr->m_restart);

    while (timer_thread_impl_ptr->m_start_pt == 0)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    EXPECT_NE(0, timer_thread_impl_ptr->get_remaining_time());
}

///
/// @brief Tests that get_remaining_timer returns 0 when the current running timer has already expired
///
/// Expected:
/// - timer_thread_impl_ptr->get_remaining_time returns 0
///
TEST_F(TimerThreadImplTimerTest, GetRemainingTimerTimerExpired)
{
    const std::chrono::milliseconds timer_interval{10};
    const std::chrono::milliseconds time_elapsed{100};
    timer_thread_impl_ptr->set_timer(timer_interval);
    // Set m_start_pt to a point in time where timer has already elapsed
    auto now                          = std::chrono::high_resolution_clock::now() - time_elapsed;
    timer_thread_impl_ptr->m_start_pt = static_cast<uint32_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count());

    EXPECT_EQ(0, timer_thread_impl_ptr->get_remaining_time());
}

///
/// @brief Tests that start_timer does not set timer_callback to timer_thread_impl_ptr->m_cbk since timer is already running
///
/// Expected:
/// - timer_thread_impl_ptr->m_cbk is equal to nullptr
///
TEST_F(TimerThreadImplTimerTest, StartTimerAlreadyRunning)
{
    timer_thread_impl_ptr->m_running = true;

    timer_thread_impl_ptr->start_timer(timer_callback);

    EXPECT_EQ(nullptr, timer_thread_impl_ptr->m_cbk);
}


class TimerThreadRestartAndStopTimerTest : public ::testing::Test
{
public:
    virtual void SetUp()
    {
        timer_thread_impl_ptr = std::make_shared<timer_thread_impl>(thread_state::E_AVAILABLE);
    }
    virtual void TearDown()
    {
        timer_thread_impl_ptr.reset();
    }
    std::shared_ptr<timer_thread_impl> timer_thread_impl_ptr;
};
///
/// @brief Tests that restart_timer and stop_timer does not set its member variables when timer is not running
///
/// Expected:
/// - timer_thread_impl_ptr->restart_timer does not throw exception
/// - timer_thread_impl_ptr->m_restart is equal to FALSE
/// - timer_thread_impl_ptr->stop_timer does not throw exception
/// - timer_thread_impl_ptr->m_stop is equal to FALSE
///
TEST_F(TimerThreadRestartAndStopTimerTest, TimerNotRunning)
{
    EXPECT_NO_THROW(timer_thread_impl_ptr->restart_timer());
    EXPECT_FALSE(timer_thread_impl_ptr->m_restart);

    EXPECT_NO_THROW(timer_thread_impl_ptr->stop_timer());
    EXPECT_FALSE(timer_thread_impl_ptr->m_stop);
}

///
/// @brief Tests that restart_timer and stop_timer not set its member variables when timer is running
///
/// Expected:
/// - timer_thread_impl_ptr->m_restart is equal to TRUE
/// - timer_thread_impl_ptr->m_stop is equal to TRUE
///
TEST_F(TimerThreadRestartAndStopTimerTest, TimerAlreadyRunning)
{
    timer_thread_impl_ptr->m_running = true;

    timer_thread_impl_ptr->restart_timer();
    EXPECT_TRUE(timer_thread_impl_ptr->m_restart);

    timer_thread_impl_ptr->stop_timer();
    EXPECT_TRUE(timer_thread_impl_ptr->m_stop);
}

class TimerThreadImplTimerInstanceTest : public ::testing::Test
{
public:
    virtual void SetUp()
    {
        invoke_cbk_count      = 0;
        timer_callback        = [&]() { invoke_cbk_count++; };
        timer_thread_impl_ptr = std::make_shared<timer_thread_impl>(thread_state::E_AVAILABLE);
        timer_thread_impl_ptr->init();
    }
    virtual void TearDown()
    {
        timer_thread_impl_ptr.reset();
    }
    const std::chrono::seconds timer_interval{5};
    const std::chrono::milliseconds timer_interval_milliseconds{10};
    std::shared_ptr<timer_thread_impl> timer_thread_impl_ptr;
    std::function<void(void)> timer_callback;
    uint8_t invoke_cbk_count;
};

///
/// @brief Tests that timer_thread_impl_ptr->m_cbk is invoked after a one-shot timer expires
///
/// Expected:
/// - timer_thread_impl_ptr->is_running is equal to FALSE
/// - invoke_cbk_count is equal to 1
///
TEST_F(TimerThreadImplTimerInstanceTest, InvokeCallbackAfterTimerExpires)
{
    timer_thread_impl_ptr->set_timer(timer_interval_milliseconds);
    timer_thread_impl_ptr->start_timer(timer_callback);

    while (timer_thread_impl_ptr->m_cbk != nullptr)
    {
        std::this_thread::sleep_for(timer_interval_milliseconds);
    }

    EXPECT_FALSE(timer_thread_impl_ptr->is_running());
    EXPECT_EQ(1, invoke_cbk_count);
}

///
/// @brief Tests that timer_thread_impl_ptr->m_cbk is invoked after a one-shot timer is restarted then expires
///
/// Expected:
/// - timer_thread_impl_ptr->is_running is equal to FALSE
/// - invoke_cbk_count is equal to 1
/// - timer_thread_impl_ptr->m_start_pt is not equal to original_start_pt
///
TEST_F(TimerThreadImplTimerInstanceTest, InvokeCallbackAfterRestartTimerExpires)
{
    uint32_t original_start_pt{0};
    timer_thread_impl_ptr->set_timer(timer_interval);
    timer_thread_impl_ptr->start_timer(timer_callback);

    while (timer_thread_impl_ptr->m_start_pt == 0)
    {
        std::this_thread::sleep_for(timer_interval_milliseconds);
    }
    original_start_pt = timer_thread_impl_ptr->m_start_pt;

    timer_thread_impl_ptr->set_timer(timer_interval_milliseconds);
    timer_thread_impl_ptr->restart_timer();

    while (timer_thread_impl_ptr->m_cbk != nullptr)
    {
        std::this_thread::sleep_for(timer_interval_milliseconds);
    }

    EXPECT_FALSE(timer_thread_impl_ptr->is_running());
    EXPECT_EQ(1, invoke_cbk_count);
    EXPECT_NE(original_start_pt, timer_thread_impl_ptr->m_start_pt);
}

///
/// @brief Tests that reset_timer_thread is called when timer expires and timer_thread_impl_ptr->m_state value is equal
/// to E_FOR_RETURN
///
/// Expected:
/// - timer_thread_impl_ptr->m_stop is equal to FALSE
/// - timer_thread_impl_ptr->m_restart is equal to FALSE
/// - invoke_cbk_count is equal to 1
/// - timer_thread_impl_ptr->m_start_pt is equal to 0
/// - timer_thread_impl_ptr->m_interval is equal to 0 microseconds
///
TEST_F(TimerThreadImplTimerInstanceTest, InvokeCallbackTimerForReturn)
{
    const std::chrono::microseconds zero_microseconds{0};
    timer_thread_impl_ptr->m_state = thread_state::E_FOR_RETURN;
    timer_thread_impl_ptr->set_timer(timer_interval_milliseconds);
    timer_thread_impl_ptr->start_timer(timer_callback);

    while (timer_thread_impl_ptr->m_state != thread_state::E_AVAILABLE)
    {
        std::this_thread::sleep_for(timer_interval_milliseconds);
    }

    EXPECT_FALSE(timer_thread_impl_ptr->m_stop);
    EXPECT_FALSE(timer_thread_impl_ptr->m_restart);
    EXPECT_EQ(1, invoke_cbk_count);
    EXPECT_EQ(0, timer_thread_impl_ptr->m_start_pt);
    EXPECT_EQ(zero_microseconds, timer_thread_impl_ptr->m_interval);
}

///
/// @brief Tests that timer_thread_impl_ptr->m_cbk is not invoked when stop_timer is called before one-shot timer expires
///
/// Expected:
/// - timer_thread_impl_ptr->is_running is equal to FALSE
/// - invoke_cbk_count is equal to 0
///
TEST_F(TimerThreadImplTimerInstanceTest, StopOneShotTimer)
{
    timer_thread_impl_ptr->set_timer(timer_interval);
    timer_thread_impl_ptr->start_timer(timer_callback);

    while (timer_thread_impl_ptr->m_start_pt == 0)
    {
        std::this_thread::sleep_for(timer_interval_milliseconds);
    }
    timer_thread_impl_ptr->stop_timer();

    while (timer_thread_impl_ptr->m_cbk != nullptr)
    {
        std::this_thread::sleep_for(timer_interval_milliseconds);
    }

    EXPECT_FALSE(timer_thread_impl_ptr->is_running());
    EXPECT_EQ(0, invoke_cbk_count);
}

///
/// @brief Tests that timer_thread_impl_ptr->m_cbk is invoked 3 times before stop_timer for periodic timer is called
///
/// Expected:
/// - timer_thread_impl_ptr->m_start_pt is not equal to original_start_pt
/// - timer_thread_impl_ptr->is_running is equal to FALSE
///
TEST_F(TimerThreadImplTimerInstanceTest, StopPeriodicTimer)
{
    const uint8_t expected_invoke_cbk_count{3};
    uint32_t original_start_pt{0};
    timer_callback = [this, &original_start_pt]() {
        if (invoke_cbk_count == 0)
        {
            original_start_pt = timer_thread_impl_ptr->m_start_pt;
        }
        invoke_cbk_count++;
    };
    timer_thread_impl_ptr->set_timer(timer_interval_milliseconds, true);
    timer_thread_impl_ptr->start_timer(timer_callback);

    while (invoke_cbk_count < expected_invoke_cbk_count)
    {
        std::this_thread::sleep_for(timer_interval_milliseconds);
    }
    timer_thread_impl_ptr->stop_timer();

    while (timer_thread_impl_ptr->m_cbk != nullptr)
    {
        std::this_thread::sleep_for(timer_interval_milliseconds);
    }

    EXPECT_NE(original_start_pt, timer_thread_impl_ptr->m_start_pt);
    EXPECT_FALSE(timer_thread_impl_ptr->is_running());
}

class TimerThreadImplStopResetThreadTest : public ::testing::Test
{
public:
    virtual void SetUp()
    {
        is_cbk_invoked        = false;
        timer_callback        = [&]() { is_cbk_invoked = true; };
        timer_thread_impl_ptr = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
        timer_thread_impl_ptr->set_timer(timer_interval);
        timer_thread_impl_ptr->set_callback(timer_callback);
        timer_thread_impl_ptr->m_start_pt = start_pt_value;
    }
    virtual void TearDown()
    {
        timer_thread_impl_ptr.reset();
    }
    const std::chrono::seconds timer_interval{5};
    const uint32_t start_pt_value{3000};
    std::shared_ptr<timer_thread_impl> timer_thread_impl_ptr;
    std::function<void(void)> timer_callback;
    bool is_cbk_invoked;
};

///
/// @brief Tests that reset_timer_thread does not set timer_thread_impl_ptr->m_state back to E_AVAILABLE when timer is
/// already running
///
/// Expected:
/// - timer_thread_impl_ptr->reset_timer_thread does not throw exception
/// - timer_thread_impl_ptr->m_state is equal to E_IN_USE
///
TEST_F(TimerThreadImplStopResetThreadTest, ResetTimerThreadAlreadyRunning)
{
    timer_thread_impl_ptr->init();
    timer_thread_impl_ptr->m_running = true;

    EXPECT_NO_THROW(timer_thread_impl_ptr->reset_timer_thread());

    EXPECT_EQ(thread_state::E_IN_USE, timer_thread_impl_ptr->m_state);
}

///
/// @brief Tests that stop correctly sets its member variable flags to stop currently running timer thread instance
///
/// Expected:
/// - timer_thread_impl_ptr->m_stop does not throw exception
/// - timer_thread_impl_ptr->m_stop is equal to TRUE
/// - timer_thread_impl_ptr->m_destroy is equal to TRUE
/// - timer_thread_impl_ptr->m_instance is not joinable since join has already been called
///
TEST_F(TimerThreadImplStopResetThreadTest, StopDestroyNotYetCalled)
{
    timer_thread_impl_ptr->init();

    EXPECT_NO_THROW(timer_thread_impl_ptr->stop());

    while (!timer_thread_impl_ptr->m_is_success)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    EXPECT_TRUE(timer_thread_impl_ptr->m_stop);
    EXPECT_TRUE(timer_thread_impl_ptr->m_destroy);
    EXPECT_FALSE(timer_thread_impl_ptr->m_instance->joinable());
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
