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
/// @file      ResourceGroupMgmtQNX_UT.cpp
/// @brief     Unit tests for the ResourceGroupMgmtQNX class
/// @author    Jyothi Kuntegowda
//====================================================================================

#include "gtest/gtest.h"
#define private public

#include "prd/ResourceGroupMgmt.hpp"
#include "prd/ResourceGroupDyn.hpp"
#include "TestMacros.hpp"
#include "function_replacement/SchedCtl.hpp"
#include <limits.h>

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
///         This unit test case is to verify the functionalities of ResourceGroupMgmtQNX_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ResourceGroupMgmtQNX_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | window_size         | Valid        | [INT16_MIN <= 100 <= INT16_MAX]     | | INT16_MIN: `initApsService_BoundaryMIN`_                      |
///         |                     |              |                                     | | 100: `initApsService`_                                        |
///         |                     |              |                                     | | INT16_MAX: `initApsService_BoundaryMAX`_                      |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | id                  | Valid        | [INT16_MIN <= 0 <= INT16_MAX]       | | INT16_MIN: `SetRuntimeId_BoundaryMIN`_                        |
///         |                     |              |                                     | | 0: `CopyConstructerOfResourceGroupDyn`_                       |
///         |                     |              |                                     | | INT16_MAX: `SetRuntimeId_BoundaryMAX`_                        |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ResourceGroupMgmtQNX_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ResourceGroupMgmtQNX_UT
class ResourceGroupMgmtQNX_UT : public ::testing::Test
{
public:
    ResourceGroupMgmtQNX_UT()
    {
        rgm = nullptr;
    }
    virtual ~ResourceGroupMgmtQNX_UT() {}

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
        // Valid window size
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
/// **Test case: Boundary test for initApsService with MAX value for window size**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, initApsService_BoundaryMAX)
{
    int16_t window_size = INT16_MAX;
    ASSERT_EQ(rgm->initApsService(window_size), StdReturnType::FATAL_ERROR);
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for initApsService with MIN value for window size**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, initApsService_BoundaryMIN)
{
    int16_t window_size = INT16_MIN;
    ASSERT_EQ(rgm->initApsService(window_size), StdReturnType::FATAL_ERROR);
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
    // Window size of out of range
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

    // Check the resource group exists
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

    // Check the resource group exists doesnot exists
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

    // Assign process to partition
    ASSERT_EQ(rgm->assignProcessToResourceGroup(pid, rgroup), StdReturnType::OK);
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

    // Assign process to a non existence partition
    ASSERT_EQ(rgm->assignProcessToResourceGroup(pid, rgroup), StdReturnType::FATAL_ERROR);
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
    ASSERT_EQ(rgm->assignProcessToResourceGroup(pid, rgroup), StdReturnType::OK);
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Copy constructer of ResourceGroupDyn**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, CopyConstructerOfResourceGroupDyn)
{
    prd::ResourceGroupDyn rgroupOrg;
    rgroupOrg.SetRuntimeId(ResourceGroupDynId::MACHINE_RESOURCEGROUP_DYN_ID);

    prd::ResourceGroupDyn rgroup(rgroupOrg);

    ASSERT_EQ(rgroup.GetRuntimeId(), ResourceGroupDynId::MACHINE_RESOURCEGROUP_DYN_ID);
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for SetRuntimeID with MAX value**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, SetRuntimeId_BoundaryMAX)
{
    prd::ResourceGroupDyn rgroupOrg;
    rgroupOrg.SetRuntimeId(static_cast<exm::ResourceGroupDynId>(INT16_MAX));

    ASSERT_EQ(rgroupOrg.GetRuntimeId(), static_cast<ResourceGroupDynId>(INT16_MAX));
}

/// @page ResourceGroupMgmtQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for SetRuntimeID with MIN value**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupMgmtQNX_UT, SetRuntimeId_BoundaryMIN)
{
    prd::ResourceGroupDyn rgroupOrg;
    rgroupOrg.SetRuntimeId(static_cast<exm::ResourceGroupDynId>(INT16_MIN));

    ASSERT_EQ(rgroupOrg.GetRuntimeId(), static_cast<ResourceGroupDynId>(INT16_MIN));
}

} // namespace testing
} // namespace exm
