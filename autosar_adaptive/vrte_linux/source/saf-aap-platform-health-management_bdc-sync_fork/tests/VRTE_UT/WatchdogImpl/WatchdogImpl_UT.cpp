//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      WatchdogImpl_UT.cpp
/// @brief     This unit test case is to verify the watchdog implementation.
//=============================================================================
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <unistd.h>

#include <memory>

#include "MockDeviceConfigFactory.hpp"
#include "MockDeviceIf.hpp"
#include "MockISafetyLogger.hpp"
#include "WatchdogHelper.hpp"
#include "bosch/vrte/saf/watchdog/WatchdogImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "libcpp/MockNewDeleteOperators.hpp"

#ifndef __QNXNTO__
#    include <linux/watchdog.h>
#else
namespace
{
constexpr char WATCHDOG_IOCTL_BASE = 'W';
constexpr std::int32_t WDIOS_ENABLECARD = 0x0002;
constexpr std::int32_t WDIOS_DISABLECARD = 0x0001;
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_KEEPALIVE =
    _IOR(WATCHDOG_IOCTL_BASE, 5, int32_t);
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_SETTIMEOUT =
    _IOWR(WATCHDOG_IOCTL_BASE, 6, int32_t);
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_SETOPTIONS =
    _IOW(WATCHDOG_IOCTL_BASE, 4, int32_t);
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_GETTIMEOUT =
    _IOR(WATCHDOG_IOCTL_BASE, 7, int32_t);
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_GETTIMELEFT =
    _IOR(WATCHDOG_IOCTL_BASE, 10, int32_t);
}  // namespace
#endif

/// @brief Unit Test of class WatchdogImpl
///
/// @page WatchdogImplUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: WatchdogImpl_UT
///     :id: TS_CLASS_WATCHDOG-WATCHDOGIMPL
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_WATCHDOG,
///         SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_NO_WAY_OUT_00014,
///         SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005
///
/// @endverbatim
/// @}

namespace tests
{
namespace unittests
{
namespace watchdog_ut
{

using namespace bosch::vrte::saf::watchdog;
using namespace bosch::vrte::saf;

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Eq;
using ::testing::Invoke;
using ::testing::Return;

namespace fixture
{
class WatchdogImpl_UT : public ::testing::Test
{
protected:
    WatchdogImpl_UT()
    {
        ON_CALL(*s_mockDeviceIf_p, ioctl).WillByDefault(Return(0));
        ON_CALL(*s_mockDeviceIf_p, write).WillByDefault(Return(0));
        ON_CALL(*s_mockDeviceIf_p, open).WillByDefault(Return(0));
        ON_CALL(*s_mockDeviceIf_p, close).WillByDefault(Return(0));

        // Don't care about logging, we will assert error messages directly for specific tests
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(_, _)).Times(AnyNumber());
    }

    DeviceConfig config{"/dev/watchdog", IWatchdogIf::kTimeoutMinMillis, IWatchdogIf::kTimeoutMaxMillis};
};
}  // namespace fixture
using fixture::WatchdogImpl_UT;
namespace
{
using Watchdog = tests::watchdog::WatchdogImplTest;

const int defaultFd = 1;
const std::int64_t defaultCycleTime = 500 * 1000000 /*ns per ms*/;
static const char* const kMagicCloseChar = "V";
std::unique_ptr<MockDeviceConfigFactory> deviceFactory;

template <typename... Config>
std::unique_ptr<Watchdog> makeWatchdog(Config... f_config)
{
    std::vector<DeviceConfig> configurations{f_config...};
    deviceFactory = std::make_unique<MockDeviceConfigFactory>();
    EXPECT_CALL(*deviceFactory, getDeviceConfigurations).WillRepeatedly(Return(configurations));
    std::unique_ptr<Watchdog> watchdog = std::make_unique<Watchdog>();
    return watchdog;
}
}  // namespace

/// @page WatchdogImplTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify watchdog initialization behavior**
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Simulate config for watchdog device config factory                    None
///     2     Set the test condition to true which would induce                     None
///           std::bad_alloc exception when the 'new' operator
///           is called during the construction of init()
///     3     Check if the init() of WatchdogImpl class                             Fails with std::bad_alloc
///           is NOT successful by verifying std::bad_alloc exception is            and return False
///           thrown.
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgInit_FailsIfMemoryAllocationfailed)
{
    std::vector<DeviceConfig> configurations{config};
    std::unique_ptr<MockDeviceConfigFactory> deviceFactory{std::make_unique<MockDeviceConfigFactory>()};
    EXPECT_CALL(*deviceFactory, getDeviceConfigurations).WillRepeatedly(Return(configurations));
    std::unique_ptr<Watchdog> watchdog = std::make_unique<Watchdog>();

    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = configurations.size() * sizeof(DeviceConfig);
    ASSERT_FALSE(watchdog->init(defaultCycleTime, *deviceFactory));
    s_mockNewfailNewOperation = false;
}

TEST_F(WatchdogImpl_UT, WdgInit_FailsIfNotInIdleState)
{
    auto watchdog = makeWatchdog(config);

    // move watchdog out of idle state
    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(1);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(AnyNumber());
    ASSERT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));
    ASSERT_TRUE(watchdog->enable());

    ASSERT_FALSE(watchdog->init(defaultCycleTime, *deviceFactory));
}

