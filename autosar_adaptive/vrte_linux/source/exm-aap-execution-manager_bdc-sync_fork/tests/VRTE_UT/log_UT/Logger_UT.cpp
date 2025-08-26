
//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     Log Test
 *  \copyright Robert Bosch GmbH 2020
 *  \author    Arnaud Riess
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "TestMacros.hpp"
#include "gtest/gtest.h"

// under test
#include "log/ILog.hpp"
#include "log/Log.hpp"
#include "log/Logger.hpp"

#include "mocks/Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "mocks/Mock_ILog.hpp"
#include "mocks/Mock_ILogStaticDataAccessor.hpp"

namespace exm
{
namespace testing
{

/// @brief Fixture for Logger unit testing
///
/// @page Logger_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Logger_UT
///      :id: TS_UT_Logger
///      :status: accepted
///      :tests:
///         SC_EXM_LOG
///
///      **Test Scope**
///
///          This test is focusing on Logger.
///
///      **Test Design**
///
///          Google test with mocked interfaces for Logger_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: Logger_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Format Null**
///
/// @endverbatim
/// @}
TEST(Logger_UT, FormatNull)
{
    log::Log(Severity::INFO, nullptr);
    log::AppLog(Severity::INFO, AppInstId::FIRST_VALID_ID, nullptr);
    log::FunGroupLog(Severity::INFO, FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID, nullptr);
}

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Logger Null**
///
/// @endverbatim
/// @}
TEST(Logger_UT, LoggerNull)
{
    log::Log(Severity::INFO, "text");
    log::AppLog(Severity::INFO, AppInstId::FIRST_VALID_ID, "text");
    log::FunGroupLog(Severity::INFO, FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID, "text");
    ASSERT_OK(log::LockLogger());
    ASSERT_OK(log::UnlockLogger());
}

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Logger Ok**
///
/// @endverbatim
/// @}
TEST(Logger_UT, LoggerOk)
{
    char procename[512] = "SomeName";

    ::testing::NiceMock<exm::testing::Mock_ILogStaticDataAccessor> ILogStaticDataAccessor;
    ::testing::NiceMock<exm::testing::Mock_IFuncGroupUniqueIdTranslator> IFuncGroupUniqueIdTranslator;
    ::testing::NiceMock<exm::testing::Mock_ILog> logger;

    EXPECT_CALL(logger, Log(::testing::_, ::testing::_))
        .Times(3);
    EXPECT_CALL(ILogStaticDataAccessor, GetProcessName(::testing::_, ::testing::_))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::SetArgPointee<1>(&procename[0]), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(IFuncGroupUniqueIdTranslator, GetFuncGroup(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(IFuncGroupUniqueIdTranslator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::OK));

    log::ILog::SetLogger(logger, ILogStaticDataAccessor, IFuncGroupUniqueIdTranslator);

    log::Log(Severity::INFO, "text");
    log::AppLog(Severity::INFO, AppInstId::FIRST_VALID_ID, "text");
    log::FunGroupLog(Severity::INFO, FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID, "text");
    ASSERT_OK(log::LockLogger());
    ASSERT_OK(log::UnlockLogger());
}

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Logger No Log Below Severity**
///
/// @endverbatim
/// @}
TEST(Logger_UT, LoggerNoLogBelowSeverity)
{
    ::testing::NiceMock<exm::testing::Mock_ILogStaticDataAccessor> ILogStaticDataAccessor;
    ::testing::NiceMock<exm::testing::Mock_IFuncGroupUniqueIdTranslator> IFuncGroupUniqueIdTranslator;
    ::testing::NiceMock<exm::testing::Mock_ILog> logger;

    EXPECT_CALL(logger, Log(::testing::_, ::testing::_))
        .Times(0);
    EXPECT_CALL(ILogStaticDataAccessor, GetProcessName(::testing::_, ::testing::_))
        .Times(0);
    EXPECT_CALL(IFuncGroupUniqueIdTranslator, GetFuncGroup(::testing::_, ::testing::_))
        .Times(0);
    EXPECT_CALL(IFuncGroupUniqueIdTranslator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
        .Times(0);
    EXPECT_CALL(logger, Lock())
        .Times(1);
    EXPECT_CALL(logger, Unlock())
        .Times(1);

    log::ILog::SetLogger(logger, ILogStaticDataAccessor, IFuncGroupUniqueIdTranslator);

    log::ILog::SetLogLevel(Severity::WARN);

    log::Log(Severity::INFO, "text");
    log::AppLog(Severity::INFO, AppInstId::FIRST_VALID_ID, "text");
    log::FunGroupLog(Severity::INFO, FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID, "text");
    ASSERT_OK(log::LockLogger());
    ASSERT_OK(log::UnlockLogger());

    log::ILog::SetLogLevel(Severity::INFO);
}

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Logger Get Fg Name Fails**
///
/// @endverbatim
/// @}
TEST(Logger_UT, LoggerGetFgNameFails)
{
    ::testing::NiceMock<exm::testing::Mock_ILogStaticDataAccessor> ILogStaticDataAccessor;
    ::testing::NiceMock<exm::testing::Mock_IFuncGroupUniqueIdTranslator> IFuncGroupUniqueIdTranslator;
    ::testing::NiceMock<exm::testing::Mock_ILog> logger;

    EXPECT_CALL(logger, Log(::testing::_, ::testing::_))
        .Times(1);
    EXPECT_CALL(IFuncGroupUniqueIdTranslator, GetFuncGroup(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(IFuncGroupUniqueIdTranslator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    log::ILog::SetLogger(logger, ILogStaticDataAccessor, IFuncGroupUniqueIdTranslator);

    log::FunGroupLog(Severity::INFO, FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID, "text");
}

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Logger Get Process Name Fails**
///
/// @endverbatim
/// @}
TEST(Logger_UT, LoggerGetProcessNameFails)
{
    char procename[512] = "SomeName";

    ::testing::NiceMock<exm::testing::Mock_ILogStaticDataAccessor> ILogStaticDataAccessor;
    ::testing::NiceMock<exm::testing::Mock_IFuncGroupUniqueIdTranslator> IFuncGroupUniqueIdTranslator;
    ::testing::NiceMock<exm::testing::Mock_ILog> logger;

    EXPECT_CALL(logger, Log(::testing::_, ::testing::_))
        .Times(1);
    EXPECT_CALL(ILogStaticDataAccessor, GetProcessName(::testing::_, ::testing::_))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::SetArgPointee<1>(&procename[0]), ::testing::Return(StdReturnType::GENERAL_ERROR)));

    log::ILog::SetLogger(logger, ILogStaticDataAccessor, IFuncGroupUniqueIdTranslator);

    log::AppLog(Severity::INFO, AppInstId::FIRST_VALID_ID, "text");
}

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Logger GetProcessName Returns Nullptr**
///
/// @endverbatim
/// @}
TEST(Logger_UT, LoggerGetProcessNameReturnsNullptr)
{
    ::testing::NiceMock<exm::testing::Mock_ILogStaticDataAccessor> ILogStaticDataAccessor;
    ::testing::NiceMock<exm::testing::Mock_IFuncGroupUniqueIdTranslator> IFuncGroupUniqueIdTranslator;
    ::testing::NiceMock<exm::testing::Mock_ILog> logger;

    EXPECT_CALL(logger, Log(::testing::_, ::testing::_))
        .Times(1);
    EXPECT_CALL(ILogStaticDataAccessor, GetProcessName(::testing::_, ::testing::_))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::SetArgPointee<1>(nullptr), ::testing::Return(StdReturnType::OK)));

    log::ILog::SetLogger(logger, ILogStaticDataAccessor, IFuncGroupUniqueIdTranslator);

    log::AppLog(Severity::INFO, AppInstId::FIRST_VALID_ID, "text");
}

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test to verify logger lock and unlock**
///
/// @endverbatim
/// @}
TEST(Logger_UT, log)
{
    log::Logger logger;
    log::ILog& ilogger = logger;
    log::MessageString msg;

    ilogger.Log(exm::Severity::DEBUG, msg);
    ilogger.Log(exm::Severity::INFO, msg);
    ilogger.Log(exm::Severity::WARN, msg);
    ilogger.Log(exm::Severity::ERROR, msg);

    ASSERT_OK(ilogger.Lock());
    ASSERT_OK(ilogger.Unlock());
}

#if defined(LOGGER_TYPE_ARALOG)
/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test to catch failing instance of logger lock and unlock**
/// Flush mutex locking only implemented if ARALOG is used, see also Defect 446345.
///
/// @endverbatim
/// @}
TEST(Logger_UT, FailLockUnlock)
{
    log::Logger logger;
    log::ILog& ilogger = logger;
    log::MessageString msg;

    FailLockingIn(1);
    ASSERT_ERR(ilogger.Lock());
    FailUnlockingIn(1);
    ASSERT_ERR(ilogger.Unlock());
}
#endif

}
}
