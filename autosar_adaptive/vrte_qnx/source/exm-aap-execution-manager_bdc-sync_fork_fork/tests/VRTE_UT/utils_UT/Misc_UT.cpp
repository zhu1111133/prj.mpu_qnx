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
/// @file      Misc_UT.cpp
/// @brief     Tests for various smaller headers and types.
/// @author    Christopher Serr
//====================================================================================

#include "gtest/gtest.h"

#include "utils/Mutex.hpp"
#include "function_replacement/Mutex.hpp"
#include "TestMacros.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/ISecurityPolicy.hpp"
#include "utils/AppRole.hpp"
#include "utils/ApplicationInfo.hpp"
#include "utils/Mutex.hpp"

namespace exm
{

namespace testing
{

/// @brief Fixture for Miscellaneous utility unit testing
///
/// @page Misc_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Misc_UT
///      :id: TS_UT_Misc
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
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
///         This test is focusing on miscellaneous utility functions and classes.
///
///      **Test Design**
///
///         Google test for miscellaneous utility functions and classes.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | index               | Valid        | [-1 <= 0 <= UINT32_MAX]             | | -1: `FuncGroupIdFromIndex_BoundaryWrong`_                     |
///         |                     |              |                                     | | 0: `FuncGroupIdFromIndex`_                                    |
///         |                     |              |                                     | | UINT32_MAX: `FuncGroupIdFromIndex_BoundaryMAX`_               |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: Misc_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Misc_UT
class Misc_UT : public ::testing::Test
{
};

/// @page Misc_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppRole Works as expected**
///
/// @endverbatim
/// @}
TEST_F(Misc_UT, AppRoleWorks)
{
    utils::AppRole role;
    role.Insert(utils::AppRole::PHM);
    EXPECT_TRUE(role.Contains(utils::AppRole::PHM));
    EXPECT_FALSE(role.Contains(utils::AppRole::SM));
}

/// @page Misc_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful construction of ApplicationInfo**
///
/// @endverbatim
/// @}
TEST_F(Misc_UT, ConstructApplicationInfo)
{
    utils::ApplicationInfo appInfo;
}

/// @page Misc_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to func_group_id::FromIndex**
///
/// @endverbatim
/// @}
TEST_F(Misc_UT, FuncGroupIdFromIndex)
{
    ASSERT_EQ(func_group_id::FromIndex(0u), FuncGroupId::FIRST_VALID_ID);
}

/// @page Misc_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test with MAX value for func_group_id::FromIndex**
///
/// @endverbatim
/// @}
TEST_F(Misc_UT, FuncGroupIdFromIndex_BoundaryMAX)
{
    ASSERT_NE(func_group_id::FromIndex(UINT32_MAX), FuncGroupId::FIRST_VALID_ID);
}

/// @page Misc_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test with wrong value for func_group_id::FromIndex**
///
/// @endverbatim
/// @}
TEST_F(Misc_UT, FuncGroupIdFromIndex_BoundaryWrong)
{
    ASSERT_NE(func_group_id::FromIndex(-1), FuncGroupId::FIRST_VALID_ID);
}

/// @page Misc_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to func_group_state_id::FromIndex**
///
/// @endverbatim
/// @}
TEST_F(Misc_UT, FuncGroupStateIdFromIndex)
{
    ASSERT_EQ(func_group_state_id::FromIndex(0u), FuncGroupStateId::FIRST_VALID_ID);
}

class MySecurityPolicy : public utils::ISecurityPolicy
{
public:
    virtual StdReturnType getQNXSecpol(utils::IMutex&, const char*, uint32_t& type_id) override
    {
        type_id = 5u;
        return StdReturnType::OK;
    }
};

// Note this following test only appears to test the overidden version of getQNXSecpol.  May have actually been added to
// simply increase test code coverage or similar
/// @page Misc_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check getQNXSecpol works as expected**
///
/// @endverbatim
/// @}
TEST_F(Misc_UT, SecurityPolicyWorks)
{
    MySecurityPolicy policy;
    uint32_t type_id = 0u;
    utils::Mutex guard;
    ASSERT_OK(policy.getQNXSecpol(guard, "foo", type_id));
    EXPECT_EQ(type_id, 5u);
}

} // namespace testing
} // namespace exm