TEST_F(WatchdogImpl_UT, WdgInit_FailsIfDeviceConfigIsErroneous)
{
    std::unique_ptr<MockDeviceConfigFactory> deviceFactory{std::make_unique<MockDeviceConfigFactory>()};
    EXPECT_CALL(*deviceFactory, getDeviceConfigurations).WillOnce(Return(ara::core::nullopt));
    Watchdog watchdog;

    ASSERT_FALSE(watchdog.init(defaultCycleTime, *deviceFactory));
}

TEST_F(WatchdogImpl_UT, WdgInit_FailsWatchdogTimeoutSmallerThenCycleTime)
{
    config.timeoutMax = IWatchdogIf::kTimeoutMinMillis;
    const std::int64_t cycleTime = (config.timeoutMax + 1) * 1000000 /*ns per ms*/;
    auto watchdog = makeWatchdog(config);

    ASSERT_FALSE(watchdog->init(cycleTime, *deviceFactory));
}

TEST_F(WatchdogImpl_UT, WdgInit_FailsIfTimeoutIsTooLarge)
{
    config.timeoutMax = IWatchdogIf::kTimeoutMaxMillis + 1;
    auto watchdog = makeWatchdog(config);

    ASSERT_FALSE(watchdog->init(defaultCycleTime, *deviceFactory));
}

TEST_F(WatchdogImpl_UT, WdgInit_FailsIfTimeoutIsTooSmall)
{
    config.timeoutMax = IWatchdogIf::kTimeoutMinMillis - 1;
    auto watchdog = makeWatchdog(config);

    ASSERT_FALSE(watchdog->init(defaultCycleTime, *deviceFactory));
}

#ifndef __QNXNTO__
TEST_F(WatchdogImpl_UT, WdgInit_FailsIfTimeoutResolutionIsWrong)
{
    // Linux timeout is only a resolution of seconds
    config.timeoutMax = IWatchdogIf::kTimeoutMinMillis + 123;
    auto watchdog = makeWatchdog(config);

    ASSERT_FALSE(watchdog->init(defaultCycleTime, *deviceFactory));
}
#endif

TEST_F(WatchdogImpl_UT, WdgInit_FailsIfSameDeviceAlreadyConfigured)
{
    auto watchdog = makeWatchdog(config, config);

    ASSERT_FALSE(watchdog->init(defaultCycleTime, *deviceFactory));
}

// Tests: SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005
TEST_F(WatchdogImpl_UT, WdgInit_SucceedsWithValidDeviceConfiguration)
{
    auto watchdog = makeWatchdog(config);

    ASSERT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));
}

TEST_F(WatchdogImpl_UT, WdgInit_SucceedsWithMultipleDifferentValidDeviceConfiguration)
{
    DeviceConfig config1;
    config1.fileName = "/dev/watchdog1";
    config1.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    DeviceConfig config2;
    config2.fileName = "/dev/watchdog2";
    config2.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    auto watchdog = makeWatchdog(config1, config2);

    ASSERT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));
}

