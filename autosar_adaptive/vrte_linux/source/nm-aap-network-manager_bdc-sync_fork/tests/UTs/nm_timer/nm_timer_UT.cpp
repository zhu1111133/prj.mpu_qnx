#include <gmock/gmock.h>
#include <gtest/gtest.h>
#define private public
#include "nm_timer.h"
#undef private
#include <chrono>

#define NM_NETWORK_TIMER_NAME "nmNetworkTimer"
#define NM_TEST_FOR_WAIT_THREAD "nmTestForWaitThread"

using namespace nm;
using ::testing::_;
using ::testing::AtLeast;
using ::testing::Return;

CNmTimer nmt;
namespace nm
{
std::mutex s_timerUpdateMutex;
} // namespace nm

class NmTimerTest : public testing::Test
{
public:
    virtual void SetUp()
    {
        std::cout << "Starting test..." << std::endl;
    }

    virtual void TearDown()
    {
        std::cout << "Ending test..." << std::endl;
    }
};

/**
 * \brief Sample test function to be invoked once the timer expires
 */
void test_function()
{
    std::cout << "invoke callback" << std::endl;
}

/**
 * \NM_TMR01
 */

/**
 * \brief Test initialize() function without providing parameter
 */
TEST_F(NmTimerTest, NM_TMR01_001)
{
    nmt.initialize();
    // WaitThread shall be started after initialization.
    EXPECT_FALSE(nmt.m_stopWait);
    EXPECT_TRUE(nmt.m_waitThread->joinable());
}

/**
 * \NM_TMR02
 */

/**
 * \brief Test registerTimer() function with the given timer interval is a negative value
 */
TEST_F(NmTimerTest, NM_TMR02_001)
{
    uint16_t timerId = 0;

    // Get timer id
    timerId = nmt.registerTimer(NM_NETWORK_TIMER_NAME, NmTimerDuration(-1.0), test_function, false);

    // Assert timer id
    EXPECT_EQ(timerId, 0);
}

/**
 * \brief Test registerTimer() function with the given timer interval is less than minimum value
 */
TEST_F(NmTimerTest, NM_TMR02_002)
{
    uint16_t timerId = 0;

    // Get timer id
    timerId = nmt.registerTimer(NM_NETWORK_TIMER_NAME, NmTimerDuration(0.0), test_function, false);

    // Assert timer id & timer map size
    EXPECT_EQ(timerId, 1);
    EXPECT_EQ(nmt.m_timerInfoMap.size(), 1);

    // Return to the state before registering the timer with timerId 0.
    (void)nmt.startTimer(timerId);
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    nmt.m_timerId = 0;

    EXPECT_EQ(nmt.m_timerInfoMap.size(), 0);
}

/**
 * \brief Test registerTimer() function with the given timer interval is the minimum value
 */
TEST_F(NmTimerTest, NM_TMR02_003)
{
    uint16_t timerId = 0;

    // Get timer id
    timerId = nmt.registerTimer(NM_NETWORK_TIMER_NAME, NmTimerDuration(1.0), test_function, false);

    // Assert timer id & timer map size
    EXPECT_EQ(timerId, 1);
    EXPECT_EQ(nmt.m_timerInfoMap.size(), 1);
}

/**
 * \brief Test registerTimer() function with the given callback function is existing
 */
TEST_F(NmTimerTest, NM_TMR02_004)
{
    uint16_t timerId = 0;

    // Get timer id
    timerId = nmt.registerTimer(NM_NETWORK_TIMER_NAME, NmTimerDuration(1.0), test_function, false);

    // Assert timer id & timer map size
    EXPECT_EQ(timerId, 2);
    EXPECT_EQ(nmt.m_timerInfoMap.size(), 2);
}

/**
 * \brief Test registerTimer() function with the given timer is one shot timer
 */
TEST_F(NmTimerTest, NM_TMR02_005)
{
    uint16_t timerId = 0;

    // Get timer id
    timerId = nmt.registerTimer(NM_NETWORK_TIMER_NAME, NmTimerDuration(1.0), test_function, false);

    // Assert timer id & timer map size
    EXPECT_EQ(timerId, 3);
    EXPECT_EQ(nmt.m_timerInfoMap.size(), 3);
}

/**
 * \brief Test registerTimer() function with the given timer is periodic timer
 */
