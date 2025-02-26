//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/main_UT/main_UT.cpp
/// @brief     Unit test of main.cpp
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <csignal>
#include <thread>
#include <tuple>

#include <cstdint>
#include <gtest/gtest.h>

#include "ara/core/core_error_domain.h"
#include "ara/core/initialization.h"
#include "ara/core/mock_instance_specifier.hpp"
#include "ara/exec/mock_execution_client.hpp"
#include "ara/phm/supervised_entities/se0_stm_main.h"
#ifdef CM_ACTIVATED
#include "bosch/vrte/stm/cm/mock_componentmanager.hpp"
#include "bosch/vrte/stm/cm/mock_componentmanagerproject.hpp"
#endif
#include "ara/common/mock_aracomproxybase.hpp"
#include "ara/core/mock_abort.hpp"
#include "ara/core/mock_initialization.hpp"
#include "ara/log/logger.h"
#include "ara/phm/mock_supervised_entityimpl.hpp"
#include "ara/runtime.hpp"
#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/mock_ceventhandler.hpp"
#include "bosch/vrte/stm/eh/mock_eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/mock_eventnames.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/fgm/mock_functiongroupmanager.hpp"
#include "bosch/vrte/stm/fgm/mock_functiongroupmanagerproject.hpp"
#include "bosch/vrte/stm/heap/mock_tracer.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_githash.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#include "bosch/vrte/stm/mock_semaphore.hpp"
#include "bosch/vrte/stm/mock_timeout.hpp"
#include "bosch/vrte/stm/mock_timeoutmain.hpp"
#include "bosch/vrte/stm/mock_timeouttypes.hpp"
#include "bosch/vrte/stm/persistency/mock_persistencyhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_idebugplugin.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_pluginmanager.hpp"
#include "bosch/vrte/stm/sh/mock_alivesupervision.hpp"
#include "bosch/vrte/stm/sh/mock_supervisionhandler.hpp"
#include "bosch/vrte/stm/sh/mock_supervisionhandlerproject.hpp"
#include "bosch/vrte/stm/smm/mock_sotastrategies.hpp"
#include "bosch/vrte/stm/smm/mock_statemachinemanager.h"
#include "bosch/vrte/stm/smm/mock_statemachinemanagerproject.h"
#include "std/mock_this_thread.hpp"
#include "utilities/mock_clock.hpp"
#include "utilities/mock_env.hpp"
#include "utilities/mock_exit.hpp"
#include "utilities/mock_ofstream.hpp"
#include "utilities/mock_perror.hpp"
#include "utilities/mock_pid.hpp"
#include "utilities/mock_signal.hpp"

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::StartsWith;
using ::testing::StrEq;

using namespace bosch::vrte::stm;

bosch::vrte::stm::ecucfg::CConfigManager::CConfigManager() {}
ara::phm::SupervisedEntityMock<ara::phm::Checkpoint>* ara::phm::supervisedEntityMockPtr = nullptr;

#define main main_ut
#define getenv getenvMock
#define setenv setenvMock
#define unsetenv unsetenvMock
#define exit exitMock
#define perror perrorMock
#define sigaction sigactionMock
#define sigemptyset sigemptysetMock
#define SteadyClock steady_clockMock
#define ofstream ofstreamMock
#define ostream ofstreamMock
#define cout coutMock
#define endl string("\n")  // convert endl to a usable type
#define this_thread Mock_this_threadDelegate
#define private public
#define getppid getppidMock
#define clock_gettime clock_gettimeMock
#include "src/main.cpp"
#undef private
#undef getenv
#undef setenv
#undef unsetenv
#undef main
#undef exit
#undef perror
#undef sigaction
#undef sigemptyset
#undef SteadyClock
#undef cout
#undef ostream
#undef ofstream
#undef endl
#undef localtime
#undef this_thread
#undef getppid

#define BOOT "boottime 000000000.000000 "
#define BOOT_STM BOOT "[STM] "

