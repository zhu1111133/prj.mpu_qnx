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
namespace machineconfigfactory_ut
{

/// @brief Unit Test of MachineConfigFactory class
///
/// @page MachineConfigFactoryUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MachineConfigFactory_UT
///      :id: TS_CLASS_MachineConfigFactory
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_FACTORY,
///         DD_OPTIONAL_MACHINE_CONFIGURATION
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
///      **Test cases**
///
///      .. doxygenpage:: MachineConfigFactoryUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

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
        // Can be overwritten in tests to nullptr to make GetPHMCOREEcuCfg return a nullptr
        // see phmcore_flatcfg_generated.h
        PHMCOREFlatBuffer::s_mockValidPhmCoreEcuCfg = new PHMCOREFlatBuffer::PHMCOREEcuCfg();
    }

    void TearDown() override
    {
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

TEST_F(MachineConfigFactory_UT, InitFails_WhenMultipleSwClustersFound)
{
    ara::core::Vector<ara::core::String> multipleSwClusters{"swcl1", "swcl2"};
    expectSwClusterLoad(multipleSwClusters);

    logCheck.capture();
    ASSERT_FALSE(machineConfigFactory.init());
    logCheck.expectLogs(__LINE__, {{"ERROR", "Loading of PHM Machine Configuration failed",
                                    "Found 2 machine configurations, expected at most 1"}});
}

TEST_F(MachineConfigFactory_UT, InitFails_WhenGetSwClusterList_ReturnsError)
{
    ara::core::Result<ara::core::Vector<ara::core::String>> result{
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromError(
            flatcfg::FlatCfgErrorCode::kInvalidSWCLName)};
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(result));

    logCheck.capture();
    ASSERT_FALSE(machineConfigFactory.init());
    logCheck.expectLogs(__LINE__, {{"ERROR", "Loading of PHM Machine Configuration failed"}});
}

TEST_F(MachineConfigFactory_UT, InitFails_WhenLoad_ReturnsError)
{
    ara::core::Vector<ara::core::String> swClusters = {"Swcl1"};
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(swClusters));
    ara::core::Result<std::shared_ptr<void>> result{
        ara::core::Result<std::shared_ptr<void>>::FromError(flatcfg::FlatCfgErrorCode::kInvalidSWCLName)};
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillOnce(Return(result));

    logCheck.capture();
    ASSERT_FALSE(machineConfigFactory.init());
    logCheck.expectLogs(__LINE__, {{"ERROR", "Loading of PHM Machine Configuration failed"}});
}

TEST_F(MachineConfigFactory_UT, InitFails_WhenLoad_ReturnsNullptr)
{
    ara::core::Vector<ara::core::String> swClusters = {"Swcl1"};
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(swClusters));
    ara::core::Result<std::shared_ptr<void>> result{nullptr};
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillOnce(Return(result));

    logCheck.capture();
    ASSERT_FALSE(machineConfigFactory.init());
    logCheck.expectLogs(__LINE__, {{"ERROR", "Loading of PHM Machine Configuration failed"}});
}

TEST_F(MachineConfigFactory_UT, InitFails_WhenGetPHMCOREEcuCfg_ReturnsNullptr)
{
    expectSwClusterLoad({"MySWCL"});
    // Pointer is returned by GetPHMCOREEcuCfg() API
    PHMCOREFlatBuffer::s_mockValidPhmCoreEcuCfg = nullptr;

    ASSERT_FALSE(machineConfigFactory.init());
}

TEST_F(MachineConfigFactory_UT, InitSucceeds_WithEmptyPhmConfigAndNoWatchdog)
{
    setupMachineConfig(noPhmConfig, noWatchdogs);

    ASSERT_TRUE(machineConfigFactory.init());
}

TEST_F(MachineConfigFactory_UT, InitSucceeds_WhenNoSwClusterFound)
{
    ara::core::Vector<ara::core::String> emptySwClusterList{};
    expectSwClusterLoad(emptySwClusterList);

    ASSERT_TRUE(machineConfigFactory.init());
}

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