TEST_F(NmTimerTest, NM_TMR02_006)
{
    uint16_t timerId = 0;

    // Get timer id
    timerId = nmt.registerTimer(NM_NETWORK_TIMER_NAME, NmTimerDuration(1.0), test_function, true);

    // Assert timer id & timer map size
    EXPECT_EQ(timerId, 4);
    EXPECT_EQ(nmt.m_timerInfoMap.size(), 4);
}

/**
 * \NM_TMR03
 */

/**
 * \brief Test startTimer() function with the given timer id is registered in timer map
 */
TEST_F(NmTimerTest, NM_TMR03_001)
{
    uint16_t timerId = 1;
    bool is_started  = false;

    // Assert if timer started successfully
    is_started = nmt.startTimer(timerId);
    EXPECT_TRUE(is_started);
    EXPECT_EQ(nmt.m_startIdMap.size(), 1);
}

/**
 * \brief Test startTimer() function with the given timer id is not registered in timer map
 */
TEST_F(NmTimerTest, NM_TMR03_002)
{
    uint16_t timerId = 5;
    bool is_started  = false;

    // Assert if timer started successfully
    is_started = nmt.startTimer(timerId);
    EXPECT_FALSE(is_started);
}

/**
 * \NM_TMR04
 */

/**
 * \brief Test restartTimer() function with the given timer id is not started
 */
TEST_F(NmTimerTest, NM_TMR04_001)
{
    uint16_t timerId  = 2;
    bool is_restarted = false;

    // Assert if timer restarted successfully
    is_restarted = nmt.restartTimer(timerId);
    EXPECT_FALSE(is_restarted);
}

/**
 * \brief Test restartTimer() function with the given timer id is registered in timer map and timer is started
 */
TEST_F(NmTimerTest, NM_TMR04_002)
{
    uint16_t timerId  = 1;
    bool is_restarted = false;

    // Assert if timer restarted successfully
    is_restarted = nmt.restartTimer(timerId);
    EXPECT_TRUE(is_restarted);
}

/**
 * \brief Test restartTimer() function with the given timer id is not registered in timer map
 */
TEST_F(NmTimerTest, NM_TMR04_003)
{
    uint16_t timerId  = 5;
    bool is_restarted = false;

    // Assert if timer restarted successfully
    is_restarted = nmt.restartTimer(timerId);
    EXPECT_FALSE(is_restarted);
}

/**
 * \NM_TMR05
 */

/**
 * \brief Test stopTimer() function with the given timer id is not started
 */
TEST_F(NmTimerTest, NM_TMR05_001)
{
    uint16_t timerId = 2;

    // Stop timer id = 2
    nmt.stopTimer(timerId);

    // Assert start timer map size count
    EXPECT_LE(1, nmt.m_startIdMap.size());

    // Assert timer map size count
    EXPECT_LE(3, nmt.m_timerInfoMap.size());
}

/**
 * \brief Test stopTimer() function with the given timer id is registered in timer map and timer is started
 */
TEST_F(NmTimerTest, NM_TMR05_002)
{
    uint16_t timerId = 1;

    // Assert if timer stopped successfully
    nmt.stopTimer(timerId);

    // Assert start timer map size count
    EXPECT_EQ(nmt.m_startIdMap.size(), 0);

    // Assert timer map size count
    EXPECT_EQ(nmt.m_timerInfoMap.size(), 2);
}

/**
 * \brief Test stopTimer() function with the given timer id is not registered in timer map
 */
TEST_F(NmTimerTest, NM_TMR05_003)
{
    uint16_t timerId = 5;

    // Stop timer id = 5
    nmt.stopTimer(timerId);

    // Assert if timer map size is still 0
    EXPECT_EQ(nmt.m_startIdMap.size(), 0);
}

/**
 * \NM_TMR06
 */

/**
 * \brief Test updateTimerId() function with timer id set to negative value
 */
TEST_F(NmTimerTest, NM_TMR06_001)
{
    // set timer id = -1
    nmt.m_timerId = -1;

    // Assert if timer id was updated successfully
    nmt.updateTimerId();
    EXPECT_EQ(nmt.m_timerId, 1);
}

/**
 * \brief Test updateTimerId() function with timer id set to less than minimum value
 */
TEST_F(NmTimerTest, NM_TMR06_002)
{
    // set timer id = 0
    nmt.m_timerId = 0;

    // Assert if timer id was updated successfully
    nmt.updateTimerId();
    EXPECT_EQ(nmt.m_timerId, 1);
}

