//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023-2024, ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file      MachineConfigFactory_UT.cpp
/// @brief     This unit test case is to verify the MachineConfigFactory class implementation.
//=============================================================================

#include "MockPhmCoreFlatBuffer.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "bosch/vrte/saf/factory/MachineConfigFactory.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "mock_flatcfg.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::Eq;
using ::testing::IsEmpty;
using ::testing::Return;
using ::testing::SizeIs;

/// @brief The PHMCOREEcuCfg pointer that will be returned by GetPHMCOREEcuCfg()
PHMCOREFlatBuffer::PHMCOREEcuCfg* PHMCOREFlatBuffer::s_mockValidPhmCoreEcuCfg;
// Temporary storage of objects so we can return pointers to those objects in tests
PHMCOREFlatBuffer::PhmConfig tempStoragePhmConfig{};
ara::core::Vector<PHMCOREFlatBuffer::Watchdog> tempStorageWatchdog{};
PHMCOREFlatBuffer::FlatBufferVector<PHMCOREFlatBuffer::Watchdog*> tempStorageWatchdogPtr;
PHMCOREFlatBuffer::FlatBufferVector<PHMCOREFlatBuffer::PhmConfig*> tempStoragePhmConfigPtr;

namespace tests
{
namespace unittests
{

// clang-format off
/// @brief Unit Test of MachineConfigFactory class
///
/// @page MachineConfigFactoryUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MachineConfigFactory_UT
///      :id: TS_UT_FACTORY-MACHINECONFIGFACTORY
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_FACTORY,
///         DD_OPTIONAL_MACHINE_CONFIGURATION
///      :tags:
///         test_equi_class,
///         test_req_based,
///         test_boundary,
///         test_interface,
///         test_fault_inj,
///         test_SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002,
///         test_SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027,
///         test_SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028,
///         test_SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029,
///         test_SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030,
///         test_SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031,
///         test_SWS_SAF_SUPPORT_NO_WATCHDOG_00010,
///         test_SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016,
///         test_SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_LINUX_00043,
///         test_SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_QNX_00044,
///         test_SWS_SAF_WATCHDOG_DISABLE_DEVICE_00045,
///         test_SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009
///
///      **Test Scope**
///
///          This unit test case is to verify functional behavior of MachineConfigFactory class.
///
///      **Test Design**
///
///          The flatbuffer API calls are mocked as well as the main generated classes (e.g. MockPHMCOREEcuCfg).
///          Generated types that are simple POD structs are not mocked for test readability.
///
///      **Test Method Rationales**
///
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///        | Method                        | Test Method     | Details                                    | Test case reference                                                       |
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///        | Constructor                   | Interface       | | Constructor is called with no arguments. | | All test cases                                                          |
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///        | init()                        | Equivalence,    | | - success                                | |                                                                         |
///        |                               | Interface,      | |   - no phmcore configuration             | | `InitSucceeds_WithEmptyPhmConfigAndNoWatchdog`_                         |
///        |                               | Fault Injection | |   - 1 phmcore configuration              | |                                                                         |
///        |                               |                 | |     - phm config contains default        | | `InitSucceeds_WhenNoSwClusterFound`_                                    |
///        |                               |                 | |     - phm config partially configured    | | `Init_ParsesPhmConfig_SomeValuesNotDefined_UseDefaultValues`_           |
///        |                               |                 | |     - phm config fully configured        | | `Init_ParsesPhmConfig_AllValuesDefinedInMachineConfig`_                 |
///        |                               |                 | |     - 0 watchdog configured              | | `Init_LogsWarning_WhenNoWatchdogConfigured`_                            |
///        |                               |                 | |     - 1 watchdog configured              | |                                                                         |
///        |                               |                 | |       - shutdown and magic close disabled| | `Init_ParsesSingleWatchdogDeviceConfig_DefaultValuesForOptionalFields`_ |
///        |                               |                 | |       - shutdown and magic close enabled | | `Init_ParsesSingleWatchdogDeviceConfig`_                                |
///        |                               |                 | |     - multiple watchdogs configured      | |                                                                         |
///        |                               |                 | |       - shutdown and magic close disabled| | `Init_ParsesMultipleWatchdogDeviceConfigs_TimeOutMax_MagicClose`_       |
///        |                               |                 | |       - shutdown and magic close enabled | | `Init_ParsesMultipleWatchdogDeviceConfigs_TimeOutMax_MagicClose`_       |
///        |                               |                 | | - failure                                | |                                                                         |
///        |                               |                 | |   - pass through of exception            | | `VerifyExceptionSpecifier_Init`_                                        |
///        |                               |                 | |   - multiple phmcore configs             | | `InitFails_WhenMultipleSwClustersFound`_                                |
///        |                               |                 | |   - loading flatcfg file                 | | `InitFails_WhenLoad_ReturnsErrorOrNullptr`_                             |
///        |                               |                 | |   - phmcore flatbuffer empty             | | `InitFails_WhenGetPHMCOREEcuCfg_ReturnsNullptr`_                        |
///        |                               |                 | |   - invalid software cluster             | | `InitFails_WhenGetSwClusterList_ReturnsError`_                          |
///        |                               |                 | |   - invalid machine config               | | `InitFails_WhenLoad_ReturnsErrorOrNullptr`_                             |
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///        | getDeviceConfigurations()     | Equivalence,    | | - 0 watchdog configured                  | | `Init_LogsWarning_WhenNoWatchdogConfigured`_                            |
///        |                               | Boundary,       | |   - 1 watchdog configured                | |                                                                         |
///        |                               | Interface       | |     - shutdown and magic close disabled  | | `Init_ParsesSingleWatchdogDeviceConfig_DefaultValuesForOptionalFields`_ |
///        |                               |                 | |     - shutdown and magic close enabled   | | `Init_ParsesSingleWatchdogDeviceConfig`_                                |
///        |                               |                 | |   - multiple watchdogs configured        | |                                                                         |
///        |                               |                 | |     - shutdown and magic close disabled  | | `Init_ParsesMultipleWatchdogDeviceConfigs_TimeOutMax_MagicClose`_       |
///        |                               |                 | |     - shutdown and magic close enabled   | | `Init_ParsesMultipleWatchdogDeviceConfigs_TimeOutMax_MagicClose`_       |
///        |                               |                 | |   - Watchdog timeoutmax 1                | | `Init_ParsesMultipleWatchdogDeviceConfigs_TimeOutMax_MagicClose`_       |
///        |                               |                 | |   - Watchdog timeoutmax 65535            | | `Init_ParsesMultipleWatchdogDeviceConfigs_TimeOutMax_MagicClose`_       |
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///        | getCycleTimeInNs()            | Equivalence,    | | - Configured Value                       | | `Init_ParsesPhmConfig_AllValuesDefinedInMachineConfig`_                 |
///        |                               | Interface       | | - Default value                          | | `Init_ParsesPhmConfig_SomeValuesNotDefined_UseDefaultValues`_           |
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///        | isPhmShutdownEnabled()        | Equivalence,    | | - Configured Value                       | | `Init_ParsesPhmConfig_AllValuesDefinedInMachineConfig`_                 |
///        |                               | Interface       | | - Default value                          | | `Init_ParsesPhmConfig_SomeValuesNotDefined_UseDefaultValues`_           |
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///        | getSupervisionBufferConfig()  | Equivalence,    | | - Default value                          | | `Init_ReturnsDefaultValues_WhenNoMachineConfigProvided`_                |
///        |                               | Boundary,       | |                                          | | `InitSucceeds_WithEmptyPhmConfigAndNoWatchdog`_                         |
///        |                               | Interface       | |                                          | | `Init_LogsWarning_WhenNonDefaultSupervisedEntitySizeConfigured`_        |
///        |                               |                 | |                                          | | `Init_LogsNoWarning_WhenDefaultSupervisedEntitySizeConfigured`_         |
///        |                               |                 +--------------------------------------------+---------------------------------------------------------------------------+
///        |                               |                 | | - Min SupervisionBufferConfig (1)        | | `Init_ParsesPhmConfig_MinBufferSizeInMachineConfig`_                    |
///        |                               |                 +--------------------------------------------+---------------------------------------------------------------------------+
///        |                               |                 | | - Configured Value (Mid values)          | | `Init_ParsesPhmConfig_AllValuesDefinedInMachineConfig`_                 |
///        |                               |                 | |                                          | | `Init_LogsMachineConfigurationValues`_                                  |
///        |                               |                 +--------------------------------------------+---------------------------------------------------------------------------+
///        |                               |                 | | - Max SupervisionBufferConfig (65535)    | | `Init_ParsesPhmConfig_MaxBufferSizeInMachineConfig`_                    |
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///
///      Equivalence classes for interface have been tested in the following test cases:
///
///      **Test cases**
///
///      .. doxygenpage:: MachineConfigFactoryUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

namespace fixture
{

class MachineConfigFactory_UT : public ::testing::Test
{
public:
    MachineConfigFactory_UT()
    {
    }

