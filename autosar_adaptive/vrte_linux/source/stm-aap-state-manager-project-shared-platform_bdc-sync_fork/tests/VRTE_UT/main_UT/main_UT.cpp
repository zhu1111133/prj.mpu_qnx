//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/main_UT/main_UT.cpp
/// @brief     Unit test of main.cpp
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <csignal>
#include <thread>
#include <tuple>

#include "mock_base.h"
#include <cstdint>
#include <gtest/gtest.h>

#include "ara/core/core_error_domain.h"
#include "ara/core/initialization.h"
#include "ara/core/instance_specifier.h"
#include "ara/exec/execution_client.h"
#include "ara/phm/supervised_entities/se0_stm_main.h"
#include "ara/phm/supervised_entity.h"
#include "ara/runtime.h"

#include "bosch/vrte/stm/cm/mock_componentmanager.h"
#include "bosch/vrte/stm/cm/mock_componentmanagerproject.h"
#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.h"
#include "bosch/vrte/stm/eh/mock_ceventhandler.h"
#include "bosch/vrte/stm/eh/mock_cieventhandler.h"
#include "bosch/vrte/stm/eh/mock_eventhandlerproject.h"
#include "bosch/vrte/stm/eh/mock_eventnames.h"
#include "bosch/vrte/stm/fgm/mock_functiongroupmanager.h"
#include "bosch/vrte/stm/fgm/mock_functiongroupmanagerproject.h"
#include "bosch/vrte/stm/mock_clogger.h"
#include "bosch/vrte/stm/nm/mock_networkmanager.h"
#include "bosch/vrte/stm/nm/mock_networkmanagerproject.h"
#include "bosch/vrte/stm/osm/mock_operationalstatemanager.h"
#include "bosch/vrte/stm/osm/mock_operationalstatemanagerproject.h"
#include "bosch/vrte/stm/persistency/mock_persistencyhandler.h"
#include "bosch/vrte/stm/pluginmanager/mock_idebugplugin.h"
#include "bosch/vrte/stm/pluginmanager/mock_pluginmanager.h"
#include "bosch/vrte/stm/sh/mock_alivesupervision.h"
#include "bosch/vrte/stm/sh/mock_supervisionhandler.h"
#include "bosch/vrte/stm/sh/mock_supervisionhandlerproject.h"
#include "bosch/vrte/stm/sm/mock_startupmanager.h"
#include "bosch/vrte/stm/sm/mock_startupmanagerproject.h"
#include "mocks/bosch/vrte/stm/osm/mock_fsmmanagerosm.h"

#include "utilities/mock_env.h"

#define STM_LOG_CONTEXT ALL
#define LOG_INFO                                                                                                       \
    ::bosch::vrte::stm::CLogger(::bosch::vrte::stm::CLogger::LogLevel::Info,                                           \
                                ::bosch::vrte::stm::CLogger::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __func__)   \
        .getStream

#define LOG_FATAL LOG_INFO
#define LOG_ERROR LOG_INFO
#define LOG_WARN LOG_INFO
#define LOG_DEBUG LOG_INFO
#define LOG_VERBOSE LOG_INFO

#define main main_ut
#define getenv getenvMock
#define setenv setenvMock
#define unsetenv unsetenvMock
#include "src/main.cpp"
#undef getenv
#undef setenv
#undef unsetenv
#undef main

using namespace ara::phm;
using namespace ara::phm::supervised_entities;
using namespace bosch::vrte::stm;
using ::testing::_;
using ::testing::Return;

// Extern variable
std::map<const char*, const char*> envs{};
namespace ara
{

Runtime* Runtime::mpInstance{nullptr};

namespace phm
{
SupervisedEntityMock<ara::phm::Checkpoint>* supervisedEntityMockPtr;
}  // namespace phm

namespace exec
{
ExecutionClientMock* executionClientMockPtr;
}  // namespace exec

}  // namespace ara

AraCoreInitializationMock* araCoreInitializationMockPtr;
bool                       instanceSpecifierReturn = true;

// Sleeping time before sending terminal signal to main
static constexpr std::chrono::milliseconds g_sleepToTerm(1000);

extern int main_ut(int argc, char** argv);

