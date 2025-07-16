//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Mutex_UT.cpp
/// @brief     Declaration/Definition of Mutex_UT
/// @author    baetz
//=============================================================================

#include "gtest/gtest.h"

#include "utils/Mutex.hpp"
#include "function_replacement/Mutex.hpp"
#include "TestMacros.hpp"

namespace exm
{

namespace testing
{
/// @brief Fixture for Mutex unit testing
///
/// @page Mutex_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Mutex_UT
///      :id: TS_UT_Mutex
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
///
///      **Test Scope**
///
///          This test is focusing on Mutex class.
///
///      **Test Design**
///
///          Google test for Mutex class.
///
///      **Test cases**
///
///      .. doxygenpage:: Mutex_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Mutex_UT
class Mutex_UT : public ::testing::Test
{
};

/// @page Mutex_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic API works as expected**
///
/// @endverbatim
/// @}
TEST_F(Mutex_UT, BasicAPIWorks)
{
    utils::Mutex mutex;
    EXPECT_OK(mutex.Lock());
    ASSERT_OK(mutex.Unlock());
}

/// @page Mutex_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails when locking fails**
///
/// @endverbatim
/// @}
TEST_F(Mutex_UT, FailsLockingWhenLockingFails)
{
    utils::Mutex mutex;
    FailLockingIn(1);
    EXPECT_ERR(mutex.Lock());
}

/// @page Mutex_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails when unlocking fails**
///
/// @endverbatim
/// @}
TEST_F(Mutex_UT, FailsUnlockingWhenUnlockingFails)
{
    utils::Mutex mutex;
    FailUnlockingIn(1);
    EXPECT_ERR(mutex.Unlock());
}

/// @page Mutex_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails using Mutex::Lock  when init fails**
///
/// @endverbatim
/// @}
TEST_F(Mutex_UT, FailsMutexLockWhenInitFails)
{
    FailMutexInitIn(1);
    utils::Mutex mutex;

    EXPECT_ERR(mutex.Lock());
    EXPECT_ERR(mutex.Unlock());
}

/// @page Mutex_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails using Mutex::TryLock when init fails**
///
/// @endverbatim
/// @}
TEST_F(Mutex_UT, FailsMutexTryLockWhenInitFails)
{
    FailMutexInitIn(1);
    utils::Mutex mutex;

    EXPECT_ERR(mutex.TryLock());
    EXPECT_ERR(mutex.Unlock());
}

/// @page Mutex_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail construction when mutex attribute could not be intialized**
///
/// @endverbatim
/// @}
TEST_F(Mutex_UT, FailConstructionWhenMutexAttributeCouldNotBeIntialized)
{
    FailMutexAttrInitIn(1);
    utils::Mutex mutex;
    EXPECT_ERR(mutex.Lock());
}

/// @page Mutex_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail construction when mutex attribute type could not be set**
///
/// @endverbatim
/// @}
TEST_F(Mutex_UT, FailConstructionWhenMutexAttributeTypeCouldNotBeSet)
{
    FailMutexAttrSetTypeIn(1);
    utils::Mutex mutex;
    EXPECT_ERR(mutex.Lock());
    EXPECT_ERR(mutex.TryLock());
}

/// @page Mutex_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to Mutex::TryLock**
///
/// @endverbatim
/// @}
TEST_F(Mutex_UT, VerifyTryLock)
{
    utils::Mutex mutex;
    EXPECT_OK(mutex.TryLock());
    ASSERT_OK(mutex.Unlock());
}

} // namespace testing
} // namespace exm
