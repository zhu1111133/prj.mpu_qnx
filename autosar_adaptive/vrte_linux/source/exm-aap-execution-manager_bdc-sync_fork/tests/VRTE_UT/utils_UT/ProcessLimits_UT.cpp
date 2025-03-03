//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      ProcessLimits.cpp
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#define private public
#include "utils/ProcessLimits.hpp"
#undef private

#include "test_support.hpp"
#include "FileSync.hpp"

extern "C" void __gcov_flush();

namespace exm
{
namespace testing
{

/// @brief   Fixture for unit testing of ProcessLimits

/// @page ProcessLimits_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ProcessLimits_UT
///      :id: TS_UT_ProcessLimits
///      :status: accepted
///      :tests: SC_EXM_UTILS
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ProcessLimits class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for ProcessLimits class.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessLimits_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessLimits_UT
class ProcessLimits_UT : public ::testing::Test
{
public:

    utils::ProcessLimits limits;    // Object under test

    virtual void SetUp() override
    {

    }

    virtual void TearDown() override
    {

    }
};

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Pushing a new process limit (good case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, PushLimit)
{
    utils::ProcessLimit tlimit(utils::ProcessLimit::LimitType::STACK,100);
    ASSERT_EQ(limits.PushLimit(tlimit),StdReturnType::OK);
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Pushing a new process limit when limit type is already set (bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, PushLimitWhenTypeAlreadySet)
{
    utils::ProcessLimit tlimit_stack0(utils::ProcessLimit::LimitType::STACK,100);
    ASSERT_EQ(limits.PushLimit(tlimit_stack0),StdReturnType::OK);

    utils::ProcessLimit tlimit_stack1(utils::ProcessLimit::LimitType::STACK,1000);
    ASSERT_EQ(limits.PushLimit(tlimit_stack1),StdReturnType::GENERAL_ERROR);

    utils::ProcessLimit tlimit_cpu(utils::ProcessLimit::LimitType::CPU,10);
    ASSERT_EQ(limits.PushLimit(tlimit_cpu),StdReturnType::OK);
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Pushing a new process limit with invalid type (bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, PushLimitWithInvalidType)
{
    utils::ProcessLimit tlimit_invalid(utils::ProcessLimit::LimitType::INVALID,100);
    ASSERT_EQ(limits.PushLimit(tlimit_invalid),StdReturnType::GENERAL_ERROR);
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get the limit of a defined type (good case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, GetLimitByType)
{
    utils::ProcessLimit::LimitValue limitValue;

    utils::ProcessLimit tlimit_stack(utils::ProcessLimit::LimitType::STACK,100);
    ASSERT_EQ(limits.PushLimit(tlimit_stack),StdReturnType::OK);

    utils::ProcessLimit tlimit_cpu(utils::ProcessLimit::LimitType::CPU,1);
    ASSERT_EQ(limits.PushLimit(tlimit_cpu),StdReturnType::OK);

    utils::ProcessLimit tlimit_addressspace(utils::ProcessLimit::LimitType::ADDRESSSPACE,10);
    ASSERT_EQ(limits.PushLimit(tlimit_addressspace),StdReturnType::OK);

    StdReturnType rv = limits.GetLimitByType(utils::ProcessLimit::LimitType::STACK, limitValue) ;

    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(limitValue, 100);

    rv = limits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, limitValue) ;

    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(limitValue, 1);

    rv = limits.GetLimitByType(utils::ProcessLimit::LimitType::ADDRESSSPACE, limitValue) ;

    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(limitValue, 10);

}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get the limit of a defined type, which is not yet set (bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, GetLimitByTypeNotYetSet)
{
    utils::ProcessLimit::LimitValue limitValue = 0U;
    utils::ProcessLimit tlimit_stack(utils::ProcessLimit::LimitType::STACK,100);
    ASSERT_EQ(limits.PushLimit(tlimit_stack),StdReturnType::OK);

    utils::ProcessLimit tlimit_addressspace(utils::ProcessLimit::LimitType::ADDRESSSPACE,10);
    ASSERT_EQ(limits.PushLimit(tlimit_addressspace),StdReturnType::OK);

    StdReturnType rv = limits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, limitValue) ;

    ASSERT_EQ(rv, StdReturnType::INVALID_STATE);
    ASSERT_EQ(limitValue, 0);

}


/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Creating a new process limit (good case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, CreateLimitDefaultCtor)
{
    utils::ProcessLimit tlimit;

    ASSERT_EQ(tlimit.GetLimitType(),utils::ProcessLimit::LimitType::INVALID);
    ASSERT_EQ(tlimit.GetLimitValue(),0U);
    ASSERT_TRUE(tlimit.IsOfType(utils::ProcessLimit::LimitType::INVALID));
}

/// @page ProcessLimits_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Creating a new process limit (good case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimits_UT, CreateLimit)
{
    utils::ProcessLimit tlimit(utils::ProcessLimit::LimitType::CPU, 10U);

    ASSERT_EQ(tlimit.GetLimitType(),utils::ProcessLimit::LimitType::CPU);
    ASSERT_EQ(tlimit.GetLimitValue(),10U);
    ASSERT_TRUE(tlimit.IsOfType(utils::ProcessLimit::LimitType::CPU));
}

/*int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("gtest_utils_unit");

    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");

    TEST_PASSED();
    #ifdef COVERAGE
        __gcov_flush();
    #endif
    FileSync::LockIfPossible("test_finished.log");

    return 0;
}*/


} // testing
} // exm
