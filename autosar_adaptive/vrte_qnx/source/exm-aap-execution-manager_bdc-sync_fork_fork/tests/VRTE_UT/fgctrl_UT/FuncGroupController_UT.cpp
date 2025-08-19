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
/// @file      FuncGroupController_UT.cpp
/// @brief     Declaration/Definition of FuncGroupController_UT
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis
//====================================================================================

#include "../../../deliverables/inc/bosch/vrte/exm/StateClientResult.hpp" // SPONGE
#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "gmock/gmock.h"
#include "mocks/Mock_IFuncGroup.hpp"
#include "mocks/Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "mocks/Mock_ISpecialStateTransitionCheck.hpp"
#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "pipc_sa/pimp/Socket.hpp"

#include "ExpectationsWrapper.hpp"
#include "gmock_extra_action.hpp"
#include "function_replacement/Thread.hpp"
#include "function_replacement/Fcntl.hpp"
#include "function_replacement/Stdio.hpp"
#define private public
#include "fgctrl/FuncGroupController.hpp"
#undef private
#include "UnrecoverableStateAccessor.hpp"

#include <chrono>
#include <thread>
#include <pthread.h>

namespace exm
{

namespace testing
{
using ::testing::DoAll;

/// @class FuncGroupController_UT
/// @brief Fixture for Functional Group Controller unit testing
///
/// @page FuncGroupController_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupController_UT
///      :id: TS_UT_FuncGroupController
///      :status: accepted
///      :tests:
///         SC_EXM_FGCTRL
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
///         This test is focusing on Functional Group Controller.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FuncGroupController_UT class.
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
///      .. doxygenpage:: FuncGroupController_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FuncGroupController_UT : public ::testing::Test
{
protected:
    FuncGroupController_UT()
    {
        unrecoverableStateHolder.create(0240U); // 0240 = write, read permission

        // Default expectations for translator mock:
        ON_CALL(translator, GetFuncGroupId(::testing::NotNull())).WillByDefault(::testing::Return(FuncGroupId::INVALID));
        ON_CALL(translator, GetFuncGroupStateId(::testing::_, ::testing::NotNull()))
                .WillByDefault(::testing::Return(FuncGroupStateId::INVALID));
        ON_CALL(itranscheck, CheckTransition(::testing::_, ::testing::_))
                .WillByDefault(::testing::Return(msm::SpecialAction::NOTHING_SPECIAL));
    }

    void ChannelInitialization()
    {
        // create the socket
        StdReturnType result = controller.channel.Init("EXM_STM");
        ASSERT_EQ(result, StdReturnType::OK);
    }

    void ChannelDeinitialization()
    {
        pipc_sa::ReturnCode result = controller.channel.socket.close();
        EXPECT_EQ(result, pipc_sa::ReturnCode::kOk);
    }

    void InternalChannelDeinitialization()
    {
        pipc_sa::ReturnCode result = controller.notificationHelper.internServer.close();
        EXPECT_EQ(result, pipc_sa::ReturnCode::kOk);
    }

    /// @brief Wrapper Thread function which sends appropriate number of signals
    static void* routine_thread(void* arg)
    {
        FuncGroupController_UT* self = static_cast<FuncGroupController_UT*>(arg);

        self->routine();

        return nullptr;
    }

    /// @brief Wrapper Thread function which sends appropriate number of signals
    static void* cancel_thread(void* arg)
    {
        FuncGroupController_UT* self = static_cast<FuncGroupController_UT*>(arg);

        self->cancel();

        return nullptr;
    }

    /// @brief function which sends number of signals to reduce number of expectations
    void routine()
    {
        // this is signaler functions which signals.
        controller.routine();
    }

    /// @brief function which sends number of signals to reduce number of expectations
    void cancel()
    {
        // this is signaler functions which signals.
        controller.Cancel();
    }
    ::testing::NiceMock<Mock_IFuncGroup> funcGroupManagerMock;
    Mock_IFuncGroupUniqueIdTranslator translator;
    Mock_IAppInstPropertiesAccessor processProperties;
    ::testing::NiceMock<Mock_ISpecialStateTransitionCheck> itranscheck;
    ::testing::NiceMock<Mock_ICriticalError> errorReporter;
    utils::PipcChannelSTM channel;

    // component under test
    FuncGroupController controller{funcGroupManagerMock, translator, itranscheck, errorReporter, processProperties};
    pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> unrecoverableStateHolder{pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
};

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for FuncGroupStateChanged (with 2 parameters) when it succeeds**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, FuncGroupStateChangedSucceed_2args)
{
    ChannelInitialization();
    utils::PipcChannelSTM channelClient;
    channelClient.Connect("EXM_STM");
    uint8_t transactionId = 1U;
    FuncGroupId fgId = static_cast<FuncGroupId>(1);
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    controller.requestContainer.requests[0].SetRequest(fgId, fgsId, transactionId, &channelClient, translator);
    controller.FuncGroupStateChanged(fgId, fgsId);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of single SetState request**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, FuncGroupStateInternalFail_2args)
{
    FuncGroupId fgId = FuncGroupId::INVALID;
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;

    controller.FuncGroupStateChanged(fgId, fgsId);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of single SetState request**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, FuncGroupStateChangedFailed_3args)
{
    FuncGroupId fgId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::OK;

    controller.FuncGroupStateChanged(fgId, fgsId, cause);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for FuncGroupStateChanged (with 3 parameters) when it succeeds
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, FuncGroupStateChangedSucceed_3args)
{
    ChannelInitialization();
    utils::PipcChannelSTM channelClient;
    channelClient.Connect("EXM_STM");
    uint8_t transactionId = 1U;

    FuncGroupId fgId = static_cast<FuncGroupId>(1);
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::OK;
    controller.requestContainer.requests[0].SetRequest(fgId, fgsId, transactionId, &channelClient, translator);
    controller.FuncGroupStateChanged(fgId, fgsId, cause);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for StartWaitingForRequests when it succeeds.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, StartWaitingForRequests_Successful)
{
    StdReturnType ret = controller.StartWaitingForRequests();
    ASSERT_EQ(ret, StdReturnType::OK);

    controller.Cancel();
    controller.Join();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for StartWaitingForRequests when thread attributes init fails.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, FailWhileInitThread)
{
    FailThreadAttrInitIn(1);
    StdReturnType ret = controller.StartWaitingForRequests();
    ASSERT_EQ(ret, StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleSetStateMessage when function group is INVALID**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleSetStateMessage_FG_INVALID)
{
    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(transactionId, PipcMessageSTM::MessageType::SET_STATE, "INVALID", "INVALID");

    ChannelInitialization();

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(FuncGroupId::INVALID));

    controller.HandleSetStateMessage(requestMsg, controller.channel);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleSetStateMessage when function group state is OFF**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleSetStateMessage_FGStateOFF)
{
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};
    EXPECT_EQ(machineFgDataMap.create(0640U), pipc_sa::ReturnCode::kOk);
    strcpy(machineFgDataMap->MachineFG, "/FunctionGroups/MachineFG");
    strcpy(machineFgDataMap->StartupState, "/FunctionGroups/MachineFG/Off");

    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(
            transactionId, PipcMessageSTM::MessageType::SET_STATE, "/FunctionGroups/MachineFG", "/FunctionGroups/MachineFG/Off");