    void SetUp() override
    {
        mockFlatCfgPtr = new MockFlatCfg();
        // Can be overwritten in tests to nullptr to make GetPHMCOREEcuCfg return a nullptr
        // see phmcore_flatcfg_generated.h
        PHMCOREFlatBuffer::s_mockValidPhmCoreEcuCfg = new PHMCOREFlatBuffer::PHMCOREEcuCfg();
    }

    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMCOREFlatBuffer::s_mockValidPhmCoreEcuCfg));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(mockFlatCfgPtr));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMCOREFlatBuffer::s_mockPHMCOREEcuCfg_p));

        delete mockFlatCfgPtr;
        delete PHMCOREFlatBuffer::s_mockValidPhmCoreEcuCfg;
    }

    test::LogCheck logCheck;
    factory::MachineConfigFactory machineConfigFactory;
};

}  // namespace fixture
using namespace fixture;

namespace
{

/// @brief Setup expectations for loading a phmcore SWCL file
/// @param [in] swClusters The list of software clusters that are found for phmcore
/// @note More than 1 found SWCL for phmcore will lead to an error
void expectSwClusterLoad(ara::core::Vector<ara::core::String> swClusters = {"Swcl1"})
{
    ara::core::Result<std::shared_ptr<void>> result(std::make_shared<int>(0));
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(swClusters));
    if (swClusters.size() == 1)
    {
        EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String(swClusters[0]))).WillOnce(Return(result));
    }
}

// Convenience Constant for "No PHM Config is part of the machine config"
ara::core::Optional<PHMCOREFlatBuffer::PhmConfig> noPhmConfig{ara::core::nullopt};
// Convenience Constant for "No Watchdog is configured as part of the machine config"
ara::core::Vector<PHMCOREFlatBuffer::Watchdog> noWatchdogs{};

