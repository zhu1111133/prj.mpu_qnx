//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <sys/ioctl.h>

#include <memory>

#include "MockDeviceIf.hpp"
#include "MockISafetyLogger.hpp"
#include "MockOsClock.hpp"
#include "WatchdogHelper.hpp"
#include "bosch/vrte/saf/watchdog/IDeviceConfigFactory.hpp"
#include "bosch/vrte/saf/watchdog/IWatchdogIf.hpp"
#include "bosch/vrte/saf/watchdog/WatchdogImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

#ifndef __QNXNTO__
#    include <linux/watchdog.h>
#else
namespace
{
constexpr char WATCHDOG_IOCTL_BASE = 'W';
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_KEEPALIVE =
    _IOR(WATCHDOG_IOCTL_BASE, 5, int32_t);
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_SETOPTIONS =
    _IOW(WATCHDOG_IOCTL_BASE, 4, int32_t);
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_GETTIMEOUT =
    _IOR(WATCHDOG_IOCTL_BASE, 7, int32_t);
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_SETTIMEOUT =
    _IOWR(WATCHDOG_IOCTL_BASE, 6, int32_t);
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_GETTIMELEFT =
    _IOR(WATCHDOG_IOCTL_BASE, 10, int32_t);
}  // namespace
#endif
constexpr char const* kMagicCloseChar{"V"};

using namespace bosch::vrte::saf::watchdog;
using namespace bosch::vrte::saf;

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Eq;
using ::testing::HasSubstr;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::SaveArgPointee;

namespace tests
{
namespace componenttests
{

namespace
{
using Watchdog = tests::watchdog::WatchdogImplTest;
}  // namespace

/// @brief Watchdog Component Test
///
/// @page WatchdogCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Watchdog_SCT
///      :id: TS_COMPONENT_WATCHDOG
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_WATCHDOG
///
///      **Test Scope**
///
///          This component test is focusing on Watchdog component.
///          The Watchdog component is treated as a black box.
///          Construction of WatchdogImpl is tested as well as the interaction
///          via the IWatchdogIf interface.
///          The interaction follows the sequence diagrams:
///          with the
///
///          - :ref:`seq-watchdog-servicing`
///          - :ref:`seq-watchdog-validation`
///          - :ref:`seq-watchdog-firing`
///
///      **Test Design**
///
///          The watchdog component is tested as-is with the exception that we use mocks for the
///          device I/O and interaction with POSIX timers.
///
///      **Test cases**
///
///      .. doxygenpage:: WatchdogCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class DeviceFactory : public IDeviceConfigFactory
{
public:
    /// @copydoc IDeviceConfigFactory::getDeviceConfigurations()
    ara::core::Optional<DeviceConfigurations> getDeviceConfigurations() const override
    {
        return deviceConfigs;
    }

    /// @brief Add a device configuration to the list
    /// @param [in] config  Device configuration
    void addDeviceConfig(const DeviceConfig& f_config_r)
    {
        deviceConfigs.push_back(f_config_r);
    }

private:
    /// @brief Flag to indicate if getDeviceConfiguration() shall return a result
    bool returnFailure{false};
    DeviceConfigurations deviceConfigs;
};

class Watchdog_SCT : public ::testing::Test
{
public:
    /// @brief Build Watchdog instance and clear environment variables btw test runs
    void SetUp() override
    {
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(_, _)).Times(AnyNumber());

        deviceConfigFactory = std::make_unique<DeviceFactory>();
        watchdog = std::make_unique<Watchdog>();

        // clear environment before each test to avoid side effects btw tests
        EXPECT_THAT(clearenv(), Eq(0));
    }

    /// @brief Sets Environment variable
    /// @param[in] key The name of the environment variable
    /// @param[in] value The value of the environment variable
    void setEnv(const ara::core::StringView& key, const ara::core::String& value)
    {
        static const int DoOverride = 1;
        setenv(key.data(), value.c_str(), DoOverride);
    }

    /// @brief Sets Environment variable
    /// @param[in] key The name of the environment variable
    /// @param[in] suffix The suffix to append to the environment variable name
    /// @param[in] value The value of the environment variable
    void setEnv(const ara::core::StringView& key, const ara::core::String& suffix, const ara::core::String& value)
    {
        static const int DoOverride = 1;
        const auto fullKey = ara::core::String(key) + suffix;
        setenv(fullKey.c_str(), value.c_str(), DoOverride);
    }

