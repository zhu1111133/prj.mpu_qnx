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
/// @file      FGM_AppInstanceController_UT.cpp
/// @brief     Unit tests for the FGM_AppInstanceController_ class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "mocks/Mock_IStateClientNotificator.hpp"
#include "mocks/Mock_IAppInstanceWorker.hpp"
#include "mocks/Mock_IFuncGroupStaticDataAccessor.hpp"
#include "mocks/Mock_ICriticalError.hpp"

#include "function_replacement/Mutex.hpp"

#define private public
#include "fgm/AppInstanceController.hpp"
#undef private

#include "fgm/FuncGroupContainer.hpp"
#include "fgm/FuncGroupManagerConfig.hpp"

namespace exm
{
namespace testing
{

/// @class    FGM_AppInstanceController_UT
/// @brief Fixture for unit testing of the FGM_AppInstanceController_UT class.
///
/// @page FGM_AppInstanceController_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGM_AppInstanceController_UT
///      :id: TS_UT_FGM_AppInstanceController
///      :status: accepted
///      :tests: SC_EXM_FGM
///      :tags:
///         test_equi_class,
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
///         This unit test case is to verify the functional behaviour of application instance controller.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FGM_AppInstanceController_UT class.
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
///      .. doxygenpage:: FGM_AppInstanceController_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FGM_AppInstanceController_UT : public ::testing::Test
{
public:
    FGM_AppInstanceController_UT()
            : funcGroupContainer(appInstCtrl, staticDataAccssr, reporter),
              appInstCtrl(appInstanceWorker, staticDataAccssr, funcGroupContainer, reporter)
    {
    }

    virtual void SetUp() override {}

    virtual void TearDown() override {}

    Mock_IAppInstanceWorker appInstanceWorker;
    Mock_IFuncGroupStaticDataAccessor staticDataAccssr;
    fgm::FuncGroupContainer funcGroupContainer;
    ::testing::NiceMock<Mock_ICriticalError> reporter;
    fgm::AppInstanceController appInstCtrl; // Unit under test
};

/// @page FGM_AppInstanceController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_AppInstanceController_UT: StartAppInst with invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(FGM_AppInstanceController_UT, StartAppInstInvalidParams)
{
    bool isStarted = false;
    ASSERT_ERR(appInstCtrl.StartAppInst(static_cast<exm::AppInstId>(0U), nullptr));
    ASSERT_ERR(appInstCtrl.StartAppInst(exm::AppInstId::INVALID, &isStarted));
}

/// @page FGM_AppInstanceController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_AppInstanceController_UT: StartAppInst with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FGM_AppInstanceController_UT, StartAppInstMutexFails)
{
    bool isStarted = false;
    FailLockingIn(1);
    ASSERT_ERR(appInstCtrl.StartAppInst(static_cast<exm::AppInstId>(0U), &isStarted));
}

/// @page FGM_AppInstanceController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_AppInstanceController_UT: StopAppInst with invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(FGM_AppInstanceController_UT, StopAppInst)
{
    bool alreadyStopped = false;
    ASSERT_ERR(appInstCtrl.StopAppInst(static_cast<exm::AppInstId>(0U), nullptr));
    ASSERT_ERR(appInstCtrl.StopAppInst(exm::AppInstId::INVALID, &alreadyStopped));
}

/// @page FGM_AppInstanceController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_AppInstanceController_UT: StopAppInst with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FGM_AppInstanceController_UT, StopAppInstMutexFails)
{
    bool alreadyStopped = false;
    FailLockingIn(1);
    ASSERT_ERR(appInstCtrl.StopAppInst(static_cast<exm::AppInstId>(0U), &alreadyStopped));
}

/// @page FGM_AppInstanceController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_AppInstanceController_UT: StartAppInst with maximum number of applications exceeded**
///
/// @endverbatim
/// @}
TEST_F(FGM_AppInstanceController_UT, StartAppInstMaxAppsExceeded)
{
    bool isStarted = false;
    for (uint32_t i = 0U; i < exm::fgm::config::noOfSupportedApplicationInstances; i++)
    {
        EXPECT_CALL(staticDataAccssr, GetNumberOfRestartAttempts(::testing::Eq(static_cast<exm::AppInstId>(i)), ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));
        ASSERT_OK(appInstCtrl.GetOrCreateIndexOfAppInstCounter(static_cast<exm::AppInstId>(i), i));
    }
    ASSERT_ERR(appInstCtrl.StartAppInst(static_cast<exm::AppInstId>(exm::fgm::config::noOfSupportedApplicationInstances + 1U), &isStarted));
}

/// @page FGM_AppInstanceController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_AppInstanceController_UT: StopAppInst with maximum number of applications exceeded**
///
/// @endverbatim
/// @}
TEST_F(FGM_AppInstanceController_UT, StopAppInstMaxAppsExceeded)
{
    bool alreadyStopped = false;
    for (uint32_t i = 0U; i < exm::fgm::config::noOfSupportedApplicationInstances; i++)
    {
        EXPECT_CALL(staticDataAccssr, GetNumberOfRestartAttempts(::testing::Eq(static_cast<exm::AppInstId>(i)), ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));
        ASSERT_OK(appInstCtrl.GetOrCreateIndexOfAppInstCounter(static_cast<exm::AppInstId>(i), i));
    }
    ASSERT_ERR(appInstCtrl.StopAppInst(
            static_cast<exm::AppInstId>(exm::fgm::config::noOfSupportedApplicationInstances + 1U), &alreadyStopped));
}

/// @page FGM_AppInstanceController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_AppInstanceController_UT: StopAppInst without request**
///
/// @endverbatim
/// @}
TEST_F(FGM_AppInstanceController_UT, StopAppInstNoRequest)
{
    bool alreadyStopped = false;
    ASSERT_ERR(appInstCtrl.StopAppInst(static_cast<exm::AppInstId>(0U), &alreadyStopped));
}

/// @page FGM_AppInstanceController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_AppInstanceController_UT: AppInstStatusChanged with failing GetListOfFuncGroupIdsByAppId**
///
/// @endverbatim
/// @}
TEST_F(FGM_AppInstanceController_UT, AppInstStatusChangedGetListOfFuncGroupIdsByAppIdFails)
{
    EXPECT_CALL(staticDataAccssr, GetListOfFuncGroupIdsByAppId(::testing::Eq(static_cast<exm::AppInstId>(0U)), ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));
    appInstCtrl.AppInstStatusChanged(
            static_cast<exm::AppInstId>(0U), exm::AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_AppInstanceController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_AppInstanceController_UT: AppInstStatusChanged with maximum number of applications exceeded**
///
/// @endverbatim
/// @}
TEST_F(FGM_AppInstanceController_UT, AppInstStatusChangedMaxAppsExceeded)
{
    EXPECT_CALL(
            staticDataAccssr,
            GetListOfFuncGroupIdsByAppId(
                    ::testing::Eq(static_cast<exm::AppInstId>(exm::fgm::config::noOfSupportedApplicationInstances + 1U)), ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::OK));
    for (uint32_t i = 0U; i < exm::fgm::config::noOfSupportedApplicationInstances; i++)
    {
        EXPECT_CALL(staticDataAccssr, GetNumberOfRestartAttempts(::testing::Eq(static_cast<exm::AppInstId>(i)), ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));
        ASSERT_OK(appInstCtrl.GetOrCreateIndexOfAppInstCounter(static_cast<exm::AppInstId>(i), i));
    }
    appInstCtrl.AppInstStatusChanged(
            static_cast<exm::AppInstId>(exm::fgm::config::noOfSupportedApplicationInstances + 1U),
            exm::AppInstStatus::RUNNING,
            apl::IProcess::AppTermState::TERM_SUCCESS);
}

} // namespace testing
} // namespace exm
