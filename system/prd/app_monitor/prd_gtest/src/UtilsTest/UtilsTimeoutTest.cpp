#include "gtest/gtest.h"
#define private public
#include "utils/Timeout.hpp"
#undef private

#include <pthread.h>
#include "TestMacros.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServices.hpp"
#include "function_replacement/Time.hpp"

namespace prd
{
namespace testing
{

TEST(UtilsTimeoutTest, FailsStartIfTimeoutIsNotInitialized)
{
    Mock_ITimeoutServices services;
    Mock_ITimeoutNotificator notificator;
    utils::Timeout timeout(services);
    timeout.start(10u, notificator, nullptr);
}

TEST(UtilsTimeoutTest, FailsStartWhenlockingFails)
{
    Mock_ITimeoutServices services;
    Mock_ITimeoutNotificator notificator;
    utils::Timeout timeout(services);
    EXPECT_CALL(services, lock()).WillOnce(::testing::Return(false));
    EXPECT_ERR(timeout.start(10u, notificator, nullptr));
}

TEST(UtilsTimeoutTest, FailsStartWhenGetTimeFails)
{
    Mock_ITimeoutServices services;
    Mock_ITimeoutNotificator notificator;
    utils::Timeout timeout(services);
    EXPECT_CALL(services, lock()).WillOnce(::testing::Return(true));
    EXPECT_CALL(services, unlock()).WillOnce(::testing::Return(true));
    timeout.start(10u, notificator, nullptr);
}

TEST(UtilsTimeoutTest, FailsStartWhenunlockingFails)
{
    Mock_ITimeoutServices services;
    Mock_ITimeoutNotificator notificator;
    utils::Timeout timeout(services);
    EXPECT_CALL(services, lock()).WillOnce(::testing::Return(true));
    EXPECT_CALL(services, unlock()).WillOnce(::testing::Return(false));
    EXPECT_ERR(timeout.start(10u, notificator, nullptr));
}

TEST(UtilsTimeoutTest, FailsStartWhenInterruptingServerFails)
{
    Mock_ITimeoutServices services;
    Mock_ITimeoutNotificator notificator;
    utils::Timeout timeout(services);
    EXPECT_CALL(services, lock()).WillOnce(::testing::Return(true));
    EXPECT_CALL(services, unlock()).WillOnce(::testing::Return(true));
    EXPECT_CALL(services, interrupt_server())
        .WillOnce(::testing::Return(false));
    EXPECT_ERR(timeout.start(10u, notificator, nullptr));
}

TEST(UtilsTimeoutTest, FailsCancelIfTimeoutIsNotInitialized) 
{
    Mock_ITimeoutServices services;
    utils::Timeout timeout(services);
    EXPECT_ERR(timeout.cancel()); 
}

TEST(UtilsTimeoutTest, FailsCancelWhenlockingFails)
{
    Mock_ITimeoutServices services;
    utils::Timeout timeout(services);
    EXPECT_CALL(services, lock()).WillOnce(::testing::Return(false));
    EXPECT_ERR(timeout.cancel());
}

TEST(UtilsTimeoutTest, FailsCancelWhenunlockingFails)
{
    Mock_ITimeoutServices services;
    utils::Timeout timeout(services);
    EXPECT_CALL(services, lock()).WillOnce(::testing::Return(true));
    EXPECT_CALL(services, unlock()).WillOnce(::testing::Return(false));
    EXPECT_ERR(timeout.cancel());
}

TEST(UtilsTimeoutTest, FailsCheckIfTimeoutIsNotInitialized)
{
    Mock_ITimeoutServices services;
    utils::Timeout timeout(services);
    utils::Time now;
    utils::Time min_abs_time;
    EXPECT_ERR(timeout.check(now, min_abs_time));
}

TEST(UtilsTimeoutTest, FailsCheckWhenlockingFails)
{
    utils::Time now;
    utils::Time min_abs_time;
    Mock_ITimeoutServices services;
    utils::Timeout timeout(services);
    EXPECT_CALL(services, lock()).WillOnce(::testing::Return(false));
    EXPECT_ERR(timeout.check(now, min_abs_time));
}

TEST(UtilsTimeoutTest, FailsCheckWhenunlockingFails)
{
    utils::Time now;
    utils::Time min_abs_time;
    Mock_ITimeoutServices services;
    utils::Timeout timeout(services);
    EXPECT_CALL(services, lock()).WillOnce(::testing::Return(true));
    EXPECT_CALL(services, unlock()).WillOnce(::testing::Return(false));
    EXPECT_ERR(timeout.check(now, min_abs_time));
}

TEST(UtilsTimeoutTest, startInUse)
{
    Mock_ITimeoutNotificator notificator;
    Mock_ITimeoutServices services;
    utils::Timeout timeout(services);
    EXPECT_CALL(services, lock())
        .WillOnce(::testing::Return(true))
        .WillOnce(::testing::Return(true));

    EXPECT_CALL(services, unlock())
        .WillOnce(::testing::Return(true))
        .WillOnce(::testing::Return(true));
    EXPECT_CALL(services, interrupt_server())
        .WillOnce(::testing::Return(true)); 

    EXPECT_TRUE(timeout.start(10u, notificator, nullptr));
    EXPECT_FALSE(timeout.start(10u, notificator, nullptr));

}

TEST(UtilsTimeoutTest, startGetTimeNowFailed)
{
    FailGetTimeIn(1);
    Mock_ITimeoutNotificator notificator;
    Mock_ITimeoutServices services;
    utils::Timeout timeout(services);
    EXPECT_CALL(services, lock())
        .WillOnce(::testing::Return(true));

    EXPECT_CALL(services, unlock())
        .WillOnce(::testing::Return(true));
    
    EXPECT_FALSE(timeout.start(10u, notificator, nullptr));

}

TEST(UtilsTimeoutTest, cancelInUse)
{
    Mock_ITimeoutNotificator notificator;
    Mock_ITimeoutServices services;
    utils::Timeout timeout(services);

    EXPECT_CALL(services, lock())
        .WillOnce(::testing::Return(true))
        .WillOnce(::testing::Return(true));
    EXPECT_CALL(services, unlock())
        .WillOnce(::testing::Return(true))
        .WillOnce(::testing::Return(true));
    EXPECT_CALL(services, interrupt_server)
        .WillOnce(::testing::Return(true)); 

    EXPECT_TRUE(timeout.start(10u, notificator, nullptr));
    EXPECT_TRUE(timeout.cancel());

}

TEST(UtilsTimeoutTest, checkInUseAndFire)
{
    Mock_ITimeoutNotificator notificator;
    Mock_ITimeoutServices services;
    utils::Timeout timeout(services);
    EXPECT_CALL(notificator, timeout_notification)
        .Times(1);
    EXPECT_CALL(services, lock())
        .WillOnce(::testing::Return(true))
        .WillOnce(::testing::Return(true));

    EXPECT_CALL(services, unlock())
        .WillOnce(::testing::Return(true))
        .WillOnce(::testing::Return(true));
    EXPECT_CALL(services, interrupt_server)
        .WillOnce(::testing::Return(true));

    utils::Time time;
    time.set(10u);
    EXPECT_TRUE(timeout.start(time.get_ms(), notificator, nullptr));

    utils::Time min_abs_time;
    utils::Time now;
    ASSERT_TRUE(now.now());
    now.accumulate(time);
    EXPECT_TRUE(timeout.check(now, min_abs_time));
}

TEST(UtilsTimeoutTest, checkInUseAndNotFire)
{
    Mock_ITimeoutNotificator notificator;
    Mock_ITimeoutServices services;
    utils::Timeout timeout(services);
    EXPECT_CALL(services, lock())
        .WillOnce(::testing::Return(true))
        .WillOnce(::testing::Return(true));

    EXPECT_CALL(services, unlock())
        .WillOnce(::testing::Return(true))
        .WillOnce(::testing::Return(true));
    EXPECT_CALL(services, interrupt_server)
        .WillOnce(::testing::Return(true));

    EXPECT_CALL(notificator, timeout_notification)
        .Times(0);
    utils::Time now;
    ASSERT_TRUE(now.now());

    utils::Time time;
    time.set(10u);
    EXPECT_TRUE(timeout.start(time.get_ms(), notificator, nullptr));

    utils::Time min_abs_time;
    EXPECT_TRUE(timeout.check(now, min_abs_time));
}

TEST(UtilsTimeoutTest, StartAccumulateFailed)
{
    Mock_ITimeoutServices services;
    Mock_ITimeoutNotificator notificator;
    
    EXPECT_CALL(services, lock())
        .WillOnce(::testing::Return(true));
    EXPECT_CALL(services, unlock())
        .WillOnce(::testing::Return(true));

    utils::Timeout timeout(services);

    EXPECT_FALSE(timeout.start(utils::Time::MSEC_MAX, notificator, nullptr));
}

} // namespace testing
} // namespace prd
