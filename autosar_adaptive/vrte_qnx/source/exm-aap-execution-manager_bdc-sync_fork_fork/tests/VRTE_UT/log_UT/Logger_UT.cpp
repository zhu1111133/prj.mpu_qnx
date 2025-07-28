
//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Logger_UT.cpp
/// @brief     Unit tests for the Logger class
/// @author    Arnaud Riess
//====================================================================================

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
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This test is focusing on Logger.
///
///      **Test Design**
///
///         Google test with mocked interfaces for Logger_UT class.
///
///         The following parameter has been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | severity            | Valid        | [-1 <= 0 <= UINT8_MAX]           | | -1: `Logger_checkforBoundary`_                                |
///         |                     |              |                                  | | 0: `Logger_checkforBoundary`_                                 |
///         |                     |              |                                  | | UINT8_MAX: `Logger_checkforBoundary`_                         |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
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
    log::LogStop();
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

    EXPECT_CALL(logger, Log(::testing::_, ::testing::_)).Times(3);
    EXPECT_CALL(ILogStaticDataAccessor, GetProcessName(::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::DoAll(::testing::SetArgPointee<1>(&procename[0]), ::testing::Return(StdReturnType::OK)));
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

    EXPECT_CALL(logger, Log(::testing::_, ::testing::_)).Times(0);
    EXPECT_CALL(ILogStaticDataAccessor, GetProcessName(::testing::_, ::testing::_)).Times(0);
    EXPECT_CALL(IFuncGroupUniqueIdTranslator, GetFuncGroup(::testing::_, ::testing::_)).Times(0);
    EXPECT_CALL(IFuncGroupUniqueIdTranslator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_)).Times(0);
    EXPECT_CALL(logger, Lock()).Times(1);
    EXPECT_CALL(logger, Unlock()).Times(1);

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
/// **Test case: Boundary checks of the severity parameter of the SetLogLevel method**
///
/// @endverbatim
/// @}
TEST(Logger_UT, Logger_checkforBoundary)
{
    log::ILog::SetLogLevel(static_cast<Severity>(-1));
    log::ILog::SetLogLevel(static_cast<Severity>(0));
    log::ILog::SetLogLevel(static_cast<Severity>(UINT8_MAX));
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

    EXPECT_CALL(logger, Log(::testing::_, ::testing::_)).Times(1);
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

    EXPECT_CALL(logger, Log(::testing::_, ::testing::_)).Times(1);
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

    EXPECT_CALL(logger, Log(::testing::_, ::testing::_)).Times(1);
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

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test to verify logger Log with invalid Severity**
///
/// @endverbatim
/// @}
TEST(Logger_UT, LogwithInvalidSeverity)
{
    log::Logger logger;
    log::ILog& ilogger = logger;
    log::MessageString msg;

    ilogger.Log(static_cast<exm::Severity>(0x04), msg);
}

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test to verify logger stop**
///
/// @endverbatim
/// @}
TEST(Logger_UT, LogStop)
{
    ::testing::NiceMock<exm::testing::Mock_ILogStaticDataAccessor> ILogStaticDataAccessor;
    ::testing::NiceMock<exm::testing::Mock_IFuncGroupUniqueIdTranslator> IFuncGroupUniqueIdTranslator;
    log::Logger logger;
    log::ILog& ilogger = logger;

    log::ILog::SetLogger(ilogger, ILogStaticDataAccessor, IFuncGroupUniqueIdTranslator);

    log::Log(Severity::INFO, "text");
    log::LogStop();
    log::Log(Severity::INFO, "text");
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

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Calling ClearLogger()**
///
/// @endverbatim
/// @}
TEST(Logger_UT, ClearLogger)
{
    log::ILog::ClearLogger();
}

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Calling AppLog() with processAccessor Null**
///
/// @endverbatim
/// @}
TEST(Logger_UT, AppLogprocessAccessorNull)
{
    exm::log::ILogStaticDataAccessor* ILogStaticDataAccessor = nullptr;
    ::testing::NiceMock<exm::testing::Mock_IFuncGroupUniqueIdTranslator> IFuncGroupUniqueIdTranslator;
    ::testing::NiceMock<exm::testing::Mock_ILog> logger;

    log::ILog::SetLogger(logger, *ILogStaticDataAccessor, IFuncGroupUniqueIdTranslator);
    log::AppLog(Severity::INFO, AppInstId::FIRST_VALID_ID, "text");
}

/// @page Logger_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Calling FunGroupLog() with funcGroupAccessor NULL**
///
/// @endverbatim
/// @}
TEST(Logger_UT, FunGroupLogfuncGroupAccessorNull)
{
    ::testing::NiceMock<exm::testing::Mock_ILogStaticDataAccessor> ILogStaticDataAccessor;
    exm::fga::IFuncGroupUniqueIdTranslator* IFuncGroupUniqueIdTranslator = nullptr;
    ::testing::NiceMock<exm::testing::Mock_ILog> logger;

    log::ILog::SetLogger(logger, ILogStaticDataAccessor, *IFuncGroupUniqueIdTranslator);
    log::FunGroupLog(Severity::INFO, FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID, "text");
}

} // namespace testing
} // namespace exm