namespace testing
{

class Main_UT : public ::testing::Test
{
public:
    static void SetUpTestCase()
    {
        // Allocate extern pointers
        araCoreInitializationMockPtr      = new AraCoreInitializationMock();
        ara::phm::supervisedEntityMockPtr = new ara::phm::SupervisedEntityMock<ara::phm::Checkpoint>();
        ara::exec::executionClientMockPtr = new ara::exec::ExecutionClientMock();
    }

    static void TearDownTestCase()
    {
        // Release extern pointers
        delete araCoreInitializationMockPtr;
        delete ara::phm::supervisedEntityMockPtr;
        delete ara::exec::executionClientMockPtr;
    }

    void TearDown() override
    {
        VERIFY_ALL_MOCKS;
        ::testing::Mock::VerifyAndClearExpectations(araCoreInitializationMockPtr);
        ::testing::Mock::VerifyAndClearExpectations(ara::phm::supervisedEntityMockPtr);
        ::testing::Mock::VerifyAndClearExpectations(ara::exec::executionClientMockPtr);
    }
};

///< dt>Description</dt><dd>Test of main_ut function with initialize returns error.</dd>
///< dt>Expected result</dt><dd>return 1</dd>
TEST_F(Main_UT, mainWithInitializeReturnError)
{
    optind = 1;

    EXPECT_CALL(*araCoreInitializationMockPtr, Initialize())
        .Times(1)
        .WillOnce(::testing::Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    const int               argc   = 1;
    std::array<char*, argc> argv   = {{(char*)__FUNCTION__}};
    int                     result = main_ut(argc, argv.data());

    ASSERT_EQ(1, result);
}

///< dt>Description</dt><dd>Test of main_ut function with instance specifier returns error.</dd>
///< dt>Expected result</dt><dd>return 1</dd>
TEST_F(Main_UT, DISABLED_mainWithInstanceSpecifierReturnError)
{
    optind = 1;

    EXPECT_CALL(*araCoreInitializationMockPtr, Initialize())
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // set returning to failed in method ara::core::InstanceSpecifier::Create()
    instanceSpecifierReturn = false;

    const int               argc   = 1;
    std::array<char*, argc> argv   = {{(char*)__FUNCTION__}};
    int                     result = main_ut(argc, argv.data());

    ASSERT_EQ(1, result);
}

///< dt>Description</dt><dd>Test of main_ut function with print help option.</dd>
///< dt>Expected result</dt><dd>return 1</dd>
TEST_F(Main_UT, mainWithPrintHelp)
{
    optind = 1;

    EXPECT_CALL(*araCoreInitializationMockPtr, Initialize())
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // set returning to success in method ara::core::InstanceSpecifier::Create()
    instanceSpecifierReturn = true;

    const int               argc   = 2;
    std::array<char*, argc> argv   = {{(char*)__FUNCTION__, (char*)"--help"}};
    int                     result = main_ut(argc, argv.data());

    ASSERT_EQ(1, result);
}

///< dt>Description</dt><dd>Test of main_ut function with unsupported log level.</dd>
///< dt>Expected result</dt><dd>return 1</dd>
TEST_F(Main_UT, mainWithUnsupportedLoggerLevel)
{
    optind = 1;

    EXPECT_CALL(*araCoreInitializationMockPtr, Initialize())
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // set returning to success in method ara::core::InstanceSpecifier::Create()
    instanceSpecifierReturn = true;

    const int               argc   = 2;
    std::array<char*, argc> argv   = {{(char*)__FUNCTION__, (char*)"-ltest"}};
    int                     result = main_ut(argc, argv.data());

    ASSERT_EQ(1, result);
}

///< dt>Description</dt><dd>Test of main_ut function with unsupported parameter.</dd>
///< dt>Expected result</dt><dd>return 1</dd>
TEST_F(Main_UT, mainWithUnsupportedParameter)
{
    optind = 1;

    EXPECT_CALL(*araCoreInitializationMockPtr, Initialize())
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // set returning to success in method ara::core::InstanceSpecifier::Create()
    instanceSpecifierReturn = true;

    const int               argc   = 2;
    std::array<char*, argc> argv   = {{(char*)__FUNCTION__, (char*)"--test"}};
    int                     result = main_ut(argc, argv.data());

    ASSERT_EQ(1, result);
}

///< dt>Description</dt><dd>Test of main_ut function with event handler run return error.</dd>
///< dt>Expected result</dt><dd>return 1</dd>
TEST_F(Main_UT, mainWithEventHandlerRunReturnError)
{
    optind = 1;

    // Set environment variable
    ::setenv("STM_DISABLE_LOG", "yes", 1);

    EXPECT_CALL(*araCoreInitializationMockPtr, Initialize())
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // set returning to success in method ara::core::InstanceSpecifier::Create()
    instanceSpecifierReturn = true;

    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(se0_stm_main::Checkpoints::se0_stm_main_start)))
        .Times(1);

