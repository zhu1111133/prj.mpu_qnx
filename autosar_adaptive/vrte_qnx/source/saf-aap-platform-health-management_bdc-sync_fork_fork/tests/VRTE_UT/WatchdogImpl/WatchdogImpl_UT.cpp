//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <unistd.h>

#include <memory>

#include "MockDeviceConfigFactory.hpp"
#include "MockDeviceIf.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "WatchdogHelper.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "bosch/vrte/saf/watchdog/Watchdog.hpp"
#include "bosch/vrte/saf/watchdog/WatchdogImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "libcpp/MockNewDeleteOperators.hpp"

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

// clang-format off
/// @brief Unit Test of class WatchdogImpl
///
/// @page WatchdogImplUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: WatchdogImpl_UT
///      :id: TS_CT_TS_UT_WATCHDOG-WATCHDOGIMPL
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_WATCHDOG,
///         SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_req_based,
///         test_interface,
///         test_fault_inj,
///         test_SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018,
///         test_SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_LINUX_00043,
///         test_SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_QNX_00044,
///         test_SWS_SAF_WATCHDOG_DISABLE_DEVICE_00045,
///         test_SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009,
///         test_SWS_SAF_SUPPORT_NO_WATCHDOG_00010,
///         test_SWS_SAF_PHM_SUPPORT_TIMEOUT_WATCHDOG_00011,
///         test_SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_NO_WAY_OUT_00014,
///         test_SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015,
///         test_SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016,
///         test_SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_QNX_00021,
///         test_SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_LINUX_00021,
///         no_test_SWS_PHM_00104,
///         no_test_SWS_PHM_00106,
///         no_test_SWS_PHM_00105
///
///      **Test Scope**
///
///          This test specification combines unit and :need:`SC_BOSCH_VRTE_SAF_WATCHDOG` component test,
///          since the :need:`SC_BOSCH_VRTE_SAF_WATCHDOG` component only consist of the WatchdogImpl class.
///          The other classes are pure interface classes or a Posix wrapper (DeviceIf).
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
///      **Test Method Rationales**
///
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------------------------+
///        | Configuration value           | Test Method     | Details                                    | Configuration reference                                                                   |
///        +===============================+=================+============================================+===========================================================================================+
///        | | Device file path            | Interface       | | - Valid path                             | | All configs                                                                             |
///        | | (fileName)                  |                 | | - Invalid path                           | | Covered by tooling: :need:`CONSTR_SAF_WATCHDOG_DEVICE_FILE_PATH_PATTERN_00023`          |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------------------------+
///        | | Min timeout                 | None            | | - Not yet used (for future window        | None                                                                                      |
///        | | (timeoutMin)                |                 |     watchdog support)                      |                                                                                           |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------------------------+
///        | | Max timeout                 | Interface,      | | - Valid timeout                          | |                                                                                         |
///        | | (timeoutMax)                | Boundary        | |   - Min: 100ms (QNX), 1sec (Linux)       | | `Config_min_values`_                                                                    |
///        |                               |                 | |   - Mid: 2sec                            | | `Config_mid_values`_                                                                    |
///        |                               |                 | |   - Max: 30sec                           | | `Config_max_values`_                                                                    |
///        |                               |                 | | - Invalid timeout (<100ms, >30sec)       | |                                                                                         |
///        |                               |                 | |   - too low                              | | `Config_timeout_too_low`_                                                               |
///        |                               |                 | |   - too high                             | | `Config_timeout_too_high`_                                                              |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------------------------+
///        | | Deactivate                  | Interface       | | - Deactivate                             | | `Config_mid_values`_, `Config_max_values`_                                              |
///        | | (canBeDeactivated)          |                 | | - No deactivation                        | | `Config_min_values`_                                                                    |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------------------------+
///        | | Needs magic close           | Interface       | | - Valid configuration                    | |                                                                                         |
///        | | (needsMagicClose)           |                 | |   - Needs magic close                    | | `Config_max_values`_                                                                    |
///        |                               |                 | |   - No magic close                       | | `Config_mid_values`_                                                                    |
///        |                               |                 | | - Invalid configuration                  | | Covered by tooling: :need:`CONSTR_SAF_WATCHDOG_MAGIC_CLOSE_DISABLED_DEACTIVATION_00025` |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------------------------+
///
///
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | Interface                     | Test Method     | Details                                    | Test case reference                                                              |
///        +===============================+=================+============================================+==================================================================================+
///        | | Initialization              | Equivalence,    | | - Success: Valid config                  | |                                                                                |
///        | | init()                      | Boundary,       | |   - No watchdog device                   | | `WdgEnable_SucceedsIfNoDeviceConfigured`_                                      |
///        |                               | Fault Injection,| |   - 1 watchdog device                    | | `WdgInit_SucceedsWithValidDeviceConfiguration`_                                |
///        |                               | Interface       | |   - Multiple watchdog devices            | | `WdgInit_SucceedsWithMultipleDifferentValidDeviceConfiguration`_               |
///        |                               |                 | | - Error: Invalid config                  | |                                                                                |
///        |                               |                 | |   - Config Read Error (Factory)          | | `WdgInit_FailsIfFactoryReturnsError`_                                          |
///        |                               |                 | |   - Device already configured            | | `WdgInit_FailsIfSameDeviceAlreadyConfigured`_                                  |
///        |                               |                 | |   - Timeout too high                     | | `WdgInit_FailsIfTimeoutIsTooLarge`_                                            |
///        |                               |                 | |   - Timeout too Low                      | | `WdgInit_FailsIfTimeoutIsTooSmall`_                                            |
///        |                               |                 | |   - Timeout resolution (only Linux)      | | `WdgInit_FailsIfTimeoutResolutionIsWrong`_                                     |
///        |                               |                 | |   - Timeout smaller cycle time           | | `WdgInit_FailsWatchdogTimeoutSmallerThenCycleTime`_                            |
///        |                               |                 | |   - (UT) Exception std::bad_alloc        | | `WdgInit_FailsIfMemoryAllocationfailed`_                                       |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | | Enable Watchdog Devices     | Equivalence,    | | - Success                                | |                                                                                |
///        | | enable()                    | Boundary,       | |   - No watchdog device                   | | `WdgEnable_SucceedsIfNoDeviceConfigured`_                                      |
///        |                               | Fault Injection,| |   - 1 watchdog device                    | | `WdgEnable_DoesNotSetConfiguredTimeoutValue_WhenTimeoutAlreadyCorrect`_        |
///        |                               |                 | |   - Multiple watchdog devices (Min, Max) | | `WdgEnable_EnablesMultipleDevices`_                                            |
///        |                               |                 | | - Error: 1 of multiple devices fail      | |                                                                                |
///        |                               |                 | |   - Open device fails                    | | `WdgEnable_FailsIfNotAllWatchdogsCouldBeEnabled`_                              |
///        |                               |                 | |   - Get timeout fails                    | | `WdgEnable_FailsIfGetTimeoutFails`_                                            |
///        |                               |                 | |   - Get remaining time fails             | | `WdgEnable_FailsIfGetRemainingTimeLeftFails`_                                  |
///        |                               |                 | |   - Set timeout fails                    | | Set timeout error:                                                             |
///        |                               |                 | |                                          | | - `WdgEnable_FailsIfSetTimeoutFails`_                                          |
///        |                               |                 | |                                          | | - `WdgEnable_FailsIfTimeoutValueIsAltered`_                                    |
///        |                               |                 | |   - Enable fails                         | | `WdgEnable_FailsIfEnablecardFails`_                                            |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | | Service Watchdog            | Equivalence,    | | - No watchdog device                     | | `WdgServiceWatchdog_NoDevice`_                                                 |
///        | | serviceWatchdog()           | Interface       | | - 1 watchdog device                      | | `WdgServiceWatchdog_OneDevice`_                                                |
///        |                               |                 | | - Multiple watchdog devices              | | `WdgServiceWatchdog_NotifiesEveryWatchdogDevice`_                              |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | | Fire Watchdog Reaction      | Equivalence,    | | - No watchdog device                     | | `WdgFireWatchdogReaction_FailsIfNotInActivatedState`_                          |
///        | | fireWatchdogReaction()      | Interface       | | - 1 watchdog device                      | | `WdgFireWatchdogReaction_OneDevice`_                                           |
///        |                               |                 | | - Multiple watchdog devices              | | `WdgFireWatchdogReaction_FiresEveryDevice`_                                    |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | | Disable Watchdog Devices    | Equivalence,    | | - No watchdog device                     | | `WdgDisable_FailsIfNotInActivatedState`_                                       |
///        | | disable()                   | Fault Injection,| | - 1 watchdog device                      | | `WdgDisable_DisablesOneDevice`_                                                |
///        |                               | Interface       | | - Multiple watchdog devices              | |                                                                                |  
///        |                               |                 | |   - Device cannot be deactivated         | | `WdgDisable_DisablesEachWatchdogDevice`_                                       |
///        |                               |                 | |   - Device with magic close              | | `WdgDisable_DisablesEachWatchdogDevice`_                                       |
///        |                               |                 | |   - Device without magic close           | | `WdgDisable_DisablesEachWatchdogDevice`_                                       |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///
///      Additional test cases for detailed design:
///
///        +-------------+--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        | State       | Input              | Action                              | Target State | TestCase                                                              |
///        +=============+====================+=====================================+==============+=======================================================================+
///        | Idle        | init()             | | Validate Device Configurations    | Idle         |                                                                       |
///        |             |                    | | - Valid: Return true              |              | | `WdgInit_SucceedsWithMultipleDifferentValidDeviceConfiguration`_    |
///        |             |                    | | - Error: Return false             |              | | `WdgInit_FailsIfFactoryReturnsError`_                               |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | enable()           | | Enable Watchdog Devices           | |            | |                                                                     |
///        |             |                    | | - Success: Return true            | |            | |                                                                     |
///        |             |                    | |   - 0 configured devices          | | Idle       | | `WdgEnable_SucceedsIfNoDeviceConfigured`_                           |
///        |             |                    | |   - All devices activated         | | Activated  | | `WdgEnable_EnablesMultipleDevices`_                                 |
///        |             |                    | | - Error: Return false             | |            | |                                                                     |
///        |             |                    | |   - 0 device activated            | | Idle       | | `WdgEnable_EnablesMultipleDevices`_                                 |
///        |             |                    | |   - Some of multiple activated    | | Activated  | | `WdgServiceWatchdog_OnlyServicesActivatedWatchdogs`_                |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | serviceWatchdog()  | None                                | Idle         | `WdgServiceWatchdog_NotInActivatedState`_                             |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | fireWatchdog()     | None                                | Idle         | `WdgFireWatchdogReaction_FailsIfNotInActivatedState`_                 |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | disable()          | None                                | Idle         | `WdgDisable_FailsIfNotInActivatedState`_                              |
///        +-------------+--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        | Activated   | init()             | Invalid: Return false               | Activated    | `WdgInit_FailsIfNotInIdleState`_                                      |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | enable()           | Invalid: Return false               | Activated    | `WdgEnable_FailsIfNotInIdleState`_                                    |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | serviceWatchdog()  | Service activated Watchdogs         | Activated    | | `WdgServiceWatchdog_OnlyServicesActivatedWatchdogs`_                |
///        |             |                    |                                     |              | | `WdgServiceWatchdog_NotifiesEveryWatchdogDevice`_                   |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | fireWatchdog()     | Fire activated Watchdogs            | React        | | `WdgFireWatchdogReaction_FiresEveryDevice`_                         |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | disable()          | | Disable Watchdog Devices          |              |                                                                       |
///        |             |                    | | - All disabled                    | | Idle       | | `WdgDisable_DisablesEachWatchdogDevice`_                            |
///        |             |                    | | - Not all disabled                | | Activated  | | `WdgDisable_IgnoresDevicesThatCannotBeDisabled`_                    |
///        +-------------+--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        | React       | Not possible       | (Already stuck in while loop)       |              |                                                                       |
///        +-------------+--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///
///      **Test configurations**
///
///      .. doxygenpage:: WatchdogImplUnitTestConfigs
///         :project: Platform_Health_Management
///
///      **Test cases**
///
///      .. doxygenpage:: WatchdogImplUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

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
    }

    void SetUp() override
    {
        setupConfigs();
    }

    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(bosch::vrte::saf::watchdog::s_mockDeviceIf_p));
    }

    // clang-format off
    /// @page WatchdogImplUnitTestConfigs
    /// @{
    /// @verbatim embed:rst:leading-slashes
    ///
    ///      +------------------------------+--------------------------+----------------+------------------+-----------------+
    ///      | Config Name                  | filename                 | timeoutMax     | canBeDeactivated | needsMagicClose |
    ///      +==============================+==========================+================+==================+=================+
    ///      | _`Config_min_values`         | /dev/watchdog_min_values | | 100 (QNX)    | false            | false           |
    ///      |                              |                          | | 1000 (Linux) |                  |                 |
    ///      +------------------------------+--------------------------+----------------+------------------+-----------------+
    ///      | _`Config_timeout_too_low`    | /dev/watchdog_too_low    | | 99 (QNX)     | false            | false           |
    ///      |                              |                          | | 999 (Linux)  |                  |                 |
    ///      +------------------------------+--------------------------+----------------+------------------+-----------------+
    ///      | _`Config_mid_values`         | /dev/watchdog_mid_values | 2000           | true             | false           |
    ///      +------------------------------+--------------------------+----------------+------------------+-----------------+
    ///      | _`Config_timeout_sub_sec`    | /dev/watchdog_sub_sec    | 2123           | true             | true            |
    ///      +------------------------------+--------------------------+----------------+------------------+-----------------+
    ///      | _`Config_max_values`         | /dev/watchdog_max_values | 30000          | true             | true            |
    ///      +------------------------------+--------------------------+----------------+------------------+-----------------+
    ///      | _`Config_timeout_too_high`   | /dev/watchdog_too_high   | 30001          | true             | true            |
    ///      +------------------------------+--------------------------+----------------+------------------+-----------------+
    ///
    ///      _`defaultCycleTime` = 50ms
    ///
    /// @endverbatim
    /// @}
    // clang-format on
    void setupConfigs()
    {
        // DeviceConfig: filename, timeoutMin, timeoutMax, canBeDeactivated, needsMagicClose
#ifndef __QNXNTO__
        deviceConfigs.insert({"Config_min_values", { "/dev/watchdog_min_values", 0, 1000, false, false }});
        deviceConfigs.insert({"Config_timeout_too_low", { "/dev/watchdog_too_low", 0, 999, false, false }});
#else
        deviceConfigs.insert({"Config_min_values", {"/dev/watchdog_min_values", 0, 100, false, false}});
        deviceConfigs.insert({"Config_timeout_too_low", {"/dev/watchdog_too_low", 0, 99, false, false}});
#endif
        deviceConfigs.insert({"Config_mid_values", {"/dev/watchdog_mid_values", 0, 2000, true, false}});
        deviceConfigs.insert({"Config_timeout_sub_sec", {"/dev/watchdog_sub_sec", 0, 2123, true, false}});
        deviceConfigs.insert({"Config_max_values", {"/dev/watchdog_max_values", 0, 30000, true, true}});
        deviceConfigs.insert({"Config_timeout_too_high", {"/dev/watchdog_too_high", 0, 30001, true, true}});
    }

    template <typename... Config>
    void ensureConfigExists(Config... f_config)
    {
        std::vector<std::string> configNames{f_config...};
        for (auto configName : configNames)
        {
            if (deviceConfigs.find(configName) == deviceConfigs.end())
            {
                throw std::invalid_argument("Config " + configName + " does not exist");
            }
        }
    }

    template <typename... Config>
    std::unique_ptr<tests::watchdog::WatchdogImplTest> makeWatchdog(Config... f_config)
    {
        ensureConfigExists(f_config...);
        std::vector<DeviceConfig> configurations{deviceConfigs.find(f_config)->second...};
        deviceFactory = std::make_unique<MockDeviceConfigFactory>();
        EXPECT_CALL(*deviceFactory, getDeviceConfigurations).WillRepeatedly(Return(configurations));
        std::unique_ptr<tests::watchdog::WatchdogImplTest> watchdog =
            std::make_unique<tests::watchdog::WatchdogImplTest>();
        return watchdog;
    }

    template <typename... Config>
    std::unique_ptr<tests::watchdog::WatchdogImplTest> makeInitializedWatchdog(Config... f_config)
    {
        auto watchdog = makeWatchdog(f_config...);
        EXPECT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));
        return watchdog;
    }

    template <typename... Config>
    std::unique_ptr<tests::watchdog::WatchdogImplTest> makeEnabledWatchdog(Config... f_config)
    {
        auto watchdog = makeWatchdog(f_config...);
        expectEnableDeviceIfCalls(f_config...);
        EXPECT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));
        EXPECT_TRUE(watchdog->enable());
        return watchdog;
    }

    template <typename... Config>
    void expectEnableDeviceIfCalls(Config... f_config)
    {
        ensureConfigExists(f_config...);
        std::vector<DeviceConfig> configurations{deviceConfigs.find(f_config)->second...};
        int numWatchdogs{static_cast<int>(configurations.size())};
        EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMEOUT, _)).Times(numWatchdogs);
        if (numWatchdogs > 0)
        {
            EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMELEFT, _))
                .Times(numWatchdogs)
                .WillRepeatedly(Invoke([&](std::int32_t, std::int32_t, std::int32_t* option) {
#ifndef __QNXNTO__
                    *option = 1;
#else
                    *option = 1000;
#endif
                    return 0;
                }));
        }
        else
        {
            EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMELEFT, _)).Times(0);
        }
        EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETOPTIONS, testing::Pointee(WDIOS_ENABLECARD)))
            .Times(numWatchdogs);
        for (auto& config : configurations)
        {
            EXPECT_CALL(*s_mockDeviceIf_p, open(::testing::StrEq(config.fileName.c_str()), _)).Times(1);
            uint16_t timeout{config.timeoutMax};
#ifndef __QNXNTO__
            timeout = timeout / 1000U; /*ms per second*/
#endif
            EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETTIMEOUT, testing::Pointee(timeout))).Times(1);
        }
    }

    const int defaultFd = 1;
    const std::int64_t defaultCycleTime = 50 * 1000000 /*ns per ms*/;
    std::unique_ptr<MockDeviceConfigFactory> deviceFactory;
    std::map<std::string, DeviceConfig> deviceConfigs;
    test::LogCheck logCheck;
};
}  // namespace fixture
using fixture::WatchdogImpl_UT;
using Watchdog = tests::watchdog::WatchdogImplTest;

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgInit_FailsIfMemoryAllocationfailed`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup deviceFactory with: `Config_mid_values`_                        None
///     2     | Call init(...)                                                      Fails with std::bad_alloc
///           | - Inject Error: Cause std::bad_alloc exception for reserve()        and return False
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgInit_FailsIfMemoryAllocationfailed)
{
    std::vector<DeviceConfig> configurations{deviceConfigs.find("Config_mid_values")->second};
    std::unique_ptr<MockDeviceConfigFactory> deviceFactory{std::make_unique<MockDeviceConfigFactory>()};
    EXPECT_CALL(*deviceFactory, getDeviceConfigurations).WillRepeatedly(Return(configurations));
    std::unique_ptr<Watchdog> watchdog = std::make_unique<Watchdog>();

    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = configurations.size() * sizeof(DeviceConfig);
    ASSERT_FALSE(watchdog->init(defaultCycleTime, *deviceFactory));
    s_mockNewfailNewOperation = false;
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgInit_FailsIfNotInIdleState`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup initialized watchdog with: `Config_mid_values`_                 init() was True
///     2     | Call enable() and expect valid DeviceIf calls                       Success: Return True
///           | - open(): fileName
///           | - ioctl(): WDIOC_GETTIMEOUT
///           | - ioctl(): WDIOC_GETTIMELEFT
///           | - ioctl(): WDIOC_SETTIMEOUT timeoutMax in ms (QNX) in sec (Linux)
///           | - ioctl(): WDIOC_SETOPTIONS WDIOS_ENABLECARD
///     3     | Call init(...) again                                                Fails: Return False
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgInit_FailsIfNotInIdleState)
{
    auto watchdog = makeInitializedWatchdog("Config_mid_values");
    expectEnableDeviceIfCalls("Config_mid_values");
    ASSERT_TRUE(watchdog->enable());
    ASSERT_FALSE(watchdog->init(defaultCycleTime, *deviceFactory));
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgInit_FailsIfFactoryReturnsError`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup deviceFactory with: Error                                       None
///     2     | Call init(...)                                                      Fails: Return False
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgInit_FailsIfFactoryReturnsError)
{
    std::unique_ptr<MockDeviceConfigFactory> deviceFactory{std::make_unique<MockDeviceConfigFactory>()};
    EXPECT_CALL(*deviceFactory, getDeviceConfigurations).WillOnce(Return(ara::core::nullopt));
    Watchdog watchdog;

    ASSERT_FALSE(watchdog.init(defaultCycleTime, *deviceFactory));
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgInit_FailsWatchdogTimeoutSmallerThenCycleTime`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup deviceFactory with: `Config_mid_values`_                        None
///     2     | Call init() with:                                                   Fails: Return False
///           | - cycleTime = `Config_mid_values`_ timeoutMax + 1ms
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgInit_FailsWatchdogTimeoutSmallerThenCycleTime)
{
    auto timeoutMax = deviceConfigs.find("Config_mid_values")->second.timeoutMax;
    const std::int64_t cycleTime = (timeoutMax + 1) * 1000000 /*ns per ms*/;
    auto watchdog = makeWatchdog("Config_mid_values");

    ASSERT_FALSE(watchdog->init(cycleTime, *deviceFactory));
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgInit_FailsIfTimeoutIsTooLarge`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup deviceFactory with: `Config_timeout_too_high`_                  None
///     2     | Call init(...)                                                      Fails: Return False
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgInit_FailsIfTimeoutIsTooLarge)
{
    auto watchdog = makeWatchdog("Config_timeout_too_high");
    ASSERT_FALSE(watchdog->init(defaultCycleTime, *deviceFactory));
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgInit_FailsIfTimeoutIsTooSmall`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup deviceFactory with: `Config_timeout_too_low`_                   None
///     2     | Call init(...)                                                      Fails: Return False
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgInit_FailsIfTimeoutIsTooSmall)
{
    auto watchdog = makeWatchdog("Config_timeout_too_low");
    ASSERT_FALSE(watchdog->init(defaultCycleTime, *deviceFactory));
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgInit_FailsIfTimeoutResolutionIsWrong` (Linux only)
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup deviceFactory with: `Config_timeout_sub_sec`_                   None
///     2     | Call init(...)                                                      Fails: Return False
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
#ifndef __QNXNTO__
TEST_F(WatchdogImpl_UT, WdgInit_FailsIfTimeoutResolutionIsWrong)
{
    // Linux timeout is only a resolution of seconds
    auto watchdog = makeWatchdog("Config_timeout_sub_sec");
    ASSERT_FALSE(watchdog->init(defaultCycleTime, *deviceFactory));
}
#endif

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgInit_FailsIfSameDeviceAlreadyConfigured`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup deviceFactory with:                                           None
///           | - `Config_mid_values`_
///           | - `Config_mid_values`_
///     2     | Call init(...)                                                      Fails: Return False
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgInit_FailsIfSameDeviceAlreadyConfigured)
{
    auto watchdog = makeWatchdog("Config_mid_values", "Config_mid_values");
    ASSERT_FALSE(watchdog->init(defaultCycleTime, *deviceFactory));
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgInit_SucceedsWithValidDeviceConfiguration`
///
/// Tests: :need:`SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
/// |         | Setup deviceFactory with:                                           None
/// | RUN 0   | - `Config_min_values`_
/// | RUN 1   | - `Config_mid_values`_
/// | RUN 2   | - `Config_max_values`_
/// All RUNS  | Call init(...)                                                      Success: Return True
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
class WatchdogImpl_UT_paramConfigName : public ::testing::WithParamInterface<std::string>, public WatchdogImpl_UT
{
};

TEST_P(WatchdogImpl_UT_paramConfigName, WdgInit_SucceedsWithValidDeviceConfiguration)
{
    auto watchdog = makeWatchdog(GetParam());
    ASSERT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));
}

