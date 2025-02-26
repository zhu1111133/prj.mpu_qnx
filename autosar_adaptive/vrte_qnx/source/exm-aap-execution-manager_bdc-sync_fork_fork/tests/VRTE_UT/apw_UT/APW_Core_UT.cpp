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
/// @file      APW_Core_UT.cpp
/// @brief     Unit tests for the ApplicationWorker class
/// @author    Denis Gurita
//====================================================================================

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
///      :tags:
///         no_test_equi_class,
///         no_test_boundary,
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
///         This unit test case is to verify process request.
///
///      **Test Design**
///
///         Google test with mocked interfaces for APW_Core_UT class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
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

/// @page APW_Core_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Start when locking fails.**
///
/// @endverbatim
/// @}
TEST_F(APW_Core_UT, FailStartWhenLockingFails)
{
    apw::ApplicationWorkerRequest request;
    FailLockingIn(1);
    EXPECT_ERR(request.Start(apl, AppInstId::FIRST_VALID_ID));
}

/// @page APW_Core_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail StartCheckingForUnexpectedTermination when locking fails.**
///
/// @endverbatim
/// @}
TEST_F(APW_Core_UT, FailStartCheckingForUnexpectedTerminationLockingFails)
{
    apw::ApplicationWorkerRequest request;
    const exm::AppInstId AppId = static_cast<exm::AppInstId>(50);
    FailLockingIn(1);
    EXPECT_ERR(request.StartCheckingForUnexpectedTermination(apl, AppId));
}

/// @page APW_Core_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Stop when locking fails.**
///
/// @endverbatim
/// @}
TEST_F(APW_Core_UT, FailStopLockingFails)
{
    apw::ApplicationWorkerRequest request;
    const exm::AppInstId AppId = static_cast<exm::AppInstId>(50);
    FailLockingIn(1);
    EXPECT_ERR(request.Stop(apl, AppId));
}

/// @page APW_Core_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Notify when locking fails.**
///
/// @endverbatim
/// @}
TEST_F(APW_Core_UT, FailNotifyLockingFails)
{
    EXPECT_CALL(apl, StartAppInst(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));

    apw::ApplicationWorkerRequest request;
    EXPECT_OK(request.Start(apl, AppInstId::FIRST_VALID_ID));
    FailLockingIn(1);
    EXPECT_ERR(request.Notify(AppInstId::FIRST_VALID_ID, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS));
}

} // namespace testing
} // namespace exm
