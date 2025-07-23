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
/// @file      Mutex_UT.cpp
/// @brief     Declaration/Definition of Mutex_UT
/// @author    baetz
//====================================================================================

#include "gtest/gtest.h"
#define private public
#include "utils/Mutex.hpp"
#undef private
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
///         This test is focusing on Mutex class.
///
///      **Test Design**
///
///         Google test for Mutex class.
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
/// **Test case: Fail construction when mutex attribute type could not be set**
///
/// @endverbatim
/// @}
TEST_F(Mutex_UT, ConstructMutexWithMutexAttributeDestroyCouldNotBeDone)
{
    FailMutexAttrDestroyIn(1);
    utils::Mutex mutex;
}

/// @page Mutex_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Mutex construction with InvalidMutexVariant.**
///
/// @endverbatim
/// @}
TEST_F(Mutex_UT, ConstructMutexWithInvalidMutexVariant)
{
    utils::Mutex mutex(static_cast<utils::Mutex::MutexVariant>(0xFFU));
    FailMutexDestroyIn(1);
    EXPECT_OK(mutex.Lock());
    EXPECT_OK(mutex.Unlock());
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

/// @page Mutex_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that lock fails with Mutex::TryLock.**
///
/// @endverbatim
/// @}
TEST_F(Mutex_UT, FailsMutexTryLock)
{
    utils::Mutex mutex;

    EXPECT_OK(mutex.TryLock());
    ASSERT_ERR(mutex.TryLock());

    FailTryLockIn(1);
    utils::Mutex mutex2;
    ASSERT_ERR(mutex2.TryLock());
}

/// @page Mutex_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that lock fails with Mutex::TryLock.**
///
/// @endverbatim
/// @}
TEST_F(Mutex_UT, VerifyRecursiveDoubleLock)
{
    utils::Mutex mutex(utils::Mutex::MutexVariant::RECURSIVE_LOCK);

    // Lock it twice
    EXPECT_OK(mutex.Lock());
    EXPECT_OK(mutex.Lock());

    // Unlock it twice
    EXPECT_OK(mutex.Unlock());
    EXPECT_OK(mutex.Unlock());

    // Unlock it a third time which will fail
    EXPECT_ERR(mutex.Unlock());
}

} // namespace testing
} // namespace exm
