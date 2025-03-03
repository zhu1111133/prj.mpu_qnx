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
/// @file      FGM_FuncGroup_UT.cpp
/// @brief     Unit tests for the ManifestFrontEnd class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "mocks/Mock_IAppInstanceWorker.hpp"
#include "mocks/Mock_IFuncGroupStaticDataAccessor.hpp"
#include "mocks/Mock_IFuncGroupNotificator.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"

#include "function_replacement/Mutex.hpp"

#define private public
#include "fgm/FuncGroup.hpp"
#include "fgm/FuncGroupContainer.hpp"
#undef private

#include "fgm/AppInstanceController.hpp"
#include "fgm/FuncGroupSocket.hpp"

namespace exm
{
namespace testing
{

/// @class    FGM_FuncGroup_UT
/// @brief Fixture for unit testing of the FGM_FuncGroup_UT class.
///
/// @page FGM_FuncGroup_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGM_FuncGroup_UT
///      :id: TS_UT_FGM_FuncGroup
///      :status: accepted
///      :tests: SC_EXM_FGM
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
///         This unit test case is to verify the states of the application instance.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FGM_FuncGroup_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-------------------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                                |
///         +=====================+==============+==================================+=========================================================================+
///         | group               | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `Init_boundaryChecks`_                                     |
///         |                     |              |                                  | | 0: `HandleAppInstStatusChangeToTerminatedRestartAvailable`_           |
///         |                     |              |                                  | | INT16_MAX: `Init_boundaryChecks`_                                     |
///         +---------------------+--------------+----------------------------------+-------------------------------------------------------------------------+
///         | funcGroupName_      | Valid        | ["" <= size_t]                   | | "": `AppInstStatusChanged_SetAppPropertiesAccessor_Success`_          |
///         +---------------------+--------------+----------------------------------+-------------------------------------------------------------------------+
///         | appInstId           | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `IsFlaggedForRestart_boundaryMIN`_                         |
///         |                     |              |                                  | | 0: `IsFlaggedForRestart`_                                             |
///         |                     |              |                                  | | INT16_MAX: `IsFlaggedForRestart_boundaryMAX`_                         |
///         +---------------------+--------------+----------------------------------+-------------------------------------------------------------------------+
///         | appInstId           | Valid        | [INT16_MIN <= -1 <= INT16_MAX]   | | INT16_MIN: `FlagForRestart_boundaryChecks`_                           |
///         |                     |              |                                  | | -1: `FlagForRestartFailsInvalidId`_                                   |
///         |                     |              |                                  | | INT16_MAX: `FlagForRestart_boundaryChecks`_                           |
///         +---------------------+--------------+----------------------------------+-------------------------------------------------------------------------+
///         | appInstId           | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `DecreaseAvailableRestarts_boundaryMIN`_                   |
///         |                     |              |                                  | | 0: `DecreaseAvailableRestartsSuccessDecrease`_                        |
///         |                     |              |                                  | | INT16_MAX: `DecreaseAvailableRestarts_boundaryMAX`_                   |
///         +---------------------+--------------+----------------------------------+-------------------------------------------------------------------------+
///         | appInstId           | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `GetAppInstRestartsLeft_boundaryMIN`_                      |
///         |                     |              |                                  | | -1: `GetAppInstRestartsLeft_boundary`_                                |
///         |                     |              |                                  | | INT16_MAX: `GetAppInstRestartsLeft_boundaryMAX`_                      |
///         +---------------------+--------------+----------------------------------+-------------------------------------------------------------------------+
///         | restartsLeft        | Valid        | [-1 <= 0 <= UINT32_MAX]          | | -1: `GetAppInstRestartsLeft_boundaryMIN`_                             |
///         |                     |              |                                  | | 0: `GetAppInstRestartsLeft_boundary`_                                 |
///         |                     |              |                                  | | UINT32_MAX: `GetAppInstRestartsLeft_boundaryMax`_                     |
///         +---------------------+--------------+----------------------------------+-------------------------------------------------------------------------+
///         | index               | Valid        | [-1 <= 0 <= UINT32_MAX]          | | -1: `MoveExpectationToFront_boundaryMIN`_                             |
///         |                     |              |                                  | | 0: `MoveExpectationToFrontAlreadyAtFront`_                            |
///         |                     |              |                                  | | UINT32_MAX: `MoveExpectationToFront_boundaryMAX`_                     |
///         +---------------------+--------------+----------------------------------+-------------------------------------------------------------------------+
///         | appInstId           | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `AddExpectedActionToList_boundaryMIN`_                     |
///         |                     |              |                                  | | 0: `AddExpectedActionToListInvalidAppInstanceExpectedActionPairIndex`_|
///         |                     |              |                                  | | INT16_MAX: `AddExpectedActionToList_boundaryMAX`_                     |
///         +---------------------+--------------+----------------------------------+-------------------------------------------------------------------------+
///         | action              | Valid        | [-1 <= 0 <= UINT8_MAX]           | | INT16_MIN: `AddExpectedActionToList_boundaryMIN`_                     |
///         |                     |              |                                  | | 0: `AddExpectedActionToListInvalidAppInstanceExpectedActionPairIndex`_|
///         |                     |              |                                  | | INT16_MAX: `AddExpectedActionToList_boundaryMAX`_                     |
///         +---------------------+--------------+----------------------------------+-------------------------------------------------------------------------+
///         | cause               | Valid        | [-1 <= 0 <= UINT32_MAX]          | | -1: `GetMachineFGStartupResult_boundaryMIN`_                          |
///         |                     |              |                                  | | 0: `GetMachineFGStartupErrorCauseSuccess`_                            |
///         |                     |              |                                  | | INT32_MAX: `GetMachineFGStartupResult_boundaryMAX`_                   |
///         +---------------------+--------------+----------------------------------+-------------------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: FGM_FuncGroup_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FGM_FuncGroup_UT : public ::testing::Test
{
public:
    FGM_FuncGroup_UT()
            : appInstCtrl(appInstanceWorker, staticDataAccssr, funcGroupContainer, reporter),
              funcGroupContainer(appInstCtrl, staticDataAccssr, reporter),
              funcGroup()
    {
    }

    virtual void SetUp() override {}

    virtual void TearDown() override {}

    Mock_IAppInstanceWorker appInstanceWorker;
    Mock_IFuncGroupStaticDataAccessor staticDataAccssr;
    Mock_IFuncGroupNotificator funcGroupNotif;
    ::testing::NiceMock<Mock_ICriticalError> reporter;
    /*! \brief MFE Interface Mock */
    Mock_IAppInstPropertiesAccessor propAccessor;
    fgm::AppInstanceController appInstCtrl;
    fgm::FuncGroupContainer funcGroupContainer;
    fgm::FuncGroup funcGroup; // Unit under test
};

constexpr unsigned long PIPC_MAXPAYLOAD = 48UL;  // pipc_sa::Socket max payload size
constexpr unsigned long PIPC_QUEUE_SIZE = 128UL; // pipc_sa::Socket queue size

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: Destructor when socket not created**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, DtorSocketNotCreated) {}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_TestCases: StartAppInst with invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, InitInvalidParams)
{
    ASSERT_ERR(funcGroup.Init(exm::FuncGroupId::INVALID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    ASSERT_ERR(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, nullptr, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    ASSERT_ERR(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, nullptr, &reporter, funcGroupContainer.m_socket));
    ASSERT_ERR(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, nullptr, funcGroupContainer.m_socket));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: SetState before proper initialization**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, SetStateNotInitialized)
{
    ASSERT_ERR(funcGroup.SetState(exm::FuncGroupStateId::FIRST_VALID_ID, funcGroupNotif));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged before proper initialization**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AppInstStatusChangedNotInitialized)
{
    funcGroup.AppInstStatusChanged(exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: SetState with failing mutex**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, SetStateMutexFails)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    FailLockingIn(1);
    ASSERT_ERR(funcGroup.SetState(static_cast<exm::FuncGroupStateId>(0U), funcGroupNotif));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: GetState with invalid param**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetStateInvalidParam)
{
    ASSERT_ERR(funcGroup.GetState(nullptr));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: GetState before proper initialization**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetStateNotInitialized)
{
    exm::FuncGroupStateId stateId;
    ASSERT_ERR(funcGroup.GetState(&stateId));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: GetState with failing mutex**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetStateMutexFails)
{
    exm::FuncGroupStateId stateId;
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    FailLockingIn(1);
    ASSERT_ERR(funcGroup.GetState(&stateId));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged with failing mutex**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AppInstStatusChangedMutexFails)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    FailLockingIn(1);
    funcGroup.AppInstStatusChanged(exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_TestCases: AppInstStatusChanged with HandleAppInstStatusChange for an unexpectedly terminated appInst**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AppInstStatusChangedHandleAppInstStatusChangeUnexpTerm)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::FIRST_VALID_ID;
    funcGroup.AppInstStatusChanged(
            exm::AppInstId::FIRST_VALID_ID, static_cast<exm::AppInstStatus>(-1), apl::IProcess::AppTermState::TERM_FAILURE);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged with HandleAppInstStatusChange for an unexpectedly terminated process. Try to set
/// the stateClient callback's arguments with invalid arguments. **
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AppInstStatusChanged_SetAppPropertiesAccessor_InvalidArgs)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::FIRST_VALID_ID;
    fga::FuncGroupArPath funcGroupName;
    ASSERT_OK(funcGroup.SetAppPropertiesAccessor(propAccessor, funcGroupName));
    EXPECT_CALL(propAccessor, GetAppInfo(::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::Return(StdReturnType::INVALID_ARGUMENTS));
    funcGroup.AppInstStatusChanged(exm::AppInstId::INVALID, static_cast<exm::AppInstStatus>(-1), apl::IProcess::AppTermState::TERM_FAILURE);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged with HandleAppInstStatusChange for an unexpectedly terminated process.
/// Set the stateClient callback's arguments. Successful case. **
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AppInstStatusChanged_SetAppPropertiesAccessor_Success)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::FIRST_VALID_ID;
    fga::FuncGroupArPath funcGroupName;
    ASSERT_OK(funcGroup.SetAppPropertiesAccessor(propAccessor, funcGroupName));
    EXPECT_CALL(propAccessor, GetAppInfo(::testing::_, ::testing::_)).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    funcGroup.AppInstStatusChanged(
            exm::AppInstId::FIRST_VALID_ID, static_cast<exm::AppInstStatus>(-1), apl::IProcess::AppTermState::TERM_FAILURE);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: SetStateClientCallbackArguments with QueueExecErrorEvent Error **
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, SetStateClientCallbackArguments_QueueExecErrorEvent)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::FIRST_VALID_ID;
    fga::FuncGroupArPath funcGroupName;
    ASSERT_OK(funcGroup.SetAppPropertiesAccessor(propAccessor, funcGroupName));
    EXPECT_CALL(propAccessor, GetAppInfo(::testing::_, ::testing::_)).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    ASSERT_EQ(funcGroup.SetStateClientCallbackArguments(exm::AppInstId::FIRST_VALID_ID), StdReturnType::OK);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: SetStateClientCallbackArguments with PIPC error **
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, SetStateClientCallbackArguments_PipcError)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::FIRST_VALID_ID;
    fga::FuncGroupArPath funcGroupName;
    ASSERT_OK(funcGroup.SetAppPropertiesAccessor(propAccessor, funcGroupName));
    EXPECT_CALL(propAccessor, GetAppInfo(::testing::_, ::testing::_)).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    funcGroup.m_socket_ptr->m_socket_created = false;
    ASSERT_EQ(funcGroup.SetStateClientCallbackArguments(exm::AppInstId::FIRST_VALID_ID), StdReturnType::GENERAL_ERROR);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged with failing HandleAppInstStatusChange**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AppInstStatusChangedHandleAppInstStatusChangeFails)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    funcGroup.AppInstStatusChanged(
            exm::AppInstId::FIRST_VALID_ID, static_cast<exm::AppInstStatus>(-3), apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged with failing HandleAppInstStatusChange**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, HandleAppInstStatusChangeToTerminatedRestartAvailable)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    funcGroup.appInstRestartDetails[0].willRestart = true;
    funcGroup.appInstRestartDetails[0].restartsLeft = 1;
    funcGroup.HandleAppInstStatusChange(
            exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the group parameter of the Init method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, Init_boundaryChecks)
{
    ASSERT_OK(funcGroup.Init(static_cast<exm::FuncGroupId>(INT16_MAX), &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    ASSERT_OK(funcGroup.Init(static_cast<exm::FuncGroupId>(INT16_MIN), &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged with failing HandleAppInstStatusChange**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, HandleAppInstStatusChangeToTerminatedAlreadyExpectedState)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    funcGroup.appInstRestartDetails[0].willRestart = true;
    funcGroup.appInstRestartDetails[0].restartsLeft = 1;
    funcGroup.appInstanceController->appInstanceCounters[0].appInstIdIsRunning = true;
    funcGroup.HandleAppInstStatusChange(
            exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged with failing HandleAppInstStatusChange**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, HandleAppInstStatusChangeToErrorRestartAvailable)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    funcGroup.appInstRestartDetails[0].restartsLeft = 2;
    funcGroup.HandleAppInstStatusChange(
            exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::ERROR, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged with failing HandleAppInstStatusChange**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, HandleAppInstStatusChangeWithTERM_FAILUREAndAppInstStatusERROR)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    uint32_t expectedNumberOfRestarts = 123;

    EXPECT_CALL(staticDataAccssr, GetNumberOfRestartAttempts(::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(expectedNumberOfRestarts), ::testing::Return(StdReturnType::OK)));

    funcGroup.HandleAppInstStatusChange(
            exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::ERROR, apl::IProcess::AppTermState::TERM_FAILURE);
    EXPECT_EQ(funcGroup.transitionErrorCause, ::bosch::vrte::exm::StateClientResult::STARTING_PROCESS_FAILED);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: HandleAppInstStatusChange with failing StartCheckingForUnexpectedTermination**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, HandleAppInstStatusChangeFailingStartCheckingForUnexpectedTermination)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));

    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    funcGroup.appInstanceExpectedActionPairIndex = 1U;
    funcGroup.appInstanceExpectedActionPairList[0].appInstId = exm::AppInstId::INVALID;
    funcGroup.appInstanceExpectedActionPairList[0].action = exm::fgm::FuncGroup::AppInstanceAction::START;

    funcGroup.HandleAppInstStatusChange(exm::AppInstId::INVALID, exm::AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: HandleAppInstStatusChange with failing FulfillExpectedActionInList because
/// appInstanceExpectedActionPairIndex doesn't contain any action for the required application**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, HandleAppInstStatusChangeFailingFulfillExpectedActionInList)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));

    funcGroup.currentState = FuncGroupStateId::INTRANSITION;

    funcGroup.HandleAppInstStatusChange(
            exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged with failing HandleAppInstStatusChange**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, HandleAppInstStatusChangeToErrorActionStop)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    funcGroup.appInstRestartDetails[0].restartsLeft = 1;
    funcGroup.appInstanceExpectedActionPairIndex = 1U;
    funcGroup.appInstanceExpectedActionPairList[0].appInstId = exm::AppInstId::FIRST_VALID_ID;
    funcGroup.appInstanceExpectedActionPairList[0].action = exm::fgm::FuncGroup::AppInstanceAction::STOP;
    funcGroup.HandleAppInstStatusChange(
            exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::ERROR, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged with failing HandleAppInstStatusChange**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, HandleAppInstStatusChangeToErrorActionInvalid)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    funcGroup.appInstanceExpectedActionPairIndex = 1U;
    funcGroup.appInstRestartDetails[0].restartsLeft = 1;
    funcGroup.appInstanceExpectedActionPairList[0].appInstId = exm::AppInstId::FIRST_VALID_ID;
    funcGroup.appInstanceExpectedActionPairList[0].action = static_cast<exm::fgm::FuncGroup::AppInstanceAction>(0x02);
    funcGroup.HandleAppInstStatusChange(
            exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::ERROR, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged with failing HandleAppInstStatusChange**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, HandleAppInstStatusChangeToErrorAppInstIdNotFound)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    funcGroup.appInstanceExpectedActionPairIndex = 1U;
    funcGroup.appInstRestartDetails[0].restartsLeft = 1;
    funcGroup.appInstanceExpectedActionPairList[0].appInstId = exm::AppInstId::INVALID;
    funcGroup.appInstanceExpectedActionPairList[0].action = exm::fgm::FuncGroup::AppInstanceAction::STOP;
    funcGroup.HandleAppInstStatusChange(
            exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::ERROR, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AppInstStatusChanged with failing HandleAppInstStatusChange**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, HandleAppInstStatusChangeProcessStateTransitionFail)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    funcGroup.transitionSubState = exm::fgm::FuncGroup::TransitionSubState::NOT_IN_TRANSITION;
    funcGroup.HandleAppInstStatusChange(
            exm::AppInstId::FIRST_VALID_ID, exm::AppInstStatus::CANCELLED, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: ProcessStateTransition without ongoing transition**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, ProcessStateTransitionNoTransition)
{
    funcGroup.transitionSubState = exm::fgm::FuncGroup::TransitionSubState::NOT_IN_TRANSITION;
    ASSERT_ERR(funcGroup.ProcessStateTransition());
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FillRestartDetailsForApps will fail due to invalid ID**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FillRestartDetailsForAppsFails)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));
    ASSERT_ERR(funcGroup.FillRestartDetailsForApps(exm::FuncGroupStateId::INVALID));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FillRestartDetailsForApps will get a valid state**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FillRestartDetailsForAppsSuccess)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::Return(StdReturnType::OK));
    ASSERT_OK(funcGroup.FillRestartDetailsForApps(exm::FuncGroupStateId::FIRST_VALID_ID));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FillRestartDetailsForAppsFailsInvalidAppId will fail due to invalid App ID**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FillRestartDetailsForAppsFailsInvalidAppId)
{
    AppInstId newAppInstIds = AppInstId::INVALID;
    uint32_t noOfNewAppInstIds = 1;
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::DoAll(
                    ::testing::SetArgPointee<2>(newAppInstIds),
                    ::testing::SetArgPointee<3>(noOfNewAppInstIds),
                    ::testing::Return(StdReturnType::OK)));
    ASSERT_ERR(funcGroup.FillRestartDetailsForApps(exm::FuncGroupStateId::FIRST_VALID_ID));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FillRestartDetailsForApps will get the correct restart attempts**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FillRestartDetailsForAppsSuccessNumberOfRestarts)
{
    AppInstId newAppInstIds = AppInstId::FIRST_VALID_ID;
    uint32_t noOfNewAppInstIds = 1;
    uint32_t expectedNumberOfRestarts = 123;
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::DoAll(
                    ::testing::SetArgPointee<2>(newAppInstIds),
                    ::testing::SetArgPointee<3>(noOfNewAppInstIds),
                    ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(staticDataAccssr, GetNumberOfRestartAttempts(::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(expectedNumberOfRestarts), ::testing::Return(StdReturnType::OK)));

    ASSERT_OK(funcGroup.FillRestartDetailsForApps(exm::FuncGroupStateId::FIRST_VALID_ID));

    ASSERT_EQ(funcGroup.appInstRestartDetails[static_cast<uint32_t>(AppInstId::FIRST_VALID_ID)].restartsLeft, expectedNumberOfRestarts + 1);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: IsFlaggedForRestart will check the restart flag**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, IsFlaggedForRestart)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 1;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart = true;

    ASSERT_EQ(funcGroup.IsFlaggedForRestart(id), true);

    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart = false;

    ASSERT_EQ(funcGroup.IsFlaggedForRestart(id), false);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check for MAX of the id parameter of the IsFlaggedForRestart method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, IsFlaggedForRestart_boundaryMAX)
{
    AppInstId id = static_cast<AppInstId>(INT16_MAX);
    ASSERT_EQ(funcGroup.IsFlaggedForRestart(id), false);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check for MIN of the appInstId parameter of the IsFlaggedForRestart method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, IsFlaggedForRestart_boundaryMIN)
{
    AppInstId id = static_cast<AppInstId>(INT16_MIN);
    ASSERT_EQ(funcGroup.IsFlaggedForRestart(id), false);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: IsFlaggedForRestart will check the restart flag**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, IsFlaggedForRestartInvalidArgument)
{
    AppInstId id = AppInstId::INVALID;
    ASSERT_EQ(funcGroup.IsFlaggedForRestart(id), false);

    id = static_cast<AppInstId>(utils::MAX_PROCESS_PER_FUNC_GROUP_STATE);
    ASSERT_EQ(funcGroup.IsFlaggedForRestart(id), false);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FlagForRestart will fail**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FlagForRestartFailsInvalidId)
{
    AppInstId id = AppInstId::INVALID;
    ASSERT_ERR(funcGroup.FlagForRestart(id));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the appInstId parameter of the FlagForRestart method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FlagForRestart_boundaryChecks)
{
    ASSERT_ERR(funcGroup.FlagForRestart(static_cast<AppInstId>(INT16_MIN)));
    ASSERT_ERR(funcGroup.FlagForRestart(static_cast<AppInstId>(INT16_MAX)));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FlagForRestart will fail 0 restarts**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FlagForRestartFails0Restarts)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 0;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart = false;

    ASSERT_ERR(funcGroup.FlagForRestart(id));
    ASSERT_EQ(funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart, false);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FlagForRestart will set the restart flag**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FlagForRestartSuccess)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 1;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart = false;

    ASSERT_OK(funcGroup.FlagForRestart(id));
    ASSERT_EQ(funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].willRestart, true);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: ResetRestartFlags simply resets all restart flags**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, ResetRestartFlags)
{
    funcGroup.ResetRestartFlags();
    for (uint32_t i = 0; i < utils::MAX_PROCESS_PER_FUNC_GROUP_STATE; ++i)
    {
        ASSERT_EQ(funcGroup.appInstRestartDetails[i].willRestart, false);
    }
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: DecreaseAvailableRestarts will decrease number of restarts**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, DecreaseAvailableRestartsSuccessDecrease)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 1;
    ASSERT_OK(funcGroup.DecreaseAvailableRestarts(id));
    ASSERT_EQ(funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft, 0);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: DecreaseAvailableRestarts will return error**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, DecreaseAvailableRestartsBadNumberOfRestarts)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 0;
    ASSERT_ERR(funcGroup.DecreaseAvailableRestarts(id));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: DecreaseAvailableRestarts will return error**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, DecreaseAvailableRestartsInvalidAppId)
{
    AppInstId id = AppInstId::INVALID;
    ASSERT_ERR(funcGroup.DecreaseAvailableRestarts(id));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check for MAX of the appInstId parameter of the DecreaseAvailableRestarts method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, DecreaseAvailableRestarts_boundaryMAX)
{
    AppInstId id = static_cast<AppInstId>(INT16_MAX);
    ASSERT_ERR(funcGroup.DecreaseAvailableRestarts(id));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check for MIN of the appInstId parameter of the DecreaseAvailableRestarts method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, DecreaseAvailableRestarts_boundaryMIN)
{
    AppInstId id = static_cast<AppInstId>(INT16_MIN);
    ASSERT_ERR(funcGroup.DecreaseAvailableRestarts(id));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: RestartIsAvailable will return true**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, RestartIsAvailableCorrectReturnTrue)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 1;
    ASSERT_EQ(funcGroup.RestartIsAvailable(id), true);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: RestartIsAvailable will return false**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, RestartIsAvailableCorrectReturnFalse)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = 0;
    ASSERT_EQ(funcGroup.RestartIsAvailable(id), false);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: RestartIsAvailable will return error**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, RestartIsAvailableInvalidAppId)
{
    AppInstId id = AppInstId::INVALID;
    ASSERT_EQ(funcGroup.RestartIsAvailable(id), false);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: GetAppInstRestartsLeftInvalidAppId will return error**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetAppInstRestartsLeftInvalidAppId)
{
    AppInstId id = AppInstId::INVALID;
    uint32_t restartsLeft;
    ASSERT_ERR(funcGroup.GetAppInstRestartsLeft(id, restartsLeft));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks for MAX of the appInstId and restartsLeft parameters of the GetAppInstRestartsLeft method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetAppInstRestartsLeft_boundaryMAX)
{
    uint32_t restartsLeft;
    ASSERT_ERR(funcGroup.GetAppInstRestartsLeft(static_cast<AppInstId>(INT16_MAX), restartsLeft));
    restartsLeft = UINT32_MAX;
    ASSERT_OK(funcGroup.GetAppInstRestartsLeft(AppInstId::FIRST_VALID_ID, restartsLeft));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks for MAX of the appInstId and restartsLeft parameters of the GetAppInstRestartsLeft method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetAppInstRestartsLeft_boundary)
{
    uint32_t restartsLeft;
    ASSERT_OK(funcGroup.GetAppInstRestartsLeft(static_cast<AppInstId>(0), restartsLeft));
    restartsLeft = 0;
    ASSERT_OK(funcGroup.GetAppInstRestartsLeft(AppInstId::FIRST_VALID_ID, restartsLeft));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks for MIN of the appInstId and restartsLeft parameters of the GetAppInstRestartsLeft method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetAppInstRestartsLeft_boundaryMIN)
{
    uint32_t restartsLeft;
    ASSERT_ERR(funcGroup.GetAppInstRestartsLeft(static_cast<AppInstId>(INT16_MIN), restartsLeft));
    restartsLeft = -1;
    ASSERT_OK(funcGroup.GetAppInstRestartsLeft(AppInstId::FIRST_VALID_ID, restartsLeft));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: GetAppInstRestartsLeftSuccess will return the correct number**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetAppInstRestartsLeftSuccess)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    uint32_t expectedRestartsLeft = 12;
    uint32_t restartsLeft = 0;

    funcGroup.appInstRestartDetails[static_cast<uint32_t>(id)].restartsLeft = expectedRestartsLeft;

    ASSERT_OK(funcGroup.GetAppInstRestartsLeft(id, restartsLeft));
    ASSERT_EQ(restartsLeft, expectedRestartsLeft);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: ProcessStateTransition with failing GetListOfAppInstanceIDs**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, BuildAppInstIdActionsGetListOfAppInstanceIDsFails)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .Times(2)
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));
    ASSERT_ERR(funcGroup.BuildAppInstIdActions(exm::FuncGroupStateId::FIRST_VALID_ID));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: ProcessStateTransition with exceeding number of old apps**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, BuildAppInstIdActionsNoOfOldAppsExceeds)
{
    uint32_t noOfAppInstIds = exm::fgm::config::noOfSupportedApplicationInstances + 1U;
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .Times(2)
            .WillOnce(::testing::DoAll(::testing::SetArgPointee<3>(noOfAppInstIds), ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::Return(StdReturnType::OK));
    ASSERT_ERR(funcGroup.BuildAppInstIdActions(exm::FuncGroupStateId::FIRST_VALID_ID));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: ProcessStateTransition with exceeding number of new apps**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, BuildAppInstIdActionsNoOfNewAppsExceeds)
{
    uint32_t noOfAppInstIds = exm::fgm::config::noOfSupportedApplicationInstances + 1U;
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .Times(2)
            .WillOnce(::testing::Return(StdReturnType::OK))
            .WillOnce(::testing::DoAll(::testing::SetArgPointee<3>(noOfAppInstIds), ::testing::Return(StdReturnType::OK)));
    ASSERT_ERR(funcGroup.BuildAppInstIdActions(exm::FuncGroupStateId::FIRST_VALID_ID));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: NotifyExistingStateChanges transitionSameStateNotification invalid**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, NotifyExistingStateChangesValidTransitionSameStateNotification)
{
    exm::fgm::FuncGroup::Notifications notification;
    IFuncGroupNotificator* funcGroupNotificator;
    funcGroupNotificator = &funcGroupNotif;
    notification.transitionSameStateNotification.funcGroupNotificator = funcGroupNotificator;

    EXPECT_CALL(funcGroupNotif, FuncGroupStateChanged(::testing::_, ::testing::_)).Times(1);

    funcGroup.NotifyExistingStateChanges(notification);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FinishTransitionIfPossible when actions are still pending**
///
/// @endverbatim
/// @}
///  FGM_FuncGroup_UT: FinishTransitionIfPossible when actions are still pending
TEST_F(FGM_FuncGroup_UT, FinishTransitionIfPossibleWaitForMore)
{
    funcGroup.currentState = FuncGroupStateId::INTRANSITION;
    funcGroup.targetState = FuncGroupStateId::FIRST_VALID_ID;
    funcGroup.appInstanceExpectedActionPairIndex = 1U;
    funcGroup.noOfFulfilledExpectedActionPairs = 0U;
    funcGroup.FinishTransitionIfPossible();
    ASSERT_EQ(funcGroup.currentState, FuncGroupStateId::INTRANSITION);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: IsInitialised without initialized AppInstanceController**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, IsInitialisedAppInstanceControllerNotInitialized)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.appInstanceController = nullptr;
    funcGroup.id = FuncGroupId::FIRST_VALID_ID;
    ASSERT_FALSE(funcGroup.IsInitialised());
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: IsInitialised without initialized ErrorReporter**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, IsInitialisedErrorReporterNotInitialized)
{
    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    funcGroup.errorReporter = nullptr;
    funcGroup.id = FuncGroupId::FIRST_VALID_ID;
    ASSERT_FALSE(funcGroup.IsInitialised());
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: MoveExpectationToFront when index is already at front**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, MoveExpectationToFrontAlreadyAtFront)
{
    funcGroup.appInstanceExpectedActionPairIndex = 0U;
    funcGroup.MoveExpectationToFront(0U);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check for MAX of the index parameter of the MoveExpectationToFront method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, MoveExpectationToFront_boundaryMAX)
{
    funcGroup.appInstanceExpectedActionPairIndex = 0U;
    funcGroup.MoveExpectationToFront(UINT32_MAX);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check for MIN of the index parameter of the MoveExpectationToFront method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, MoveExpectationToFront_boundaryMIN)
{
    funcGroup.appInstanceExpectedActionPairIndex = 0U;
    funcGroup.MoveExpectationToFront(-1);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: ExecuteAction with unknown action**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, ExecuteActionUnknownAction)
{
    funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket);
    funcGroup.targetState = FuncGroupStateId::FIRST_VALID_ID;

    funcGroup.appInstanceExpectedActionPairList[0U].action = static_cast<exm::fgm::FuncGroup::AppInstanceAction>(-1U);
    ASSERT_ERR(funcGroup.ExecuteAction(0U));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: ExecuteAction with StartAppInst fail**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, ExecuteActionStartAppInstFail)
{
    funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket);
    funcGroup.targetState = FuncGroupStateId::FIRST_VALID_ID;
    funcGroup.appInstanceExpectedActionPairList[0U].appInstId = AppInstId::INVALID;
    funcGroup.appInstanceExpectedActionPairList[0U].action = exm::fgm::FuncGroup::AppInstanceAction::START;
    ASSERT_ERR(funcGroup.ExecuteAction(0U));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: ExecuteAction with StopAppInst fail**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, ExecuteActionStopAppInstFail)
{
    funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket);
    funcGroup.targetState = FuncGroupStateId::FIRST_VALID_ID;
    funcGroup.appInstanceExpectedActionPairList[0U].appInstId = AppInstId::INVALID;
    funcGroup.appInstanceExpectedActionPairList[0U].action = exm::fgm::FuncGroup::AppInstanceAction::STOP;
    ASSERT_ERR(funcGroup.ExecuteAction(0U));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FulfillExpectedActionInList with empty list**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FulfillExpectedActionInListEmptyList)
{
    funcGroup.appInstanceExpectedActionPairIndex = 0U;
    exm::fgm::FuncGroup::AppInstanceAction action = exm::fgm::FuncGroup::AppInstanceAction::START;
    ASSERT_ERR(funcGroup.FulfillExpectedActionInList(AppInstId::FIRST_VALID_ID, action));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: FulfillExpectedActionInList with wrong action**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, FulfillExpectedActionInListWrongAction)
{
    funcGroup.appInstanceExpectedActionPairIndex = 1U;
    exm::fgm::FuncGroup::AppInstanceAction action = exm::fgm::FuncGroup::AppInstanceAction::START;
    funcGroup.appInstanceExpectedActionPairList[0U].action = exm::fgm::FuncGroup::AppInstanceAction::STOP;
    funcGroup.appInstanceExpectedActionPairList[0U].appInstId = AppInstId::FIRST_VALID_ID;
    ASSERT_ERR(funcGroup.FulfillExpectedActionInList(AppInstId::FIRST_VALID_ID, action));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: MoveExpectationToFront move to front**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, MoveExpectationToFrontMove)
{
    funcGroup.appInstanceExpectedActionPairIndex = 2U;
    funcGroup.appInstanceExpectedActionPairList[0U].action = exm::fgm::FuncGroup::AppInstanceAction::STOP;
    funcGroup.appInstanceExpectedActionPairList[0U].appInstId = AppInstId::INVALID;
    funcGroup.appInstanceExpectedActionPairList[1U].action = exm::fgm::FuncGroup::AppInstanceAction::START;
    funcGroup.appInstanceExpectedActionPairList[1U].appInstId = AppInstId::FIRST_VALID_ID;
    funcGroup.MoveExpectationToFront(0U);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AddExpectedActionToList with already existing action**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AddExpectedActionToListActionAlreadyExists)
{
    funcGroup.appInstanceExpectedActionPairIndex = 1U;
    exm::fgm::FuncGroup::AppInstanceAction action = exm::fgm::FuncGroup::AppInstanceAction::STOP;
    funcGroup.appInstanceExpectedActionPairList[0U].action = exm::fgm::FuncGroup::AppInstanceAction::STOP;
    funcGroup.appInstanceExpectedActionPairList[0U].appInstId = AppInstId::FIRST_VALID_ID;
    ASSERT_OK(funcGroup.AddExpectedActionToList(AppInstId::FIRST_VALID_ID, action));
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: AddExpectedActionToList with Invalid appInstanceExpectedActionPairIndex **
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AddExpectedActionToListInvalidAppInstanceExpectedActionPairIndex)
{
    funcGroup.appInstanceExpectedActionPairIndex = exm::fgm::config::noOfSupportedApplicationInstances;
    exm::fgm::FuncGroup::AppInstanceAction action = exm::fgm::FuncGroup::AppInstanceAction::START;
    funcGroup.appInstanceExpectedActionPairList[0U].action = exm::fgm::FuncGroup::AppInstanceAction::START;
    funcGroup.appInstanceExpectedActionPairList[0U].appInstId = AppInstId::FIRST_VALID_ID;
    ASSERT_EQ(funcGroup.AddExpectedActionToList(AppInstId::FIRST_VALID_ID, action), StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks for MAX values of the appInstId and action parameters of the AddExpectedActionToList method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AddExpectedActionToList_boundaryMAX)
{
    funcGroup.appInstanceExpectedActionPairIndex = exm::fgm::config::noOfSupportedApplicationInstances;
    exm::fgm::FuncGroup::AppInstanceAction action = exm::fgm::FuncGroup::AppInstanceAction::START;
    funcGroup.appInstanceExpectedActionPairList[0U].action = exm::fgm::FuncGroup::AppInstanceAction::START;
    ASSERT_EQ(funcGroup.AddExpectedActionToList(static_cast<AppInstId>(INT16_MAX), action), StdReturnType::INSUFFICIENT_RESOURCES);
    funcGroup.appInstanceExpectedActionPairList[0U].action = static_cast<exm::fgm::FuncGroup::AppInstanceAction>(UINT8_MAX);
    ASSERT_EQ(funcGroup.AddExpectedActionToList(AppInstId::FIRST_VALID_ID, action), StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks for MIN values of the appInstId and action parameters of the AddExpectedActionToList method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, AddExpectedActionToList_boundaryMIN)
{
    funcGroup.appInstanceExpectedActionPairIndex = exm::fgm::config::noOfSupportedApplicationInstances;
    exm::fgm::FuncGroup::AppInstanceAction action = exm::fgm::FuncGroup::AppInstanceAction::START;
    funcGroup.appInstanceExpectedActionPairList[0U].action = exm::fgm::FuncGroup::AppInstanceAction::START;
    ASSERT_EQ(funcGroup.AddExpectedActionToList(static_cast<AppInstId>(INT16_MIN), action), StdReturnType::INSUFFICIENT_RESOURCES);
    funcGroup.appInstanceExpectedActionPairList[0U].action = static_cast<exm::fgm::FuncGroup::AppInstanceAction>(-1);
    ASSERT_EQ(funcGroup.AddExpectedActionToList(AppInstId::FIRST_VALID_ID, action), StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroup_UT: GetMachineFGStartupErrorCauseSuccess gets the cause of the startup error**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetMachineFGStartupErrorCauseSuccess)
{
    ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::OK;
    ASSERT_EQ(funcGroup.GetMachineFGStartupErrorCause(cause), StdReturnType::INVALID_STATE);
    ASSERT_EQ(cause, ::bosch::vrte::exm::StateClientResult::OK);
    // Initial setting.
    funcGroup.SetMachineFGStartupResult(::bosch::vrte::exm::StateClientResult::CANCELLED);
    // Not set because it has already been set.
    funcGroup.SetMachineFGStartupResult(::bosch::vrte::exm::StateClientResult::STARTING_PROCESS_FAILED);
    ASSERT_EQ(funcGroup.GetMachineFGStartupErrorCause(cause), StdReturnType::OK);
    ASSERT_EQ(cause, ::bosch::vrte::exm::StateClientResult::CANCELLED);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check for MAX value of the cause parameter of the SetMachineFGStartupResult method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetMachineFGStartupResult_boundaryMAX)
{
    ::bosch::vrte::exm::StateClientResult cause = static_cast<::bosch::vrte::exm::StateClientResult>(UINT32_MAX);
    funcGroup.SetMachineFGStartupResult(static_cast<::bosch::vrte::exm::StateClientResult>(cause));
    ASSERT_EQ(funcGroup.GetMachineFGStartupErrorCause(cause), StdReturnType::OK);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check for MIN value of the cause parameter of the SetMachineFGStartupResult method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, GetMachineFGStartupResult_boundaryMIN)
{
    ::bosch::vrte::exm::StateClientResult cause = static_cast<::bosch::vrte::exm::StateClientResult>(-1);
    funcGroup.SetMachineFGStartupResult(cause);
    ASSERT_EQ(funcGroup.GetMachineFGStartupErrorCause(cause), StdReturnType::OK);
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for QueueExecErrorEvent Successful**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, QueueExecErrorEventSuccessful)
{
    ara::exec::fgStopped fgS;
    pipc_sa::pimp::Socket<PIPC_MAXPAYLOAD, PIPC_QUEUE_SIZE> client;
    funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket);

    auto retObject = funcGroup.QueueExecErrorEvent(fgS);
    EXPECT_NE(retObject, ara::core::Result<void>::FromError(ara::exec::ExecErrc::kFailed).Error());
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for QueueExecErrorEvent failed**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, QueueExecErrorEventFailed)
{
    ara::exec::fgStopped fgS;
    pipc_sa::pimp::Socket<PIPC_MAXPAYLOAD, PIPC_QUEUE_SIZE> client;

    funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket);

    for (size_t i = 1; i <= PIPC_QUEUE_SIZE; i++)
    {
        funcGroup.QueueExecErrorEvent(fgS);
    }

    auto retObject = funcGroup.QueueExecErrorEvent(fgS);
    EXPECT_EQ(retObject, ara::core::Result<void>::FromError(ara::exec::ExecErrc::kFailed).Error());
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for LogAppInstList method**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, LogAppInstListOK)
{
    funcGroup.appInstanceExpectedActionPairIndex = 1;
    funcGroup.LogAppInstList("LogAppInstList");
}

/// @page FGM_FuncGroup_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for BuildAppInstIdActions Max process and restart**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroup_UT, BuildAppInstIdActionsMaxProcess)
{
    uint32_t noOfAppInstIds = utils::PROCESS_MAX;
    AppInstId appInstIds{};

    ASSERT_OK(funcGroup.Init(exm::FuncGroupId::FIRST_VALID_ID, &appInstCtrl, &staticDataAccssr, &reporter, funcGroupContainer.m_socket));
    EXPECT_CALL(staticDataAccssr, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .Times(2)
            .WillOnce(::testing::DoAll(
                ::testing::SetArgPointee<2>(appInstIds),
                ::testing::SetArgPointee<3>(noOfAppInstIds),
                ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::DoAll(
                ::testing::SetArgPointee<2>(appInstIds),
                ::testing::SetArgPointee<3>(noOfAppInstIds),
                ::testing::Return(StdReturnType::OK)));

    cfgldr::IConfigLoaderDriver::ShortName state;
    state.TrySetNonEmptyStr("StateA");

    EXPECT_CALL(staticDataAccssr, GetStartupConfigurationNameFromState(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<2>(state), ::testing::Return(StdReturnType::OK)));

    ASSERT_OK(funcGroup.BuildAppInstIdActions(exm::FuncGroupStateId::FIRST_VALID_ID));
}

} // namespace testing
} // namespace exm