    EXPECT_CALL(*mockCLoggerPtr, Init(_, CLogger::LogLevel::Info)).Times(1);

#ifdef STM_USES_STATIC_LINKING
#else
    const char* envPluginsPath = ::getenv("LOAD_STM_PLUGINS_PATH");
    if (envPluginsPath)
    {
        EXPECT_CALL(*pluginmanager::mockCPluginManagerPtr, load(envPluginsPath)).Times(1);
    }
    else
    {
        EXPECT_CALL(*pluginmanager::mockCPluginManagerPtr, load(pluginmanager::DEFAULT_LOAD_PLUGINS_PATH)).Times(1);
    }
#endif
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, reloadEcuCfg()).WillOnce(Return(false));

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "OSM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "FGM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "CM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "SM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "NM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::sh::CISupervisionHandler*>(testing::_)))
        .Times(1);

    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getAliveReferenceCycle())
        .WillOnce(Return(std::chrono::milliseconds(500)));

    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getExpectedAliveIndications()).WillOnce(Return(2));

    EXPECT_CALL(*eh::mockCEventHandlerPtr, run()).Times(1).WillOnce(Return(false));

    std::thread termThread{[] {
        std::this_thread::sleep_for(g_sleepToTerm);
        std::raise(SIGTERM);
    }};

    const int               argc   = 2;
    std::array<char*, argc> argv   = {{(char*)__FUNCTION__, (char*)"-linfo"}};
    int                     result = main_ut(argc, argv.data());

    ASSERT_EQ(1, result);

    ::unsetenv("STM_DISABLE_LOG");

    termThread.join();
}

///< dt>Description</dt><dd>Test of main_ut function with all negative cases.</dd>
///< dt>Expected result</dt><dd>return 1</dd>
TEST_F(Main_UT, mainWithAllNegativeCases)
{
    optind                 = 1;
    const char* pluginPath = "/opt/vrte/stm-aap-state-manager/lib";

    // Set environment variable
    ::setenv("STM_LOG_TO_STDOUT", "yes", 1);
    ::setenv("LOAD_STM_PLUGINS_PATH", pluginPath, 1);

    EXPECT_CALL(*araCoreInitializationMockPtr, Initialize())
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // set returning to success in method ara::core::InstanceSpecifier::Create()
    instanceSpecifierReturn = true;

    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(se0_stm_main::Checkpoints::se0_stm_main_start)))
        .Times(1);

    EXPECT_CALL(*mockCLoggerPtr, Init(_, CLogger::LogLevel::Verbose)).Times(1);

#ifdef STM_USES_STATIC_LINKING
#else
    EXPECT_CALL(*pluginmanager::mockCPluginManagerPtr, load(pluginPath)).Times(1);
