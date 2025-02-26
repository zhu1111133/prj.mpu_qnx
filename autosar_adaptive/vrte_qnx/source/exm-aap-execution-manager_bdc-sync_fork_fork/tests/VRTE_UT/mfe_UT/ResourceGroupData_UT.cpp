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
/// @file      ResourceGroupData_UT.cpp
/// @brief     Unit tests for the ResourceGroupData class
/// @author    Jyothi Kuntegowda
//====================================================================================

#include "gtest/gtest.h"
#define private public

#include "mfe/ResourceGroupData.hpp"
#include "TestMacros.hpp"

namespace exm
{
namespace testing
{

/// @class    ResourceGroupData_UT
/// @brief   Fixture for unit testing of ResourceGroupData
///
/// @page ResourceGroupData_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ResourceGroupData_UT
///      :id: TS_UT_ResourceGroupData
///      :status: accepted
///      :tests: SC_EXM_MFE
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
///         This unit test case is to verify the functionalities of ResourceGroupData_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ResourceGroupData_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | index_value         | Valid        | [0 <= UINT32_MAX]                | | -1: `GetGroupIdFromIndex_BoundaryChecks`_                     |
///         |                     |              |                                  | | 0: `GetGroupIdFromIndex_BoundaryChecks`_                      |
///         |                     |              |                                  | | UINT32_MAX: `GetGroupIdFromIndex_BoundaryChecks`_             |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | _windowSize         | Valid        | [0 <= UINT16_MAX]                | | -1: `ResourceGroup_SetWindowSize_BoundaryChecks`_             |
///         |                     |              |                                  | | 0: `ResourceGroup_SetWindowSizefails_SizeZero`_               |
///         |                     |              |                                  | | UINT16_MAX: `ResourceGroup_SetWindowSize_BoundaryChecks`_     |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ResourceGroupData_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class ResourceGroupData_UT : public ::testing::Test
{
public:
    ResourceGroupData_UT()
    {
        rgd = nullptr;
    }
    virtual ~ResourceGroupData_UT() {}

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        rgd = new mfe::ResourceGroupData();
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
        delete rgd;
    }

