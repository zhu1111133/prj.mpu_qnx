//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   MachineStateManager_UT.cpp
/// @brief  test for MachineStateManager class
//=============================================================================

#include <stdio.h>

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "msm/MachineStateManager.hpp"

namespace exm
{
namespace testing
{

static constexpr uint8_t NAME_SIZE_MAX = 100;
static constexpr FuncGroupId MACHINE_STATE_ID = static_cast<FuncGroupId>(2);
static constexpr FuncGroupStateId OFF_ID = static_cast<FuncGroupStateId>(1);
static constexpr FuncGroupStateId SHUTDOWN_ID = static_cast<FuncGroupStateId>(5);
static constexpr FuncGroupStateId RESTART_ID = static_cast<FuncGroupStateId>(6);

/// @class MachineStateManager_UT
/// @brief Fixture for Machine State Manager unit testing
///
/// @page MachineStateManager_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MachineStateManager_UT
///      :id: TS_UT_MachineStateManager
///      :status: accepted
///      :tests:
///         SC_EXM_FGCHNL
///
///      **Test Scope**
///
///          This test is focusing on Machine state manager.
///
///      **Test Design**
///
///          Google test with mocked interfaces for MachineStateManager_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: MachineStateManager_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class MachineStateManager_UT : public ::testing::Test
{

public:
    MachineStateManager_UT()
    {
    }

    virtual void SetUp()
    {
        msm_default = new msm::MachineStateManager();
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        delete msm_default;
    }

    msm::MachineStateManager* msm_default;
};

/// @page MachineStateManager_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test the CheckTransition() api for negative cases**
///
/// @endverbatim
/// @}
/* test the CheckTransition() api for negative cases */
TEST_F(MachineStateManager_UT, CheckTransition)
{
    /* calling CheckTransition() to disabled shm */
    msm::SpecialAction ret2 = msm_default->CheckTransition(MACHINE_STATE_ID, OFF_ID);
    ASSERT_NE(ret2, msm::SpecialAction::IGNORE_REQUEST);
    ASSERT_EQ(ret2, msm::SpecialAction::NOTHING_SPECIAL);

    /* calling CheckTransition() to disabled shm */
    ret2 = msm_default->CheckTransition(MACHINE_STATE_ID, SHUTDOWN_ID);
    ASSERT_NE(ret2, msm::SpecialAction::IGNORE_REQUEST);
    ASSERT_EQ(ret2, msm::SpecialAction::NOTHING_SPECIAL);

    /* calling CheckTransition() to disabled shm */
    ret2 = msm_default->CheckTransition(MACHINE_STATE_ID, RESTART_ID);
    ASSERT_NE(ret2, msm::SpecialAction::IGNORE_REQUEST);
    ASSERT_EQ(ret2, msm::SpecialAction::NOTHING_SPECIAL);
}
}
} /* namespaces */