#endif

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "OSM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "FGM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "CM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "SM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "NM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::sh::CISupervisionHandler*>(testing::_)))
        .Times(1);

    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getAliveReferenceCycle())
        .WillOnce(Return(std::chrono::milliseconds(500)));

    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getExpectedAliveIndications()).WillOnce(Return(2));

    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, reloadEcuCfg()).WillOnce(Return(false));

    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(se0_stm_main::Checkpoints::se0_stm_main_final)))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr, run()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*cm::mockCComponentManagerPtr, run()).Times(1);
    EXPECT_CALL(*fgm::mockCFunctionGroupManagerProjectPtr, run()).Times(1);
    EXPECT_CALL(*nm::mockCNetworkManager, run()).Times(1);
    EXPECT_CALL(*sm::mockCStartupManagerPtr, run()).Times(1);
    EXPECT_CALL(*osm::mockCOperationalStateManagerPtr, run()).Times(1);
    EXPECT_CALL(*sh::mockCSupervisionHandlerPtr, run()).Times(1);

    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> pluginList;
    std::shared_ptr<pluginmanager::StubCIDebugPlugin>   stubCIDebugPlugin =
        std::make_shared<pluginmanager::StubCIDebugPlugin>();
    std::shared_ptr<osm::testing::CMockFsmManagerOSM> fsmmanagerosm =
        std::make_shared<osm::testing::CMockFsmManagerOSM>();
    std::shared_ptr<pluginmanager::StubCIDebugPlugin> nullPlugin(nullptr);

    pluginList.push_back(stubCIDebugPlugin);
    pluginList.push_back(fsmmanagerosm);
    pluginList.push_back(nullPlugin);

    EXPECT_CALL(*pluginmanager::mockCPluginManagerPtr,
                getAll(pluginmanager::EServerPlugin::stm, pluginmanager::EPluginType::debug))
        .Times(1)
        .WillOnce(Return(pluginList));

    EXPECT_CALL(*pluginmanager::mockCIDebugPluginPtr, run(_, _, _, _, _, _)).Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr, stop()).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerProjectPtr, destroyExternalInterfaces()).Times(1);

    EXPECT_CALL(*araCoreInitializationMockPtr, Deinitialize())
        .Times(1)
        .WillOnce(::testing::Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    std::thread termThread{[] {
        std::this_thread::sleep_for(g_sleepToTerm);
        std::raise(SIGTERM);
    }};

    const int               argc   = 2;
    std::array<char*, argc> argv   = {{(char*)__FUNCTION__, (char*)"--stdout"}};
    int                     result = main_ut(argc, argv.data());

    ASSERT_EQ(1, result);

    ::unsetenv("STM_LOG_TO_STDOUT");
    ::unsetenv("LOAD_STM_PLUGINS_PATH");

    termThread.join();
}

///< dt>Description</dt><dd>Test of main_ut function with all negative cases except loading config</dd>
///< dt>Expected result</dt><dd>return 1</dd>
TEST_F(Main_UT, mainWithAllNegativeCasesButNotReloadEcuCfg)
{
    optind                 = 1;
    const char* pluginPath = "/opt/vrte/stm-aap-state-manager/lib";

    // Set environment variable
    ::setenv("STM_LOG_TO_STDOUT", "yes", 1);
    ::setenv("LOAD_STM_PLUGINS_PATH", pluginPath, 1);

    EXPECT_CALL(*araCoreInitializationMockPtr, Initialize())
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // set returning to success in method ara::core::InstanceSpecifier::Create()
    instanceSpecifierReturn = true;

    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(se0_stm_main::Checkpoints::se0_stm_main_start)))
        .Times(1);

    EXPECT_CALL(*mockCLoggerPtr, Init(_, CLogger::LogLevel::Verbose)).Times(1);

#ifdef STM_USES_STATIC_LINKING
#else
    EXPECT_CALL(*pluginmanager::mockCPluginManagerPtr, load(pluginPath)).Times(1);
#endif

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "OSM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "FGM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "CM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "SM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "NM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::sh::CISupervisionHandler*>(testing::_)))
        .Times(1);

    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getAliveReferenceCycle())
        .WillOnce(Return(std::chrono::milliseconds(500)));

    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getExpectedAliveIndications()).WillOnce(Return(2));

    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, reloadEcuCfg()).WillOnce(Return(true));
    EXPECT_CALL(*ara::exec::executionClientMockPtr, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .Times(1)
        .WillOnce(::testing::Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(se0_stm_main::Checkpoints::se0_stm_main_final)))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr, run()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*eh::mockCEventHandlerProjectPtr, runExternalInterfaces()).Times(1);
    EXPECT_CALL(*cm::mockCComponentManagerPtr, run()).Times(1);
    EXPECT_CALL(*fgm::mockCFunctionGroupManagerProjectPtr, run()).Times(1);
    EXPECT_CALL(*nm::mockCNetworkManager, run()).Times(1);
    EXPECT_CALL(*sm::mockCStartupManagerPtr, run()).Times(1);
    EXPECT_CALL(*osm::mockCOperationalStateManagerPtr, run()).Times(1);
    EXPECT_CALL(*sh::mockCSupervisionHandlerPtr, run()).Times(1);

    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> pluginList;
    std::shared_ptr<pluginmanager::StubCIDebugPlugin>   stubCIDebugPlugin =
        std::make_shared<pluginmanager::StubCIDebugPlugin>();
    std::shared_ptr<osm::testing::CMockFsmManagerOSM> fsmmanagerosm =
        std::make_shared<osm::testing::CMockFsmManagerOSM>();
    std::shared_ptr<pluginmanager::StubCIDebugPlugin> nullPlugin(nullptr);

    pluginList.push_back(stubCIDebugPlugin);
    pluginList.push_back(fsmmanagerosm);
    pluginList.push_back(nullPlugin);

    EXPECT_CALL(*pluginmanager::mockCPluginManagerPtr,
                getAll(pluginmanager::EServerPlugin::stm, pluginmanager::EPluginType::debug))
        .Times(1)
        .WillOnce(Return(pluginList));

    EXPECT_CALL(*pluginmanager::mockCIDebugPluginPtr, run(_, _, _, _, _, _)).Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr, stop()).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerProjectPtr, destroyExternalInterfaces()).Times(1);

    EXPECT_CALL(*araCoreInitializationMockPtr, Deinitialize())
        .Times(1)
        .WillOnce(::testing::Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    std::thread termThread{[] {
        std::this_thread::sleep_for(g_sleepToTerm);
        std::raise(SIGTERM);
    }};

    const int               argc   = 2;
    std::array<char*, argc> argv   = {{(char*)__FUNCTION__, (char*)"--stdout"}};
    int                     result = main_ut(argc, argv.data());

    ASSERT_EQ(1, result);

    ::unsetenv("STM_LOG_TO_STDOUT");
    ::unsetenv("LOAD_STM_PLUGINS_PATH");

    termThread.join();
}

