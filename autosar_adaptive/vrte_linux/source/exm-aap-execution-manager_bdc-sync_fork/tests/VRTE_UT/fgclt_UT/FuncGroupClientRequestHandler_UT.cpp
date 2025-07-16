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

#include "function_replacement/Mutex.hpp"

#define private public
#include "fgclt/FuncGroupClientRequestHandler.hpp"
#undef private

namespace exm
{
namespace testing
{

/// @class    FuncGroupClientRequestHandler_UT
/// @brief Fixture for unit testing of the FuncGroupClientRequestHandler class.
///
/// @page FuncGroupClientRequestHandler_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupClientRequestHandler_UT
///      :id: TS_UT_FuncGroupClientRequestHandler
///      :status: accepted
///      :tests: SC_EXM_FGCLT
///
///      **Test Scope**
///
///           This unit test case is to verify the function group client request handling.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FuncGroupClientRequestHandler_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FuncGroupClientRequestHandler_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FuncGroupClientRequestHandler_UT : public ::testing::Test
{
    public:

    FuncGroupClientRequestHandler_UT(): jobContainer(), channel(), funcGroupReqHandler(channel,jobContainer)
    {
    }

    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }

    FuncGroupJob jobContainer[fgclt::config::maxNrOfParallelJobs];
    Channel channel;
    FuncGroupClientRequestHandler funcGroupReqHandler;  // Unit under test
    Mock_IStateClientNotificator notif;
};

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: SetState with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, SetStateMutexFails)
{
    FailLockingIn(1);
    ::bosch::vrte::exm::FuncGroupTransition singleTransition("DummyGroup", "DummyState");
    ::bosch::vrte::exm::StateClient::TransitionRequests singleRequest;
    ASSERT_TRUE(singleRequest.Push_back(singleTransition));
    ::bosch::vrte::exm::StateClientResult result = funcGroupReqHandler.SetState(singleRequest,notif);
    ASSERT_NE(result,::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: GetState with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, GetStateMutexFails)
{
    FailLockingIn(1);
    ::bosch::vrte::exm::StateClientResult result =
        funcGroupReqHandler.GetState("DummyGroup", const_cast<char*>("DummyState"), 20U, notif, false);
    ASSERT_NE(result,::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: GetState with invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, GetStateInvalidArguments)
{
    ::bosch::vrte::exm::StateClientResult result = funcGroupReqHandler.GetState(nullptr,nullptr,0,notif,false);
    ASSERT_NE(result,::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: SetState with invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, SetStateInvalidArguments)
{
    ::bosch::vrte::exm::StateClientResult result = funcGroupReqHandler.SetState(nullptr,nullptr,notif);
    ASSERT_NE(result,::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: GetExecutionError with invalid parameter**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, GetExecutionErrorInvalidParam)
{
    ASSERT_EQ(::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
        funcGroupReqHandler.GetExecutionError(nullptr, const_cast<char*>(""), 0, notif));
    ASSERT_EQ(::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
        funcGroupReqHandler.GetExecutionError(const_cast<char*>(""), nullptr, 0, notif));
    ASSERT_EQ(::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
        funcGroupReqHandler.GetExecutionError(const_cast<char*>(""), const_cast<char*>(""), 0, notif));
}

} // testing
} // exm
