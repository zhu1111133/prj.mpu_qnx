//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// \file      APW_Core_UT.cpp
/// \brief     APW Unit Test Cases
/// \copyright Robert Bosch GmbH  2018
///

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include <pthread.h>

#include "function_replacement/Thread.hpp"
#include "function_replacement/Stdio.hpp"
#include "function_replacement/Mutex.hpp"

// mocks
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IAppInstanceLauncher.hpp"
#include "mocks/Mock_IAppInstanceWorkerNotificator.hpp"

// Hack to ensure calls to private methods are possible
#define private public

#include "apw/ApplicationWorker.hpp"        // component under test
#include "apw/ApplicationWorkerRequest.hpp" // component under test

#undef private

namespace exm
{
namespace testing
{

/// @brief Fixture for Application Worker testing

/// @page APW_Core_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APW_Core_UT
///      :id: TS_UT_APW_Core
///      :status: accepted
///      :tests: SC_EXM_APW
///
///      **Test Scope**
///
///           This unit test case is to verify process request.
///
///      **Test Design**
///
///          Google test with mocked interfaces for APW_Core_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: APW_Core_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    APW_Core_UT
class APW_Core_UT : public ::testing::Test
{
public:
    /*! \brief APW Test Constructor
     *
     */
    APW_Core_UT() : criticalError(), apl(), appworker(apl, criticalError) {}

    /*! \brief APW Set State Test Destructor
     *
     */
    virtual ~APW_Core_UT()
    {
        // intentionally left blank
    }

    /*! \brief REP Interface Mock */
    Mock_ICriticalError criticalError;

    /*! \brief Notificator Interface Mock */
    Mock_IAppInstanceWorkerNotificator appInsWorkerNotif1;
    Mock_IAppInstanceWorkerNotificator appInsWorkerNotif2;

    /*! \brief Application Launcher Mock */
    Mock_IAppInstanceLauncher apl;

    /*! \brief Component Under Test */
    apw::ApplicationWorker appworker;
};

/// @page APW_Core_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail GetFreeRequest when locking fails**
///
/// @endverbatim
/// @}
TEST_F(APW_Core_UT, FailGetFreeRequestWhenLockingFails)
{
    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(1);
    FailLockingIn(1);
    EXPECT_EQ(appworker.GetFreeRequest(&appInsWorkerNotif1), nullptr);
}

/// @page APW_Core_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Partially fail GetFreeRequest when unlocking fails.**
///
/// @endverbatim
/// @}
TEST_F(APW_Core_UT, PartiallyFailGetFreeRequestWhenUnlockingFails)
{
    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(1);
    FailUnlockingIn(1);
    EXPECT_NE(appworker.GetFreeRequest(&appInsWorkerNotif1), nullptr);
}

/// @page APW_Core_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail FreeRequest when passing nullptr.**
///
/// @endverbatim
/// @}
TEST_F(APW_Core_UT, FailFreeRequestWhenPassingNullptr)
{
    EXPECT_ERR(appworker.FreeRequest(nullptr));
}

/// @page APW_Core_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail FreeRequest when locking fails.**
///
/// @endverbatim
/// @}
TEST_F(APW_Core_UT, FailFreeRequestWhenLockingFails)
{
    exm::apw::ApplicationWorkerRequest* request = appworker.GetFreeRequest(&appInsWorkerNotif1);
    FailLockingIn(1);
    EXPECT_ERR(appworker.FreeRequest(request));
}

/// @page APW_Core_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail FreeRequest when unlocking fails.**
///
/// @endverbatim
/// @}
TEST_F(APW_Core_UT, FailFreeRequestWhenUnlockingFails)
{
    exm::apw::ApplicationWorkerRequest* request = appworker.GetFreeRequest(&appInsWorkerNotif1);
    FailUnlockingIn(1);
    EXPECT_ERR(appworker.FreeRequest(request));
}
}
}
