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
/// @file      RingBuffer_UT.cpp
/// @brief     Tests for RingBuffer
/// @author    baetz
//====================================================================================

#include "gtest/gtest.h"

#include "utils/RingBuffer.hpp"
#include "utils/Expectations.hpp"
#include "function_replacement/Mutex.hpp"
#include "function_replacement/Time.hpp"
#include "function_replacement/CondVar.hpp"
#include "TestMacros.hpp"
#include "UnrecoverableStateAccessor.hpp"

#include <string.h>

static constexpr uint32_t RING_MS_TIMEOUT_DEFAULT = 0U;

namespace exm
{

namespace testing
{

/// @brief   Fixture for unit testing of RingBuffer

/// @page RingBuffer_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  RingBuffer_UT
///      :id: TS_UT_RingBuffer
///      :status: accepted
///      :tests: SC_EXM_UTILS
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
///         This unit test case is to verify the functionalities of RingBuffer class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for RingBuffer class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | ms_timeout          | Valid        | [-1 <= 0 <= UINT32_MAX]             | | -1: `Write_BoundaryWRONG`_                                    |
///         |                     |              |                                     | | 0: `BasicOperation`_                                          |
///         |                     |              |                                     | | UINT32_MAX: `Write_BoundaryMAX`_                              |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | ms_retry            | Valid        | [-1 <= 5 <= UINT32_MAX]             | | -1: `Write_BoundaryWRONG`_                                    |
///         |                     |              |                                     | | 5: `BasicOperation`_                                          |
///         |                     |              |                                     | | UINT32_MAX: `Write_BoundaryMAX`_                              |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: RingBuffer_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    RingBuffer_UT
class RingBuffer_UT : public ::testing::Test
{
protected:
    static constexpr uint32_t capacityRing1 = 15;

    utils::Expectations e;

    /// @brief First element under test, with simple data type
    utils::RingBuffer<uint32_t, capacityRing1> ring1;
    utils::RingBuffer<uint32_t, 0> ringNoCapacity;

    RingBuffer_UT() : ring1(e), ringNoCapacity(e)
    {
        unrecoverableStateHolder.create(0240U); // 0240 = write, read permission
    }

    pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> unrecoverableStateHolder{pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
};

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simple construction/destruction test**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, Creation)
{
    // Simple construction/destruction test.
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Read new queue. Should be empty**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, NewRead)
{
    // Simple construction/destruction test.
    uint32_t readValue = 0;
    StdReturnType result = ring1.read(&readValue);
    ASSERT_NE(result, StdReturnType::OK);
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing correct basic operation**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, BasicOperation)
{
    uint32_t newValue = 12;
    StdReturnType result = ring1.write(newValue, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT);
    ASSERT_EQ(result, StdReturnType::OK);
    newValue = 15;
    result = ring1.write(newValue, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT);
    ASSERT_EQ(result, StdReturnType::OK);
    uint32_t readValue = 0;
    result = ring1.read(&readValue);
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_EQ(readValue, 12u);
    result = ring1.read(&readValue);
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_EQ(readValue, 15u);
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for Write with MAX values**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, Write_BoundaryMAX)
{
    uint32_t newValue = 12;
    StdReturnType result = ring1.write(newValue, UINT32_MAX, UINT32_MAX);
    ASSERT_EQ(result, StdReturnType::OK);
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for Write with WRONG values**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, Write_BoundaryWRONG)
{
    uint32_t newValue = 12;
    StdReturnType result = ring1.write(newValue, -1, -1);
    ASSERT_EQ(result, StdReturnType::OK);
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Write/Read two times around**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, WriteReadLoop)
{
    uint32_t readValue = 0;
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    // Going round three times
    for (uint32_t i = 0; i < capacityRing1 * 3; i++)
    {
        result = ring1.write(i, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT);
        ASSERT_EQ(result, StdReturnType::OK);
        result = ring1.read(&readValue);
        ASSERT_EQ(result, StdReturnType::OK);
        ASSERT_EQ(readValue, i);
    }
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Write RingBuffer until full, read empty**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, FullEmpty)
{
    // Repeat three times
    for (uint32_t rep = 0; rep < 3; rep++)
    {
        // Full test
        uint32_t readValue = 0;
        StdReturnType result = StdReturnType::GENERAL_ERROR;
        uint32_t sizeValue = ring1.size();
        ASSERT_EQ(sizeValue, 0u);

        bool checkResult = ring1.full();
        ASSERT_EQ(checkResult, false);

        checkResult = ring1.empty();
        ASSERT_EQ(checkResult, true);

        for (uint32_t i = 0; i < capacityRing1; i++)
        {
            checkResult = ring1.full();
            ASSERT_EQ(checkResult, false);
            result = ring1.write(i, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT);
            ASSERT_EQ(result, StdReturnType::OK);
            checkResult = ring1.empty();
            ASSERT_EQ(checkResult, false);
            sizeValue = ring1.size();
            ASSERT_EQ(sizeValue, i + 1);
        }
        checkResult = ring1.full();
        ASSERT_EQ(checkResult, true);
        uint32_t newValue = 99;
        result = ring1.write(newValue, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT);
        ASSERT_NE(result, StdReturnType::OK);
        checkResult = ring1.full();
        ASSERT_EQ(checkResult, true);
        checkResult = ring1.empty();
        ASSERT_EQ(checkResult, false);

        // Read all data
        for (uint32_t i = 0; i < capacityRing1; i++)
        {
            sizeValue = ring1.size();
            ASSERT_EQ(sizeValue, capacityRing1 - i);
            checkResult = ring1.empty();
            ASSERT_EQ(checkResult, false);
            result = ring1.read(&readValue);
            ASSERT_EQ(result, StdReturnType::OK);
            ASSERT_EQ(readValue, i);
            checkResult = ring1.full();
            ASSERT_EQ(checkResult, false);
        }
        sizeValue = ring1.size();
        ASSERT_EQ(sizeValue, 0u);
        result = ring1.read(&readValue);
        ASSERT_NE(result, StdReturnType::OK);
        checkResult = ring1.empty();
        ASSERT_EQ(checkResult, true);
        checkResult = ring1.full();
        ASSERT_EQ(checkResult, false);
        sizeValue = ring1.size();
        ASSERT_EQ(sizeValue, 0u);
    }
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test invalid input arguments, i.e. a nullptr**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, BadInputs)
{
    uint32_t inValue = 276;
    StdReturnType result = ring1.write(inValue, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT);
    ASSERT_EQ(result, StdReturnType::OK);

    result = ring1.read(nullptr);
    ASSERT_NE(result, StdReturnType::OK);
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Writing When Locking Fails**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, FailsWritingWhenLockingFails)
{
    uint32_t inValue = 276;
    FailLockingIn(1);
    ASSERT_ERR(ring1.write(inValue, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT));
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Writing When Unlocking Fails When Retrying**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, FailsWritingWhenUnlockingFailsWhenRetrying)
{
    uint32_t inValue = 276;
    FailUnlockingIn(1);
    ASSERT_ERR(ringNoCapacity.write(inValue, 10, 5));
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Writing When There Is Not Enough Capacity**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, FailsWritingWhenThreIsNotEnoughCapacity)
{
    // Note: this test has to happen before
    // FailsWritingWhenLockingFailsWhenRetrying on QNX, as this ensures that
    // the symbol for nanosleep is properly loaded.
    uint32_t inValue = 276;
    ASSERT_ERR(ringNoCapacity.write(inValue, 10, 5));
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Writing When Sleep Fails When Retrying**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, FailsWritingWhenSleepFailsWhenRetrying)
{
    uint32_t inValue = 276;
    FailClockNanosleepIn(1);
    ASSERT_ERR(ringNoCapacity.write(inValue, 10, 5));
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Writing When Locking Fails When Retrying**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, FailsWritingWhenLockingFailsWhenRetrying)
{
    uint32_t inValue = 276;
    FailLockingIn(2);
    ASSERT_ERR(ringNoCapacity.write(inValue, 10, 5));
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Writing When Signaling Fails**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, FailsWritingWhenSignalingFails)
{
    uint32_t inValue = 276;
    FailCondSignalIn(1);
    ASSERT_ERR(ring1.write(inValue, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT));
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Reading When Locking Fails**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, FailsReadingWhenLockingFails)
{
    uint32_t inValue = 276;
    ASSERT_OK(ring1.write(inValue, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT));

    FailLockingIn(1);
    ASSERT_ERR(ring1.read(&inValue));
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Reading When Unlocking Fails**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, FailsReadingWhenUnlockingFails)
{
    uint32_t inValue = 276;
    ASSERT_OK(ring1.write(inValue, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT));

    FailUnlockingIn(1);
    ASSERT_ERR(ring1.read(&inValue));
}

/// @page RingBuffer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Reading When Incrementing Expectations Fails**
///
/// @endverbatim
/// @}
TEST_F(RingBuffer_UT, FailsReadingWhenIncrementingExpectationsFails)
{
    uint32_t inValue = 276;
    ASSERT_OK(ring1.write(inValue, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT));

    FailLockingIn(2);
    ASSERT_ERR(ring1.read(&inValue));
}

} // namespace testing
} // namespace exm