INSTANTIATE_TEST_SUITE_P(Boundary, WatchdogImpl_UT_paramConfigName,
                         testing::Values("Config_min_values", "Config_mid_values", "Config_max_values"),
                         [](const ::testing::TestParamInfo<WatchdogImpl_UT_paramConfigName::ParamType>& info) {
                             const std::string name = info.param;
                             return name;
                         });

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgInit_SucceedsWithMultipleDifferentValidDeviceConfiguration`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup deviceFactory with:                                           None
///           | - `Config_min_values`_
///           | - `Config_mid_values`_
///           | - `Config_max_values`_
///     2     | Call init(...)                                                      Success: Return True
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgInit_SucceedsWithMultipleDifferentValidDeviceConfiguration)
{
    auto watchdog = makeWatchdog("Config_min_values", "Config_mid_values", "Config_max_values");
    ASSERT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgEnable_SucceedsIfNoDeviceConfigured`
///
/// Tests: :need:`SWS_SAF_SUPPORT_NO_WATCHDOG_00010`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup deviceFactory with: No device config                          None
///     2     | Call init(...)                                                      Success: Return True
///     3     | Call enable()                                                       Success: Return True
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgEnable_SucceedsIfNoDeviceConfigured)
{
    auto watchdog = makeWatchdog();
    ASSERT_TRUE(watchdog->init(defaultCycleTime, *deviceFactory));
    ASSERT_TRUE(watchdog->enable());
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgEnable_FailsIfNotInIdleState`
///
/// Tests:
///
///    - :need:`SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018`
///    - :need:`SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_LINUX_00043`
///    - :need:`SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_QNX_00044`
///    - :need:`SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009`
///    - :need:`SWS_SAF_PHM_SUPPORT_TIMEOUT_WATCHDOG_00011`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup initialized watchdog with: `Config_mid_values`_                 init() was True
///     2     | Call enable() and expect valid DeviceIf calls:                      Success: Return True
///           | - open(): fileName
///           | - ioctl(): WDIOC_GETTIMEOUT
///           | - ioctl(): WDIOC_GETTIMELEFT
///           | - ioctl(): WDIOC_SETTIMEOUT timeoutMax in ms (QNX) in sec (Linux)
///           | - ioctl(): WDIOC_SETOPTIONS WDIOS_ENABLECARD
///     3     Call enable() again                                                   Fails: Return False
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfNotInIdleState)
{
    auto watchdog = makeInitializedWatchdog("Config_mid_values");
    expectEnableDeviceIfCalls("Config_mid_values");
    ASSERT_TRUE(watchdog->enable());

    ASSERT_FALSE(watchdog->enable());
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgEnable_FailsIfNotAllWatchdogsCouldBeEnabled`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup initialized watchdog with:                                    init() was True
///           | - `Config_mid_values`_
///           | - `Config_max_values`_
///     2     | Call enable() and fault injection for DeviceIf calls:               Fails: Return False
///           | - open(): first call succeeds, second call fails
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfNotAllWatchdogsCouldBeEnabled)
{
    auto watchdog = makeInitializedWatchdog("Config_mid_values", "Config_max_values");
    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(2).WillOnce(Return(0)).WillOnce(testing::Return(-1));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(AnyNumber());
    ASSERT_FALSE(watchdog->enable());
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgEnable_DoesNotSetConfiguredTimeoutValue_WhenTimeoutAlreadyCorrect`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup initialized watchdog with: `Config_mid_values`_                 init() was True
///     2     | Call enable() and expect valid DeviceIf calls:                      Success: Return True
///           | - open(): fileName
///           | - ioctl(): WDIOC_GETTIMEOUT timeout matches configured timeoutMax
///           | - ioctl(): WDIOC_SETOPTIONS WDIOS_ENABLECARD
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgEnable_DoesNotSetConfiguredTimeoutValue_WhenTimeoutAlreadyCorrect)
{
    auto timeoutMax = deviceConfigs.find("Config_mid_values")->second.timeoutMax;
    auto watchdog = makeInitializedWatchdog("Config_mid_values");

    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(1);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETOPTIONS, testing::Pointee(WDIOS_ENABLECARD)))
        .Times(1)
        .WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMEOUT, _))
        .Times(1)
        .WillOnce(Invoke([&](std::int32_t, std::int32_t, std::int32_t* timeout) {
    // Devices timeout is already the correct timeout
#ifdef __QNXNTO__
            *timeout = timeoutMax;
#else
            *timeout = timeoutMax / 1000 /*ms per sec*/;
#endif
            return 0;
        }));
    // no need to get timeleft explicitly, provided timeout is already same as configured timeout
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMELEFT, _)).Times(0);
    // no need to set timeout explicitly, timeout is already correct
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETTIMEOUT, _)).Times(0);
    ASSERT_TRUE(watchdog->enable());
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgEnable_FailsIfGetTimeoutFails`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup initialized watchdog with: `Config_mid_values`_                 init() was True
///     2     | Call enable() and fault injection for DeviceIf calls:               Fails: Return False
///           | - ioctl(): WDIOC_GETTIMEOUT fails
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfGetTimeoutFails)
{
    auto watchdog = makeInitializedWatchdog("Config_mid_values");

    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(1);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMEOUT, _)).Times(1).WillOnce(Return(-1));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMELEFT, _)).Times(0);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETTIMEOUT, _)).Times(0);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETOPTIONS, _)).Times(0);
    ASSERT_FALSE(watchdog->enable());
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgEnable_FailsIfGetRemainingTimeLeftFails`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup initialized watchdog with: `Config_mid_values`_                 init() was True
///     2     | Call enable() and fault injection for DeviceIf calls:               Fails: Return False
///           | - ioctl(): WDIOC_GETTIMELEFT fails
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfGetRemainingTimeLeftFails)
{
    auto watchdog = makeInitializedWatchdog("Config_mid_values");

    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(1);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMELEFT, _)).Times(1).WillOnce(Return(-1));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETTIMEOUT, _)).Times(0);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETOPTIONS, _)).Times(0);
    ASSERT_FALSE(watchdog->enable());
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgEnable_FailsIfSetTimeoutFails`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup initialized watchdog with: `Config_mid_values`_                 init() was True
///     2     | Call enable() and fault injection for DeviceIf calls:               Fails: Return False
///           | - ioctl(): WDIOC_SETTIMEOUT fails
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfSetTimeoutFails)
{
    auto watchdog = makeInitializedWatchdog("Config_mid_values");

    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(1);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMELEFT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETTIMEOUT, _)).Times(1).WillOnce(Return(-1));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETOPTIONS, _)).Times(0);
    ASSERT_FALSE(watchdog->enable());
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgEnable_FailsIfTimeoutValueIsAltered`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup initialized watchdog with: `Config_mid_values`_                 init() was True
///     2     | Call enable() and fault injection for DeviceIf calls:               Fails: Return False
///           | - ioctl(): WDIOC_SETTIMEOUT modifies timeout value
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfTimeoutValueIsAltered)
{
    auto timeoutMax = deviceConfigs.find("Config_mid_values")->second.timeoutMax;
    auto watchdog = makeInitializedWatchdog("Config_mid_values");

    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(1);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMELEFT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETTIMEOUT, _))
        .Times(1)
        .WillOnce(Invoke([&](std::int32_t, std::int32_t, std::int32_t* option) {
            // modify timeout value
            *option = timeoutMax + 100;
            return 0;
        }));
    ASSERT_FALSE(watchdog->enable());
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgEnable_FailsIfEnablecardFails`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup initialized watchdog with: `Config_mid_values`_                 init() was True
///     2     | Call enable() and fault injection for DeviceIf calls:               Fails: Return False
///           | - ioctl(): WDIOC_SETOPTIONS WDIOS_ENABLECARD fails
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgEnable_FailsIfEnablecardFails)
{
    auto watchdog = makeInitializedWatchdog("Config_mid_values");

    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(1);
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_GETTIMELEFT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETTIMEOUT, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETOPTIONS, testing::Pointee(WDIOS_ENABLECARD)))
        .Times(1)
        .WillOnce(Return(-1));

    ASSERT_FALSE(watchdog->enable());
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgEnable_FailsForMultipleDevices`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup initialized watchdog with:                                    init() was True
///           | - `Config_min_values`_
///           | - `Config_max_values`_
///     2     | Call enable() and fault injection for DeviceIf calls:               Fails: Return False
///           | - open(): fails for all devices
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgEnable_FailsForMultipleDevices)
{
    auto watchdog = makeInitializedWatchdog("Config_min_values", "Config_max_values");

    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(2).WillRepeatedly(Return(-1));

    ASSERT_FALSE(watchdog->enable());
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgEnable_EnablesMultipleDevices`
///
/// Tests:
///
///    - :need:`SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018`
///    - :need:`SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_LINUX_00043`
///    - :need:`SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_QNX_00044`
///    - :need:`SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009`
///    - :need:`SWS_SAF_PHM_SUPPORT_TIMEOUT_WATCHDOG_00011`
///    - :need:`SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016`
///    - :need:`SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_QNX_00021`
///    - :need:`SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_LINUX_00021`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup initialized watchdog with:                                    | init() was True
///           | - `Config_min_values`_                                              |
///           | - `Config_mid_values`_                                              |
///           | - `Config_max_values`_                                              |
///     2     | Call enable() and expect valid DeviceIf calls for all 3 devices:    | Success: Return True
///           | - open(): fileName                                                  | Expect log message for
///           | - ioctl(): WDIOC_GETTIMEOUT                                         | 1sec remaining time
///           | - ioctl(): WDIOC_GETTIMELEFT 1sec                                   |
///           | - ioctl(): WDIOC_SETTIMEOUT timeoutMax in ms (QNX) in sec (Linux)   |
///           | - ioctl(): WDIOC_SETOPTIONS WDIOS_ENABLECARD                        |
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgEnable_EnablesMultipleDevices)
{
    auto watchdog = makeInitializedWatchdog("Config_min_values", "Config_mid_values", "Config_max_values");
    expectEnableDeviceIfCalls("Config_min_values", "Config_mid_values", "Config_max_values");

    logCheck.capture();
    ASSERT_TRUE(watchdog->enable());
    logCheck.expectLogs(__LINE__,
                        {{"INFO", "Remaining time for watchdog ( /dev/watchdog_min_values ) is 1000 ms"},
                         {"INFO", "Remaining time for watchdog ( /dev/watchdog_mid_values ) is 1000 ms"},
                         {"INFO", "Remaining time for watchdog ( /dev/watchdog_max_values ) is 1000 ms"}},
                        true);
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgServiceWatchdog_OnlyServicesActivatedWatchdogs`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup initialized watchdog with:                                    init() was True
///           | - `Config_min_values`_
///           | - `Config_mid_values`_
///     2     | Call enable() and fault injection for DeviceIf calls:               Fails: Return False
///           | - open(): first call succeeds, second call fails
///     3     | Call serviceWatchdog() and expect valid DeviceIf calls:             Success: Return True
///           | - ioctl(): WDIOC_KEEPALIVE for first device
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgServiceWatchdog_OnlyServicesActivatedWatchdogs)
{
    auto watchdog = makeInitializedWatchdog("Config_min_values", "Config_mid_values");

    // Second watchdog enablement fails
    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(2).WillOnce(Return(1)).WillOnce(Return(-1));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(4).WillRepeatedly(Return(0));
    EXPECT_FALSE(watchdog->enable());

    // Only one watchdog is serviced
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(1, WDIOC_KEEPALIVE, _)).Times(1).WillOnce(Return(0));
    watchdog->serviceWatchdog();
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgServiceWatchdog_NotInActivatedState`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup initialized watchdog with: No device                            init() was True
///     2     Call serviceWatchdog()                                                No DeviceIf calls
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgServiceWatchdog_NotInActivatedState)
{
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(0);
    auto watchdog = makeWatchdog();
    watchdog->serviceWatchdog();
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgServiceWatchdog_NoDevice`
///
/// Tests: :need:`SWS_SAF_SUPPORT_NO_WATCHDOG_00010`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup activated watchdog with: No device                              init(), enable() was True
///     2     Call serviceWatchdog()                                                No DeviceIf calls
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgServiceWatchdog_NoDevice)
{
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(0);
    auto watchdog = makeEnabledWatchdog();
    watchdog->serviceWatchdog();
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgServiceWatchdog_OneDevice`
///
/// Tests :need:`SWS_SAF_PHM_SUPPORT_TIMEOUT_WATCHDOG_00011`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup activated watchdog with: `Config_mid_values`_                   init(), enable() was True
///     2     Call serviceWatchdog()                                                1 DeviceIf ioctl() call
///                                                                                 WDIOC_KEEPALIVE
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgServiceWatchdog_OneDevice)
{
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_KEEPALIVE, _)).Times(1).WillRepeatedly(Return(0));
    auto watchdog = makeEnabledWatchdog("Config_mid_values");
    watchdog->serviceWatchdog();
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgServiceWatchdog_NotifiesEveryWatchdogDevice`
///
/// Tests
///
///    - :need:`SWS_SAF_PHM_SUPPORT_TIMEOUT_WATCHDOG_00011`
///    - :need:`SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup activated watchdog with:                                      init(), enable() was True
///           | - `Config_mid_values`_
///           | - `Config_max_values`_
///     2     Call serviceWatchdog()                                                2 DeviceIf ioctl() call
///                                                                                 WDIOC_KEEPALIVE
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgServiceWatchdog_NotifiesEveryWatchdogDevice)
{
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_KEEPALIVE, _)).Times(2).WillRepeatedly(Return(0));
    auto watchdog = makeEnabledWatchdog("Config_mid_values", "Config_max_values");
    watchdog->serviceWatchdog();
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgFireWatchdogReaction_FailsIfNotInActivatedState`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup initialzed watchdog with: No device                             init() was True
///     2     Call fireWatchdogReaction() (watchdog in idle state)                  No DeviceIf calls
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgFireWatchdogReaction_FailsIfNotInActivatedState)
{
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(0);
    auto watchdog = makeInitializedWatchdog();
    watchdog->fireWatchdogReaction();
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgFireWatchdogReaction_OneDevice`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup activated watchdog with: `Config_mid_values`_                   init(), enable() was True
///     3     Call fireWatchdogReaction()                                           1 DeviceIf ioctl() call
///                                                                                 WDIOC_SETTIMEOUT 0
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgFireWatchdogReaction_OneDevice)
{
    auto watchdog = makeEnabledWatchdog("Config_mid_values");
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETTIMEOUT, testing::Pointee(0))).Times(1).WillRepeatedly(Return(0));
    EXPECT_CALL(*watchdog, waitForever).Times(1);
    watchdog->fireWatchdogReaction();
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgFireWatchdogReaction_FiresEveryDevice`
///
/// Tests: :need:`SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup activated watchdog with:                                      init(), enable() was True
///           | - `Config_mid_values`_
///           | - `Config_min_values`_
///     3     Call fireWatchdogReaction()                                           2 DeviceIf ioctl() call
///                                                                                 WDIOC_SETTIMEOUT 0
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgFireWatchdogReaction_FiresEveryDevice)
{
    auto watchdog = makeEnabledWatchdog("Config_mid_values", "Config_min_values");
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETTIMEOUT, testing::Pointee(0))).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(*watchdog, waitForever).Times(1);
    watchdog->fireWatchdogReaction();
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgFireWatchdogReaction_OnlyFiresActivatedWatchdogs`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup initialized watchdog with:                                    init(), was True
///           | - `Config_mid_values`_
///           | - `Config_min_values`_
///     2     Call enable() with fault injection for Config_min_values open() call  Fails: Return False
///     3     Call fireWatchdogReaction()                                           1 DeviceIf ioctl() call
///                                                                                 WDIOC_SETTIMEOUT 0
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgFireWatchdogReaction_OnlyFiresActivatedWatchdogs)
{
    auto watchdog = makeInitializedWatchdog("Config_mid_values", "Config_min_values");

    // Second watchdog enablement fails
    EXPECT_CALL(*s_mockDeviceIf_p, open).Times(2).WillOnce(Return(defaultFd)).WillOnce(Return(-1));
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(4).WillRepeatedly(Return(0));
    EXPECT_FALSE(watchdog->enable());

    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETTIMEOUT, testing::Pointee(0))).Times(1).WillRepeatedly(Return(0));
    EXPECT_CALL(*watchdog, waitForever).Times(1);

    logCheck.capture();
    watchdog->fireWatchdogReaction();
    logCheck.expectLogs(__LINE__, {{"FATAL", "RESET for watchdog /dev/watchdog_mid_values"}});
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgDisable_FailsIfNotInActivatedState`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     Setup initialized watchdog with: No device                            init() was True
///     2     Call disable()                                                        No DeviceIf calls
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgDisable_FailsIfNotInActivatedState)
{
    auto watchdog = makeWatchdog("Config_mid_values");
    EXPECT_CALL(*s_mockDeviceIf_p, ioctl).Times(0);
    watchdog->disable();
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgDisable_DisablesOneDevice`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup activated watchdog with:                                      init(), enable() was True
///           | - `Config_mid_values`_ (needsMagicClose false)
///     2     Call disable()                                                        | DeviceIf calls
///                                                                                 | - ioctl(): (once)
///                                                                                 |   - WDIOC_SETOPTIONS
///                                                                                 |   - WDIOS_DISABLECARD
///                                                                                 | - close(): (twice)
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgDisable_DisablesOneDevice)
{
    auto watchdog = makeEnabledWatchdog("Config_mid_values");

    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETOPTIONS, testing::Pointee(WDIOS_DISABLECARD)))
        .Times(1)
        .WillRepeatedly(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, close(_)).Times(1).WillRepeatedly(Return(0));

    watchdog->disable();
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgDisable_DisablesEachWatchdogDevice`
///
/// Tests:
///
///    - :need:`SWS_SAF_WATCHDOG_DISABLE_DEVICE_00045`
///    - :need:`SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015`
///    - :need:`SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup activated watchdog with:                                      init(), enable() was True
///           | - `Config_min_values`_ (canBeDeactivated false)
///           | - `Config_mid_values`_ (needsMagicClose false)
///           | - `Config_max_values`_ (needsMagicClose true)
///     2     Call disable()                                                        | DeviceIf calls
///                                                                                 | - ioctl(): (twice)
///                                                                                 |   - WDIOC_SETOPTIONS
///                                                                                 |   - WDIOS_DISABLECARD
///                                                                                 | - write(): "V" (once)
///                                                                                 | - close(): (twice)
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgDisable_DisablesEachWatchdogDevice)
{
    auto watchdog = makeEnabledWatchdog("Config_min_values", "Config_mid_values", "Config_max_values");

    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETOPTIONS, testing::Pointee(WDIOS_DISABLECARD)))
        .Times(2)
        .WillRepeatedly(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, write(_, kMagicCloseChar, _)).Times(1).WillRepeatedly(Return(0));
    EXPECT_CALL(*s_mockDeviceIf_p, close(_)).Times(2).WillRepeatedly(Return(0));

    watchdog->disable();
}

/// @page WatchdogImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// Test case: _`WdgDisable_IgnoresDevicesThatCannotBeDisabled`
///
/// Tests:
///
///    - :need:`SWS_SAF_WATCHDOG_DISABLE_DEVICE_00045`
///    - :need:`SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_NO_WAY_OUT_00014`
///    - :need:`SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== =========================
///     1     | Setup activated watchdog with: `Config_min_values`_                 init(), enable() was True
///           | - canBeDeactivated: false
///     2     Call disable()                                                        | No DeviceIf calls:
///                                                                                 | - ioctl()
///                                                                                 | - write()
///                                                                                 | - close()
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(WatchdogImpl_UT, WdgDisable_IgnoresDevicesThatCannotBeDisabled)
{
    auto watchdog = makeEnabledWatchdog("Config_min_values");

    EXPECT_CALL(*s_mockDeviceIf_p, ioctl(_, WDIOC_SETOPTIONS, _)).Times(0);
    EXPECT_CALL(*s_mockDeviceIf_p, write(_, _, _)).Times(0);
    EXPECT_CALL(*s_mockDeviceIf_p, close(_)).Times(0);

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

    delete bosch::vrte::saf::watchdog::s_mockDeviceIf_p;
    return testresult;
}