namespace
{
template <typename... Config>
std::unique_ptr<Watchdog> makeInitializedWatchdog(Config... f_config)
{
    constexpr std::size_t numberOfConfigs = sizeof...(Config);
    auto watchdog = makeWatchdog(f_config...);
    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(numberOfConfigs).WillRepeatedly(Return(defaultFd));
    EXPECT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));
    return watchdog;
}
}  // namespace

TEST_F(WatchdogImpl_UT, WdgEnable_SucceedsIfNoDeviceConfigured)
{
    auto watchdog = makeWatchdog();
    ASSERT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));
    ASSERT_TRUE(watchdog->enable());
}

TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfNotInIdleState)
{
    auto watchdog = makeInitializedWatchdog(config);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(AnyNumber());
    // move to state activated
    ASSERT_TRUE(watchdog->enable());

    ASSERT_FALSE(watchdog->enable());
}

TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfNotAllWatchdogsCouldBeEnabled)
{
    DeviceConfig config1;
    config1.fileName = "/dev/watchdog1";
    config1.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    DeviceConfig config2;
    config2.fileName = "/dev/watchdog2";
    config2.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    auto watchdog = makeWatchdog(config1, config);
    watchdog->init(defaultCycleTime, *deviceFactory);

    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(2).WillOnce(Return(0)).WillOnce(testing::Return(-1));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(AnyNumber());
    ASSERT_FALSE(watchdog->enable());
}

TEST_F(WatchdogImpl_UT, WdgEnable_SetsDeviceEnableOptionCorrectly)
{
    auto watchdog = makeInitializedWatchdog(config);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMELEFT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETOPTIONS, _))
        .Times(1)
        .WillOnce(Invoke([](std::int32_t, std::int32_t, std::int32_t* option) {
            // verify that WDIOS_ENABLECARD is passed as argument
            EXPECT_THAT(*option, Eq(WDIOS_ENABLECARD));
            return 0;
        }));

    ASSERT_TRUE(watchdog->enable());
}

TEST_F(WatchdogImpl_UT, WdgEnable_SetsConfiguredTimeoutValue)
{
    config.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    auto watchdog = makeInitializedWatchdog(config);

    // enable watchdog
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETOPTIONS, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMELEFT, _)).Times(1).WillOnce(Return(0));
    // new timeout set successfully
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETTIMEOUT, _))
        .Times(1)
        .WillOnce(Invoke([&](std::int32_t, std::int32_t, std::int32_t* option) {
    // verify that configured timeout is passed
#ifndef __QNXNTO__
            EXPECT_THAT(*option, Eq((config.timeoutMax / 1000U) /*ms per second*/));
#else
            EXPECT_THAT(*option, Eq(config.timeoutMax));
#endif
            return 0;
        }));
    ASSERT_TRUE(watchdog->enable());
}

TEST_F(WatchdogImpl_UT, WdgEnable_DoesNotSetConfiguredTimeoutValue_WhenTimeoutAlreadyCorrect)
{
    config.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    auto watchdog = makeInitializedWatchdog(config);

    // enable watchdog
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETOPTIONS, _)).Times(1).WillOnce(Return(0));
    // returned timeout does not match configured timeout
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMEOUT, _))
        .Times(1)
        .WillOnce(Invoke([&](std::int32_t, std::int32_t, std::int32_t* timeout) {
    // Devices timeout is already the correct timeout
#ifdef __QNXNTO__
            *timeout = config.timeoutMax;
#else
            *timeout = config.timeoutMax / 1000 /*ms per sec*/;
#endif
            return 0;
        }));
    // no need to get timeleft explicitly, provided timeout is already same as configured timeout
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMELEFT, _)).Times(0);
    // no need to set timeout explicitly, timeout is already correct
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETTIMEOUT, _)).Times(0);
    ASSERT_TRUE(watchdog->enable());
}

TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfGetTimeoutFails)
{
    auto watchdog = makeInitializedWatchdog(config);

    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMEOUT, _)).Times(1).WillOnce(Return(-1));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMELEFT, _)).Times(0);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETTIMEOUT, _)).Times(0);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETOPTIONS, _)).Times(0);
    ASSERT_FALSE(watchdog->enable());
}

TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfGetRemainingTimeLeftFails)
{
    auto watchdog = makeInitializedWatchdog(config);

    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMELEFT, _)).Times(1).WillOnce(Return(-1));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETTIMEOUT, _)).Times(0);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETOPTIONS, _)).Times(0);
    ASSERT_FALSE(watchdog->enable());
}

TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfSetTimeoutFails)
{
    auto watchdog = makeInitializedWatchdog(config);

    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMELEFT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETTIMEOUT, _)).Times(1).WillOnce(Return(-1));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETOPTIONS, _)).Times(0);
    ASSERT_FALSE(watchdog->enable());
}

TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfTimeoutValueIsAltered)
{
    auto watchdog = makeInitializedWatchdog(config);

    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMELEFT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETTIMEOUT, _))
        .Times(1)
        .WillOnce(Invoke([&](std::int32_t, std::int32_t, std::int32_t* option) {
            // modify timeout value
            *option = config.timeoutMax + 100;
            return 0;
        }));
    ASSERT_FALSE(watchdog->enable());
}

TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfEnablecardFails)
{
    auto watchdog = makeInitializedWatchdog(config);

    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_GETTIMELEFT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETOPTIONS, _)).Times(1).WillOnce(Return(-1));

    ASSERT_FALSE(watchdog->enable());
}

TEST_F(WatchdogImpl_UT, WdgEnable_EnablesMultipleDevices)
{
    DeviceConfig config1;
    config1.fileName = "/dev/watchdog1";
    config1.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    DeviceConfig config2;
    config2.fileName = "/dev/watchdog2";
    config2.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    auto watchdog = makeInitializedWatchdog(config1, config2);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(4 * 2).WillRepeatedly(Return(0));
    ASSERT_TRUE(watchdog->enable());
}

namespace
{
template <typename... Config>
std::unique_ptr<Watchdog> makeEnabledWatchdog(Config... f_config)
{
    constexpr std::size_t numberOfConfigs = sizeof...(Config);
    auto watchdog = makeWatchdog(f_config...);
    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(numberOfConfigs).WillRepeatedly(Return(defaultFd));
    EXPECT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));

    constexpr std::size_t ioctlOperationsPerConfig = 4U;
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(ioctlOperationsPerConfig * numberOfConfigs).WillRepeatedly(Return(0));
    EXPECT_TRUE(watchdog->enable());
    return watchdog;
}
}  // namespace

TEST_F(WatchdogImpl_UT, WdgServiceWatchdog_OnlyServicesActivatedWatchdogs)
{
    // First watchdog works
    DeviceConfig config1;
    config1.fileName = "/dev/watchdog1";
    config1.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    // Second watchdog does not work
    DeviceConfig config2;
    config2.fileName = "/dev/watchdog2";
    config2.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    auto watchdog = makeWatchdog(config1, config2);
    EXPECT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));

    // Second watchdog enablement fails
    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(2).WillOnce(Return(0)).WillOnce(Return(-1));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(4).WillRepeatedly(Return(0));
    EXPECT_FALSE(watchdog->enable());

    // Only one watchdog is serviced
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_KEEPALIVE, _)).Times(1).WillOnce(Return(0));
    watchdog->serviceWatchdog();
}

TEST_F(WatchdogImpl_UT, WdgServiceWatchdog_FailsIfNotInActivatedState)
{
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(0);
    auto watchdog = makeWatchdog();
    watchdog->serviceWatchdog();
}

TEST_F(WatchdogImpl_UT, WdgServiceWatchdog_NotifiesEveryWatchdogDevice)
{
    DeviceConfig config1;
    config1.fileName = "/dev/watchdog1";
    config1.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    DeviceConfig config2;
    config2.fileName = "/dev/watchdog2";
    config2.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    auto watchdog = makeEnabledWatchdog(config1, config2);

    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_KEEPALIVE, _)).Times(2).WillRepeatedly(Return(0));
    watchdog->serviceWatchdog();
}

TEST_F(WatchdogImpl_UT, WdgFireWatchdogReaction_FailsIfNotInActivatedState)
{
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(0);
    auto watchdog = makeWatchdog();
    watchdog->fireWatchdogReaction();
}