/// @brief Setup the content of the machine configuration
/// @param [in] phmConfig  The content of the PhmConfig part of the machine configuration.
/// If ara::core::nullopt is provided, then no PhmConfig will be part of the machine config.
/// @param [in] watchdogs The watchdog device configurations that are part of the machine configuration
void setupMachineConfig(ara::core::Optional<PHMCOREFlatBuffer::PhmConfig> phmConfig = noPhmConfig,
                        ara::core::Vector<PHMCOREFlatBuffer::Watchdog> watchdogs = {})
{
    expectSwClusterLoad({"Swcl1"});

    // Since the flatbuffer API returns vectors of pointers, we need to store the actual objects in a temporary storage
    // that outlives this method call so that the pointers remain valid after returning from this method.
    tempStoragePhmConfigPtr.clear();
    if (phmConfig.has_value())
    {
        tempStoragePhmConfig = *phmConfig;
        tempStoragePhmConfigPtr.push_back(&tempStoragePhmConfig);
    }

    tempStorageWatchdog.clear();
    tempStorageWatchdog.reserve(watchdogs.size());
    tempStorageWatchdogPtr.clear();
    tempStorageWatchdogPtr.reserve(watchdogs.size());
    for (auto& wdg : watchdogs)
    {
        tempStorageWatchdog.push_back(std::move(wdg));
        tempStorageWatchdogPtr.push_back(&tempStorageWatchdog.back());
    }
    EXPECT_CALL(*PHMCOREFlatBuffer::s_mockPHMCOREEcuCfg_p, config).WillRepeatedly(Return(&tempStoragePhmConfigPtr));
    EXPECT_CALL(*PHMCOREFlatBuffer::s_mockPHMCOREEcuCfg_p, watchdogs).WillRepeatedly(Return(&tempStorageWatchdogPtr));
}

}  // namespace

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`VerifyExceptionSpecifier_Init`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///    1      Check noexcept specification for init()                       false
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, VerifyExceptionSpecifier_Init)
{
    EXPECT_EQ(noexcept(machineConfigFactory.init()), false);
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`InitFails_WhenMultipleSwClustersFound`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///    1      | Construct and call init()                                   | returns failure (false)
///           | Fault injection: Multiple phmcore configurations            | Error log is obtained
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, InitFails_WhenMultipleSwClustersFound)
{
    ara::core::Vector<ara::core::String> multipleSwClusters{"swcl1", "swcl2"};
    expectSwClusterLoad(multipleSwClusters);

    logCheck.capture();
    ASSERT_FALSE(machineConfigFactory.init());
    logCheck.expectLogs(__LINE__, {{"ERROR", "Loading of PHM Machine Configuration failed",
                                    "Found 2 machine configurations, expected at most 1"}});
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`InitFails_WhenGetSwClusterList_ReturnsError`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///    1      Verify init() with the invalid software cluster               failure, Error log is obtained.
///           via getSwClusterList()                                        Note: Fault Injection
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, InitFails_WhenGetSwClusterList_ReturnsError)
{
    // 1
    ara::core::Result<ara::core::Vector<ara::core::String>> result{
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromError(
            flatcfg::FlatCfgErrorCode::kInvalidSWCLName)};
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(result));

    logCheck.capture();
    ASSERT_FALSE(machineConfigFactory.init());
    logCheck.expectLogs(__LINE__, {{"ERROR", "Loading of PHM Machine Configuration failed"}});
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`InitSucceeds_WhenNoSwClusterFound`
///
/// ========= ============================================================= ======================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ======================================
///    1      | Invoke machine config init() with empty software cluster.   | The machine config is initialized
///           |                                                             | successfully.
/// ========= ============================================================= ======================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, InitSucceeds_WhenNoSwClusterFound)
{
    ara::core::Vector<ara::core::String> emptySwClusterList{};
    expectSwClusterLoad(emptySwClusterList);

    logCheck.capture();
    ASSERT_TRUE(machineConfigFactory.init());
    logCheck.expectLogs(__LINE__, {{"INFO", "No PHM Machine Configuration found. Using default configuration"}}, true);
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`InitFails_WhenLoad_ReturnsErrorOrNullptr`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///    1      verify init() with invalid machine config (error) via load()  failure, Error log is obtained
///    2      verify init() with invalid machine config (nullptr)           failure, Error log is obtained
///           via load()                                                    Note: Fault Injection
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, InitFails_WhenLoad_ReturnsErrorOrNullptr)
{
    // 1
    ara::core::Vector<ara::core::String> swClusters = {"Swcl1"};
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(swClusters));
    ara::core::Result<std::shared_ptr<void>> result{
        ara::core::Result<std::shared_ptr<void>>::FromError(flatcfg::FlatCfgErrorCode::kInvalidSWCLName)};

    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillOnce(Return(result));
    logCheck.capture();
    ASSERT_FALSE(machineConfigFactory.init());
    logCheck.expectLogs(__LINE__, {{"ERROR", "Loading of PHM Machine Configuration failed"}});

    // 2
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(swClusters));
    result = ara::core::Result<std::shared_ptr<void>>::FromValue(nullptr);

    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillOnce(Return(result));
    logCheck.capture();
    ASSERT_FALSE(machineConfigFactory.init());
    logCheck.expectLogs(__LINE__, {{"ERROR", "Loading of PHM Machine Configuration failed"}});
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`InitFails_WhenGetPHMCOREEcuCfg_ReturnsNullptr`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///    1      verify init() with invalid machine config (nullptr)           failure, Error log is obtained
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, InitFails_WhenGetPHMCOREEcuCfg_ReturnsNullptr)
{
    expectSwClusterLoad({"MySWCL"});
    // Pointer is returned by GetPHMCOREEcuCfg() API
    PHMCOREFlatBuffer::s_mockValidPhmCoreEcuCfg = nullptr;

    ASSERT_FALSE(machineConfigFactory.init());
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`InitSucceeds_WithEmptyPhmConfigAndNoWatchdog`
///
/// ========= =========================================================== ========================================
/// Test Step         Description                                               Expected Result
/// ========= =========================================================== ========================================
///    1      | Invoke machine config init() without Phm config and       | The specified configuration elements
///           | watchdog config.                                          | are loaded successfully.
///           | Default Config:                                           | (Warning log is obtained for watchdog)
///           | - bufferSizeAliveSupervision = 100U                       |
///           | - bufferSizeDeadlineSupervision = 100U                    |
///           | - bufferSizeLogicalSupervision = 100U                     |
///           | - bufferSizeLocalSupervision = 100U                       |
///           | - bufferSizeGlobalSupervision = 100U                      |
///           | - bufferSizeSupervisedEntity = 512U                       |
///           | - shutdownBool = false                                    |
///           | - watchdogConfigs = 0                                     |
/// ========= =========================================================== ========================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, InitSucceeds_WithEmptyPhmConfigAndNoWatchdog)
{
    setupMachineConfig(noPhmConfig, noWatchdogs);

    logCheck.capture();
    ASSERT_TRUE(machineConfigFactory.init());
    logCheck.expectLog(__LINE__, {"WARN", "No watchdog configured"}, true /*permissive*/);

    ASSERT_THAT(*machineConfigFactory.getDeviceConfigurations(), IsEmpty());
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(),
                Eq(factory::StaticConfig::k_phmDaemonDefaultShutdownEnabled));

    const auto bufferConfig = machineConfigFactory.getSupervisionBufferConfig();
    ASSERT_THAT(bufferConfig.bufferSizeAliveSupervision,
                Eq(factory::StaticConfig::k_DefaultAliveSupCheckpointBufferElements));
    ASSERT_THAT(bufferConfig.bufferSizeDeadlineSupervision,
                Eq(factory::StaticConfig::k_DefaultDeadlineSupCheckpointBufferElements));
    ASSERT_THAT(bufferConfig.bufferSizeLogicalSupervision,
                Eq(factory::StaticConfig::k_DefaultLogicalSupCheckpointBufferElements));
    ASSERT_THAT(bufferConfig.bufferSizeGlobalSupervision,
                Eq(factory::StaticConfig::k_DefaultGlobalSupStatusUpdateBufferElements));
    ASSERT_THAT(bufferConfig.bufferSizeLocalSupervision,
                Eq(factory::StaticConfig::k_DefaultLocalSupStatusUpdateBufferElements));
    ASSERT_THAT(bufferConfig.bufferSizeSupervisedEntity,
                Eq(factory::StaticConfig::k_DefaultSupervisedEntityBufferElements));
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`Init_ReturnsDefaultValues_WhenNoMachineConfigProvided`
///
/// ========= ============================================================= ======================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ======================================
///    1      | Invoke init() without machine config.                       The specified configuration elements
///           | Default Config:                                             are loaded successfully.
///           | - bufferSizeAliveSupervision = 100U
///           | - bufferSizeDeadlineSupervision = 100U
///           | - bufferSizeLogicalSupervision = 100U
///           | - bufferSizeLocalSupervision = 100U
///           | - bufferSizeGlobalSupervision = 100U
///           | - bufferSizeSupervisedEntity = 512U
///           | - shutdownBool = false
///           | - cycletime= 10ms
/// ========= ============================================================= ======================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, Init_ReturnsDefaultValues_WhenNoMachineConfigProvided)
{
    ara::core::Vector<ara::core::String> emptySwClusterList{};
    expectSwClusterLoad(emptySwClusterList);

    ASSERT_TRUE(machineConfigFactory.init());

    ASSERT_THAT(*machineConfigFactory.getDeviceConfigurations(), IsEmpty());
    ASSERT_THAT(machineConfigFactory.getCycleTimeInNs(), Eq(factory::StaticConfig::k_phmDaemonDefaultCycleTime));
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(),
                Eq(factory::StaticConfig::k_phmDaemonDefaultShutdownEnabled));
    const auto bufferConfig = machineConfigFactory.getSupervisionBufferConfig();
    ASSERT_THAT(bufferConfig.bufferSizeAliveSupervision,
                Eq(factory::StaticConfig::k_DefaultAliveSupCheckpointBufferElements));
    ASSERT_THAT(bufferConfig.bufferSizeDeadlineSupervision,
                Eq(factory::StaticConfig::k_DefaultDeadlineSupCheckpointBufferElements));
    ASSERT_THAT(bufferConfig.bufferSizeLogicalSupervision,
                Eq(factory::StaticConfig::k_DefaultLogicalSupCheckpointBufferElements));
    ASSERT_THAT(bufferConfig.bufferSizeGlobalSupervision,
                Eq(factory::StaticConfig::k_DefaultGlobalSupStatusUpdateBufferElements));
    ASSERT_THAT(bufferConfig.bufferSizeLocalSupervision,
                Eq(factory::StaticConfig::k_DefaultLocalSupStatusUpdateBufferElements));
    ASSERT_THAT(bufferConfig.bufferSizeSupervisedEntity,
                Eq(factory::StaticConfig::k_DefaultSupervisedEntityBufferElements));
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`Init_LogsWarning_WhenNoWatchdogConfigured`
/// | :need:`SWS_SAF_SUPPORT_NO_WATCHDOG_00010`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///    1      Verify init() without watchdog config                         Warning log is obtained
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, Init_LogsWarning_WhenNoWatchdogConfigured)
{
    ara::core::Vector<ara::core::String> emptySwClusterList{};
    expectSwClusterLoad(emptySwClusterList);

    logCheck.capture();
    ASSERT_TRUE(machineConfigFactory.init());
    logCheck.expectLog(__LINE__, {"WARN", "No watchdog configured"}, true /*permissive*/);

    ASSERT_THAT(*machineConfigFactory.getDeviceConfigurations(), IsEmpty());
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`Init_ParsesSingleWatchdogDeviceConfig`
///
/// ========= ============================================================= =======================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= =======================================
///    1      | Construct single watchdog config:                            The specified watchdog configuration
///           |  - file path: "/dev/watchdog"                                parameters are constructed and loaded.
///           |  - maxTimeout: 100
///           |  - deactivateOnShutdown: false
///           |  - requireMagicClose: true
///           | Verify the configured values by getDeviceConfigurations()
/// ========= ============================================================= =======================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, Init_ParsesSingleWatchdogDeviceConfig)
{
    ara::core::Vector<PHMCOREFlatBuffer::Watchdog> watchdogs{};
    PHMCOREFlatBuffer::Watchdog wdg{};
    wdg.m_deviceFilePath = "/dev/watchdog";
    wdg.m_maxTimeout = 100;
    wdg.m_deactivateOnShutdown = false;
    wdg.m_requireMagicClose = true;
    watchdogs.push_back(wdg);
    setupMachineConfig(noPhmConfig, watchdogs);

    ASSERT_TRUE(machineConfigFactory.init());

    const auto deviceConfigs = machineConfigFactory.getDeviceConfigurations();
    ASSERT_TRUE(deviceConfigs.has_value());
    ASSERT_THAT(*deviceConfigs, SizeIs(1));
    ASSERT_THAT((*deviceConfigs)[0].fileName, Eq("/dev/watchdog"));
    ASSERT_THAT((*deviceConfigs)[0].timeoutMax, Eq(100));
    ASSERT_THAT((*deviceConfigs)[0].needsMagicClose, true);
    ASSERT_THAT((*deviceConfigs)[0].canBeDeactivated, false);
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`Init_ParsesSingleWatchdogDeviceConfig_DefaultValuesForOptionalFields`
///
/// ========= ============================================================= ======================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ======================================
///    1      | Construct watchdog config with default values (not set):    The specified watchdog configuration
///           |  - file path: "/dev/watchdog"                               parameters are constructed and loaded.
///           |  - maxTimeout: 100
///           |  - deactivateOnShutdown: true (default)
///           |  - requireMagicClose: false (default)
///           | Verify the configured values by getDeviceConfigurations()
/// ========= ============================================================= ======================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, Init_ParsesSingleWatchdogDeviceConfig_DefaultValuesForOptionalFields)
{
    ara::core::Vector<PHMCOREFlatBuffer::Watchdog> watchdogs{};
    PHMCOREFlatBuffer::Watchdog wdg{};
    wdg.m_deviceFilePath = "/dev/watchdog";
    wdg.m_maxTimeout = 100;
    watchdogs.push_back(wdg);
    setupMachineConfig(noPhmConfig, watchdogs);

    ASSERT_TRUE(machineConfigFactory.init());

    const auto deviceConfigs = machineConfigFactory.getDeviceConfigurations();
    ASSERT_TRUE(deviceConfigs.has_value());
    ASSERT_THAT(*deviceConfigs, SizeIs(1));
    // checks default values since those fields have not been set
    ASSERT_THAT((*deviceConfigs)[0].needsMagicClose, false);
    ASSERT_THAT((*deviceConfigs)[0].canBeDeactivated, true);
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`Init_ParsesMultipleWatchdogDeviceConfigs_TimeOutMax_MagicClose`
/// | :need:`SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016`
/// | :need:`SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_LINUX_00043`
/// | :need:`SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_QNX_00044`
/// | :need:`SWS_SAF_WATCHDOG_DISABLE_DEVICE_00045`
/// | :need:`SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009`
///
/// ========= ============================================================= ========================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ========================================
///    1      | Construct watchdog config 1:                                The specified watchdog configuration
///           |  - file path: "/dev/watchdog1"                              parameters are constructed and loaded.
///           |  - maxTimeout: 1
///           |  - deactivateOnShutdown: false
///           |  - requireMagicClose: true
///           | Construct watchdog config 2:
///           |  - file path: "/dev/watchdog2"
///           |  - maxTimeout: 65535
///           |  - deactivateOnShutdown: true
///           |  - requireMagicClose: false (default)
///           | Verify the configured values by getDeviceConfigurations()
/// ========= ============================================================= ========================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, Init_ParsesMultipleWatchdogDeviceConfigs_TimeOutMax_MagicClose)
{
    ara::core::Vector<PHMCOREFlatBuffer::Watchdog> watchdogs{};
    PHMCOREFlatBuffer::Watchdog wdg1{};
    wdg1.m_deviceFilePath = "/dev/watchdog1";
    wdg1.m_maxTimeout = 1;
    wdg1.m_deactivateOnShutdown = false;
    wdg1.m_requireMagicClose = true;
    watchdogs.push_back(wdg1);
    PHMCOREFlatBuffer::Watchdog wdg2{};
    wdg2.m_deviceFilePath = "/dev/watchdog2";
    wdg2.m_maxTimeout = 65535;
    wdg2.m_deactivateOnShutdown = true;
    // wdg2.m_requireMagicClose = false; // not set, checking for default value
    watchdogs.push_back(wdg2);
    setupMachineConfig(noPhmConfig, watchdogs);

    ASSERT_TRUE(machineConfigFactory.init());

    const auto deviceConfigs = machineConfigFactory.getDeviceConfigurations();
    ASSERT_TRUE(deviceConfigs.has_value());
    ASSERT_THAT(*deviceConfigs, SizeIs(2));
    ASSERT_THAT((*deviceConfigs)[0].fileName, Eq("/dev/watchdog1"));
    ASSERT_THAT((*deviceConfigs)[0].timeoutMax, Eq(1));
    ASSERT_THAT((*deviceConfigs)[0].needsMagicClose, true);
    ASSERT_THAT((*deviceConfigs)[0].canBeDeactivated, false);
    ASSERT_THAT((*deviceConfigs)[1].fileName, Eq("/dev/watchdog2"));
    ASSERT_THAT((*deviceConfigs)[1].timeoutMax, Eq(65535));
    ASSERT_THAT((*deviceConfigs)[1].needsMagicClose, false);
    ASSERT_THAT((*deviceConfigs)[1].canBeDeactivated, true);
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`Init_ParsesPhmConfig_AllValuesDefinedInMachineConfig`
/// | :need:`SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031`
///
/// ========= ============================================================= =======================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= =======================================
///    1      | Invoke init() with following config:                        The specified configuration elements
///           | Config:                                                     are loaded successfully.
///           | - bufferSizeAliveSupervision = 500U
///           | - bufferSizeDeadlineSupervision = 501U
///           | - bufferSizeLogicalSupervision = 502U
///           | - bufferSizeLocalSupervision = 503U
///           | - bufferSizeGlobalSupervision = 504U
///           | - bufferSizeSupervisedEntity = 505U
///           | - shutdownBool = true
///           | - periodicity = 123 (cycleTimeNs)
///           | - watchdogConfigs = 0
/// ========= ============================================================= =======================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, Init_ParsesPhmConfig_AllValuesDefinedInMachineConfig)
{
    PHMCOREFlatBuffer::PhmConfig config;
    config.m_bufferSizeAliveSupervision = 500;
    config.m_bufferSizeDeadlineSupervision = 501;
    config.m_bufferSizeLogicalSupervision = 502;
    config.m_bufferSizeLocalSupervision = 503;
    config.m_bufferSizeGlobalSupervision = 504;
    config.m_bufferSizeSupervisedEntity = 505;
    config.m_enableTerminationRequest = true;
    config.m_periodicity = 123;
    ara::core::Optional<PHMCOREFlatBuffer::PhmConfig> phmConfig{config};
    setupMachineConfig(phmConfig, noWatchdogs);

    ASSERT_TRUE(machineConfigFactory.init());

    ASSERT_THAT(machineConfigFactory.getCycleTimeInNs(), Eq(123 * 1000000));
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(), Eq(true));
    const auto bufferConfig = machineConfigFactory.getSupervisionBufferConfig();
    ASSERT_THAT(bufferConfig.bufferSizeAliveSupervision, Eq(500));
    ASSERT_THAT(bufferConfig.bufferSizeDeadlineSupervision, Eq(501));
    ASSERT_THAT(bufferConfig.bufferSizeLogicalSupervision, Eq(502));
    ASSERT_THAT(bufferConfig.bufferSizeLocalSupervision, Eq(503));
    ASSERT_THAT(bufferConfig.bufferSizeGlobalSupervision, Eq(504));
    ASSERT_THAT(bufferConfig.bufferSizeSupervisedEntity,
                Eq(factory::StaticConfig::k_DefaultSupervisedEntityBufferElements));
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`Init_ParsesPhmConfig_MaxBufferSizeInMachineConfig`
///
/// ========= ============================================================= =======================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= =======================================
///    1      | Invoke init() with following config:                        The specified configuration elements
///           | Config:                                                     are loaded successfully.
///           | - bufferSizeAliveSupervision = 65535
///           | - bufferSizeDeadlineSupervision = 65535
///           | - bufferSizeLogicalSupervision = 65535
///           | - bufferSizeLocalSupervision = 65535
///           | - bufferSizeGlobalSupervision = 65535
///           | - bufferSizeSupervisedEntity = 512
///           | - shutdownBool = true
///           | - periodicity = 123 (cycleTimeNs)
///           | - watchdogConfigs = 0
/// ========= ============================================================= =======================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, Init_ParsesPhmConfig_MaxBufferSizeInMachineConfig)
{
    PHMCOREFlatBuffer::PhmConfig config;
    config.m_bufferSizeAliveSupervision = 65535U;
    config.m_bufferSizeDeadlineSupervision = 65535U;
    config.m_bufferSizeLogicalSupervision = 65535U;
    config.m_bufferSizeLocalSupervision = 65535U;
    config.m_bufferSizeGlobalSupervision = 65535U;
    config.m_bufferSizeSupervisedEntity = 65535U;
    config.m_enableTerminationRequest = true;
    config.m_periodicity = 123;
    ara::core::Optional<PHMCOREFlatBuffer::PhmConfig> phmConfig{config};
    setupMachineConfig(phmConfig, noWatchdogs);

    ASSERT_TRUE(machineConfigFactory.init());

    ASSERT_THAT(machineConfigFactory.getCycleTimeInNs(), Eq(123 * 1000000));
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(), Eq(true));
    const auto bufferConfig = machineConfigFactory.getSupervisionBufferConfig();
    ASSERT_THAT(bufferConfig.bufferSizeAliveSupervision, Eq(65535));
    ASSERT_THAT(bufferConfig.bufferSizeDeadlineSupervision, Eq(65535));
    ASSERT_THAT(bufferConfig.bufferSizeLogicalSupervision, Eq(65535));
    ASSERT_THAT(bufferConfig.bufferSizeLocalSupervision, Eq(65535));
    ASSERT_THAT(bufferConfig.bufferSizeGlobalSupervision, Eq(65535));
    ASSERT_THAT(bufferConfig.bufferSizeSupervisedEntity,
                Eq(factory::StaticConfig::k_DefaultSupervisedEntityBufferElements));
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`Init_ParsesPhmConfig_MinBufferSizeInMachineConfig`
///
/// ========= ============================================================= =====================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= =====================================
///    1      | Invoke init() with following config:                        The specified configuration elements
///           | Config:                                                     are loaded successfully.
///           | - bufferSizeAliveSupervision = 1
///           | - bufferSizeDeadlineSupervision = 1
///           | - bufferSizeLogicalSupervision = 1
///           | - bufferSizeLocalSupervision = 1
///           | - bufferSizeGlobalSupervision = 1
///           | - bufferSizeSupervisedEntity = 512
///           | - shutdownBool = true
///           | - periodicity = 123 (cycleTimeNs)
///           | - watchdogConfigs = 0
/// ========= ============================================================= =====================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, Init_ParsesPhmConfig_MinBufferSizeInMachineConfig)
{
    PHMCOREFlatBuffer::PhmConfig config;
    config.m_bufferSizeAliveSupervision = 1;
    config.m_bufferSizeDeadlineSupervision = 1;
    config.m_bufferSizeLogicalSupervision = 1;
    config.m_bufferSizeLocalSupervision = 1;
    config.m_bufferSizeGlobalSupervision = 1;
    config.m_bufferSizeSupervisedEntity = 1;
    config.m_enableTerminationRequest = true;
    config.m_periodicity = 123;
    ara::core::Optional<PHMCOREFlatBuffer::PhmConfig> phmConfig2{config};
    setupMachineConfig(phmConfig2, noWatchdogs);

    ASSERT_TRUE(machineConfigFactory.init());

    ASSERT_THAT(machineConfigFactory.getCycleTimeInNs(), Eq(123 * 1000000));
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(), Eq(true));
    const auto bufferConfig2 = machineConfigFactory.getSupervisionBufferConfig();
    ASSERT_THAT(bufferConfig2.bufferSizeAliveSupervision, Eq(1));
    ASSERT_THAT(bufferConfig2.bufferSizeDeadlineSupervision, Eq(1));
    ASSERT_THAT(bufferConfig2.bufferSizeLogicalSupervision, Eq(1));
    ASSERT_THAT(bufferConfig2.bufferSizeLocalSupervision, Eq(1));
    ASSERT_THAT(bufferConfig2.bufferSizeGlobalSupervision, Eq(1));
    ASSERT_THAT(bufferConfig2.bufferSizeSupervisedEntity,
                Eq(factory::StaticConfig::k_DefaultSupervisedEntityBufferElements));
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`Init_LogsWarning_WhenNonDefaultSupervisedEntitySizeConfigured`
///
/// ========= ============================================================= =====================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= =====================================
///    1      Construct non default value (999) for the supervised entity   Default value (512) is retained for
///           size and report init()                                        supervised entity buffer size.
///                                                                         Warning is logged for the unsupported
///                                                                         supervised entity buffer size (999).
/// ========= ============================================================= =====================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, Init_LogsWarning_WhenNonDefaultSupervisedEntitySizeConfigured)
{
    PHMCOREFlatBuffer::PhmConfig config;
    config.m_bufferSizeSupervisedEntity = 999;
    ara::core::Optional<PHMCOREFlatBuffer::PhmConfig> phmConfig{config};
    setupMachineConfig(phmConfig, noWatchdogs);

    logCheck.capture();
    ASSERT_TRUE(machineConfigFactory.init());
    logCheck.expectLogs(
        __LINE__,
        {{"WARN", "Configuring Supervised Entity buffer size", "not supported",
          "default buffer size of " + std::to_string(factory::StaticConfig::k_DefaultSupervisedEntityBufferElements)}},
        true /*permissive*/);

    ASSERT_THAT(machineConfigFactory.getSupervisionBufferConfig().bufferSizeSupervisedEntity,
                Eq(factory::StaticConfig::k_DefaultSupervisedEntityBufferElements));
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`Init_LogsNoWarning_WhenDefaultSupervisedEntitySizeConfigured`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///    1      Construct default value (512) for the supervised entity size  logs no warning for the
///           and report init()                                             Supervised Entity buffer size
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, Init_LogsNoWarning_WhenDefaultSupervisedEntitySizeConfigured)
{
    PHMCOREFlatBuffer::PhmConfig config;
    config.m_bufferSizeSupervisedEntity = factory::StaticConfig::k_DefaultSupervisedEntityBufferElements;
    ara::core::Optional<PHMCOREFlatBuffer::PhmConfig> phmConfig{config};
    setupMachineConfig(phmConfig, noWatchdogs);

    logCheck.capture();
    ASSERT_TRUE(machineConfigFactory.init());
    logCheck.expectNoMatch(__LINE__, {"WARN", "Configuring Supervised Entity buffer size"});

    ASSERT_THAT(machineConfigFactory.getSupervisionBufferConfig().bufferSizeSupervisedEntity,
                Eq(factory::StaticConfig::k_DefaultSupervisedEntityBufferElements));
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`Init_ParsesPhmConfig_SomeValuesNotDefined_UseDefaultValues`
///
/// ========= ============================================================= ========================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ========================================
///    1      | Invoke init() with following config:                        | The specified configuration elements
///           | Config:                                                     | are loaded successfully.
///           | - bufferSizeAliveSupervision = 100                          | Deadline, Logical, Global: non-default
///           | - bufferSizeDeadlineSupervision = 501                       | Other config parameters: default
///           | - bufferSizeLogicalSupervision = 502                        |
///           | - bufferSizeLocalSupervision = 100                          |
///           | - bufferSizeGlobalSupervision = 504                         |
///           | - bufferSizeSupervisedEntity = 512                          |
///           | - shutdownBool = false                                      |
///           | - periodicity = 10ms                                        |
///           | - watchdogConfigs = 0                                       |
/// ========= ============================================================= ========================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, Init_ParsesPhmConfig_SomeValuesNotDefined_UseDefaultValues)
{
    PHMCOREFlatBuffer::PhmConfig config;
    config.m_bufferSizeDeadlineSupervision = 501;
    config.m_bufferSizeLogicalSupervision = 502;
    config.m_bufferSizeGlobalSupervision = 504;
    ara::core::Optional<PHMCOREFlatBuffer::PhmConfig> phmConfig{config};
    setupMachineConfig(phmConfig, noWatchdogs);

    ASSERT_TRUE(machineConfigFactory.init());

    ASSERT_THAT(machineConfigFactory.getCycleTimeInNs(), Eq(factory::StaticConfig::k_phmDaemonDefaultCycleTime));
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(),
                Eq(factory::StaticConfig::k_phmDaemonDefaultShutdownEnabled));
    const auto bufferConfig = machineConfigFactory.getSupervisionBufferConfig();
    ASSERT_THAT(bufferConfig.bufferSizeDeadlineSupervision, Eq(501));
    ASSERT_THAT(bufferConfig.bufferSizeLogicalSupervision, Eq(502));
    ASSERT_THAT(bufferConfig.bufferSizeGlobalSupervision, Eq(504));
    ASSERT_THAT(bufferConfig.bufferSizeAliveSupervision,
                Eq(factory::StaticConfig::k_DefaultAliveSupCheckpointBufferElements));
    ASSERT_THAT(bufferConfig.bufferSizeLocalSupervision,
                Eq(factory::StaticConfig::k_DefaultLocalSupStatusUpdateBufferElements));
    ASSERT_THAT(bufferConfig.bufferSizeSupervisedEntity,
                Eq(factory::StaticConfig::k_DefaultSupervisedEntityBufferElements));
}

/// @page MachineConfigFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`Init_LogsMachineConfigurationValues`
///
/// ========= ============================================================= ======================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ======================================
///    1      | Invoke init() with following config:                        The specified configuration elements
///           | Config:                                                     are loaded successfully.
///           | - bufferSizeAliveSupervision = 500
///           | - bufferSizeDeadlineSupervision = 501
///           | - bufferSizeLogicalSupervision = 502
///           | - bufferSizeLocalSupervision = 503
///           | - bufferSizeGlobalSupervision = 504
///           | - bufferSizeSupervisedEntity = 500
///           | - shutdownBool = true
///           | - periodicity = 123 (cycleTimeNs)
///           | Watchdog1 Config:
///           | - timeoutMax = 100
///           | - canBeDeactivated = false
///           | - needsMagicClose = false
///           | - fileName = "/dev/watchdog1"
///           | Watchdog2 Config:
///           | - timeoutMax = 250
///           | - canBeDeactivated = true
///           | - needsMagicClose = true
///           | - fileName = "/dev/watchdog2"
/// ========= ============================================================= ======================================
///
/// @endverbatim
/// @}
TEST_F(MachineConfigFactory_UT, Init_LogsMachineConfigurationValues)
{
    // Configure PHM settings
    PHMCOREFlatBuffer::PhmConfig config;
    config.m_bufferSizeAliveSupervision = 500;
    config.m_bufferSizeDeadlineSupervision = 501;
    config.m_bufferSizeLogicalSupervision = 502;
    config.m_bufferSizeLocalSupervision = 503;
    config.m_bufferSizeGlobalSupervision = 504;
    config.m_bufferSizeSupervisedEntity = 500;
    config.m_enableTerminationRequest = true;
    config.m_periodicity = 123;
    ara::core::Optional<PHMCOREFlatBuffer::PhmConfig> phmConfig{config};
    // Configured watchdogs
    ara::core::Vector<PHMCOREFlatBuffer::Watchdog> watchdogs{};
    PHMCOREFlatBuffer::Watchdog wdg1{};
    wdg1.m_deviceFilePath = "/dev/watchdog1";
    wdg1.m_maxTimeout = 100;
    wdg1.m_deactivateOnShutdown = false;
    wdg1.m_requireMagicClose = false;
    watchdogs.push_back(wdg1);
    PHMCOREFlatBuffer::Watchdog wdg2{};
    wdg2.m_deviceFilePath = "/dev/watchdog2";
    wdg2.m_maxTimeout = 250;
    wdg2.m_deactivateOnShutdown = true;
    wdg2.m_requireMagicClose = true;
    watchdogs.push_back(wdg2);

    setupMachineConfig(phmConfig, watchdogs);

    logCheck.capture();
    ASSERT_TRUE(machineConfigFactory.init());
    logCheck.expectLogs(
        __LINE__,
        {{"Alive Supervision buffer", "500"},
         {"Deadline Supervision buffer", "501"},
         {"Logical Supervision buffer", "502"},
         {"Local Supervision buffer", "503"},
         {"Global Supervision buffer", "504"},
         {"SupervisedEntity buffer", std::to_string(factory::StaticConfig::k_DefaultSupervisedEntityBufferElements)},
         {"Shutdown enabled", "true"},
         {"Periodicity", "123"},
         {"watchdogs:", "2"},
         {"Watchdog 1", "/dev/watchdog1"},
         {"Watchdog 1", "max timeout", "100"},
         {"Watchdog 1", "magic close", "false"},
         {"Watchdog 1", "deactivate", "false"},
         {"Watchdog 2", "/dev/watchdog2"},
         {"Watchdog 2", "max timeout", "250"},
         {"Watchdog 2", "magic close", "true"},
         {"Watchdog 2", "deactivate", "true"}},
        true /*permissive*/);
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    PHMCOREFlatBuffer::s_mockPHMCOREEcuCfg_p = new PHMCOREFlatBuffer::MockPHMCOREEcuCfg();

    int testResult = RUN_ALL_TESTS();

    delete PHMCOREFlatBuffer::s_mockPHMCOREEcuCfg_p;

    return testResult;
}