/// @brief : Class to test main.cpp with multi parameters
class Main_LogLevel_UT
    : public Main_UT,
      public ::testing::WithParamInterface<
          std::tuple<std::string, CLogger::LogLevel, ara::phm::LocalSupervisionStatus, CLogger::Context>>
{
public:
    static void SetUpTestCase()
    {
        Main_UT::SetUpTestCase();
    }

    static void TearDownTestCase()
    {
        Main_UT::TearDownTestCase();
        DELETE_ALL_MOCKS;
    }

    void TearDown() override
    {
        VERIFY_ALL_MOCKS;
    }
};

///< dt>Description</dt><dd>Test of main_ut function with all positive cases.</dd>
///< dt>Expected result</dt><dd>return 0</dd>
TEST_P(Main_LogLevel_UT, mainWithAllPositiveCases)
{
    optind = 1;

    // Set environment variable
    ::setenv("STM_MIN_LOG_LEVEL", "debug", 1);

    EXPECT_CALL(*araCoreInitializationMockPtr, Initialize())
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(se0_stm_main::Checkpoints::se0_stm_main_start)))
        .Times(1);

    CLogger::LogLevel logLevel = std::get<1>(GetParam());
    if (logLevel != CLogger::LogLevel::Off)
    {
        EXPECT_CALL(*mockCLoggerPtr, Init(_, logLevel)).Times(1);
    }

    CLogger::callback_t logCallback = CLogger::GetCallback();
    if (logCallback)
    {
        logCallback(std::get<3>(GetParam()), logLevel, "");
    }

#ifndef STM_USES_STATIC_LINKING
    // Force using default plugin path
    ::unsetenv("LOAD_STM_PLUGINS_PATH");
    EXPECT_CALL(*pluginmanager::mockCPluginManagerPtr, load(pluginmanager::DEFAULT_LOAD_PLUGINS_PATH)).Times(1);