class Main_UT : public StateManagementTest
{
public:
    static void SetUpTestCase()
    {
        StateManagementTest::SetUpTestCase();
        HashString = strdup("githash");
    }
    static void TearDownTestCase()
    {
        StateManagementTest::TearDownTestCase();
        free(HashString);
    }
    void SetUp() override
    {
        debugPlugin = std::make_shared<bosch::vrte::stm::pluginmanager::TestDebugPlugin>();
        testPlugin  = std::make_shared<bosch::vrte::stm::pluginmanager::TestPlugin>();

        g_stop = false;
        EXPECT_CALL(*bosch::vrte::stm::g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        EXPECT_CALL(*bosch::vrte::stm::heap::g_MockTracerPtr, GetMaxUsedMemory()).WillRepeatedly(Return(0U));
        EXPECT_CALL(*g_MockOfStreamPtr, flush()).Times(AnyNumber());
        EXPECT_CALL(*g_MockOfStreamPtr, endl()).Times(AnyNumber());
        EXPECT_CALL(*g_MockOfStreamPtr, write(_)).Times(AnyNumber());
        EXPECT_CALL(*g_MockClockPtr, seconds()).WillRepeatedly(Return(0U));
        EXPECT_CALL(*g_MockClockPtr, nanoseconds()).WillRepeatedly(Return(0U));
        EXPECT_CALL(*g_mock_Semaphore, acquire(_)).WillRepeatedly(Return(true));
    }
    static ara::Runtime runtime;
    char**              get_args()
    {
        return (char**)args;
    }
    void expect_calls_main_before_run()
    {
        EXPECT_CALL(*g_mockCTimeoutMain, init(_, _, _)).Times(1);
        EXPECT_CALL(*g_mockCTimeoutMain, finish()).Times(1);
        EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupManagerProjectPtr, setReceivedShutdownFlagCallback(_))
            .Times(1);
        EXPECT_CALL(*g_MockEnvPtr, getenv(StrEq("STM_LOG_TO_STDOUT"))).WillOnce(Return(nullptr));
        EXPECT_CALL(*g_MockEnvPtr, getenv(StrEq("LOAD_STM_PLUGINS_PATH"))).WillOnce(Return(nullptr));
        EXPECT_CALL(*bosch::vrte::stm::g_mockCLogger, Init(_, _)).Times(1);
        EXPECT_CALL(*bosch::vrte::stm::g_MockGitHashPtr, GitHash()).WillOnce(Return(HashString));
        EXPECT_CALL(*bosch::vrte::stm::pluginmanager::mockCPluginManagerPtr,
                    load(std::string(pluginmanager::DEFAULT_LOAD_PLUGINS_PATH)))
            .Times(1);
        EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getExpectedAliveIndications)
            .WillOnce(Return(1));
        EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getAliveReferenceCycle)
            .WillOnce(Return(std::chrono::milliseconds(1)));
        EXPECT_CALL(*bosch::vrte::stm::eh::mockCEventHandlerPtr, registerClient(_)).Times(1);
        EXPECT_CALL(*bosch::vrte::stm::eh::mockCEventHandlerPtr, registerClient(_, _, _)).Times(AnyNumber());
        EXPECT_CALL(*g_MockSignalPtr, sigemptyset(_)).WillOnce(Return(0));
        EXPECT_CALL(*g_MockSignalPtr, sigaction(_, _, _)).WillOnce(Return(0));

        EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
        EXPECT_CALL(*ara::core::g_MockInstanceSpecifierPtr, Create(_))
            .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>(
                ara::core::InstanceSpecifier::CreateOriginal(ara::core::String("test")))));
        EXPECT_CALL(*ara::g_RuntimePtr, GetInstance(StrEq("/rb-stm"))).WillOnce(ReturnRef(runtime));
        EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmConfigParameter)
            .WillOnce(Return(false));
    }
    static void stop(const std::chrono::milliseconds&)
    {
        g_stop = true;
    }

    void expect_calls_main()
    {
        expect_calls_main_before_run();
        EXPECT_CALL(*bosch::vrte::stm::sh::mockCSupervisionHandlerPtr, run()).Times(1);
        EXPECT_CALL(*bosch::vrte::stm::smm::g_mockStateMachineManagerProject, run()).Times(1);
#ifdef CM_ACTIVATED
        EXPECT_CALL(*bosch::vrte::stm::cm::mockCComponentManagerPtr, run()).Times(1);
#endif
        EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupManagerProjectPtr, run()).Times(1);
        EXPECT_CALL(*std::g_mockthis_thread, sleep_for(_)).WillOnce(Invoke(stop));
        EXPECT_CALL(*bosch::vrte::stm::pluginmanager::mockCPluginManagerPtr, getAll)
            .WillOnce(Return(std::vector<std::weak_ptr<pluginmanager::CIPlugin>>{
                debugPlugin, testPlugin, std::shared_ptr<bosch::vrte::stm::pluginmanager::TestPlugin>(nullptr)}));
        EXPECT_CALL(*bosch::vrte::stm::sh::mockCSupervisionHandlerPtr, stop()).Times(1);
        EXPECT_CALL(*bosch::vrte::stm::eh::mockCEventHandlerPtr, stop()).Times(1);
        EXPECT_CALL(*bosch::vrte::stm::eh::mockCEventHandlerProjectPtr, destroyExternalInterfaces()).Times(1);
        EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize()).Times(1);
    }
    std::shared_ptr<bosch::vrte::stm::pluginmanager::TestDebugPlugin> debugPlugin;
    std::shared_ptr<bosch::vrte::stm::pluginmanager::TestPlugin>      testPlugin;
    static const char*                                                args[];
    static char*                                                      HashString;
};

