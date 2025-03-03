//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define private public
#include "pipc/loan/SamplePool.hpp"
#undef private

#include "DataContainer.hpp"

#include <gtest/gtest.h>
#include <iostream>

using TEST_DATA = DataContainer<8U, true>;

using namespace pipc;
using namespace loan;
using namespace ::testing;

namespace test
{
namespace loan_ut
{
/// @defgroup SamplePool_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SamplePool_UT
///     :id: TS_UT_SamplePool
///     :status: accepted
///     :tests: SC_PIPC_LOAN
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of SamplePool.
///
///     **Test Design**
///
///         Construct a new SamplePool instance, call its methods, and check the results.
///
///     .. doxygengroup:: SamplePool_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class SamplePool_UT : public ::testing::Test
{
public:
    SamplePool_UT()
    {
        pool.create(0600);
    }

    /** @brief Unit under Test. */
    SamplePool<TEST_DATA, 2U> pool{pipc::utils::StringView{"my_sample_pool"}, 2U};
};

/**
 * @test Some basic function tests.
 */
TEST_F(SamplePool_UT, BasicTest)
{
    // The free list should be full at the beginning
    ASSERT_TRUE(pool.freeList_.full());
    {
        // Allocate two samples and make sure they are distinct
        auto samplePtr = pool.allocate();
        ASSERT_TRUE(samplePtr);
        auto samplePtr2 = pool.allocate();
        ASSERT_TRUE(samplePtr2);
        ASSERT_NE(samplePtr.getSampleId(), samplePtr2.getSampleId());
        ASSERT_NE(samplePtr.get(), samplePtr2.get());
        // Make sure the sample IDs match the underlying mempool indices
        samplePtr->payload[0] = 42;
        ASSERT_EQ(*reinterpret_cast<uint64_t*>(reinterpret_cast<size_t>(pool.sampleStorage_.get())
                                               + samplePtr.getSampleId() * pool.stride_),
                  42);
        // The free list should be empty now
        ASSERT_TRUE(pool.freeList_.empty());
        // A third allocation must fail
        auto samplePtr3 = pool.allocate();
        ASSERT_FALSE(samplePtr3);
    }
    // Destroying the sample pointers shall free the slots again
    {
        auto samplePtr = pool.allocate();
        ASSERT_TRUE(samplePtr);
        auto samplePtr2 = pool.allocate();
        ASSERT_TRUE(samplePtr2);
    }
}

/**
 * @test Test the default constructor , init and capacity functions.
 */
TEST_F(SamplePool_UT, DefaultConstructor_init_capacity)
{
    // Default constructor
    SamplePool<TEST_DATA, 2U> samplePool(2U);

    // Test init function on the intance created above
    const utils::StringView path("my_topic__my_samples");
    samplePool.setPath(static_cast<pipc::utils::StringView>(path));
    ASSERT_EQ(samplePool.sampleStorage_.name_, pipc::utils::StringView{"/my_topic__my_samples"});
    ASSERT_EQ(samplePool.stride_, sizeof(TEST_DATA));

    // Capacity shall be 16 for 2 TEST_DATA of size 8
    ASSERT_EQ(samplePool.capacity(), 16);
}

/**
 * @test Calling open and size.
 */
/// @addtogroup SamplePool_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call open and size method.**
///
/// **Test Steps**
///  1. Call constructor with size 2.
///  2. Call open.
///  3. Call size.
///
/// **Expected Result**
///  1. It completes without error.
///  2. freeList\_.full returns true.
///  3. size returns correct size.
///
/// @endverbatim
TEST_F(SamplePool_UT, TestOpenAndSize)
{
    SamplePool<TEST_DATA, 2U> samplePool{pipc::utils::StringView{"my_sample_pool"}, 2U};
    ASSERT_TRUE(samplePool.freeList_.empty());
    samplePool.open();
    ASSERT_TRUE(samplePool.freeList_.full());
    ASSERT_EQ(samplePool.size(), 2U);
}

/**
 * @test Test stride too small is overwritten with valid stride.
 */
TEST_F(SamplePool_UT, TestStrideTooSmall)
{
    size_t strideTooSmall = 2;
    SamplePool<size_t, 2U> samplePool{utils::StringView{"my_sample_pool"}, strideTooSmall};
    ASSERT_EQ(samplePool.stride_, sizeof(size_t));
}

/// @addtogroup SamplePool_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call create method occurs error.**
///
/// **Test Steps**
///  1. Call constructor with size 0.
///  2. Call create.
///
/// **Expected Result**
///  1. It completes without error.
///  2. freeList\_ is empty.
///
/// @endverbatim
TEST_F(SamplePool_UT, CreateError)
{
    SamplePool<TEST_DATA, 2U> samplePool{pipc::utils::StringView{"my_sample_pool"}, 0U};
    samplePool.create(0600);
    ASSERT_TRUE(samplePool.freeList_.empty());
}

/// @addtogroup SamplePool_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call open method occurs error.**
///
/// **Test Steps**
///  1. Call constructor with size 0.
///  2. Call open.
///
/// **Expected Result**
///  1. It completes without error.
///  2. freeList\_ is empty.
///
/// @endverbatim
TEST_F(SamplePool_UT, OpenError)
{
    SamplePool<TEST_DATA, 2U> samplePool{pipc::utils::StringView{"my_sample_pool"}, 0U};
    samplePool.open();
    ASSERT_TRUE(samplePool.freeList_.empty());
}

/// @addtogroup SamplePool_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: constructor with invalid name for sample pool.**
///
/// **Test Steps**
///  1. Call constructor with a path with length shmem::Mapping::MAX_NAME_SIZE.
///
/// **Expected Result**
///  1. Expect an error in the log (not checked automatically yet).
///
/// @endverbatim
TEST_F(SamplePool_UT, SampleStorageNameTooLong)
{
    std::string invalidSamplePoolName(pipc::shmem::Mapping::MAX_NAME_SIZE, 'a');
    SamplePool<TEST_DATA, 2U> samplePool{pipc::utils::StringView{invalidSamplePoolName.c_str()}, 2U};

    // TODO: check of error in log
}

} // namespace loan_ut
} // namespace test
