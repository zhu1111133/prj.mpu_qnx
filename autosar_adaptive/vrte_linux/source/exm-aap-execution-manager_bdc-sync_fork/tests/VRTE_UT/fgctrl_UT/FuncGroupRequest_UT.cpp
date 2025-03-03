//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FuncGroupRequest_UT.cpp
/// @brief     Declaration/Definition of FuncGroupRequest_UT
/// @author    Avnish Kasbi
//=============================================================================

#include "gtest/gtest.h"
#include "bosch/vrte/exm/StateClientResult.hpp"
#define private public
#include "fgctrl/FuncGroupRequest.hpp"
#undef private
#include "mocks/Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "mocks/Mock_IChannel.hpp"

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
///
///      **Test Scope**
///
///          This test is focusing on Functional Group Controller.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FuncGroupRequest_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FuncGroupRequest_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @brief Test fixture class for FuncGroupRequest
class FuncGroupRequest_UT: public ::testing::Test
{
    public:
    void SetUp()
    {

    }

    virtual void TearDown()
    {

    }
    FuncGroupRequest request;
    Mock_IChannel m_channel;
    Mock_IFuncGroupUniqueIdTranslator translator;

};

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for SendSetStateResponse when SendMessage failure**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, SendSetStateResponse_SendMessageFail)
{
    EXPECT_CALL(translator, GetFuncGroup(::testing::_, ::testing::_))
    .Times(1)
    .WillOnce(
             ::testing::Return(StdReturnType::OK));
    EXPECT_CALL(translator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
    .Times(1)
    .WillOnce(
             ::testing::Return(StdReturnType::OK));

    EXPECT_CALL(m_channel, SendMessage(::testing::_))
    .Times(1)
    .WillOnce(::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    request.requestChannel = &m_channel;
    request.SendSetStateResponse(::bosch::vrte::exm::StateClientResult::OK, translator);
}

/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for SendSetStateResponse when GetFuncGroup failure**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, SendSetStateResponse_GetFuncGroupFail)
{
    EXPECT_CALL(translator, GetFuncGroup(::testing::_, ::testing::_))
    .Times(1)
    .WillOnce(
             ::testing::Return(StdReturnType::INVALID_ARGUMENTS));

     EXPECT_CALL(m_channel, SendMessage(::testing::_))
    .Times(1)
    .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(translator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
    .Times(1)
    .WillOnce(
             ::testing::Return(StdReturnType::OK));

    request.requestChannel = &m_channel;
    request.SendSetStateResponse(::bosch::vrte::exm::StateClientResult::OK, translator);
}
/// @page FuncGroupRequest_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for SendSetStateResponse when GetFuncGroupState failure**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequest_UT, SendSetStateResponse_GetFuncGroupStateFail)
{
    EXPECT_CALL(translator, GetFuncGroup(::testing::_, ::testing::_))
    .Times(1)
    .WillOnce(
             ::testing::Return(StdReturnType::OK));

     EXPECT_CALL(m_channel, SendMessage(::testing::_))
    .Times(1)
    .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(translator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
    .Times(1)
    .WillOnce(
             ::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    request.requestChannel = &m_channel;
    request.SendSetStateResponse(::bosch::vrte::exm::StateClientResult::OK, translator);
}

}
}