TEST_F(MachineConfigFactory_UT, Init_LogsWarning_WhenNoWatchdogConfigured)
{
    ara::core::Vector<ara::core::String> emptySwClusterList{};
    expectSwClusterLoad(emptySwClusterList);

    logCheck.capture();
    ASSERT_TRUE(machineConfigFactory.init());
    logCheck.expectLog(__LINE__, {"WARN", "No watchdog configured"}, true /*permissive*/);

    ASSERT_THAT(*machineConfigFactory.getDeviceConfigurations(), IsEmpty());
}

TEST_F(MachineConfigFactory_UT, Init_ParsesSingleWatchdogDeviceConfig)
{
    ara::core::Vector<PHMCOREFlatBuffer::Watchdog> watchdogs{};
    PHMCOREFlatBuffer::Watchdog wdg{};
    wdg.m_deviceFilePath = "/dev/watchdog";
    wdg.m_maxTimeout = 100;
    wdg.m_deactivateOnShutdown = false;
    wdg.m_requireMagicClose = false;
    watchdogs.push_back(wdg);
    setupMachineConfig(noPhmConfig, watchdogs);

    ASSERT_TRUE(machineConfigFactory.init());

    const auto deviceConfigs = machineConfigFactory.getDeviceConfigurations();
    ASSERT_TRUE(deviceConfigs.has_value());
    ASSERT_THAT(*deviceConfigs, SizeIs(1));
    ASSERT_THAT((*deviceConfigs)[0].fileName, Eq("/dev/watchdog"));
    ASSERT_THAT((*deviceConfigs)[0].timeoutMax, Eq(100));
    ASSERT_THAT((*deviceConfigs)[0].needsMagicClose, false);
    ASSERT_THAT((*deviceConfigs)[0].canBeDeactivated, false);
}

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

TEST_F(MachineConfigFactory_UT, Init_ParsesMultipleWatchdogDeviceConfigs)
{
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
    // wdg2.m_requireMagicClose = false; // not set, checking for default value
    watchdogs.push_back(wdg2);
    setupMachineConfig(noPhmConfig, watchdogs);

    ASSERT_TRUE(machineConfigFactory.init());

    const auto deviceConfigs = machineConfigFactory.getDeviceConfigurations();
    ASSERT_TRUE(deviceConfigs.has_value());
    ASSERT_THAT(*deviceConfigs, SizeIs(2));
    ASSERT_THAT((*deviceConfigs)[0].fileName, Eq("/dev/watchdog1"));
    ASSERT_THAT((*deviceConfigs)[0].timeoutMax, Eq(100));
    ASSERT_THAT((*deviceConfigs)[0].needsMagicClose, false);
    ASSERT_THAT((*deviceConfigs)[0].canBeDeactivated, false);
    ASSERT_THAT((*deviceConfigs)[1].fileName, Eq("/dev/watchdog2"));
    ASSERT_THAT((*deviceConfigs)[1].timeoutMax, Eq(250));
    ASSERT_THAT((*deviceConfigs)[1].needsMagicClose, false);
    ASSERT_THAT((*deviceConfigs)[1].canBeDeactivated, true);
}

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

TEST_F(MachineConfigFactory_UT, Init_LogsWarning_WhenNonDefaultSharedMemorySizeConfigured)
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

TEST_F(MachineConfigFactory_UT, Init_LogsNoWarning_WhenDefaultSharedMemorySizeConfigured)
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
    logCheck.expectLogs(__LINE__,
                        {
                            {"Alive Supervision buffer", "500"},
                            {"Deadline Supervision buffer", "501"},
                            {"Logical Supervision buffer", "502"},
                            {"Local Supervision buffer", "503"},
                            {"Global Supervision buffer", "504"},
                            {"SupervisedEntity buffer", "500"},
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
                            {"Watchdog 2", "deactivate", "true"},

                        },
                        true /*permissive*/);
}

}  // namespace machineconfigfactory_ut
}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    mockFlatCfgPtr = new MockFlatCfg();
    PHMCOREFlatBuffer::s_mockPHMCOREEcuCfg_p = new PHMCOREFlatBuffer::MockPHMCOREEcuCfg();

    int testResult = RUN_ALL_TESTS();

    delete mockFlatCfgPtr;
    delete PHMCOREFlatBuffer::s_mockPHMCOREEcuCfg_p;

    return testResult;
}
