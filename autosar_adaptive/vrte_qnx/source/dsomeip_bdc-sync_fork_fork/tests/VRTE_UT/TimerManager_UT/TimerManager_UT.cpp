#include "gtest/gtest.h"
#include <ara/core/string.h>
#include <ara/core/vector.h>

#define private public
#include "timer_manager.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class TimerManagerTest : public ::testing::Test
{
public:
    virtual void SetUp()
    {
        m_timer_manager = std::make_shared<timer_manager>();
    }
    virtual void TearDown()
    {
        m_timer_manager.reset();
    }
    std::shared_ptr<timer_manager> m_timer_manager;
};

///
/// @brief Tests the behavior of init()
/// when timer_manager is already initialized
/// also tests default values set by the constructor
///
/// Expected:
/// - m_stopped initial value is false
/// - m_initialized initial value is false
/// - m_timer_ids size is equal to TIMER_ID_ARRAY_SIZE
/// - m_initialized will remain true
///
TEST_F(TimerManagerTest, InitTimerManagerInitialized)
{
    EXPECT_FALSE(m_timer_manager->m_stopped);
    EXPECT_FALSE(m_timer_manager->m_initialized);
    EXPECT_EQ(sizeof(m_timer_manager->m_timer_ids) / sizeof(m_timer_manager->m_timer_ids[0]), TIMER_ID_ARRAY_SIZE);
    m_timer_manager->m_initialized = true;

    m_timer_manager->init();

    EXPECT_TRUE(m_timer_manager->m_initialized);
}

///
/// @brief Tests the behavior of init()
/// when timer_manager is not initialized
///
/// Expected:
/// - m_initialized will be set to true
///
TEST_F(TimerManagerTest, InitTimerManagerNotInitialized)
{
    m_timer_manager->m_initialized = false;
    m_timer_manager->m_stopped     = true;

    m_timer_manager->init();

    EXPECT_TRUE(m_timer_manager->m_initialized);
    m_timer_manager->m_thread.join();
}

///
/// @brief Tests the behavior of stop()
/// when thread is joinable
///
/// Expected:
/// - m_stopped is set to true
///
TEST_F(TimerManagerTest, StopThreadJoinable)
{
    EXPECT_FALSE(m_timer_manager->m_stopped);
    m_timer_manager->m_thread = std::thread([&]() {});

    m_timer_manager->stop();

    EXPECT_TRUE(m_timer_manager->m_stopped);
}

///
/// @brief Tests the behavior of stop()
/// when thread is not joinable then becomes joinable
///
/// Expected:
/// - m_stopped is set to true
///
TEST_F(TimerManagerTest, StopThreadNotJoinable)
{
    EXPECT_FALSE(m_timer_manager->m_stopped);
    std::thread joinable_thread([&]() {
        m_timer_manager->m_thread = std::thread([&]() { std::this_thread::sleep_for(std::chrono::milliseconds(100)); });
    });

    m_timer_manager->stop();

    EXPECT_TRUE(m_timer_manager->m_stopped);
    joinable_thread.join();
}

///
/// @brief Tests the behavior of stop()
/// when m_timer_map is not empty
///
/// Expected:
/// - m_stopped is set to true
/// - m_timer_map is empty
///
TEST_F(TimerManagerTest, StopNotEmptyMap)
{
    m_timer_manager->m_timer_map[0].emplace(1, nullptr);
    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 1);

    m_timer_manager->m_thread = std::thread([&]() {});

    m_timer_manager->stop();

    EXPECT_TRUE(m_timer_manager->m_stopped);
    EXPECT_TRUE(m_timer_manager->m_timer_map.empty());
}

///
/// @brief Tests the behavior of stop()
/// when m_timer_map is empty
///
/// Expected:
/// - No exception is thrown
/// - Timer is not stopped
///
TEST_F(TimerManagerTest, StopEmptyMap)
{
    bool stopped{true};
    EXPECT_NO_THROW(stopped = m_timer_manager->stop(1));
    EXPECT_FALSE(stopped);
}

///
/// @brief Tests the behavior of stop()
/// when m_timer_map is not empty but key does not exist
///
/// Expected:
/// - Timer is not stopped
/// - m_timer_map size will remain 1
///
TEST_F(TimerManagerTest, StopKeyNotFound)
{
    m_timer_manager->m_timer_map[0].emplace(1, nullptr);
    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 1);

    EXPECT_FALSE(m_timer_manager->stop(2));

    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 1);
}

