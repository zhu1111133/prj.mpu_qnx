//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      RingBuffer.cpp
/// @brief     Tests for RingBuffer
/// @author    baetz
//=============================================================================

#include "gtest/gtest.h"

#include "utils/RingBuffer.hpp"
#include "utils/Expectations.hpp"
#include "function_replacement/Mutex.hpp"
#include "function_replacement/Time.hpp"
#include "function_replacement/CondVar.hpp"
#include "TestMacros.hpp"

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
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of RingBuffer class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for RingBuffer class.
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

    RingBuffer_UT() : ring1(e), ringNoCapacity(e) {}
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
    StdReturnType result
        = ring1.write(newValue, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT);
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
    StdReturnType result
        = ring1.write(inValue, RING_MS_TIMEOUT_DEFAULT, ring1.RING_MS_RETRY_DEFAULT);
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
    FailNanosleepIn(1);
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