/**
 * \brief Test updateTimerId() function with timer id set to valid value
 */
TEST_F(NmTimerTest, NM_TMR06_003)
{
    // set timer id = 10
    nmt.m_timerId = 10;

    // Assert if timer id was updated successfully
    nmt.updateTimerId();
    EXPECT_EQ(nmt.m_timerId, 11);
}

/**
 * \brief Test updateTimerId() function with timer id set to maximum value
 */
TEST_F(NmTimerTest, NM_TMR06_004)
{
    // set timer id = 65535
    nmt.m_timerId = 65535;

    // Assert if timer id was updated successfully
    nmt.updateTimerId();
    EXPECT_EQ(nmt.m_timerId, 1);
}

/**
 * \brief Test updateTimerId() function with timer id set to greater than maximum value
 */
TEST_F(NmTimerTest, NM_TMR06_005)
{
    // set timer id = 65537
    nmt.m_timerId = 65537;

    // Assert if timer id was updated successfully
    nmt.updateTimerId();
    EXPECT_EQ(nmt.m_timerId, 2);
}

/**
 * \NM_TMR07
 */

/**
 * \brief Test isValidId() function with the given timer id is registered in timer map
 */
TEST_F(NmTimerTest, NM_TMR07_001)
{
    uint16_t timerId = 3;
    bool isValidId   = false;

    // Assert if timer id is valid
    isValidId = nmt.isValidId(timerId);
    EXPECT_TRUE(isValidId);
}

/**
 * \brief Test isValidId() function with the given timer id is not registered in timer map
 */
TEST_F(NmTimerTest, NM_TMR07_002)
{
    uint16_t timerId = 5;
    bool isValidId   = false;

    // Assert if timer id is invalid
    isValidId = nmt.isValidId(timerId);
    EXPECT_FALSE(isValidId);
}

/**
 * \NM_TMR08
 */

/**
 * \brief Test isRunning() function with the given timer id is registered in timer map and timer is started
 */
TEST_F(NmTimerTest, NM_TMR08_001)
{
    uint16_t timerId = 3;
    bool isStarted   = false;
    bool isRunning   = false;

    // Assert if timer started successfully
    isStarted = nmt.startTimer(timerId);
    EXPECT_TRUE(isStarted);

    // Assert if timer id is running
    isRunning = nmt.isRunning(timerId);
    EXPECT_TRUE(isRunning);
}

/**
 * \brief Test isRunning() function with the given timer id is registered in timer map and timer is not started
 */
TEST_F(NmTimerTest, NM_TMR08_002)
{
    uint16_t timerId = 4;
    bool isRunning   = false;

    // Assert if timer id is not running
    isRunning = nmt.isRunning(timerId);
    EXPECT_FALSE(isRunning);
}

/**
 * \brief Test isRunning() function with the given timer id is not registered in timer map
 */
TEST_F(NmTimerTest, NM_TMR08_003)
{
    uint16_t timerId = 5;
    bool isRunning   = false;

    // Assert if timer id is not running
    isRunning = nmt.isRunning(timerId);
    EXPECT_FALSE(isRunning);
}

/**
 * \NM_TMR09
 */

/**
 * \brief Test waitThread() function start with initialize, and notify from startTimer twice
 */
TEST_F(NmTimerTest, NM_TMR09_001)
{
    for (uint16_t id = 0; id < 10; ++id)
    {
        nmt.stopTimer(id);
    }

    ara::core::Map<uint16_t, double> m_timerIdAndExpireTimeMap{};
    // initialize and register and start timer.
    uint16_t timerIdFirst = nmt.registerTimer(
        NM_NETWORK_TIMER_NAME,
        NmTimerDuration(1.0),
        [&] {
            std::cout << "Call1" NM_TEST_FOR_WAIT_THREAD << std::endl;
            auto expireTime = std::chrono::duration_cast<std::chrono::duration<double>>(std::chrono::high_resolution_clock::now().time_since_epoch()).count();
            m_timerIdAndExpireTimeMap[timerIdFirst] = expireTime;
        },
        false);
    uint16_t timerIdSecond = nmt.registerTimer(
        NM_NETWORK_TIMER_NAME,
        NmTimerDuration(5.0),
        [&] {
            std::cout << "Call2" NM_TEST_FOR_WAIT_THREAD << std::endl;
            auto expireTime = std::chrono::duration_cast<std::chrono::duration<double>>(std::chrono::high_resolution_clock::now().time_since_epoch()).count();
            m_timerIdAndExpireTimeMap[timerIdSecond] = expireTime;
        },
        false);

    EXPECT_EQ(true, nmt.startTimer(timerIdFirst));
    EXPECT_EQ(true, nmt.startTimer(timerIdSecond));

    // wait callbak(use waitThread)
    std::this_thread::sleep_for(std::chrono::milliseconds(6000));
    EXPECT_TRUE(m_timerIdAndExpireTimeMap.count(timerIdFirst) > 0U);
    EXPECT_TRUE(m_timerIdAndExpireTimeMap.count(timerIdSecond) > 0U);
    EXPECT_LT(m_timerIdAndExpireTimeMap[timerIdFirst], m_timerIdAndExpireTimeMap[timerIdSecond]);
}