    ChannelInitialization();

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(static_cast<FuncGroupId>(1)));
    EXPECT_CALL(translator, GetFuncGroupStateId(::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(FuncGroupStateId::OFF));

    controller.HandleSetStateMessage(requestMsg, controller.channel);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleSetStateMessage when the return type for GetRequest is OK**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleSetStateMessage_GetRequestOK)
{
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};
    EXPECT_EQ(machineFgDataMap.create(0640U), pipc_sa::ReturnCode::kOk);
    strcpy(machineFgDataMap->MachineFG, "/FunctionGroups/MachineFG");
    strcpy(machineFgDataMap->StartupState, "/FunctionGroups/MachineFG/Off");

    ChannelInitialization();

    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(
            transactionId, PipcMessageSTM::MessageType::SET_STATE, "/FunctionGroups/MachineFG", "/FunctionGroups/MachineFG/Off");

    FuncGroupId fgId = static_cast<FuncGroupId>(2);

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(2).WillRepeatedly(::testing::Return(fgId));
    EXPECT_CALL(translator, GetFuncGroupStateId(::testing::_, ::testing::_))
            .Times(2)
            .WillRepeatedly(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));
    EXPECT_CALL(translator, GetFuncGroup(::testing::_, ::testing::_)).Times(1).WillRepeatedly(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(translator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    controller.HandleSetStateMessage(requestMsg, controller.channel);

    controller.HandleSetStateMessage(requestMsg, controller.channel);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleSetStateMessage when the return type for GetFreeElement is INSUFFICIENT_RESOURCES**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleSetStateMessage_GetFreeElement_INSUFFICIENT_RESOURCES)
{
    ChannelInitialization();

    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(
            transactionId, PipcMessageSTM::MessageType::SET_STATE, "/FunctionGroups/MachineFG", "/FunctionGroups/MachineFG/Off");
    uint32_t count = 0U; /* Let setUnrecoverableState succeed */

    for (count = 0U; count <= fgctrl::config::maxNrOfRequests + 5U; count++)
    {
        FuncGroupId fgId = static_cast<FuncGroupId>(count);

        EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(fgId));
        EXPECT_CALL(translator, GetFuncGroupStateId(::testing::_, ::testing::_))
                .WillRepeatedly(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

        controller.HandleSetStateMessage(requestMsg, controller.channel);
    }

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleSetStateMessage when function group is MachineFG and function group state is OFF**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleSetStateMessage_Succeeds)
{
    ChannelInitialization();

    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(
            transactionId, PipcMessageSTM::MessageType::SET_STATE, "/FunctionGroups/MachineFG", "/FunctionGroups/MachineFG/Off");

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(static_cast<FuncGroupId>(1)));
    EXPECT_CALL(translator, GetFuncGroupStateId(::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));
    controller.HandleSetStateMessage(requestMsg, controller.channel);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleGetStateMessage when function group and function group state are INVALID**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleGetStateMessage_FG_INVALID)
{
    ChannelInitialization();

    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(transactionId, PipcMessageSTM::MessageType::GET_STATE, "INVALID", "INVALID");

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(FuncGroupId::INVALID));

    controller.HandleGetStateMessage(requestMsg, controller.channel);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleGetStateMessage succeed. GetMachineFGStartupErrorCause returns OK**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleGetStateMessage_Succeed)
{
    ChannelInitialization();

    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(
            transactionId, PipcMessageSTM::MessageType::GET_STATE, "/FunctionGroups/MachineFG", "/FunctionGroups/MachineFG/Off");

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(static_cast<FuncGroupId>(1)));

    controller.HandleGetStateMessage(requestMsg, controller.channel);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleGetStateMessage when GetMachineFGStartupErrorCause returns INVALID_STATE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleGetStateMessage_InvalidState)
{
    ChannelInitialization();

    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(
            transactionId, PipcMessageSTM::MessageType::GET_STATE, "/FunctionGroups/MachineFG", "/FunctionGroups/MachineFG/Off");

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(static_cast<FuncGroupId>(1)));
    EXPECT_CALL(funcGroupManagerMock, GetMachineFGStartupErrorCause(::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::INVALID_STATE));

    controller.HandleGetStateMessage(requestMsg, controller.channel);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleGetStateMessage when GetMachineFGStartupErrorCause returns INVALID_ARGUMENTS**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleGetStateMessage_InvalidArguments)
{
    ChannelInitialization();

    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(
            transactionId, PipcMessageSTM::MessageType::GET_STATE, "/FunctionGroups/MachineFG", "/FunctionGroups/MachineFG/Off");

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(static_cast<FuncGroupId>(1)));
    EXPECT_CALL(funcGroupManagerMock, GetMachineFGStartupErrorCause(::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    controller.HandleGetStateMessage(requestMsg, controller.channel);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleGetExecutionErrorMessage when function group is INVALID**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleGetExecutionErrorMessage_FG_INVALID)
{
    ChannelInitialization();

    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(transactionId, PipcMessageSTM::MessageType::GET_EXECUTION_ERROR, "INVALID", "INVALID");

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(FuncGroupId::INVALID));

    controller.HandleGetExecutionErrorMessage(requestMsg, controller.channel);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleGetExecutionErrorMessage when GetExecutionError returns GENERAL_ERROR**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleGetExecutionErrorMessage_GeneralError)
{
    ChannelInitialization();

    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(
            transactionId, PipcMessageSTM::MessageType::GET_EXECUTION_ERROR, "/FunctionGroups/MachineFG", "/FunctionGroups/MachineFG/Off");

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(static_cast<FuncGroupId>(1)));
    EXPECT_CALL(funcGroupManagerMock, GetExecutionError(::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    controller.HandleGetExecutionErrorMessage(requestMsg, controller.channel);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleGetExecutionErrorMessage when GetAppInfo returns GENERAL_ERROR**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleGetExecutionErrorMessage_GetAppInfoGeneralError)
{
    ChannelInitialization();

    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(
            transactionId, PipcMessageSTM::MessageType::GET_EXECUTION_ERROR, "/FunctionGroups/MachineFG", "/FunctionGroups/MachineFG/Off");

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(static_cast<FuncGroupId>(1)));
    EXPECT_CALL(funcGroupManagerMock, GetExecutionError(::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(processProperties, GetAppInfo(::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    controller.HandleGetExecutionErrorMessage(requestMsg, controller.channel);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for HandleGetExecutionErrorMessage when runs successfully**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleGetExecutionErrorMessage_Succeed)
{
    ChannelInitialization();

    uint8_t transactionId = 1U;
    PipcMessageSTM requestMsg(
            transactionId, PipcMessageSTM::MessageType::GET_EXECUTION_ERROR, "/FunctionGroups/MachineFG", "/FunctionGroups/MachineFG/Off");

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(static_cast<FuncGroupId>(1)));
    EXPECT_CALL(funcGroupManagerMock, GetExecutionError(::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(processProperties, GetAppInfo(::testing::_, ::testing::_)).Times(1).WillRepeatedly(::testing::Return(StdReturnType::OK));

    controller.HandleGetExecutionErrorMessage(requestMsg, controller.channel);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for Cancel()
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, Cancel)
{
    ChannelInitialization();

    controller.Cancel();

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for Join() for not initialized thread
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, Join_notInitialized)
{
    ChannelInitialization();

    controller.isInitialized = false;
    controller.Join();

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for Join() for initialized thread
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, Join_Initialized)
{
    ChannelInitialization();

    controller.isInitialized = true;
    controller.Join();

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for ProcessNotifications when connect fails because the socket doesn't exist**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, ProcessNotifications_connectFails)
{
    FuncGroupController::NotificationHelper Notificator(errorReporter);
    IFuncGroupNotificator* receiver = nullptr;

    Notificator.~NotificationHelper();
    Notificator.ProcessNotifications(*receiver);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for ProcessNotifications when reading message fails**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, ProcessNotifications_FailWhileReadNextMessage)
{
    ChannelDeinitialization();
    FuncGroupController::NotificationHelper Notificator(errorReporter);
    IFuncGroupNotificator* receiver = nullptr;

    Notificator.ProcessNotifications(*receiver);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for ProcessNotifications when it is called FuncGroupStateChanged (with 3 param)**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, ProcessNotifications_FuncGroupStateChanged3)
{
    FuncGroupController::NotificationHelper Notificator(errorReporter);
    IFuncGroupNotificator* receiver = nullptr;

    pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> socket;
    EXPECT_EQ(socket.connect("FGCInternal", pipc_sa::pimp::ConnectionMode::kStraight), pipc_sa::ReturnCode::kOk);

    PipcMessageSTM message;
    message.funcGroupId = static_cast<int16_t>(FuncGroupId::FIRST_VALID_ID);
    message.funcGroupStateId = static_cast<int16_t>(FuncGroupStateId::FIRST_VALID_ID);
    ASSERT_EQ(socket.trySend(message), pipc_sa::ReturnCode::kOk);

    receiver = dynamic_cast<IFuncGroupNotificator*>(&controller);
    Notificator.ProcessNotifications(*receiver);

    socket.close();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for ProcessNotifications when it is called FuncGroupStateChanged (with 2 param)**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, ProcessNotifications_FuncGroupStateChanged2)
{
    InternalChannelDeinitialization();
    FuncGroupController::NotificationHelper Notificator(errorReporter);
    IFuncGroupNotificator* receiver = nullptr;

    pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> socket;
    EXPECT_EQ(socket.connect("FGCInternal", pipc_sa::pimp::ConnectionMode::kStraight), pipc_sa::ReturnCode::kOk);

    PipcMessageSTM message;
    message.funcGroupId = static_cast<int16_t>(FuncGroupId::FIRST_VALID_ID);
    message.funcGroupStateId = static_cast<int16_t>(FuncGroupStateId::FIRST_VALID_ID);
    message.setResult = bosch::vrte::exm::StateClientResult::OK;
    ASSERT_EQ(socket.trySend(message), pipc_sa::ReturnCode::kOk);

    receiver = dynamic_cast<IFuncGroupNotificator*>(&controller);
    Notificator.ProcessNotifications(*receiver);

    socket.close();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for NotificationHelper when FuncGroupStateChanged (with 2 param) fails because the queue is full**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, NotificationHelper_FuncGroupStateChanged2_Fail)
{
    InternalChannelDeinitialization();
    FuncGroupController::NotificationHelper Notificator(errorReporter);

    FuncGroupId fgId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;

    pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> socket;
    EXPECT_EQ(socket.connect("FGCInternal", pipc_sa::pimp::ConnectionMode::kStraight), pipc_sa::ReturnCode::kOk);

    for (size_t i = 0; i <= exm::utils::PIPCSTM_QUEUE_SIZE; i++)
    {
        PipcMessageSTM baseMessage;
        socket.trySend(baseMessage);
    }

    Notificator.FuncGroupStateChanged(fgId, fgsId);

    socket.close();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for NotificationHelper when FuncGroupStateChanged (with 2 param) succeeds**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, NotificationHelper_FuncGroupStateChanged2_Success)
{
    InternalChannelDeinitialization();
    FuncGroupController::NotificationHelper Notificator(errorReporter);

    pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> socket;
    EXPECT_EQ(socket.connect("FGCInternal", pipc_sa::pimp::ConnectionMode::kStraight), pipc_sa::ReturnCode::kOk);

    FuncGroupId fgId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;

    Notificator.FuncGroupStateChanged(fgId, fgsId);

    socket.close();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for NotificationHelper when FuncGroupStateChanged (with 3 param) fails because the queue is full **
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, NotificationHelper_FuncGroupStateChanged3_Fail)
{
    InternalChannelDeinitialization();
    FuncGroupController::NotificationHelper Notificator(errorReporter);

    FuncGroupId fgId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::OK;

    pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> socket;
    EXPECT_EQ(socket.connect("FGCInternal", pipc_sa::pimp::ConnectionMode::kStraight), pipc_sa::ReturnCode::kOk);

    for (size_t i = 0; i <= exm::utils::PIPCSTM_QUEUE_SIZE; i++)
    {
        PipcMessageSTM baseMessage;
        socket.trySend(baseMessage);
    }

    Notificator.FuncGroupStateChanged(fgId, fgsId, cause);

    socket.close();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for NotificationHelper when FuncGroupStateChanged (with 3 param) succeeds**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, NotificationHelper_FuncGroupStateChanged3_Success)
{
    InternalChannelDeinitialization();
    FuncGroupController::NotificationHelper Notificator(errorReporter);

    pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> socket;
    EXPECT_EQ(socket.connect("FGCInternal", pipc_sa::pimp::ConnectionMode::kStraight), pipc_sa::ReturnCode::kOk);

    FuncGroupId fgId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::OK;

    Notificator.FuncGroupStateChanged(fgId, fgsId, cause);

    socket.close();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for routine when QueuedMessagesOverflow is true**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, routine_QueuedMessagesOverflow_true)
{
    ChannelInitialization();

    utils::PipcChannelSTM channelClient;
    channelClient.Connect("EXM_STM");

    for (size_t i = 0; i <= exm::utils::PIPCSTM_QUEUE_SIZE; i++)
    {
        PipcMessageSTM baseMessage;
        channelClient.SendMessage(baseMessage);
    }

    controller.routine();

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for routine when finishLoop is true**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, routine_finishLoop_true)
{
    controller.finishLoop.store(true);
    controller.routine();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for routine when QueuedMessagesOverflow is false**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, routine_QueuedMessagesOverflow_false)
{
    ChannelInitialization();
    pthread_t thread1;
    pthread_t thread2;
    utils::PipcChannelSTM channelClient;
    channelClient.Connect("EXM_STM");

    PipcMessageSTM baseMessage;
    channelClient.SendMessage(baseMessage);

    pthread_create(&thread1, nullptr, routine_thread, this);
    pthread_create(&thread2, nullptr, cancel_thread, this);

    pthread_join(thread1, nullptr);
    pthread_join(thread2, nullptr);

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleIncomingMessages when message type is SET_STATE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleIncomingMessages_SET_STATE)
{
    ChannelInitialization();

    utils::PipcChannelSTM channelClient;
    channelClient.Connect("EXM_STM");

    PipcMessageSTM baseMessage(1, 1);
    baseMessage.msgType = PipcMessageSTM::MessageType::SET_STATE;

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(static_cast<FuncGroupId>(1)));
    EXPECT_CALL(translator, GetFuncGroupStateId(::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    channelClient.SendMessage(baseMessage);

    controller.HandleIncomingMessages();

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleIncomingMessages when message type is GET_STATE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleIncomingMessages_GET_STATE)
{
    ChannelInitialization();

    utils::PipcChannelSTM channelClient;
    channelClient.Connect("EXM_STM");

    PipcMessageSTM baseMessage(2, 2);
    baseMessage.msgType = PipcMessageSTM::MessageType::GET_STATE;

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(static_cast<FuncGroupId>(2)));

    channelClient.SendMessage(baseMessage);

    controller.HandleIncomingMessages();

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleIncomingMessages when message type is GET_EXECUTION_ERROR**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleIncomingMessages_GET_EXECUTION_ERROR)
{
    ChannelInitialization();

    utils::PipcChannelSTM channelClient;
    channelClient.Connect("EXM_STM");

    PipcMessageSTM baseMessage(2, 2);
    baseMessage.msgType = PipcMessageSTM::MessageType::GET_EXECUTION_ERROR;

    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(1).WillRepeatedly(::testing::Return(static_cast<FuncGroupId>(2)));
    EXPECT_CALL(processProperties, GetAppInfo(::testing::_, ::testing::_)).Times(1).WillRepeatedly(::testing::Return(StdReturnType::OK));

    channelClient.SendMessage(baseMessage);

    controller.HandleIncomingMessages();

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleIncomingMessages when message type is SET_STATE_RESPONSE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleIncomingMessages_SET_STATE_RESPONSE)
{
    ChannelInitialization();

    utils::PipcChannelSTM channelClient;
    channelClient.Connect("EXM_STM");

    PipcMessageSTM baseMessage(2, 2);
    baseMessage.msgType = PipcMessageSTM::MessageType::SET_STATE_RESPONSE;
    channelClient.SendMessage(baseMessage);

    baseMessage.msgType = PipcMessageSTM::MessageType::GET_EXECUTION_ERROR_RESPONSE;
    channelClient.SendMessage(baseMessage);

    baseMessage.msgType = PipcMessageSTM::MessageType::GET_STATE_RESPONSE;
    channelClient.SendMessage(baseMessage);

    baseMessage.msgType = PipcMessageSTM::MessageType::INVALID;
    channelClient.SendMessage(baseMessage);

    controller.HandleIncomingMessages();

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleIncomingMessages when state transition ignored**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleIncomingMessages_CheckTransitionIgnored)
{
    ChannelInitialization();

    utils::PipcChannelSTM channelClient;
    channelClient.Connect("EXM_STM");

    PipcMessageSTM baseMessage(2, 2);
    baseMessage.msgType = PipcMessageSTM::MessageType::SET_STATE_RESPONSE;
    channelClient.SendMessage(baseMessage);
    EXPECT_CALL(itranscheck, CheckTransition(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(exm::msm::SpecialAction::IGNORE_REQUEST));
    controller.HandleIncomingMessages();

    ChannelDeinitialization();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleStateRequests when it fails because no message is sent**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleStateRequests_Fail)
{
    ChannelInitialization();

    controller.HandleStateRequests();

    ChannelDeinitialization();
}

} // namespace testing
} // namespace exm