const char*  Main_UT::args[]     = {"stm", nullptr};
char*        Main_UT::HashString = nullptr;
ara::Runtime Main_UT::runtime;

TEST_F(Main_UT, s_catch_signals_sigemptysetFails)
{
    EXPECT_CALL(*g_MockSignalPtr, sigemptyset(_)).WillOnce(Return(-1));
    CATCH_EXIT
    EXPECT_EQ(s_catch_signals(), EXIT_FAILURE);
}

TEST_F(Main_UT, s_catch_signals_sigactionFails)
{
    EXPECT_CALL(*g_MockSignalPtr, sigemptyset(_)).WillOnce(Return(0));
    EXPECT_CALL(*g_MockSignalPtr, sigaction(_, _, _)).WillOnce(Return(-1));
    CATCH_EXIT
    EXPECT_EQ(s_catch_signals(), EXIT_FAILURE);
}

TEST_F(Main_UT, s_catch_signals_success)
{
    EXPECT_CALL(*g_MockSignalPtr, sigemptyset(_)).WillOnce(Return(0));
    EXPECT_CALL(*g_MockSignalPtr, sigaction(_, _, _)).WillOnce(Return(0));
    EXPECT_EQ(s_catch_signals(), EXIT_SUCCESS);
}

TEST_F(Main_UT, signalHandler)
{
    siginfo_t sigInfo;
    auto      senderId = 1;
    sigInfo.si_pid     = senderId;
    set_received_shutdown_request_flag(true);
    EXPECT_CALL(*g_MockPidPtr, getppid()).WillRepeatedly(Return(senderId));
    for (int i = 0; i < SIGRTMAX; ++i)
    {
        g_stop = false;
        s_signal_action_handler(i, &sigInfo, nullptr);
        if (i == SIGTERM)
        {
            EXPECT_TRUE(g_stop);
        }
        else
        {
            EXPECT_FALSE(g_stop);
        }
    }
}

TEST_F(Main_UT, signalHandlerNagativeCases)
{
    EXPECT_CALL(*g_MockPidPtr, getppid()).Times(0);
    s_signal_action_handler(SIGTERM, nullptr, nullptr);
    EXPECT_FALSE(g_stop);

    siginfo_t sigInfo;
    auto      senderId          = 1;
    sigInfo.si_pid              = senderId;
    g_isReceivedShutdownRequest = false;
    EXPECT_CALL(*g_MockPidPtr, getppid()).Times(0);
    s_signal_action_handler(SIGTERM, &sigInfo, nullptr);
    EXPECT_FALSE(g_stop);

    sigInfo.si_pid              = senderId;
    g_isReceivedShutdownRequest = true;
    EXPECT_CALL(*g_MockPidPtr, getppid()).WillRepeatedly(Return(10));
    s_signal_action_handler(SIGTERM, &sigInfo, nullptr);
    EXPECT_FALSE(g_stop);
}

