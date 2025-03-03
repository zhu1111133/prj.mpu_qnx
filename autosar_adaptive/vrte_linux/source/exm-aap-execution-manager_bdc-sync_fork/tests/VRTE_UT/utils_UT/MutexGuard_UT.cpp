//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      MutexGuard.cpp
/// @brief     Tests for MutexGuard
/// @author    Yohan Pistor
//=============================================================================

#include "gtest/gtest.h"

#include "utils/MutexGuard.hpp"
#include "utils/Mutex.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IMutex.hpp"
#include "function_replacement/Mutex.hpp"
#include "log/Log.hpp"

namespace exm
{

namespace testing
{
/// @brief Fixture for MutexGuard unit testing
///
/// @page MutexGuard_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MutexGuard_UT
///      :id: TS_UT_MutexGuard
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
///
///      **Test Scope**
///
///          This test is focusing on MutexGuard class.
///
///      **Test Design**
///
///          Google test for MutexGuard class.
///
///      **Test cases**
///
///      .. doxygenpage:: MutexGuard_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    MutexGuard_UT
class MutexGuard_UT: public ::testing::Test
{
public:
    /// \brief UTILS MutexGuard Test Constructor
    ///
    ///
    MutexGuard_UT()
    {
    }

    /// \brief UTILS MutexGuard Test Destructor
    ///
    ///
    ~MutexGuard_UT()
    {
        // intentionally left blank
    }

    Mock_ICriticalError criticalerror_mocked;
    Mock_IMutex mutex_mocked;
    utils::Mutex mutex;
};

/// @page MutexGuard_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simple construction/destruction test**
///
/// @endverbatim
/// @}
TEST_F(MutexGuard_UT, ConstructionDestruction)
{
    ::testing::InSequence checkorder;
    EXPECT_CALL(mutex_mocked, Lock())
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(mutex_mocked, Unlock())
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::OK));
    {
        utils::MutexGuard testguard(mutex_mocked);
        ASSERT_EQ(testguard.GetMutexReturnType(), StdReturnType::OK);
    }
}

/// @page MutexGuard_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construction/destruction test with failing lock**
///
/// @endverbatim
/// @}
TEST_F(MutexGuard_UT, ConstructionDestructionLockFailed)
{
    ::testing::InSequence checkorder;
    EXPECT_CALL(mutex_mocked, Lock())
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(mutex_mocked, Unlock())
        .Times(0);
    {
        utils::MutexGuard testguard(mutex_mocked);
        ASSERT_EQ(testguard.GetMutexReturnType(), StdReturnType::GENERAL_ERROR);
    }
}

/// @page MutexGuard_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construction/destruction test with failing unlock**
///
/// @endverbatim
/// @}
TEST_F(MutexGuard_UT, ConstructionDestructionUnlockFailed)
{
    ::testing::InSequence checkorder;
    EXPECT_CALL(mutex_mocked, Lock())
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(mutex_mocked, Unlock())
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    {
        utils::MutexGuard testguard(mutex_mocked);
        ASSERT_EQ(testguard.GetMutexReturnType(), StdReturnType::OK);
    }
}

/// @page MutexGuard_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construction/destruction test using LOCK macro**
///
/// @endverbatim
/// @}
TEST_F(MutexGuard_UT, LockMacroWithoutReporting)
{
    ::testing::InSequence checkorder;
    EXPECT_CALL(mutex_mocked, Lock())
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(mutex_mocked, Unlock())
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::OK));
    {
        LOCK(mutex_mocked, "", );
        ASSERT_EQ(mguard.GetMutexReturnType(), StdReturnType::OK);
    }
}

/// @page MutexGuard_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construction/destruction test using LOCK macro with failing lock**
///
/// @endverbatim
/// @}
TEST_F(MutexGuard_UT, LockMacroWithoutReportingLockFailed)
{
    ::testing::InSequence checkorder;
    EXPECT_CALL(mutex_mocked, Lock())
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(mutex_mocked, Unlock())
        .Times(0);
    {
        LOCK(mutex_mocked, "", );
        FAIL(); // LOCK macro should return from function in case of failing lock
    }
}

