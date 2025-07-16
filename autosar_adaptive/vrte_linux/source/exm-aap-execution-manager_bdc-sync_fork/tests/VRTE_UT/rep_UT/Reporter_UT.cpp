//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      Reporter_UT.cpp
 *  \brief     REP Test Cases
 *  \copyright Robert Bosch GmbH  2018
 *  \author    David Sperber
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "rep/Reporter.hpp"
#include "mocks/Mock_IExecInstanceStaticDataAccessor.hpp"
#include "mocks/Mock_IMutex.hpp"
#include "utils/AppInstId.hpp"
#include "utils/Mutex.hpp"

namespace exm
{
namespace rep
{
    bool error_critical_called = false;
    bool error_app_called = false;

    void ErrorCritical(ICriticalError::CriticalError errortype, utils::IMutex& fdlock)
    {
        (void) errortype;   // suppress unused variable warning
        (void) fdlock;      // suppress unused variable warning
        error_critical_called = true;
    }

    void ErrorApp(IApplicationError::ApplicationError errortype, AppInstId appid, const void* const errordata, utils::IMutex& fdlock)
    {
       (void)errortype;   // suppress unused variable warning
       (void)appid;       // suppress unused variable warning
       (void)errordata;   // suppress unused variable warning
       (void) fdlock;     // suppress unused variable warning
       error_app_called = true;
    }
}
namespace testing
{


/// @brief Fixture for Reporter unit testing
///
/// @page Reporter_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Reporter_UT
///      :id: TS_UT_Reporter
///      :status: accepted
///      :tests:
///         SC_EXM_REP
///
///      **Test Scope**
///
///          This component test is focusing on Reporterss.
///
///      **Test Design**
///
///          Google test with mocked interfaces for Reporter_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: Reporter_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Reporter_UT
class Reporter_UT: public ::testing::Test
{
public:
    Mock_IExecInstanceStaticDataAccessor accessor_mock;
    utils::Mutex lock;
    rep::Reporter rep{accessor_mock, lock};

    virtual void SetUp()
    {
        // return OK to reach else block in report function
        EXPECT_CALL(accessor_mock, GetExecutableName(AppInstId::FIRST_VALID_ID, ::testing::_))
                                .WillRepeatedly(::testing::Return(StdReturnType::OK));
        // return !OK to reach if block in report function
        EXPECT_CALL(accessor_mock, GetExecutableName(AppInstId::INVALID, ::testing::_))
                        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));
    }

};

/// @page Reporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Do nothing, no error expected**
///
/// @endverbatim
/// @}
TEST_F(Reporter_UT, DoNothing)
{
    // do nothing, appart of calling the constructor/destructor
}

/// @page Reporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Checks critical error report**
///
/// @endverbatim
/// @}
TEST_F(Reporter_UT, CheckCriticalError)
{

    rep.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::GENERAL_ERROR), "GENERAL_ERROR");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::INVALID_ARGUMENT), "INVALID_ARGUMENT");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::INVALID_STATE);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::INVALID_STATE), "INVALID_STATE");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::MUTEX_ERROR);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::MUTEX_ERROR), "MUTEX_ERROR");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE), "OUT_OF_RESOURCE");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::POSIX_ERROR), "POSIX_ERROR");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::SERVICE_ERROR), "SERVICE_ERROR");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::STARTUP_ERROR);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::STARTUP_ERROR), "STARTUP_ERROR");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::TIMEOUT);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::TIMEOUT), "TIMEOUT");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(static_cast<rep::ICriticalError::CriticalError>(9));
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(static_cast<rep::ICriticalError::CriticalError>(9)), "Unknown Error");
    ASSERT_TRUE(rep::error_critical_called);

}

/// @page Reporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Checks application error report**
///
/// @endverbatim
/// @}
TEST_F(Reporter_UT, CheckAppError)
{
    const void* const errordata = nullptr;

    rep.report(rep::IApplicationError::ApplicationError::GENERAL_ERROR,
            AppInstId::INVALID, errordata);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::GENERAL_ERROR),"GENERAL_ERROR");
    ASSERT_FALSE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::GENERAL_ERROR,
            AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::GENERAL_ERROR),"GENERAL_ERROR");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::ENTER_TIMEOUT,
            AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::ENTER_TIMEOUT),"ENTER_TIMEOUT");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::EXIT_TIMEOUT,
            AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::EXIT_TIMEOUT),"EXIT_TIMEOUT");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::UNEXPECTED_TERMINATION,
            AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::UNEXPECTED_TERMINATION),"UNEXPECTED_TERMINATION");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::CHANGE_TO_RUNNING_ERROR,
            AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::CHANGE_TO_RUNNING_ERROR),"CHANGE_TO_RUNNING_ERROR");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR,
            AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR),"CHANGE_TO_TERMINATING_ERROR");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::TERMINATE_TIMEOUT_ERROR,
            AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::TERMINATE_TIMEOUT_ERROR),"TERMINATE_TIMEOUT_ERROR");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::TERMINATE_ERROR,
            AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::TERMINATE_ERROR),"TERMINATE_ERROR");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::FATAL_ERROR,
            AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::FATAL_ERROR),"FATAL_ERROR");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(static_cast<rep::IApplicationError::ApplicationError>(9),
            AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(static_cast<rep::IApplicationError::ApplicationError>(9)),"Unknown Error");
    ASSERT_TRUE(rep::error_app_called);

}

}
}
