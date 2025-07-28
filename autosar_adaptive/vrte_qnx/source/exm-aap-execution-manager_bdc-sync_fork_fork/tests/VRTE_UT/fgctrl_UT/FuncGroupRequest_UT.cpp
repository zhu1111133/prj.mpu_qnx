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
/// @file      FuncGroupRequest_UT.cpp
/// @brief     Declaration/Definition of FuncGroupRequest_UT
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis
//====================================================================================

#include "gtest/gtest.h"
#include "bosch/vrte/exm/StateClientResult.hpp"
#define private public
#include "fgctrl/FuncGroupRequest.hpp"
#undef private
#include "mocks/Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "mocks/Mock_IFuncGroup.hpp"
#include "mocks/Mock_IFuncGroupNotificator.hpp"
#include "utils/PipcChannelSTM.hpp"
#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"

namespace exm
{

namespace testing
{

/// @class FuncGroupRequest_UT
/// @brief Fixture for Functional Group Controller unit testing
///
/// @page FuncGroupRequest_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupRequest_UT
///      :id: TS_UT_FuncGroupRequest
///      :status: accepted
///      :tests:
///         SC_EXM_FGCTRL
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
///         This test is focusing on Functional Group Controller.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FuncGroupRequest_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | fgId,               | Valid        | [INT16_MIN <= 1 <= INT16_MAX]       | | INT16_MIN: `SetRequest_BoundaryMIN`_                          |
///         | fgStateId           |              |                                     | | 1: `SetRequest_IsWaitingForResult_true`_                      |
///         |                     |              |                                     | | INT16_MAX: `SetRequest_BoundaryMAX`_                          |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | transId             | Valid        | [-1 <= 1 <= UINT8_MAX]              | | -1: `SetRequest_BoundaryMIN`_                                 |
///         |                     |              |                                     | | 1: `SetRequest_IsWaitingForResult_true`_                      |
///         |                     |              |                                     | | UINT8_MAX: `SetRequest_BoundaryMAX`_                          |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | state_              | Valid        | [-1 <= 0 <= UINT8_MAX]              | | -1: `SetState_BoundaryMIN`_                                   |
///         |                     |              |                                     | | 0: `FuncGroupStateChanged_IsWaitingForResult_true`_           |
///         |                     |              |                                     | | UINT8_MAX: `SetState_BoundaryMAX`_                            |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: FuncGroupRequest_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @brief Test fixture class for FuncGroupRequest
class FuncGroupRequest_UT : public ::testing::Test
{
public:
    void SetUp() {}

    virtual void TearDown() {}

    void ChannelInitialization()
    {
        // create the socket
        StdReturnType result = channel.Init("EXM_STM");
        ASSERT_EQ(result, StdReturnType::OK);
    }

