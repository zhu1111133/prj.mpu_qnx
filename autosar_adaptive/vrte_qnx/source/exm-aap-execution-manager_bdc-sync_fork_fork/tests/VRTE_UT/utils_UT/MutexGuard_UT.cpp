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
/// @file      MutexGuard_UT.cpp
/// @brief     Tests for MutexGuard
/// @author    Yohan Pistor
//====================================================================================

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
///      :tags:
///         test_equi_class,
///         no_test_boundary,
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
///         This test is focusing on MutexGuard class.
///
///      **Test Design**
///
///         Google test for MutexGuard class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: MutexGuard_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    MutexGuard_UT
class MutexGuard_UT : public ::testing::Test
{
public:
    /// \brief UTILS MutexGuard Test Constructor
    ///
    ///
    MutexGuard_UT() {}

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
    EXPECT_CALL(mutex_mocked, Lock()).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(mutex_mocked, Unlock()).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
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
    EXPECT_CALL(mutex_mocked, Lock()).Times(1).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(mutex_mocked, Unlock()).Times(0);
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
    EXPECT_CALL(mutex_mocked, Lock()).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(mutex_mocked, Unlock()).Times(1).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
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
    EXPECT_CALL(mutex_mocked, Lock()).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(mutex_mocked, Unlock()).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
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
    EXPECT_CALL(mutex_mocked, Lock()).Times(1).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(mutex_mocked, Unlock()).Times(0);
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
    EXPECT_CALL(mutex_mocked, Lock()).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(mutex_mocked, Unlock()).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(criticalerror_mocked, report(::testing::_)).Times(0);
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
    EXPECT_CALL(mutex_mocked, Lock()).Times(1).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(mutex_mocked, Unlock()).Times(0);
    EXPECT_CALL(criticalerror_mocked, report(rep::ICriticalError::CriticalError::MUTEX_ERROR)).Times(1);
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
    EXPECT_CALL(criticalerror_mocked, report(::testing::_)).Times(0);
    FailUnlockingIn(1);
    {
        LOCK_REPORT(mutex, criticalerror_mocked, /*void*/, "");
        ASSERT_EQ(mguard.GetMutexReturnType(), StdReturnType::OK);
    }
    EXPECT_CALL(criticalerror_mocked, report(rep::ICriticalError::CriticalError::MUTEX_ERROR)).Times(1);
    {
        LOCK_REPORT(mutex, criticalerror_mocked, /*void*/, "");
        FAIL(); // LOCK_REPORT macro should return from function in case of failing lock
    }
}

} // namespace testing
} // namespace exm