///
/// @brief Tests the behavior of stop()
/// when timer instance is nullptr
///
/// Expected:
/// - No exception is thrown
/// - Timer is not stopped
/// - m_timer_map size is equal to 0
///
TEST_F(TimerManagerTest, StopNullptrInstance)
{
    bool stopped{true};
    m_timer_manager->m_timer_map[0].emplace(1, nullptr);
    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 1);

    EXPECT_NO_THROW(stopped = m_timer_manager->stop(1));

    EXPECT_FALSE(stopped);
    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 0);
}

///
/// @brief Tests the behavior of stop()
/// when current time is less than current time and timer is one shot
///
/// Expected:
/// - Timer is not stopped
/// - is_stopped member will remain false
///
TEST_F(TimerManagerTest, StopLessThanCurrentTimeOneShot)
{
    std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};
    m_timer_manager->m_timer_map[0].emplace(1, timer_instance);

    EXPECT_FALSE(m_timer_manager->stop(1));

    EXPECT_FALSE(timer_instance->is_stopped);
}

///
/// @brief Tests the behavior of stop()
/// when current time is less than current time and timer is periodic
///
/// Expected:
/// - Timer is stopped
/// - is_stopped member is set to true
///
TEST_F(TimerManagerTest, StopLessThanCurrentTimePeriodic)
{
    std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};
    timer_instance->is_periodic = true;
    m_timer_manager->m_timer_map[0].emplace(1, timer_instance);

    EXPECT_TRUE(m_timer_manager->stop(1));

    EXPECT_TRUE(timer_instance->is_stopped);
}

///
/// @brief Tests the behavior of stop()
/// when current time is greater than current time
///
/// Expected:
/// - Timer is stopped
/// - m_timer_map size is equal to 0
///
TEST_F(TimerManagerTest, StopGreaterThanCurrentTime)
{
    std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};
    m_timer_manager->m_timer_map[std::numeric_limits<uint64_t>::max()].emplace(1, timer_instance);
    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 1);

    EXPECT_TRUE(m_timer_manager->stop(1));

    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 0);
}

///
/// @brief Tests the behavior of start() using microseconds timevalue
/// when callback is set to nullptr
///
/// Expected:
/// - No exception is thrown
/// - timer id is invalid and is set to 0
///
TEST_F(TimerManagerTest, StartNullptrCbk)
{
    uint16_t timer_id{1};
    EXPECT_NO_THROW(timer_id = m_timer_manager->start(std::chrono::microseconds(100), nullptr));
    EXPECT_EQ(timer_id, 0);
}

///
/// @brief Tests the behavior of start() using milliseconds timevalue
/// when m_timer_map is empty
///
/// Expected:
/// - m_timer_map size is equal to 1
/// - timer id is valid and is set to 1
/// - wait_thread will unblock because m_timer_map_cv will be notified
///
TEST_F(TimerManagerTest, StartEmptyMap)
{
    std::thread wait_thread([&]() {
        std::unique_lock<std::mutex> lock(m_timer_manager->m_timer_map_mutex);
        m_timer_manager->m_timer_map_cv.wait(lock, [this]() { return (!m_timer_manager->m_timer_map.empty()); });
    });

    const uint16_t timer_id{m_timer_manager->start(std::chrono::milliseconds(100), [&]() {})};

    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 1);
    EXPECT_EQ(timer_id, 1);

    while (!wait_thread.joinable())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    wait_thread.join();
}

///
/// @brief Tests the behavior of start() using seconds timevalue
/// when m_timer_map is not empty
///
/// Expected:
/// - m_timer_map size is equal to 2
/// - timer id is valid and is set to 1
/// - timer name is not set in the first map value and is set on the second map value
/// - timer type is one shot in the first map value and is periodic on the second map value
///
TEST_F(TimerManagerTest, StartNotEmptyMap)
{
    int index = 0;
    std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};
    timer_instance->name        = "";
    timer_instance->is_periodic = false;

    ara::core::Vector<ara::core::String> timer_names{"", "sample_name"};
    ara::core::Vector<bool> timer_is_periodic{false, true};

    m_timer_manager->m_timer_map[0].emplace(1, timer_instance);

    const uint16_t timer_id{m_timer_manager->start(
        std::chrono::seconds(1), [&]() {}, true, "sample_name")};

    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 2);
    EXPECT_EQ(timer_id, 1);

    for (auto itr = m_timer_manager->m_timer_map.begin(); itr != m_timer_manager->m_timer_map.end(); itr++)
    {
        EXPECT_EQ(itr->second.begin()->second->name, timer_names[index]);
        EXPECT_EQ(itr->second.begin()->second->is_periodic, timer_is_periodic[index]);
        index++;
    }
}