/**
 * \NM_TMR10
 */

/**
 * \brief Test waitThread() function start with initialize, and notify from waitThread(timer kind is one-shot)
 */
TEST_F(NmTimerTest, NM_TMR10_001)
{
    bool bCall = false;

    // initialize and register and start timer.
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    uint16_t timerIdFirst = nmt.registerTimer(
        NM_NETWORK_TIMER_NAME,
        NmTimerDuration(1.0),
        [&] {
            // callback function is called from waitThread()
            bCall = true;
            std::cout << "Call" NM_TEST_FOR_WAIT_THREAD << std::endl;
        },
        false);

    // EXPECT_EQ(1, nmt.m_timerInfoMap.size());
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    EXPECT_EQ(true, nmt.startTimer(timerIdFirst));

    // wait callbak(callback function is called from waitThread())
    std::this_thread::sleep_for(std::chrono::milliseconds(1100));

    EXPECT_EQ(0, nmt.m_timerInfoMap.size());
    EXPECT_EQ(true, bCall);

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
}

/**
 * \brief Test waitThread() function start with initialize, and notify from waitThread(timer kind is Periodic)
 */
TEST_F(NmTimerTest, NM_TMR10_002)
{
    bool bCall = false;
    // initialize and register and start timer.
    nmt.initialize();
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    uint16_t timerIdFirst = nmt.registerTimer(
        NM_NETWORK_TIMER_NAME,
        NmTimerDuration(1.0),
        [&] {
            // callback function is called from waitThread()
            bCall = true;
            std::cout << "Call" NM_TEST_FOR_WAIT_THREAD << std::endl;
        },
        true);

    EXPECT_EQ(1, nmt.m_timerInfoMap.size());
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    EXPECT_EQ(true, nmt.startTimer(timerIdFirst));

    // wait callbak(callback function is called from waitThread())
    std::this_thread::sleep_for(std::chrono::milliseconds(1100));

    EXPECT_EQ(1, nmt.m_timerInfoMap.size());
    EXPECT_EQ(true, bCall);

    nmt.terminate();
}

/**
 * \NM_TMR11
 */

/**
 * \brief Test terminate() function with after each test run
 */
TEST_F(NmTimerTest, NM_TMR11_001)
{
    // Assert if each data is cleared
    nmt.terminate();
    EXPECT_TRUE(nmt.m_stopWait);
    EXPECT_EQ(nmt.m_timerId, 0);
    EXPECT_EQ(nmt.m_timerInfoMap.size(), 0);
    EXPECT_EQ(nmt.m_startIdMap.size(), 0);
    EXPECT_EQ(nmt.m_runningIds.size(), 0);
    EXPECT_EQ(nmt.m_waitThread, nullptr);
}

TEST_F(NmTimerTest, CTimerInfoStruct_constractor_NonameTimer)
{
    CTimerInfoStruct    timerInfo(false, NmTimerDurationValue(0.0), NmTimerDurationValue(0.0), NmTimerDuration(1.0), test_function);
    EXPECT_FALSE(timerInfo.m_isPeriodic);
    EXPECT_EQ(timerInfo.m_endTime, NmTimerDurationValue(0.0));
    EXPECT_EQ(timerInfo.m_startTime, NmTimerDurationValue(0.0));
    EXPECT_EQ(timerInfo.m_interval, NmTimerDuration(1.0));
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