    /// @brief Expect correct device enablement
    /// @details This comprises:
    ///     * Getting the current timeout via WDIOC_GETTIMEOUT
    ///     * Getting the remaining time left via WDIOC_GETTIMELEFT
    ///     * Setting the configured timeout via WDIOC_SETTIMEOUT
    ///     * Enabling the watchdog device via WDIOC_SETOPTIONS
    /// @param[in] wdgFiles List of watchdog device file paths
    void expectCorrectDeviceEnablement(const ara::core::Vector<ara::core::String> wdgFiles)
    {
        const std::int32_t numberOfWatchdogs = static_cast<std::int32_t>(wdgFiles.size());
        const std::int32_t fileDescriptor = 0;
        for (const auto& configuredFilePath : wdgFiles)
        {
            EXPECT_CALL(*s_mockDeviceIf_p, open(::testing::StrEq(configuredFilePath.c_str()), _))
                .Times(1)
                .WillOnce(Return(0));
        }
        EXPECT_CALL(*s_mockDeviceIf_p, ioctl(fileDescriptor, WDIOC_GETTIMEOUT, _))
            .Times(numberOfWatchdogs)
            .WillRepeatedly(Return(0));
        EXPECT_CALL(*s_mockDeviceIf_p, ioctl(fileDescriptor, WDIOC_GETTIMELEFT, _))
            .Times(numberOfWatchdogs)
            .WillRepeatedly(Return(0));
        EXPECT_CALL(*s_mockDeviceIf_p, ioctl(fileDescriptor, WDIOC_SETTIMEOUT, _))
            .Times(numberOfWatchdogs)
            .WillRepeatedly(Return(0));
        EXPECT_CALL(*s_mockDeviceIf_p, ioctl(fileDescriptor, WDIOC_SETOPTIONS, _))
            .Times(numberOfWatchdogs)
            .WillRepeatedly(Return(0));
    }

    /// @brief Expect that each configured watchdog is serviced
    /// @details This comprises:
    ///     * ioctl on each eatchdog device with WDIOC_KEEPALIVE
    /// @param[in] numberOfCalls The number of serviceWatchdog calls
    /// @param[in] numberOfWatchdogs The number of configured watchdogs
    void expectCorrectWatchdogServicing(const std::int32_t numberOfCalls = 1, const std::int32_t numberOfWatchdogs = 1)
    {
        EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_KEEPALIVE, _))
            .Times(numberOfCalls * numberOfWatchdogs)
            .WillRepeatedly(Return(0));
    }

    /// @brief Expect that each watchdog is correctly fired
    /// @details This comprises:
    ///     * Setting the timeout to zero via WDIOC_SETTIMEOUT
    ///     * Sleeping forever
    /// @param[in] wdg The watchdog
    /// @param[in] numberOfWatchdogs The number of configured watchdogs
    void expectCorrectWatchdogFiring(Watchdog& wdg, const std::int32_t numberOfWatchdogs = 1)
    {
        const int fileDescriptor = 0;
        EXPECT_CALL(*s_mockDeviceIf_p, ioctl(fileDescriptor, WDIOC_SETTIMEOUT, _))
            .Times(numberOfWatchdogs)
            .WillRepeatedly(Return(0));

        EXPECT_CALL(wdg, waitForever).Times(1);
    }

    /// @brief Expect that watchdog is correctly disabled
    /// @details This comprises:
    ///     * Ioctl WDIOC_SETOPTIONS call on each watchdog device for disablement
    ///     * Writing the magic close char if configured
    ///     * Closing the open file descriptor
    /// @param[in] numberOfWatchdogs The number of configured watchdogs
    /// @param[in] magicClose True if we expect all watchdogs to do a magic close operation
    void expectCorrectWatchdogDisable(const std::int32_t numberOfWatchdogs = 1, bool magicClose = false)
    {
        EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETOPTIONS, _))
            .Times(numberOfWatchdogs)
            .WillRepeatedly(Return(0));
        if (magicClose)
        {
            const int fileDescriptor = 0;
            EXPECT_CALL(*s_mockDeviceIf_p, write(fileDescriptor, kMagicCloseChar, _))
                .Times(numberOfWatchdogs)
                .WillOnce(Return(0));
        }
        EXPECT_CALL(*s_mockDeviceIf_p, close(_)).Times(numberOfWatchdogs).WillRepeatedly(Return(0));
    }

protected:
    std::unique_ptr<Watchdog> watchdog;
    std::unique_ptr<DeviceFactory> deviceConfigFactory;
};

const std::int64_t defaultCycleTime = 100 /*ms*/ * 1000000 /*ns per ms*/;