///
/// @brief Tests the behavior of delete_info()
/// when m_timer_map is empty
///
/// Expected:
/// - No exception is thrown
///
TEST_F(TimerManagerTest, DeleteInfoEmptyMap)
{
    EXPECT_NO_THROW(m_timer_manager->delete_info(1, 1, false));
}

///
/// @brief Tests the behavior of delete_info()
/// when m_timer_map is not empty with single content
///
/// Expected:
/// - m_timer_map will be empty
/// - m_timer_ids[0] will be reset to 0
///
TEST_F(TimerManagerTest, DeleteInfoSingleMapContent)
{
    const uint16_t timer_id = m_timer_manager->get_id();
    EXPECT_EQ(m_timer_manager->m_timer_ids[0], 1);

    const uint64_t key = m_timer_manager->get_current_time() + 100;
    std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};

    m_timer_manager->m_timer_map[key].emplace(timer_id, timer_instance);
    m_timer_manager->delete_info(key, timer_id, true);

    EXPECT_EQ(m_timer_manager->m_timer_map[key].size(), 0);
    EXPECT_EQ(m_timer_manager->m_timer_ids[0], 0);
}

///
/// @brief Tests the behavior of delete_info()
/// when m_timer_map is not empty with multiple contents using the same key
///
/// Expected:
/// - timer_id1 will be deleted
/// - timer_id2 will not be deleted
///
TEST_F(TimerManagerTest, DeleteInfoMultipleMapContentsSameKey)
{
    const uint16_t timer_id1 = m_timer_manager->get_id();
    const uint16_t timer_id2 = m_timer_manager->get_id();

    const uint64_t key = m_timer_manager->get_current_time() + 100;
    std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};

    m_timer_manager->m_timer_map[key].emplace(timer_id1, timer_instance);
    m_timer_manager->m_timer_map[key].emplace(timer_id2, timer_instance);
    EXPECT_EQ(m_timer_manager->m_timer_map[key].size(), 2);

    m_timer_manager->delete_info(key, timer_id1);

    EXPECT_EQ(m_timer_manager->m_timer_map[key].size(), 1);
    EXPECT_EQ(m_timer_manager->m_timer_map.begin()->second.begin()->first, timer_id2);
}

///
/// @brief Tests the behavior of delete_info()
/// when m_timer_map is not empty with multiple contents using different keys
///
/// Expected:
/// - timer_id2 will be deleted
/// - timer_id1 will not be deleted
///
TEST_F(TimerManagerTest, DeleteInfoMultipleMapContentsDiffKey)
{
    const uint16_t timer_id1 = m_timer_manager->get_id();
    const uint16_t timer_id2 = m_timer_manager->get_id();

    const uint64_t key1 = m_timer_manager->get_current_time() + 100;
    const uint64_t key2 = m_timer_manager->get_current_time() + 200;
    std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};

    m_timer_manager->m_timer_map[key1].emplace(timer_id1, timer_instance);
    m_timer_manager->m_timer_map[key2].emplace(timer_id2, timer_instance);
    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 2);

    m_timer_manager->delete_info(key2, timer_id2);

    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 1);
    EXPECT_EQ(m_timer_manager->m_timer_map.begin()->second.begin()->first, timer_id1);
}

///
/// @brief Tests the behavior of restart()
/// when m_timer_map is empty
///
/// Expected:
/// - No exception is thrown
/// - Timer is not restarted
///
TEST_F(TimerManagerTest, RestartEmptyMap)
{
    bool restarted{true};
    EXPECT_NO_THROW(restarted = m_timer_manager->restart(1));
    EXPECT_FALSE(restarted);
}

///
/// @brief Tests the behavior of restart()
/// when m_timer_map is not empty but key does not exist
///
/// Expected:
/// - Timer is not restarted
///
TEST_F(TimerManagerTest, RestartKeyNotFound)
{
    m_timer_manager->m_timer_map[0].emplace(1, nullptr);
    EXPECT_FALSE(m_timer_manager->restart(2));
}