TEST_F(Main_UT, getLogger)
{
    ara::log::Logger logger;
    init_loggers();
    for (int i = 0; i < 2; ++i)
    {
        EXPECT_NO_THROW(logger = get_logger(CLogger::Context::Count));
        EXPECT_EQ(logger.GetId(), "ALL");
        EXPECT_NO_THROW(logger = get_logger(CLogger::Context::ALL));
        EXPECT_EQ(logger.GetId(), "ALL");
        EXPECT_NO_THROW(logger = get_logger(CLogger::Context::CM));
        EXPECT_EQ(logger.GetId(), "CM");
        EXPECT_NO_THROW(logger = get_logger(CLogger::Context::EH));
        EXPECT_EQ(logger.GetId(), "EH");
        EXPECT_NO_THROW(logger = get_logger(CLogger::Context::FGM));
        EXPECT_EQ(logger.GetId(), "FGM");
        EXPECT_NO_THROW(logger = get_logger(CLogger::Context::SMM));
        EXPECT_EQ(logger.GetId(), "SMM");
        EXPECT_NO_THROW(logger = get_logger(CLogger::Context::PLG));
        EXPECT_EQ(logger.GetId(), "PLG");
        EXPECT_NO_THROW(logger = get_logger(CLogger::Context::SH));
        EXPECT_EQ(logger.GetId(), "SH");
    }
}

TEST_F(Main_UT, firstTimeConstructorCLogToFileInstance)
{
    EXPECT_CALL(*g_MockOfStreamPtr, ofstreamConstructor(LOGFILE_PATH, std::ios::out | std::ios::trunc));
    EXPECT_NO_THROW(CLogToFile::getInstance());
    EXPECT_EQ(CLogToFile::getInstance().m_ostream, &std::coutMock);
}

TEST_F(Main_UT, setOutputFile)
{
    EXPECT_NO_THROW(CLogToFile::getInstance().setOutputFile());
    EXPECT_EQ(CLogToFile::getInstance().m_ostream, &CLogToFile::getInstance().m_fileStream);
}

TEST_F(Main_UT, getTimeString)
{
    EXPECT_CALL(*g_MockClockPtr, seconds())
        .WillOnce(Return(0U))
        .WillOnce(Return(17384564))
        .WillOnce(Return(std::numeric_limits<time_t>::max()))
        .WillOnce(Return(std::numeric_limits<time_t>::min()));
    EXPECT_CALL(*g_MockClockPtr, nanoseconds())
        .WillOnce(Return(0U))
        .WillOnce(Return(483U * 1000U * 1000U))
        .WillOnce(Return(std::numeric_limits<long>::max()))
        .WillOnce(Return(std::numeric_limits<long>::min()));
    char timeString[CLogToFile::TimeStringBufferSize];
    EXPECT_NO_THROW(CLogToFile::getInstance().getTimeString(timeString));
    EXPECT_EQ(0, ::strcmp(timeString, BOOT));
    EXPECT_NO_THROW(CLogToFile::getInstance().getTimeString(timeString));
    EXPECT_EQ(0, ::strcmp(timeString, "boottime 017384564.483000 "));
    // check worst case ever the print can result with max values
    char buffer[CLogToFile::TimeStringBufferSize * 2U];
    EXPECT_NO_THROW(CLogToFile::getInstance().getTimeString(buffer));
    EXPECT_TRUE(strlen(buffer) < CLogToFile::TimeStringBufferSize);
    sprintf(buffer, CLogToFile::BootTimeMessage, std::numeric_limits<time_t>::max(), std::numeric_limits<long>::max());
    EXPECT_TRUE(strlen(buffer) < CLogToFile::TimeStringBufferSize);
    // check worst case ever the print can result with min values
    EXPECT_NO_THROW(CLogToFile::getInstance().getTimeString(buffer));
    EXPECT_TRUE(strlen(buffer) < CLogToFile::TimeStringBufferSize);
    sprintf(buffer, CLogToFile::BootTimeMessage, std::numeric_limits<time_t>::min(), std::numeric_limits<long>::min());
    EXPECT_TRUE(strlen(buffer) < CLogToFile::TimeStringBufferSize);
}