/// @page WatchdogCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful watchdog interaction when no watchdog configured**
///
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                               | Expected reaction                      |
/// +=========+===========================================================+========================================+
/// |  Setup  | Configure a multiple Watchdogs via environment variables  |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |         |                                                           |                                        |
/// |    1    | Initialize the watchdog library                           | Returns true                           |
/// |         |                                                           | No interaction with any watchdog device|
/// |         |                                                           |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |         |                                                           |                                        |
/// |    2    | Enable all configured watchdog devices                    | Returns true                           |
/// |         |                                                           | No interaction with any watchdog device|
/// |         |                                                           |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    3    | All Watchdogs are serviced                                | No interaction with any watchdog device|
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    4    | Disable all watchdogs                                     | No interaction with any watchdog device|
/// +---------+-----------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(Watchdog_SCT, Successful_InteractionWhenNoWatchdogConfigured)
{
    // Setup
    // No watchdog configured
    EXPECT_CALL(*s_mockDeviceIf_p, open(_, _)).Times(0);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, _, _)).Times(0);
    EXPECT_CALL(*s_mockDeviceIf_p, write(_, _, _)).Times(0);
    EXPECT_CALL(*s_mockDeviceIf_p, close(_)).Times(0);

    // Step 1 & 2
    ASSERT_TRUE(watchdog->init(defaultCycleTime, *deviceConfigFactory));
    ASSERT_TRUE(watchdog->enable());

    // Step 3
    watchdog->serviceWatchdog();

    // Step 4
    watchdog->disable();
}

/// @page WatchdogCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful activation and deactivation of a single watchdog**
///
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                                  | Expected reaction                      |
/// +=========+==============================================================+========================================+
/// |  Setup  | Configure a single Watchdog via environment variables        |                                        |
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |    1    | Initialize the watchdog library                              | All initialization checks successful   |
/// |         |                                                              |                                        |
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |         |                                                              |                                        |
/// |    2    | Enable the configured watchdog device                        | Watchdog device is enabled by          |
/// |         |                                                              |  * opening the correct device file     |
/// |         |                                                              |  * requesting current timeout          |
/// |         |                                                              |  * setting target timeout              |
/// |         |                                                              |  * ENABLECARD operation                |
/// |         |                                                              |                                        |
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |         |                                                              |                                        |
/// |    3    | Service Watchdog three times                                 | Three keepalive operations on watchdog |
/// |         |                                                              | device                                 |
/// |         |                                                              |                                        |
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |         |                                                              |                                        |
/// |    4    | Disable all watchdogs                                        | Watchdog is disabled by:               |
/// |         |                                                              |  * DISABLECARD operation               |
/// |         |                                                              |  * closing watchdog device file        |
/// |         |                                                              |                                        |
/// +---------+--------------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(Watchdog_SCT, Successful_Activation_Servicing_Deactivation_singleWatchdog)
{
    // Setup
    const std::int32_t numberOfWatchdogs = 1;
    const bool isMagicClose = true;
    DeviceConfig config{};
    config.fileName = "/dev/watchdog";
    config.timeoutMax = 1000;
    config.timeoutMin = 0;
    config.needsMagicClose = isMagicClose;
    config.canBeDeactivated = true;
    deviceConfigFactory->addDeviceConfig(config);

    // Step 1 & 2
    expectCorrectDeviceEnablement({"/dev/watchdog"});
    ASSERT_TRUE(watchdog->init(defaultCycleTime, *deviceConfigFactory));
    ASSERT_TRUE(watchdog->enable());

    // Step 3
    expectCorrectWatchdogServicing(3);
    watchdog->serviceWatchdog();
    watchdog->serviceWatchdog();
    watchdog->serviceWatchdog();

    // Step 4
    expectCorrectWatchdogDisable(numberOfWatchdogs, isMagicClose);
    watchdog->disable();
}

/// @page WatchdogCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful activation and deactivation of multiple watchdogs**
///
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                                  | Expected reaction                      |
/// +=========+==============================================================+========================================+
/// |  Setup  | Configure a multiple Watchdogs via environment variables     |                                        |
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |         |                                                              |                                        |
/// |    1    | Initialize the watchdog library                              | All initialization checks successful   |
/// |         |                                                              |                                        |
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |         |                                                              |                                        |
/// |    2    | Enable all configured watchdog devices                       | All Watchdog devices enabled by        |
/// |         |                                                              |  * opening the correct device file     |
/// |         |                                                              |  * requesting current timeout          |
/// |         |                                                              |  * setting target timeout              |
/// |         |                                                              |  * ENABLECARD operation                |
/// |         |                                                              |                                        |
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |         |                                                              |                                        |
/// |    3    | All Watchdogs are serviced three times                       | Three keepalive operations on each     |
/// |         |                                                              | watchdog device                        |
/// |         |                                                              |                                        |
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |         |                                                              |                                        |
/// |    4    | Disable all watchdogs                                        | All Watchdogs are disabled by:         |
/// |         |                                                              |  * DISABLECARD operation               |
/// |         |                                                              |  * closing each watchdog device file   |
/// |         |                                                              |                                        |
/// +---------+--------------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(Watchdog_SCT, Successful_Activation_Servicing_Deactivation_multipleWatchdogs)
{
    // Setup
    const std::int32_t numberOfWatchdogs = 2;
    DeviceConfig config1{};
    config1.fileName = "/dev/watchdog";
    config1.timeoutMax = 1000;
    config1.timeoutMin = 0;
    config1.needsMagicClose = false;
    config1.canBeDeactivated = true;
    DeviceConfig config2{};
    config2.fileName = "/dev/watchdog2";
    config2.timeoutMax = 2000;
    config2.timeoutMin = 0;
    config2.needsMagicClose = false;
    config2.canBeDeactivated = true;
    deviceConfigFactory->addDeviceConfig(config1);
    deviceConfigFactory->addDeviceConfig(config2);

    // Step 1 & 2
    expectCorrectDeviceEnablement({"/dev/watchdog", "/dev/watchdog2"});
    ASSERT_TRUE(watchdog->init(defaultCycleTime, *deviceConfigFactory));
    ASSERT_TRUE(watchdog->enable());

    // Step 3
    expectCorrectWatchdogServicing(3, numberOfWatchdogs);
    watchdog->serviceWatchdog();
    watchdog->serviceWatchdog();
    watchdog->serviceWatchdog();

    // Step 4
    expectCorrectWatchdogDisable(numberOfWatchdogs);
    watchdog->disable();
}

/// @page WatchdogCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Watchdog Firing resets timeout of specified watchdog device**
///
/// +---------+----------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                              | Expected reaction                      |
/// +=========+==========================================================+========================================+
/// |  Setup  | Configure a single Watchdog via environment variables    |                                        |
/// +---------+----------------------------------------------------------+----------------------------------------+
/// |    1    | Initialize the watchdog library                          | All initialization checks successful   |
/// |         |                                                          |                                        |
/// +---------+----------------------------------------------------------+----------------------------------------+
/// |         |                                                          |                                        |
/// |    2    | Enable the configured watchdog device                    | Watchdog device is enabled by          |
/// |         |                                                          |  * opening the correct device file     |
/// |         |                                                          |  * requesting current timeout          |
/// |         |                                                          |  * setting target timeout              |
/// |         |                                                          |  * ENABLECARD operation                |
/// |         |                                                          |                                        |
/// +---------+----------------------------------------------------------+----------------------------------------+
/// |         |                                                          |                                        |
/// |    3    | Watchdog is serviced one time                            | One keepalive operations on watchdog   |
/// |         |                                                          | device                                 |
/// |         |                                                          |                                        |
/// +---------+----------------------------------------------------------+----------------------------------------+
/// |         |                                                          |                                        |
/// |    4    | Watchdog is fired                                        | Watchdog is fired by:                  |
/// |         |                                                          |  * Resetting timeout to zero of wdg    |
/// |         |                                                          |    device                              |
/// |         |                                                          |                                        |
/// +---------+----------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(Watchdog_SCT, WatchdogFiring)
{
    // Setup
    DeviceConfig config{};
    config.fileName = "/dev/watchdog123";
    config.timeoutMax = 2000;
    deviceConfigFactory->addDeviceConfig(config);

    // Step 1 & 2
    expectCorrectDeviceEnablement({"/dev/watchdog123"});
    ASSERT_TRUE(watchdog->init(defaultCycleTime, *deviceConfigFactory));
    ASSERT_TRUE(watchdog->enable());

    // Step 3
    expectCorrectWatchdogServicing();
    watchdog->serviceWatchdog();

    // Step 4
    expectCorrectWatchdogFiring(*watchdog);
    watchdog->fireWatchdogReaction();
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    // logging mock object is created on the heap in MockISafetyLogger.hpp once per test process
    delete logging::s_mockISafetyLogger_p;
    delete watchdog::s_mockDeviceIf_p;

    return result;
}