    FuncGroupRequest request;
    utils::PipcChannelSTM channel;
    Mock_IFuncGroupUniqueIdTranslator translator;
    ::testing::NiceMock<Mock_IFuncGroup> funcGroupManagerMock;
    ::testing::NiceMock<Mock_IFuncGroupNotificator> funcGroupNotificator;
    ::testing::NiceMock<Mock_IAppInstPropertiesAccessor> appInstancePropertiesAccessor;
};

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for SetRequest when IsWaitingForResult is true**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, SetRequest_IsWaitingForResult_true)
{
    request.SetState(FuncGroupRequest::State::WaitForResult);

    FuncGroupId fgId = static_cast<FuncGroupId>(1);
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    uint8_t transactionId = 1U;

    ASSERT_EQ(request.SetRequest(fgId, fgsId, transactionId, &channel, translator), StdReturnType::INVALID_STATE);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for SetRequest when channel is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, SetRequest_ChannelIsNullptr)
{
    FuncGroupId fgId = static_cast<FuncGroupId>(1);
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    uint8_t transactionId = 1U;

    ASSERT_EQ(request.SetRequest(fgId, fgsId, transactionId, nullptr, translator), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for FuncGroupStateChanged when the fgState is FuncGroupStateId::CANCELED**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, FuncGroupStateChanged_FuncGroupStateIdCANCELED)
{
    ChannelInitialization();

    FuncGroupId fgId = static_cast<FuncGroupId>(1);
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    uint8_t transactionId = 1U;

    EXPECT_CALL(translator, GetFuncGroup(::testing::_, ::testing::_)).Times(1).WillRepeatedly(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(translator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    ASSERT_EQ(request.SetRequest(fgId, fgsId, transactionId, &channel, translator), StdReturnType::OK);

    request.SetState(FuncGroupRequest::State::WaitForResult);

    fgsId = FuncGroupStateId::CANCELED;

    request.FuncGroupStateChanged(fgsId, translator);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for FuncGroupStateChanged when the fgState is funcGroupStateId **
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, FuncGroupStateChanged_funcGroupStateId)
{
    ChannelInitialization();

    FuncGroupId fgId = static_cast<FuncGroupId>(1);
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    uint8_t transactionId = 1U;

    EXPECT_CALL(translator, GetFuncGroup(::testing::_, ::testing::_)).Times(1).WillRepeatedly(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(translator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    ASSERT_EQ(request.SetRequest(fgId, fgsId, transactionId, &channel, translator), StdReturnType::OK);

    request.SetState(FuncGroupRequest::State::WaitForResult);

    request.FuncGroupStateChanged(fgsId, translator);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for SFuncGroupStateChanged when IsWaitingForResult is true**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, FuncGroupStateChanged_IsWaitingForResult_true)
{
    ChannelInitialization();

    FuncGroupId fgId = static_cast<FuncGroupId>(1);
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    FuncGroupStateId fgsId2 = static_cast<FuncGroupStateId>(2);
    uint8_t transactionId = 1U;

    request.SetState(FuncGroupRequest::State::Unused);

    EXPECT_EQ(request.SetRequest(fgId, fgsId, transactionId, &channel, translator), StdReturnType::OK);

    request.SetState(FuncGroupRequest::State::WaitForProcessing);

    request.FuncGroupStateChanged(fgsId2, translator);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for FuncGroupStateChanged when the fgState is FuncGroupStateId::ERROR**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, FuncGroupStateChanged_FuncGroupStateIdERROR)
{
    ChannelInitialization();

    FuncGroupId fgId = static_cast<FuncGroupId>(1);
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    uint8_t transactionId = 1U;

    EXPECT_CALL(translator, GetFuncGroup(::testing::_, ::testing::_)).Times(1).WillRepeatedly(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(translator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    ASSERT_EQ(request.SetRequest(fgId, fgsId, transactionId, &channel, translator), StdReturnType::OK);

    request.SetState(FuncGroupRequest::State::WaitForResult);

    fgsId = FuncGroupStateId::ERROR;

    request.FuncGroupStateChanged(fgsId, translator);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for ProcessRequest when SetAppPropertiesAccessor fails**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, ProcessRequest_SetAppPropertiesAccessorFailed)
{
    EXPECT_CALL(funcGroupManagerMock, SetAppPropertiesAccessor(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    request.SetState(FuncGroupRequest::State::WaitForProcessing);

    request.ProcessRequest(funcGroupManagerMock, funcGroupNotificator, translator, appInstancePropertiesAccessor);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for ProcessRequest when SetState returns StdReturnType::NOT_APPLICABLE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, ProcessRequest_SetStateReturnsNOT_APPLICABLE)
{
    ChannelInitialization();

    EXPECT_CALL(translator, GetFuncGroup(::testing::_, ::testing::_)).Times(1).WillRepeatedly(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(translator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(funcGroupManagerMock, SetState(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::Return(StdReturnType::NOT_APPLICABLE));

    FuncGroupId fgId = static_cast<FuncGroupId>(1);
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    uint8_t transactionId = 1U;

    ASSERT_EQ(request.SetRequest(fgId, fgsId, transactionId, &channel, translator), StdReturnType::OK);

    request.SetState(FuncGroupRequest::State::WaitForProcessing);

    request.ProcessRequest(funcGroupManagerMock, funcGroupNotificator, translator, appInstancePropertiesAccessor);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for ProcessRequest when SetState returns is StdReturnType::INVALID_STATE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, ProcessRequest_SetStateReturnsINVALID_STATE)
{
    ChannelInitialization();

    EXPECT_CALL(translator, GetFuncGroup(::testing::_, ::testing::_)).Times(1).WillRepeatedly(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(translator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(funcGroupManagerMock, SetState(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::Return(StdReturnType::INVALID_STATE));

    FuncGroupId fgId = static_cast<FuncGroupId>(1);
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    uint8_t transactionId = 1U;

    ASSERT_EQ(request.SetRequest(fgId, fgsId, transactionId, &channel, translator), StdReturnType::OK);

    request.SetState(FuncGroupRequest::State::WaitForProcessing);

    request.ProcessRequest(funcGroupManagerMock, funcGroupNotificator, translator, appInstancePropertiesAccessor);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for SendSetStateResponse when GetFuncGroup returns is StdReturnType::INVALID_ARGUMENTS**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, SendSetStateResponse_GetFuncGroupReturnsINVALID_ARGUMENTS)
{
    ChannelInitialization();

    EXPECT_CALL(translator, GetFuncGroup(::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::INVALID_ARGUMENTS));
    EXPECT_CALL(translator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    FuncGroupId fgId = static_cast<FuncGroupId>(1);
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    uint8_t transactionId = 1U;

    ASSERT_EQ(request.SetRequest(fgId, fgsId, transactionId, &channel, translator), StdReturnType::OK);

    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::OK;

    request.SendSetStateResponse(result, translator);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for SetRequest with MAX values**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, SetRequest_BoundaryMAX)
{
    ChannelInitialization();

    FuncGroupId fgId = static_cast<FuncGroupId>(INT16_MAX);
    FuncGroupStateId fgsId = static_cast<FuncGroupStateId>(INT16_MAX);
    uint8_t transactionId = UINT8_MAX;

    ASSERT_EQ(request.SetRequest(fgId, fgsId, transactionId, &channel, translator), StdReturnType::OK);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for SetRequest with MIN values**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, SetRequest_BoundaryMIN)
{
    ChannelInitialization();

    FuncGroupId fgId = static_cast<FuncGroupId>(INT16_MIN);
    FuncGroupStateId fgsId = static_cast<FuncGroupStateId>(INT16_MIN);
    uint8_t transactionId = static_cast<uint8_t>(-1);

    ASSERT_EQ(request.SetRequest(fgId, fgsId, transactionId, &channel, translator), StdReturnType::OK);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for SetState with MAX value**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, SetState_BoundaryMAX)
{
    request.SetState(static_cast<FuncGroupRequest::State>(UINT8_MAX));
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for SetState with MIN value**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, SetState_BoundaryMIN)
{
    request.SetState(static_cast<FuncGroupRequest::State>(-1));
}

} // namespace testing
} // namespace exm