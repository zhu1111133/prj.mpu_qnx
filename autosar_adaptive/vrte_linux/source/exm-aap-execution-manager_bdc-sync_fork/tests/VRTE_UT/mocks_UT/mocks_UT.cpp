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
 *  \copyright Robert Bosch GmbH  2020
 *  \author    Avnish Kasbi
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "ara/core/promise.h"
#include "test_support.hpp"
#include "FileSync.hpp"

#include "gtest/gtest.h"

#include "mocks/Mock_IExecutionClient_R1911.hpp"
#include "mocks/Mock_IStateClient_R1911.hpp"

/// @page mocks_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: mocks_UT
///      :id: TS_UT_mocks
///      :status: accepted
///      :tests: SC_EXM_APW
///
///      **Test Scope**
///
///           This unit test case is to verify process request.
///
///      **Test Design**
///
///          Google test with mocked interfaces for APW_StartAndCancel_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: mocks_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page mocks_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the calling of exclt mock method with ExecErrc**
///
/// @endverbatim
/// @}
TEST(mocks_UT, ExcltMockWithExecError)
{
    exm::testing::Mock_IExecutionClient_R1911 Exclt;

    EXPECT_CALL(Exclt, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillOnce(
            ::testing::Return(
                ara::core::Result<void>::FromError(
                    ara::exec::ExecErrc::kGeneralError)));

    Exclt.ReportExecutionState(ara::exec::ExecutionState::kRunning);
}

/// @page mocks_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the calling of Stateclient mock method with ExecErrc**
///
/// @endverbatim
/// @}
TEST(mocks_UT, StateClientMockWithExecError)
{
    exm::testing::Mock_IStateClient_R1911 StateClt;

    EXPECT_CALL(StateClt, GetInitialMachineStateTransitionResult())
    .WillOnce(
        ::testing::Return(
            ::testing::ByMove(
                StateClt.ReturnErrorCode(
                    ara::exec::ExecErrc::kGeneralError))));

    StateClt.GetInitialMachineStateTransitionResult();

}