    mfe::ResourceGroupData* rgd;
    uint8_t min_guarantee = 10;
    uint8_t max_budget = 100;
    const char* resGrpName = "Test Resource Group";
    const char* resGrpName2 = "Test Resource Group Two";
};

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the index_value parameter of the GetGroupIdFromIndex method**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, GetGroupIdFromIndex_BoundaryChecks)
{
    ASSERT_EQ(rgd->GetResGrpGroupIdFromIndex(-1), ResourceGroupId::INVALID);
    ASSERT_EQ(rgd->GetResGrpGroupIdFromIndex(0), ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
    ASSERT_EQ(rgd->GetResGrpGroupIdFromIndex(UINT32_MAX), ResourceGroupId::INVALID);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetGroupIdFromIndex fails - index out of bounds**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, GetGroupIdFromIndex_Fails)
{
    ASSERT_EQ(rgd->GetResGrpGroupIdFromIndex(utils::MAX_RESOURCE_GROUP + 1), ResourceGroupId::INVALID);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetGroupIdFromIndex fails - index out of bounds**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, GetGroupIdFromIndex_MaxResGrp)
{
    ASSERT_EQ(rgd->GetResGrpGroupIdFromIndex(utils::MAX_RESOURCE_GROUP), ResourceGroupId::INVALID);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetGroupIdFromIndex pass**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, GetGroupIdFromIndex_Pass)
{
    ASSERT_EQ(rgd->GetResGrpGroupIdFromIndex(0), ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ResourceGroup_SetWindowSize fails due to out of range size**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_SetWindowSizefails_SizeZero)
{
    uint16_t windowSize = 0;
    ASSERT_EQ(rgd->ResourceGroup_SetWindowSize(windowSize), StdReturnType::GENERAL_ERROR);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the _windowSize parameter of the ResourceGroup_SetWindowSize method**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_SetWindowSize_BoundaryChecks)
{
    ASSERT_EQ(rgd->ResourceGroup_SetWindowSize(-1), StdReturnType::OK);
    ASSERT_EQ(rgd->ResourceGroup_SetWindowSize(UINT16_MAX), StdReturnType::OK);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ResourceGroup_SetWindowSize passes**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_SetWindowSizePass)
{
    uint16_t windowSize = 100;
    ASSERT_EQ(rgd->ResourceGroup_SetWindowSize(windowSize), StdReturnType::OK);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ResourceGroup_SetWindowSize passes**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_GetWindowSizePass)
{
    uint16_t windowSize = 50;
    ASSERT_EQ(rgd->ResourceGroup_SetWindowSize(windowSize), StdReturnType::OK);

    // Get window size
    ASSERT_EQ(rgd->GetWindowSize(), windowSize);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ResourceGroup_GetOrCreate ResGrpName is empty**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_GetOrCreate_ResGrpNameEmpty)
{
    const char* resGrpNameEmpty = nullptr;
    ASSERT_EQ(rgd->ResourceGroup_GetOrCreate(resGrpNameEmpty), ResourceGroupId::INVALID);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ResourceGroup_GetOrCreate valid ResGrpName**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_GetOrCreate_ResGrpOK)
{
    ResourceGroupId rgid = rgd->ResourceGroup_GetOrCreate(resGrpName);
    ASSERT_NE(rgid, ResourceGroupId::INVALID);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ResourceGroup_GetOrCreate finds ID**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_GetOrCreate_FindsId)
{
    ResourceGroupId rgid = rgd->ResourceGroup_GetOrCreate(resGrpName);
    ASSERT_NE(rgid, ResourceGroupId::INVALID);

    ASSERT_EQ(rgd->ResourceGroup_SetBudget(rgid, min_guarantee, max_budget), StdReturnType::OK);

    // Try create already existing group
    ResourceGroupId newrgid = rgd->ResourceGroup_GetOrCreate(resGrpName);
    ASSERT_EQ(newrgid, rgid);

    ASSERT_EQ(rgd->ResourceGroup_SetBudget(rgid, min_guarantee + 10, max_budget - 10), StdReturnType::OK);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for SetBudgetFailed due to  minimum_guarantee exceeds limit**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_SetBudget_MinguaranteeExceeds)
{
    ResourceGroupId rgid = ResourceGroupId::INVALID;
    rgid = rgd->ResourceGroup_GetOrCreate(resGrpName);
    ASSERT_NE(rgid, ResourceGroupId::INVALID);
    // MIN range should be (1 - 100)
    ASSERT_EQ(rgd->ResourceGroup_SetBudget(rgid, 101, max_budget), StdReturnType::GENERAL_ERROR);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for SetBudgetFailed due to maxbudget is 0**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_MaxBudget_ZERO)
{
    ResourceGroupId rgid = ResourceGroupId::INVALID;
    rgid = rgd->ResourceGroup_GetOrCreate(resGrpName);
    ASSERT_NE(rgid, ResourceGroupId::INVALID);
    // Budget should be (1 - 100)
    ASSERT_EQ(rgd->ResourceGroup_SetBudget(rgid, min_guarantee, 0), StdReturnType::GENERAL_ERROR);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for SetBudgetFailed due to  minimum_guarantee is 0**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_MinGuarantee_ZERO)
{
    ResourceGroupId rgid = ResourceGroupId::INVALID;
    rgid = rgd->ResourceGroup_GetOrCreate(resGrpName);
    ASSERT_NE(rgid, ResourceGroupId::INVALID);
    // Budget should be (1 - 100)
    ASSERT_EQ(rgd->ResourceGroup_SetBudget(rgid, 0, max_budget), StdReturnType::GENERAL_ERROR);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for SetBudgetFailed due MaxBudget exceeds limit**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_SetBudget_MaxBudgetExceeds)
{
    ResourceGroupId rgid = ResourceGroupId::INVALID;
    rgid = rgd->ResourceGroup_GetOrCreate(resGrpName);
    ASSERT_NE(rgid, ResourceGroupId::INVALID);
    // MAX range should be (1 - 100)
    ASSERT_EQ(rgd->ResourceGroup_SetBudget(rgid, min_guarantee, max_budget + 10), StdReturnType::GENERAL_ERROR);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for SetBudgetFailed due to invalid ID**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, SetBudgetFailed_INVALID_ID)
{
    ResourceGroupId rgid = ResourceGroupId::INVALID;
    rgid = rgd->ResourceGroup_GetOrCreate(resGrpName);

    ASSERT_NE(rgid, ResourceGroupId::INVALID);
    ASSERT_EQ(rgd->ResourceGroup_SetBudget(ResourceGroupId::INVALID, min_guarantee, max_budget), StdReturnType::GENERAL_ERROR);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetResourceGroupId pass**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, GetResourceGroupId_pass)
{
    ResourceGroupId rgid = ResourceGroupId::INVALID;
    rgid = rgd->ResourceGroup_GetOrCreate(resGrpName);
    ASSERT_NE(rgid, ResourceGroupId::INVALID);

    ASSERT_EQ(rgd->ResourceGroup_SetBudget(rgid, min_guarantee, max_budget), StdReturnType::OK);

    ResourceGroupId resGrpId = ResourceGroupId::INVALID;
    resGrpId = rgd->GetResourceGroupId(resGrpName);
    ASSERT_EQ(resGrpId, rgid);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for Maximum Resource group exceeds**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_GetOrCreate_usedgrpExceeds)
{
    rgd->usedResourceGroups = utils::MAX_RESOURCE_GROUP;
    ResourceGroupId rgid = rgd->ResourceGroup_GetOrCreate(resGrpName);
    ASSERT_EQ(rgid, ResourceGroupId::INVALID);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetBudget fails for unused resource group**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, ResourceGroup_SetBudget_usedgrpExceeds)
{
    ResourceGroupId rgid = static_cast<ResourceGroupId>(10); // some random Id
    ASSERT_NE(rgd->ResourceGroup_GetOrCreate(resGrpName), ResourceGroupId::INVALID);
    ASSERT_NE(rgd->ResourceGroup_GetOrCreate(resGrpName2), ResourceGroupId::INVALID);
    ASSERT_EQ(rgd->ResourceGroup_SetBudget(rgid, min_guarantee, max_budget), StdReturnType::GENERAL_ERROR);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetResourceGroupFails_IndexOutOfRange**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, GetResourceGroupFails_IndexOutOfRange)
{
    uint32_t index = utils::MAX_RESOURCE_GROUP;
    utils::ResourceGroup rgroup;

    ResourceGroupId rgid = rgd->ResourceGroup_GetOrCreate(resGrpName);
    ASSERT_NE(rgid, ResourceGroupId::INVALID);
    ASSERT_EQ(rgd->ResourceGroup_SetBudget(rgid, min_guarantee, max_budget), StdReturnType::OK);
    ASSERT_EQ(rgd->GetResourceGroup(index, rgroup), StdReturnType::INVALID_ARGUMENTS);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetResourceGroupPass**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, GetResourceGroupPass)
{
    uint32_t index = 0;

    ResourceGroupId rgid = rgd->ResourceGroup_GetOrCreate(resGrpName);
    ASSERT_NE(rgid, ResourceGroupId::INVALID);
    ASSERT_EQ(rgd->ResourceGroup_SetBudget(rgid, min_guarantee, max_budget), StdReturnType::OK);

    utils::ResourceGroup rgroup;
    ASSERT_EQ(rgd->GetResourceGroup(index, rgroup), StdReturnType::OK);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetNumberOfResourceGroups**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, GetNumberOfResourceGroups)
{
    ResourceGroupId rgid = rgd->ResourceGroup_GetOrCreate(resGrpName);

    ASSERT_NE(rgid, ResourceGroupId::INVALID);
    ASSERT_EQ(rgd->ResourceGroup_SetBudget(rgid, min_guarantee, max_budget), StdReturnType::OK);

    // 1 : Test Resource Group
    ASSERT_EQ(rgd->GetNumberOfResourceGroups(), 1);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetResGrpIndexFromGroupIdFailed**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, GetResGrpIndexFromGroupIdFailed)
{
    ResourceGroupId rgId = ResourceGroupId::INVALID;
    ASSERT_EQ(rgd->GetResGrpIndexFromGroupId(rgId), utils::MAX_RESOURCE_GROUP);
}

/// @page ResourceGroupData_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetResGrpIndexFromGroupId_ ResGrpMax**
///
/// @endverbatim
/// @}
TEST_F(ResourceGroupData_UT, GetResGrpIndexFromGroupId_ResGrpMax)
{
    ResourceGroupId rgId = ResourceGroupId::MACHINE_RESOURCEGROUP_ID;
    ASSERT_EQ(rgd->GetResGrpIndexFromGroupId(rgId), 0U);
}
} // namespace testing
} // namespace exm
