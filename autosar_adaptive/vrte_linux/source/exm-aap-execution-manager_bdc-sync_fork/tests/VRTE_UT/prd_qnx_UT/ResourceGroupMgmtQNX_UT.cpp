//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      ResourceGroupMgmtQNX_UT.cpp
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author    Jyothi Kuntegowda
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */
#include "gtest/gtest.h"
#define private public

#include "prd/ResourceGroupMgmt.hpp"
#include "prd/ResourceGroupDyn.hpp"
#include "TestMacros.hpp"
#include "function_replacement/SchedCtl.hpp"

namespace exm
{
namespace testing
{

/// @brief   Fixture for unit testing of ResourceGroupMgmtQNX_UT

/// @page ResourceGroupMgmtQNX_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ResourceGroupMgmtQNX_UT
///      :id: TS_UT_ResourceGroupMgmtQNX
///      :status: accepted
///      :tests: SC_EXM_PRD_QNX
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ResourceGroupMgmtQNX_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for ResourceGroupMgmtQNX_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: ResourceGroupMgmtQNX_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ResourceGroupMgmtQNX_UT
class ResourceGroupMgmtQNX_UT: public ::testing::Test
{
public:

    ResourceGroupMgmtQNX_UT()
    {
        rgm = nullptr;
    }
    virtual ~ResourceGroupMgmtQNX_UT()
    {
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        rgm = new prd::ResourceGroupMgmt();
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
        delete rgm;
    }

    void doInitApsService()
    {
        //Valid window size
        int16_t window_size = 100;
        ASSERT_EQ(rgm->initApsService(window_size), StdReturnType::OK);
    }