///
/// @brief Tests the behavior of restart()
/// when timer instance is nullptr
///
/// Expected:
/// - No exception is thrown
/// - Timer is not restarted
/// - m_timer_map size is equal to 0
///
TEST_F(TimerManagerTest, RestartNullptrInstance)
{
    bool restarted{true};
    m_timer_manager->m_timer_map[0].emplace(1, nullptr);
    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 1);

    EXPECT_NO_THROW(restarted = m_timer_manager->restart(1));

    EXPECT_FALSE(restarted);
    EXPECT_EQ(m_timer_manager->m_timer_map.size(), 0);
}

///
/// @brief Tests the behavior of restart()
/// when current time is less than current time and timer is one shot
///
/// Expected:
/// - Timer is not restarted
///
TEST_F(TimerManagerTest, RestartLessThanCurrentTimeOneShot)
{
    std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};
    m_timer_manager->m_timer_map[0].emplace(1, timer_instance);

    EXPECT_FALSE(m_timer_manager->restart(1));
}

///
/// @brief Tests the behavior of restart()
/// when current time is less than current time and timer is periodic
///
/// Expected:
/// - Timer is not restarted
///
TEST_F(TimerManagerTest, RestartLessThanCurrentTimePeriodic)
{
    std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};
    timer_instance->is_periodic = true;
    m_timer_manager->m_timer_map[0].emplace(1, timer_instance);

    EXPECT_FALSE(m_timer_manager->restart(1));
}

///
/// @brief Tests the behavior of restart()
/// when current time is greater than current time with duration less than available runtime
///
/// Expected:
/// - Timer is restarted
/// - Previous key is changed to a new value
///
TEST_F(TimerManagerTest, RestartGreaterThanCurrentTimeValid)
{
    std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};
    timer_instance->duration = 0;
    m_timer_manager->m_timer_map[std::numeric_limits<uint64_t>::max()].emplace(1, timer_instance);
    EXPECT_EQ(std::numeric_limits<uint64_t>::max(), m_timer_manager->m_timer_map.begin()->first);

    EXPECT_TRUE(m_timer_manager->restart(1));
    EXPECT_NE(std::numeric_limits<uint64_t>::max(), m_timer_manager->m_timer_map.begin()->first);
}

///
/// @brief Tests the behavior of get_id()
/// when all IDs are free
///
/// Expected:
/// - timer_id returned is equal to 1
/// - m_timer_ids[0] will be set to 1
///
TEST_F(TimerManagerTest, GetIdEmptyArray)
{
    EXPECT_EQ(m_timer_manager->m_timer_ids[0], 0);

    const uint16_t timer_id = m_timer_manager->get_id();

    EXPECT_EQ(timer_id, 1);
    EXPECT_EQ(m_timer_manager->m_timer_ids[0], 1);
}

///
/// @brief Tests the behavior of get_id()
/// when one ID exists
///
/// Expected:
/// - timer_id returned is equal to 2
/// - m_timer_ids[0] will be set to 3
///
TEST_F(TimerManagerTest, GetIdNotEmptyArray)
{
    EXPECT_EQ(m_timer_manager->m_timer_ids[0], 0);
    m_timer_manager->m_timer_ids[0] = 1;
    EXPECT_EQ(m_timer_manager->m_timer_ids[0], 1);
    const uint16_t timer_id = m_timer_manager->get_id();

    EXPECT_EQ(timer_id, 2);
    EXPECT_EQ(m_timer_manager->m_timer_ids[0], 3);
}

///
/// @brief Tests the behavior of get_id()
/// when timer id array index 0 reached maximum value
///
/// Expected:
/// - timer_id returned is equal to 65
/// - m_timer_ids[0] is not changed
/// - m_timer_ids[1] will be set to 1
///
TEST_F(TimerManagerTest, GetIdFirstIndexAllInUse)
{
    EXPECT_EQ(m_timer_manager->m_timer_ids[0], 0);
    EXPECT_EQ(m_timer_manager->m_timer_ids[1], 0);
    m_timer_manager->m_timer_ids[0] = std::numeric_limits<uint64_t>::max();

    const uint16_t timer_id = m_timer_manager->get_id();

    EXPECT_EQ(timer_id, 65);
    EXPECT_EQ(m_timer_manager->m_timer_ids[0], std::numeric_limits<uint64_t>::max());
    EXPECT_EQ(m_timer_manager->m_timer_ids[1], 1);
}