TEST_F(Main_UT, writeLog_unknownContext_unknownLevel)
{
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq(BOOT))).Times(1);
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("[STM] [???] "))).Times(1);
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("unknown: "))).Times(1);
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("message"))).Times(1);
    EXPECT_CALL(*g_MockOfStreamPtr, endl()).Times(1);
    EXPECT_CALL(*g_MockOfStreamPtr, flush()).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::Count, CLogger::LogLevel::Count, "message"));
}

TEST_F(Main_UT, writeLog_AllValidContexts_unknownLevel)
{
    EXPECT_CALL(*g_MockOfStreamPtr, endl()).Times(8);
    EXPECT_CALL(*g_MockOfStreamPtr, flush()).Times(8);
     EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq(BOOT))).Times(8);
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("unknown: "))).Times(8);
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("message"))).Times(8);
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("[STM] [ALL] "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::ALL, CLogger::LogLevel::Count, "message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("[STM] [CM ] "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::CM, CLogger::LogLevel::Count, "message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("[STM] [EH ] "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::EH, CLogger::LogLevel::Count, "message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("[STM] [FGM] "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::FGM, CLogger::LogLevel::Count, "message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("[STM] [SMM] "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::SMM, CLogger::LogLevel::Count, "message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("[STM] [PLG] "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::PLG, CLogger::LogLevel::Count, "message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("[STM] [CFG] "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::CFG, CLogger::LogLevel::Count, "message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("[STM] [SH ] "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::SH, CLogger::LogLevel::Count, "message"));
}

TEST_F(Main_UT, writeLog_unknownContext_AllLevels)
{
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq(BOOT))).Times(6);
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("[STM] [???] "))).Times(6);
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("message"))).Times(6);
    EXPECT_CALL(*g_MockOfStreamPtr, endl()).Times(6);
    EXPECT_CALL(*g_MockOfStreamPtr, flush()).Times(6);
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("FATAL:   "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::Count, CLogger::LogLevel::Fatal, "message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("ERROR:   "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::Count, CLogger::LogLevel::Error, "message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("WARNING: "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::Count, CLogger::LogLevel::Warn, "message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("INFO:    "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::Count, CLogger::LogLevel::Info, "message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("DEBUG:   "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::Count, CLogger::LogLevel::Debug, "message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("VERBOSE: "))).Times(1);
    EXPECT_NO_THROW(CLogToFile::getInstance().writeLog(CLogger::Context::Count, CLogger::LogLevel::Verbose, "message"));
}

TEST_F(Main_UT, log_callback_aralog_AllLevels)
{
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq(BOOT))).Times(7);
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("[STM] [ALL] "))).Times(7);
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("other message"))).Times(7);
    EXPECT_CALL(*g_MockOfStreamPtr, endl()).Times(7);
    EXPECT_CALL(*g_MockOfStreamPtr, flush()).Times(7);

    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("FATAL:   "))).Times(1);
    EXPECT_NO_THROW(log_callback_aralog(CLogger::Context::ALL, CLogger::LogLevel::Fatal, "other message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("ERROR:   "))).Times(1);
    EXPECT_NO_THROW(log_callback_aralog(CLogger::Context::ALL, CLogger::LogLevel::Error, "other message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("WARNING: "))).Times(1);
    EXPECT_NO_THROW(log_callback_aralog(CLogger::Context::ALL, CLogger::LogLevel::Warn, "other message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("INFO:    "))).Times(1);
    EXPECT_NO_THROW(log_callback_aralog(CLogger::Context::ALL, CLogger::LogLevel::Info, "other message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("DEBUG:   "))).Times(1);
    EXPECT_NO_THROW(log_callback_aralog(CLogger::Context::ALL, CLogger::LogLevel::Debug, "other message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("VERBOSE: "))).Times(1);
    EXPECT_NO_THROW(log_callback_aralog(CLogger::Context::ALL, CLogger::LogLevel::Verbose, "other message"));
    EXPECT_CALL(*g_MockOfStreamPtr, write(StrEq("unknown: "))).Times(1);
    EXPECT_NO_THROW(log_callback_aralog(CLogger::Context::ALL, CLogger::LogLevel::Count, "other message"));
}

TEST_F(Main_UT, create_instance_specifier_failed)
{
    EXPECT_CALL(*ara::core::g_MockInstanceSpecifierPtr, Create(_))
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromError(
            ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    EXPECT_FALSE(create_instance_specifier());
}

TEST_F(Main_UT, create_instance_specifier_success)
{
    EXPECT_CALL(*ara::core::g_MockInstanceSpecifierPtr, Create(_))
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>(
            ara::core::InstanceSpecifier::CreateOriginal(ara::core::String("test")))));
    EXPECT_TRUE(create_instance_specifier());
}

TEST_F(Main_UT, init_ara_core_failed)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    EXPECT_NO_THROW(init_ara_core());
}

TEST_F(Main_UT, init_ara_core_success)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_NO_THROW(init_ara_core());
}

TEST_F(Main_UT, init_log_successfully_read_loglevel)
{
    char envContent[] = "";
    EXPECT_CALL(*g_MockEnvPtr, getenv(StrEq("STM_LOG_TO_STDOUT"))).WillOnce(Return(envContent));
    EXPECT_CALL(*bosch::vrte::stm::g_mockCLogger, Init(_, CLogger::LogLevel::Error));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmLogLevel)
        .WillOnce(DoAll(SetArgReferee<0>(CLogger::LogLevel::Error), Return(true)));
    EXPECT_CALL(*bosch::vrte::stm::g_mockCLogger, trace(_, _, StartsWith("Read log-level from configuration: 2")));

    bosch::vrte::stm::ecucfg::CConfigManagerProject config;
    EXPECT_NO_THROW(init_log(config));
}

TEST_F(Main_UT, init_log_failed_reading_loglevel)
{
    char envContent[] = "";
    EXPECT_CALL(*g_MockEnvPtr, getenv(StrEq("STM_LOG_TO_STDOUT"))).WillOnce(Return(envContent));
    EXPECT_CALL(*bosch::vrte::stm::g_mockCLogger, Init(_, CLogger::LogLevel::Verbose));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmLogLevel).WillOnce(Return(false));
    EXPECT_CALL(*bosch::vrte::stm::g_mockCLogger,
                trace(_, _, StartsWith("Reading log-level from configuration failed. Using default value: 6")));

    bosch::vrte::stm::ecucfg::CConfigManagerProject config;
    EXPECT_NO_THROW(init_log(config));
}

TEST_F(Main_UT, init_log_no_stdout)
{
    EXPECT_CALL(*g_MockEnvPtr, getenv(StrEq("STM_LOG_TO_STDOUT"))).WillOnce(Return(nullptr));
    EXPECT_CALL(*bosch::vrte::stm::g_mockCLogger, Init(_, CLogger::LogLevel::Info));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmLogLevel)
        .WillOnce(DoAll(SetArgReferee<0>(CLogger::LogLevel::Info), Return(true)));

    bosch::vrte::stm::ecucfg::CConfigManagerProject config;
    EXPECT_NO_THROW(init_log(config));
}

TEST_F(Main_UT, load_plugins_defaultPath)
{
    bosch::vrte::stm::pluginmanager::CPluginManager pluginManager;
    EXPECT_CALL(*g_MockEnvPtr, getenv(StrEq("LOAD_STM_PLUGINS_PATH"))).WillOnce(Return(nullptr));
    EXPECT_CALL(*bosch::vrte::stm::pluginmanager::mockCPluginManagerPtr,
                load(std::string(pluginmanager::DEFAULT_LOAD_PLUGINS_PATH)))
        .Times(1);
    EXPECT_NO_THROW(load_plugins(pluginManager));
}

TEST_F(Main_UT, load_plugins_environmentPath)
{
    bosch::vrte::stm::pluginmanager::CPluginManager pluginManager;
    EXPECT_CALL(*g_MockEnvPtr, getenv(StrEq("LOAD_STM_PLUGINS_PATH"))).WillOnce(Return(strdup("envpath")));
    EXPECT_CALL(*bosch::vrte::stm::pluginmanager::mockCPluginManagerPtr, load(std::string("envpath"))).Times(1);
    EXPECT_NO_THROW(load_plugins(pluginManager));
}

TEST_F(Main_UT, deinitialize_ara_core_failed)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    EXPECT_NO_THROW(deinitialize_ara_core());
}

TEST_F(Main_UT, deinitialize_ara_core_success)
{
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_NO_THROW(deinitialize_ara_core());
}

TEST_F(Main_UT, main_init_ara_core_fails)
{
    EXPECT_CALL(*g_mockCLogger, Init(_, _)).Times(1);
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getStmLogLevel(_)).WillOnce(Return(false));
    EXPECT_CALL(*g_MockEnvPtr, getenv(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    EXPECT_NE(0, main_ut(1, get_args()));
}

TEST_F(Main_UT, main_create_instance_specifier_fails)
{
    EXPECT_CALL(*g_mockCLogger, Init(_, _)).Times(1);
    EXPECT_CALL(*g_MockEnvPtr, getenv(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getStmLogLevel(_)).WillOnce(Return(false));
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*ara::core::g_MockInstanceSpecifierPtr, Create(_))
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>::FromError(
            ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_EQ(EXIT_FAILURE, main_ut(1, get_args()));
}

TEST_F(Main_UT, main_s_catch_signals_fails)
{
    EXPECT_CALL(*g_mockCLogger, Init(_, _)).Times(1);
    EXPECT_CALL(*g_MockEnvPtr, getenv(_)).WillOnce(Return(nullptr));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getStmLogLevel(_)).WillOnce(Return(false));
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Initialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*ara::core::g_MockInstanceSpecifierPtr, Create(_))
        .WillOnce(Return(ara::core::Result<ara::core::InstanceSpecifier>(
            ara::core::InstanceSpecifier::CreateOriginal(ara::core::String("test")))));
    EXPECT_CALL(*g_MockSignalPtr, sigemptyset(_)).WillOnce(Return(-1));
    EXPECT_CALL(*g_araCoreInitializationMockPtr, Deinitialize).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_EQ(EXIT_FAILURE, main_ut(1, get_args()));
}

TEST_F(Main_UT, main_run_fails)
{
    expect_calls_main_before_run();
    EXPECT_CALL(*bosch::vrte::stm::eh::mockCEventHandlerPtr, run()).WillOnce(Return(false));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, reloadEcuCfg).WillOnce(Return(false));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmLogLevel)
        .WillOnce(DoAll(SetArgReferee<0>(CLogger::LogLevel::Info), Return(true)));
    EXPECT_NE(0, main_ut(1, get_args()));
}

TEST_F(Main_UT, main_run_noEcuCfgLoaded)
{
    expect_calls_main();
    EXPECT_CALL(*bosch::vrte::stm::eh::mockCEventHandlerPtr, run()).WillOnce(Return(true));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, reloadEcuCfg).WillOnce(Return(false));
#ifdef STM_SAFE_MEMORY_ALLOCATOR
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmSafeMemoryPoolSize)
        .WillOnce(Return(size_t(16)));
#endif

#ifdef CM_ACTIVATED
    EXPECT_CALL(*bosch::vrte::stm::pluginmanager::mockCPluginPtr, run(_, _, _, _)).Times(1);
#else
    EXPECT_CALL(*bosch::vrte::stm::pluginmanager::mockCPluginPtr, run(_, _, _)).Times(1);
#endif
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmLogLevel)
        .WillOnce(DoAll(SetArgReferee<0>(CLogger::LogLevel::Info), Return(true)));
    EXPECT_EQ(0, main_ut(1, get_args()));
}

TEST_F(Main_UT, main_run_ReportExecutionState_fails)
{
    expect_calls_main();
    EXPECT_CALL(*bosch::vrte::stm::eh::mockCEventHandlerPtr, run()).WillOnce(Return(true));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, reloadEcuCfg).WillOnce(Return(true));