    prd::ResourceGroupMgmt* rgm;
    uint8_t min_guarantee = 10U;
    uint8_t max_budget = 100U;
    const char* partition0 = "Partition0";
    const char* partition1 = "Partition1";
    const char* partition2 = "Partition2";
    const char* partition3 = "Partition3";
    const char* partition4 = "Partition4";
};

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for initApsService with vaild window size**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, initApsService)
{
    doInitApsService();
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetGroupIdFromIndex fails - index out of bounds**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, initApsServiceFail)
{
    //Window size of out of range
    int16_t window_size = 1000;
    ASSERT_EQ(rgm->initApsService(window_size), StdReturnType::FATAL_ERROR);
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for createResourceGroup with valid information**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, createResourceGroupPass)
{
    doInitApsService();

    prd::ResourceGroupDyn rgroup;
    rgroup.SetResourceGroupName(partition0);
    rgroup.SetResourceBudget(min_guarantee, max_budget);
    ASSERT_EQ(rgm->createResourceGroup(rgroup), StdReturnType::OK);
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for createResourceGroup with out of range max  budget**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, createResourceGroup_MaxbudgetFail)
{
    doInitApsService();

    prd::ResourceGroupDyn rgroup;
    rgroup.SetResourceGroupName(partition0);
    // Max budget is out of range
    rgroup.SetResourceBudget(min_guarantee, (max_budget + 100U));
    ASSERT_EQ(rgm->createResourceGroup(rgroup), StdReturnType::FATAL_ERROR);
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for createResourceGroup with out of range minimum budget**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, createResourceGroup_MinBudgetFail)
{
    doInitApsService();

    prd::ResourceGroupDyn rgroup;
    rgroup.SetResourceGroupName(partition0);
    // Min budget is out of range
    rgroup.SetResourceBudget(110, max_budget);
    ASSERT_EQ(rgm->createResourceGroup(rgroup), StdReturnType::FATAL_ERROR);
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ModifyResourceGroup_pass**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, ModifyResourceGroupPass)
{
    doInitApsService();

    prd::ResourceGroupDyn rgroup;
    rgroup.SetResourceGroupName(partition1);
    rgroup.SetResourceBudget(min_guarantee, max_budget);
    ASSERT_EQ(rgm->createResourceGroup(rgroup), StdReturnType::OK);

    // ModifyResourceGroup partition information
    rgroup.SetResourceBudget(min_guarantee + 10, max_budget);
    ASSERT_EQ(rgm->modifyResourceGroup(rgroup), StdReturnType::OK);
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ModifyResourceGroup_pass**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, ModifyResourceGroupFail)
{
    doInitApsService();

    prd::ResourceGroupDyn rgroup;
    rgroup.SetResourceGroupName(partition2);
    rgroup.SetResourceBudget(min_guarantee, max_budget);
    ASSERT_EQ(rgm->createResourceGroup(rgroup), StdReturnType::OK);

    // ModifyResourceGroup partition information min budget out of range
    rgroup.SetResourceBudget(110, max_budget);
    ASSERT_EQ(rgm->modifyResourceGroup(rgroup), StdReturnType::FATAL_ERROR);
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ModifyResourceGroup_pass**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, ResourceGroupExistsPass)
{
    doInitApsService();

    prd::ResourceGroupDyn rgroup;
    rgroup.SetResourceGroupName(partition3);
    rgroup.SetResourceBudget(min_guarantee, max_budget);
    ASSERT_EQ(rgm->createResourceGroup(rgroup), StdReturnType::OK);

    //Check the resource group exists
    ASSERT_EQ(rgm->ResourceGroupExists(rgroup), true);
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ModifyResourceGroup_pass**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, ResourceGroupExistsFail)
{
    doInitApsService();

    prd::ResourceGroupDyn rgroup;
    rgroup.SetResourceGroupName(partition3);
    rgroup.SetResourceBudget(min_guarantee, max_budget);

    //Check the resource group exists doesnot exists
    ASSERT_EQ(rgm->ResourceGroupExists(rgroup), false);
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ModifyResourceGroup_pass**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, assignProcessToResourceGroupPass)
{
    doInitApsService();

    prd::ResourceGroupDyn rgroup;
    rgroup.SetResourceGroupName(partition4);
    rgroup.SetResourceBudget(min_guarantee, max_budget);
    ASSERT_EQ(rgm->createResourceGroup(rgroup), StdReturnType::OK);

    pid_t pid = getpid();

    //Assign process to partition
    ASSERT_EQ(rgm->assignProcessToResourceGroup(pid, rgroup), StdReturnType::OK );
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ModifyResourceGroup_pass**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, assignProcessToResourceGroupFail)
{
    doInitApsService();

    prd::ResourceGroupDyn rgroup;
    rgroup.SetResourceGroupName(partition4);

    pid_t pid = getpid();

    //Assign process to a non existence partition
    ASSERT_EQ(rgm->assignProcessToResourceGroup(pid, rgroup), StdReturnType::FATAL_ERROR );
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ResourceGroup management deactivation in case init fails**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, ApsDeactivationAfterInitFails)
{
    // initApsService should return error if APS is not properly working
    FailSchedCtl(1);
    ASSERT_EQ(rgm->initApsService(100), StdReturnType::FATAL_ERROR);

    // createResourceGroup should return OK even if APS is not properly working
    FailSchedCtl(1);
    prd::ResourceGroupDyn rgroup;
    rgroup.SetResourceGroupName(partition0);
    rgroup.SetResourceBudget(min_guarantee, max_budget);
    ASSERT_EQ(rgm->createResourceGroup(rgroup), StdReturnType::OK);

    // modifyResourceGroup should return OK even if APS is not properly working
    FailSchedCtl(1);
    rgroup.SetResourceBudget(min_guarantee + 10, max_budget);
    ASSERT_EQ(rgm->modifyResourceGroup(rgroup), StdReturnType::OK);

    // assignProcessToResourceGroup should return OK even if APS is not properly working
    FailSchedCtl(1);
    pid_t pid = getpid();
    ASSERT_EQ(rgm->assignProcessToResourceGroup(pid, rgroup), StdReturnType::OK );
}


}   // testing
}   // exm