///
/// @brief Tests the behavior of get_id()
/// when all IDs are in use
///
/// Expected:
/// - timer_id starts from 1 ~ max timer size
/// - timer_id is 0 when all timers are allocated
/// - m_timer_ids[1] will be set to 1
///
TEST_F(TimerManagerTest, GetIdAllInUse)
{
    uint16_t timer_id;
    uint64_t max_timer_size = (TIMER_ID_ARRAY_SIZE * 64) - 1;

    // get all timers
    for (uint64_t idx = 1; idx <= max_timer_size; idx++)
    {
        timer_id = m_timer_manager->get_id();
        EXPECT_EQ(timer_id, idx);
    }

    // get additional timer > max_timer size
    timer_id = m_timer_manager->get_id();
    EXPECT_EQ(timer_id, 0);
}

///
/// @brief Tests the behavior of run_thread()
/// when m_stopped is set to false after entry to while loop
///
/// Expected:
/// - No exception will occur
/// - run_thread will unblock
///
TEST_F(TimerManagerTest, RunThreadSetToStop)
{
    std::thread stop_thread([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        std::lock_guard<std::mutex> lock(m_timer_manager->m_timer_map_mutex);
        m_timer_manager->m_stopped.store(true, std::memory_order_release);
        m_timer_manager->m_timer_map_cv.notify_one();
    });

    EXPECT_NO_THROW(m_timer_manager->run_thread());

    stop_thread.join();
}

///
/// @brief Tests the behavior of run_thread()
/// when timer key is greater than current time and timer instance is nullptr
///
/// Expected:
/// - No exception will occur
/// - timer is released
/// - m_timer_map is empty
///
TEST_F(TimerManagerTest, RunThreadGreaterThanCurrentTime)
{
    const auto duration = std::chrono::microseconds(500000); // 500ms
    m_timer_manager->m_timer_map[m_timer_manager->get_current_time() + duration.count()]
        .emplace(m_timer_manager->get_id(), nullptr);

    std::thread stop_thread([&]() {
        while (!m_timer_manager->m_timer_map.empty())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        {
            std::lock_guard<std::mutex> lock(m_timer_manager->m_timer_map_mutex);
            m_timer_manager->m_stopped.store(true, std::memory_order_release);
        }
        m_timer_manager->m_timer_map_cv.notify_one();
    });

    EXPECT_NO_THROW(m_timer_manager->run_thread());
    EXPECT_EQ(m_timer_manager->m_timer_ids[0], 0);
    EXPECT_TRUE(m_timer_manager->m_timer_map.empty());

    stop_thread.join();
}

///
/// @brief Tests the behavior of run_thread()
/// when timer key is less than current time, timer instance is not nullptr
/// timer type is periodic and map is not cleared before calling stop
///
/// Expected:
/// - No exception will occur
/// - timer is not released
/// - callback is invoked
///
TEST_F(TimerManagerTest, RunThreadLessThanCurrentTimePeriodic)
{
    bool is_invoked{false};
    std::function<void(void)> cbk = [&]() {
        is_invoked = true;
        m_timer_manager->m_stopped.store(true, std::memory_order_release);
    };

    std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};
    timer_instance->callback    = cbk;
    timer_instance->is_periodic = true;
    m_timer_manager->m_timer_map[0].emplace(m_timer_manager->get_id(), timer_instance);

    EXPECT_NO_THROW(m_timer_manager->run_thread());
    EXPECT_EQ(m_timer_manager->m_timer_ids[0], 1);
    EXPECT_TRUE(is_invoked);
}

///
/// @brief Tests the behavior of run_thread()
/// when timer key is less than current time, timer instance is not nullptr
/// timer type is one shot and map is cleared before calling stop
///
/// Expected:
/// - No exception will occur
/// - timer is released
/// - callback is invoked
///
TEST_F(TimerManagerTest, RunThreadLessThanCurrentOneShot)
{
    bool is_invoked{false};
    std::function<void(void)> cbk = [&]() {
        is_invoked = true;
        m_timer_manager->m_timer_map.clear();
        m_timer_manager->m_stopped.store(true, std::memory_order_release);
    };

    std::shared_ptr<timer_info_s> timer_instance{std::make_shared<timer_info_s>()};
    timer_instance->callback = cbk;
    m_timer_manager->m_timer_map[0].emplace(m_timer_manager->get_id(), timer_instance);

    EXPECT_NO_THROW(m_timer_manager->run_thread());
    EXPECT_EQ(m_timer_manager->m_timer_ids[0], 0);
    EXPECT_TRUE(is_invoked);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara