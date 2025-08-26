//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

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
///
///      **Test Scope**
///
///           This unit test case is to verify the functional behaviour of application instance controller.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FGM_AppInstanceController_UT class.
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

    FGM_AppInstanceController_UT():
        funcGroupContainer(appInstCtrl,staticDataAccssr,reporter),
        appInstCtrl(appInstanceWorker,staticDataAccssr,funcGroupContainer,reporter)
    {}

    virtual void SetUp() override
    {

    }

    virtual void TearDown() override
    {

    }

    Mock_IAppInstanceWorker appInstanceWorker;
    Mock_IFuncGroupStaticDataAccessor staticDataAccssr;
    fgm::FuncGroupContainer funcGroupContainer;
    ::testing::NiceMock<Mock_ICriticalError> reporter;
    fgm::AppInstanceController appInstCtrl;  // Unit under test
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
    ASSERT_ERR(appInstCtrl.StartAppInst(static_cast<exm::AppInstId>(0U),nullptr));
    ASSERT_ERR(appInstCtrl.StartAppInst(exm::AppInstId::INVALID,&isStarted));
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
    ASSERT_ERR(appInstCtrl.StartAppInst(static_cast<exm::AppInstId>(0U),&isStarted));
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
    ASSERT_ERR(appInstCtrl.StopAppInst(static_cast<exm::AppInstId>(0U),nullptr));
    ASSERT_ERR(appInstCtrl.StopAppInst(exm::AppInstId::INVALID,&alreadyStopped));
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
    ASSERT_ERR(appInstCtrl.StopAppInst(static_cast<exm::AppInstId>(0U),&alreadyStopped));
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
        EXPECT_CALL(staticDataAccssr,
            GetNumberOfRestartAttempts(::testing::Eq(static_cast<exm::AppInstId>(i)), ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));
        ASSERT_OK(appInstCtrl.GetOrCreateIndexOfAppInstCounter(static_cast<exm::AppInstId>(i),&i));
    }
    ASSERT_ERR(appInstCtrl.StartAppInst(static_cast<exm::AppInstId>(exm::fgm::config::noOfSupportedApplicationInstances+1U),&isStarted));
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
        EXPECT_CALL(staticDataAccssr,
            GetNumberOfRestartAttempts(::testing::Eq(static_cast<exm::AppInstId>(i)), ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));
        ASSERT_OK(appInstCtrl.GetOrCreateIndexOfAppInstCounter(static_cast<exm::AppInstId>(i),&i));
    }
    ASSERT_ERR(appInstCtrl.StopAppInst(static_cast<exm::AppInstId>(exm::fgm::config::noOfSupportedApplicationInstances+1U),&alreadyStopped));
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
    ASSERT_ERR(appInstCtrl.StopAppInst(static_cast<exm::AppInstId>(0U),&alreadyStopped));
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
    appInstCtrl.AppInstStatusChanged(static_cast<exm::AppInstId>(0U),exm::AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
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
    EXPECT_CALL(staticDataAccssr, GetListOfFuncGroupIdsByAppId(::testing::Eq(static_cast<exm::AppInstId>(exm::fgm::config::noOfSupportedApplicationInstances+1U)), ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::OK));
    for (uint32_t i = 0U; i < exm::fgm::config::noOfSupportedApplicationInstances; i++)
    {
        EXPECT_CALL(staticDataAccssr,
            GetNumberOfRestartAttempts(::testing::Eq(static_cast<exm::AppInstId>(i)), ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));
        ASSERT_OK(appInstCtrl.GetOrCreateIndexOfAppInstCounter(static_cast<exm::AppInstId>(i),&i));
    }
    appInstCtrl.AppInstStatusChanged(static_cast<exm::AppInstId>(exm::fgm::config::noOfSupportedApplicationInstances+1U),exm::AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

} // testing
} // exm