#endif

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "OSM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "FGM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "CM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "SM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::CIEventAcceptor*>(testing::_), "NM", testing::_))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                registerClient(::testing::Matcher<bosch::vrte::stm::sh::CISupervisionHandler*>(testing::_)))
        .Times(1);

    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getAliveReferenceCycle())
        .WillOnce(Return(std::chrono::milliseconds(500)));

    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getExpectedAliveIndications()).WillOnce(Return(2));

    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, reloadEcuCfg()).WillOnce(Return(true));
    EXPECT_CALL(*ara::exec::executionClientMockPtr, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*ara::phm::supervisedEntityMockPtr,
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(se0_stm_main::Checkpoints::se0_stm_main_final)))
        .Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr, run()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*eh::mockCEventHandlerProjectPtr, runExternalInterfaces()).Times(1);
    EXPECT_CALL(*cm::mockCComponentManagerPtr, run()).Times(1);
    EXPECT_CALL(*fgm::mockCFunctionGroupManagerProjectPtr, run()).Times(1);
    EXPECT_CALL(*nm::mockCNetworkManager, run()).Times(1);
    EXPECT_CALL(*sm::mockCStartupManagerPtr, run()).Times(1);
    EXPECT_CALL(*osm::mockCOperationalStateManagerPtr, run()).Times(1);
    EXPECT_CALL(*sh::mockCSupervisionHandlerPtr, run()).Times(1);

    // set returning to success in method ara::core::InstanceSpecifier::Create()
    instanceSpecifierReturn = true;

    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> pluginList;
    std::shared_ptr<pluginmanager::StubCIDebugPlugin>   stubCIDebugPlugin =
        std::make_shared<pluginmanager::StubCIDebugPlugin>();
    std::shared_ptr<osm::testing::CMockFsmManagerOSM> fsmmanagerosm =
        std::make_shared<osm::testing::CMockFsmManagerOSM>();
    std::shared_ptr<pluginmanager::StubCIDebugPlugin> nullPlugin(nullptr);

    pluginList.push_back(stubCIDebugPlugin);
    pluginList.push_back(fsmmanagerosm);
    pluginList.push_back(nullPlugin);

    EXPECT_CALL(*pluginmanager::mockCPluginManagerPtr,
                getAll(pluginmanager::EServerPlugin::stm, pluginmanager::EPluginType::debug))
        .Times(1)
        .WillOnce(Return(pluginList));

    EXPECT_CALL(*pluginmanager::mockCIDebugPluginPtr, run(_, _, _, _, _, _)).Times(1);

    EXPECT_CALL(*eh::mockCEventHandlerPtr, stop()).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerProjectPtr, destroyExternalInterfaces()).Times(1);

    EXPECT_CALL(*araCoreInitializationMockPtr, Deinitialize())
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    std::thread termThread{[] {
        std::this_thread::sleep_for(g_sleepToTerm);
        std::raise(SIGTERM);
    }};

    std::string logLevelParam = "-l" + std::get<0>(GetParam());

    const int               argc   = 2;
    std::array<char*, argc> argv   = {{(char*)__FUNCTION__, const_cast<char*>(logLevelParam.c_str())}};
    int                     result = main_ut(argc, argv.data());

    ASSERT_EQ(0, result);

    ::unsetenv("STM_MIN_LOG_LEVEL");

    termThread.join();
}

INSTANTIATE_TEST_CASE_P(loglevel_parameter,
                        Main_LogLevel_UT,
                        ::testing::Values(std::make_tuple(std::string("verbose"),
                                                          CLogger::LogLevel::Verbose,
                                                          ara::phm::LocalSupervisionStatus::kExpired,
                                                          CLogger::Context::CM),
                                          std::make_tuple(std::string("fatal"),
                                                          CLogger::LogLevel::Fatal,
                                                          ara::phm::LocalSupervisionStatus::kDeactivated,
                                                          CLogger::Context::EH),
                                          std::make_tuple(std::string("verbose"),
                                                          CLogger::LogLevel::Verbose,
                                                          ara::phm::LocalSupervisionStatus::kDeactivated,
                                                          CLogger::Context::CM),
                                          std::make_tuple(std::string("error"),
                                                          CLogger::LogLevel::Error,
                                                          ara::phm::LocalSupervisionStatus::kOK,
                                                          CLogger::Context::FGM),
                                          std::make_tuple(std::string("warn"),
                                                          CLogger::LogLevel::Warn,
                                                          ara::phm::LocalSupervisionStatus::kFailed,
                                                          CLogger::Context::OSM),
                                          std::make_tuple(std::string("info"),
                                                          CLogger::LogLevel::Info,
                                                          ara::phm::LocalSupervisionStatus::kExpired,
                                                          CLogger::Context::SM),
                                          std::make_tuple(std::string("info"),
                                                          CLogger::LogLevel::Info,
                                                          ara::phm::LocalSupervisionStatus::kExpired,
                                                          CLogger::Context::SH),
                                          std::make_tuple(std::string("off"),
                                                          CLogger::LogLevel::Off,
                                                          ara::phm::LocalSupervisionStatus::kExpired,
                                                          CLogger::Context::PLG),
                                          std::make_tuple(std::string("off"),
                                                          CLogger::LogLevel::Off,
                                                          ara::phm::LocalSupervisionStatus::kExpired,
                                                          CLogger::Context::ALL),
                                          std::make_tuple(std::string("debug"),
                                                          CLogger::LogLevel::Debug,
                                                          ara::phm::LocalSupervisionStatus::kExpired,
                                                          CLogger::Context::CFG)));

}  // namespace testing
