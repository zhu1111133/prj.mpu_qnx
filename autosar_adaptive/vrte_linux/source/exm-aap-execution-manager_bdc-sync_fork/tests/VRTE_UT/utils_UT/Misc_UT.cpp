//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Misc_UT.cpp
/// @brief     Tests for various smaller headers and types.
/// @author    Christopher Serr
//=============================================================================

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
///
///      **Test Scope**
///
///          This test is focusing on miscellaneous utility functions and classes.
///
///      **Test Design**
///
///          Google test for miscellaneous utility functions and classes.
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
TEST_F(Misc_UT, ConstructApplicationInfo) { utils::ApplicationInfo appInfo; }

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
    virtual StdReturnType getQNXSecpol(utils::IMutex& , const char*, uint32_t& type_id) override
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
