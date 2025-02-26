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
/// @file      RingBufferExpectation_UT.cpp
/// @brief     Tests for RingBuffer
/// @author    baetz
//====================================================================================

#include "gtest/gtest.h"

#include "utils/RingBuffer.hpp"
#include "utils/Expectations.hpp"

#include <string.h>
#include <thread>

static constexpr uint32_t RING_MS_TIMEOUT_DEFAULT = 0U;

namespace exm
{

namespace testing
{

/// @brief   Fixture for unit testing of additional RingBuffer functionality

/// @page RingBufferExpectation_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  RingBufferExpectation_UT
///      :id: TS_UT_RingBufferExpectation
///      :status: accepted
///      :tests: SC_EXM_UTILS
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
///         This unit test case is to verify additional functionalities of RingBuffer class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for RingBuffer class.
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
///      .. doxygenpage:: RingBufferExpectation_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    RingBufferExpectation_UT
class RingBufferExpectation_UT : public ::testing::Test, public utils::ICondition
{
public:
    RingBufferExpectation_UT() : ring1(e), ring2(e) {}

    bool Fullfilled(int32_t count)
    {
        return (count < 0);
    }

    static constexpr uint32_t capacityRing1 = 100;
    static constexpr uint32_t capacityRing2 = 150;

    utils::Expectations e;

    /// @brief First element under test, with simple data type
    utils::RingBuffer<uint32_t, capacityRing1> ring1;
    utils::RingBuffer<uint64_t, capacityRing2> ring2;
};

void write_data_ring1(RingBufferExpectation_UT* test)
{
    for (uint32_t i = 0; i < RingBufferExpectation_UT::capacityRing1; i++)
    {
        StdReturnType result = test->ring1.write(i, RING_MS_TIMEOUT_DEFAULT, test->ring1.RING_MS_RETRY_DEFAULT);
        ASSERT_EQ(result, StdReturnType::OK);
    }
}

void write_data_ring2(RingBufferExpectation_UT* test)
{
    for (uint64_t i = 0; i < RingBufferExpectation_UT::capacityRing2; i++)
    {
        StdReturnType result = test->ring2.write(i, RING_MS_TIMEOUT_DEFAULT, test->ring2.RING_MS_RETRY_DEFAULT);
        ASSERT_EQ(result, StdReturnType::OK);
    }
}

/// @page RingBufferExpectation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simple construction/destruction test**
///
/// @endverbatim
/// @}
TEST_F(RingBufferExpectation_UT, Creation)
{
    // Simple construction/destruction test.
}

/// @page RingBufferExpectation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Synchronous write and read on ring1**
///
/// @endverbatim
/// @}
TEST_F(RingBufferExpectation_UT, Ring1ReadWrite)
{
    StdReturnType rv_wait = StdReturnType::OK;
    StdReturnType rv_read = StdReturnType::OK;
    uint32_t x = 36u;
    uint32_t count = 0;
    const uint32_t expected = capacityRing1;

    write_data_ring1(this);

    StdReturnType rv = ring1.write(x, 20u, 5u);
    ASSERT_EQ(rv, StdReturnType::INSUFFICIENT_RESOURCES);

    while ((StdReturnType::OK == rv_wait) && (StdReturnType::OK == rv_read))
    {
        rv_read = ring1.read(&x);
        rv_wait = e.StartWaiting(100, this);

        count++;
    }

    // wait() shall return TIMEOUT when the ring is empty
    ASSERT_EQ(rv_wait, StdReturnType::TIMEOUT);
    ASSERT_EQ(rv_read, StdReturnType::OK);
    ASSERT_EQ(count, expected);

    rv_read = ring1.read(&x);
    ASSERT_EQ(rv_read, StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page RingBufferExpectation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Asynchronous write and read on ring1**
///
/// @endverbatim
/// @}
TEST_F(RingBufferExpectation_UT, Ring1ReadWriteAsync)
{
    // Launch a thread
    std::thread t1(write_data_ring1, this);
    StdReturnType rv_wait = StdReturnType::OK;
    StdReturnType rv_read = StdReturnType::OK;
    uint32_t x;
    uint32_t count = 0;
    const uint32_t expected = capacityRing1;

    while (expected != count)
    {
        rv_wait = e.StartWaiting(100, this);
        rv_read = ring1.read(&x);

        count++;
    }

    ASSERT_EQ(rv_wait, StdReturnType::OK);
    ASSERT_EQ(rv_read, StdReturnType::OK);

    rv_read = ring1.read(&x);
    rv_wait = e.StartWaiting(100, this);
    ASSERT_EQ(rv_wait, StdReturnType::TIMEOUT);
    ASSERT_EQ(rv_read, StdReturnType::INSUFFICIENT_RESOURCES);

    // Join the thread with the main thread
    t1.join();
}

/// @page RingBufferExpectation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Asynchronous write and read on ring1 and ring2**
///
/// @endverbatim
/// @}
TEST_F(RingBufferExpectation_UT, Ring1Ring2ReadWriteAsync)
{
    // Launch a thread
    std::thread t1(write_data_ring1, this);
    std::thread t2(write_data_ring2, this);
    StdReturnType rv_wait = StdReturnType::OK;
    StdReturnType rv_read1 = StdReturnType::OK;
    StdReturnType rv_read2 = StdReturnType::OK;
    uint32_t x;
    uint64_t y;
    uint32_t count = 0;
    const uint32_t expected = capacityRing1 + capacityRing2;

    while (expected != count)
    {
        rv_wait = e.StartWaiting(100, this);

        if (ring1.read(&x) == StdReturnType::OK)
        {
            count++;
        }

        if (ring2.read(&y) == StdReturnType::OK)
        {
            count++;
        }
    }

    rv_read1 = ring1.read(&x);
    rv_read2 = ring2.read(&y);
    rv_wait = e.StartWaiting(100, this);
    ASSERT_EQ(rv_wait, StdReturnType::TIMEOUT);
    ASSERT_EQ(rv_read1, StdReturnType::INSUFFICIENT_RESOURCES);
    ASSERT_EQ(rv_read2, StdReturnType::INSUFFICIENT_RESOURCES);

    // Join the thread with the main thread
    t1.join();
    t2.join();
}

} // namespace testing
} // namespace exm