#ifdef STM_SAFE_MEMORY_ALLOCATOR
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmSafeMemoryPoolSize)
        .WillOnce(Return(size_t(16)));
#endif
    EXPECT_CALL(*bosch::vrte::stm::eh::mockCEventHandlerProjectPtr, runExternalInterfaces()).Times(1);
    EXPECT_CALL(*ara::exec::g_executionClientMockPtr, ReportExecutionState(_))
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
#ifdef CM_ACTIVATED
    EXPECT_CALL(*bosch::vrte::stm::pluginmanager::mockCPluginPtr, run(_, _, _, _)).Times(1);
#else
    EXPECT_CALL(*bosch::vrte::stm::pluginmanager::mockCPluginPtr, run(_, _, _)).Times(1);
#endif
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmLogLevel)
        .WillOnce(DoAll(SetArgReferee<0>(CLogger::LogLevel::Info), Return(true)));
    EXPECT_EQ(0, main_ut(1, get_args()));
}


TEST_F(Main_UT, main_run_but_diagnostic_hangs)
{
    expect_calls_main();
    EXPECT_CALL(*g_mock_Semaphore, acquire(_)).WillOnce(Return(false));
    EXPECT_CALL(*bosch::vrte::stm::eh::mockCEventHandlerPtr, run()).WillOnce(Return(true));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, reloadEcuCfg).WillOnce(Return(true));