TEST_F(WatchdogImpl_UT, WdgFireWatchdogReaction_OnlyFiresActivatedWatchdogs)
{
    // First watchdog works
    DeviceConfig config1;
    config1.fileName = "/dev/watchdog1";
    config1.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    // Second watchdog does not work
    DeviceConfig config2;
    config2.fileName = "/dev/watchdog2";
    config2.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    auto watchdog = makeWatchdog(config1, config2);
    EXPECT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));

    // Second watchdog enablement fails
    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(2).WillOnce(Return(defaultFd)).WillOnce(Return(-1));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(4).WillRepeatedly(Return(0));
    EXPECT_FALSE(watchdog->enable());

    // Only one watchdog is fired
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETTIMEOUT, _))
        .Times(1)
        .WillOnce(Invoke([&](std::int32_t, std::int32_t, std::int32_t* option) {
            // New timeout should be 0
            EXPECT_THAT(*option, Eq(0));
            return 0;
        }));
    EXPECT_CALL(*watchdog, waitForever).Times(1);
    watchdog->fireWatchdogReaction();
}

TEST_F(WatchdogImpl_UT, WdgFireWatchdogReaction_ResetsTimeoutToZero)
{
    auto watchdog = makeEnabledWatchdog(config);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETTIMEOUT, _))
        .Times(1)
        .WillOnce(Invoke([&](std::int32_t, std::int32_t, std::int32_t* option) {
            // New timeout should be 0
            EXPECT_THAT(*option, Eq(0));
            return 0;
        }));

    EXPECT_CALL(*watchdog, waitForever).Times(1);
    watchdog->fireWatchdogReaction();
}

TEST_F(WatchdogImpl_UT, WdgDisable_FailsIfNotInActivatedState)
{
    auto watchdog = makeWatchdog(config);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(0);

    watchdog->disable();
}

TEST_F(WatchdogImpl_UT, WdgDisable_DisablesEachWatchdogDevice)
{
    DeviceConfig config1;
    config1.fileName = "/dev/watchdog1";
    config1.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    config1.canBeDeactivated = true;
    config1.needsMagicClose = false;
    DeviceConfig config2;
    config2.fileName = "/dev/watchdog2";
    config2.timeoutMax = IWatchdogIf::kTimeoutMaxMillis;
    config2.canBeDeactivated = true;
    config2.needsMagicClose = false;
    auto watchdog = makeEnabledWatchdog(config1, config2);

    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETOPTIONS, _))
        .Times(2)
        .WillRepeatedly(Invoke([](std::int32_t, std::int32_t, std::int32_t* option) {
            // verify that WDIOS_DISABLECARD is passed as argument
            EXPECT_THAT(*option, Eq(WDIOS_DISABLECARD));
            return 0;
        }));
    EXPECT_CALL(*s_mockDeviceIf_p, close(_)).Times(2).WillRepeatedly(Return(0));

    watchdog->disable();
}

TEST_F(WatchdogImpl_UT, WdgDisable_WriteMagicCloseOperation)
{
    config.needsMagicClose = true;
    auto watchdog = makeEnabledWatchdog(config);

    EXPECT_CALL(*s_mockDeviceIf_p, write(defaultFd, kMagicCloseChar, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETOPTIONS, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, close(_)).Times(1).WillOnce(Return(0));

    watchdog->disable();
}

// Tests: SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_NO_WAY_OUT_00014
TEST_F(WatchdogImpl_UT, WdgDisable_IgnoresDevicesThatCannotBeDisabled)
{
    config.canBeDeactivated = false;
    auto watchdog = makeEnabledWatchdog(config);

    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(defaultFd, WDIOC_SETOPTIONS, _)).Times(0);
    EXPECT_CALL(*s_mockDeviceIf_p, close(defaultFd)).Times(0);

    watchdog->disable();
}

}  // namespace watchdog_ut
}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testresult = RUN_ALL_TESTS();

    delete bosch::vrte::saf::logging::s_mockISafetyLogger_p;
    delete bosch::vrte::saf::watchdog::s_mockDeviceIf_p;
    return testresult;
}