/// @page MutexGuard_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construction/destruction test using reporting LOCK macro**
///
/// @endverbatim
/// @}
TEST_F(MutexGuard_UT, LockMacroWithReporting)
{
    ::testing::InSequence checkorder;
    EXPECT_CALL(mutex_mocked, Lock())
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(mutex_mocked, Unlock())
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(criticalerror_mocked, report(::testing::_))
        .Times(0);
    {
        LOCK_REPORT(mutex_mocked, criticalerror_mocked, /*void*/, "");
        ASSERT_EQ(mguard.GetMutexReturnType(), StdReturnType::OK);
    }
}

/// @page MutexGuard_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construction/destruction test using reporting LOCK macro with failing lock**
///
/// @endverbatim
/// @}
TEST_F(MutexGuard_UT, LockMacroWithReportingLockFailed)
{
    ::testing::InSequence checkorder;
    EXPECT_CALL(mutex_mocked, Lock())
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(mutex_mocked, Unlock())
        .Times(0);
    EXPECT_CALL(criticalerror_mocked, report(rep::ICriticalError::CriticalError::MUTEX_ERROR))
        .Times(1);
    {
        LOCK_REPORT(mutex_mocked, criticalerror_mocked, /*void*/, "");
        FAIL(); // LOCK_REPORT macro should return from function in case of failing lock
    }
}

/// @page MutexGuard_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construction/destruction test with failing unlock und subsequent usage of the Mutex**
///
/// @endverbatim
/// @}
TEST_F(MutexGuard_UT, ConstructionDestructionUnlockFailedSuccessive)
{
    ::testing::InSequence checkorder;
    FailUnlockingIn(1);
    {
        utils::MutexGuard testguard(mutex);
        ASSERT_EQ(testguard.GetMutexReturnType(), StdReturnType::OK);
    }
    {
        utils::MutexGuard testguard(mutex);
        ASSERT_EQ(testguard.GetMutexReturnType(), StdReturnType::GENERAL_ERROR);
    }
}

/// @page MutexGuard_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construction/destruction test using LOCK macro with failing unlock und subsequent usage of the Mutex**
///
/// @endverbatim
/// @}
TEST_F(MutexGuard_UT, LcokMacroWithoutReportingUnlockFailedSuccessive)
{
    ::testing::InSequence checkorder;
    FailUnlockingIn(1);
    {
        LOCK(mutex, "", );
        ASSERT_EQ(mguard.GetMutexReturnType(), StdReturnType::OK);
    }
    {
        LOCK(mutex, "", );
        FAIL(); // LOCK macro should return from function in case of failing lock
    }
}

/// @page MutexGuard_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construction/destruction test using reporting LOCK macro with failing unlock und subsequent usage of the Mutex**
///
/// @endverbatim
/// @}
TEST_F(MutexGuard_UT, LcokMacroWithReportingUnlockFailedSuccessive)
{
    ::testing::InSequence checkorder;
    EXPECT_CALL(criticalerror_mocked, report(::testing::_))
        .Times(0);
    FailUnlockingIn(1);
    {
        LOCK_REPORT(mutex, criticalerror_mocked, /*void*/, "");
        ASSERT_EQ(mguard.GetMutexReturnType(), StdReturnType::OK);
    }
    EXPECT_CALL(criticalerror_mocked, report(rep::ICriticalError::CriticalError::MUTEX_ERROR))
        .Times(1);
    {
        LOCK_REPORT(mutex, criticalerror_mocked, /*void*/, "");
        FAIL(); // LOCK_REPORT macro should return from function in case of failing lock
    }
}

}  // namespace testing
}  // namespace exm