#ifdef STM_SAFE_MEMORY_ALLOCATOR
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmSafeMemoryPoolSize)
        .WillOnce(Return(size_t(16)));
#endif
    EXPECT_CALL(*bosch::vrte::stm::eh::mockCEventHandlerProjectPtr, runExternalInterfaces()).Times(1);
    EXPECT_CALL(*ara::exec::g_executionClientMockPtr, ReportExecutionState(_))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
#ifdef CM_ACTIVATED
    EXPECT_CALL(*bosch::vrte::stm::pluginmanager::mockCPluginPtr, run(_, _, _, _)).Times(1);
#else
    EXPECT_CALL(*bosch::vrte::stm::pluginmanager::mockCPluginPtr, run(_, _, _)).Times(1);
#endif
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmLogLevel)
        .WillOnce(DoAll(SetArgReferee<0>(CLogger::LogLevel::Info), Return(true)));
    EXPECT_CALL(*bosch::vrte::stm::heap::g_MockTracerPtr, GetMaxUsedMemory()).WillOnce(Return(1000000U));
    EXPECT_CALL(*g_MockOfStreamPtr, write(::testing::HasSubstr("wait for diagmonitor runs into timeout")));
    EXPECT_EQ(0, main_ut(1, get_args()));
}

TEST_F(Main_UT, main_run)
{
    expect_calls_main();
    EXPECT_CALL(*bosch::vrte::stm::eh::mockCEventHandlerPtr, run()).WillOnce(Return(true));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, reloadEcuCfg).WillOnce(Return(true));
#ifdef STM_SAFE_MEMORY_ALLOCATOR
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmSafeMemoryPoolSize)
        .WillOnce(Return(size_t(16)));
#endif
    EXPECT_CALL(*bosch::vrte::stm::eh::mockCEventHandlerProjectPtr, runExternalInterfaces()).Times(1);
    EXPECT_CALL(*ara::exec::g_executionClientMockPtr, ReportExecutionState(_))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
#ifdef CM_ACTIVATED
    EXPECT_CALL(*bosch::vrte::stm::pluginmanager::mockCPluginPtr, run(_, _, _, _)).Times(1);
#else
    EXPECT_CALL(*bosch::vrte::stm::pluginmanager::mockCPluginPtr, run(_, _, _)).Times(1);
#endif
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCConfigManagerProjectPtr, getStmLogLevel)
        .WillOnce(DoAll(SetArgReferee<0>(CLogger::LogLevel::Info), Return(true)));
    EXPECT_CALL(*bosch::vrte::stm::heap::g_MockTracerPtr, GetMaxUsedMemory()).WillOnce(Return(1000000U));
    EXPECT_CALL(*g_MockOfStreamPtr, write(::testing::HasSubstr("maximum allocated memory: 1000000")));
    EXPECT_EQ(0, main_ut(1, get_args()));
}
