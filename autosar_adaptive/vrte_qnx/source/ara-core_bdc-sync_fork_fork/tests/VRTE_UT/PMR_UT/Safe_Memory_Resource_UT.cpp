//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <type_traits>

#include "ara/core/abort.h"
#include "ara/core/pmr/internal/new_delete_memory_resource.h"
#include "ara/core/pmr/memory_resource.h"
#include "mocks/include/MemoryMock.h"
EXCLUDE_COVERAGE_END

#define private public
#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/pmr/internal/tlsf.h"
#undef private

using namespace ara::core;
using ara::core::pmr::create_default_memory_resource;
using ara::core::pmr::get_default_resource;
using ara::core::pmr::memory_resource;
using ara::core::pmr::safe_memory_resource;
using ara::core::pmr::thread_safe_memory_resource;
using ara::core::pmr::internal::new_delete_memory_resource;
using ara::core::tlsf::internal::Block;
using ara::core::tlsf::internal::mapping_insert;
using ara::core::tlsf::internal::SMALLEST_BLOCK_SIZE;
using ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
std::unique_ptr<MemoryMock> mem_mock;

namespace core_ut_saferesource {

extern "C" void abort_handler(int signo) {
    mem_mock.reset();
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

/// @brief Unit-Tests of the (Thread-)Safe memory resource and Utility functions
///
/// @page SafeMemRes_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: SafeResourceTest
///     :id: TS_UT_SAFEMEMRES
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_SAFEMEMRES
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222423, SWS_AUTOSAR_CORETYPES_EXT_222203, SWS_AUTOSAR_CORETYPES_EXT_222823, SWS_AUTOSAR_CORETYPES_EXT_222233
///     :tags: test_req_based, test_interface, test_boundary, test_equi_class, test_fault_inj
///
///      **Test Goal:**
///
///          - Verify the behaviour of the (thread-)safe_memory_resource classes and all their offered public APIs.
///          - Verify the behaviour of the provided utility functions to calculate the required memory-pool size for
///            Map, Vector, ara::core::Promise and any continuation function attached to Future.then() API.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Tested boundary values and equivalence classes:**
///
///          The following boundary values and equivalence classes are tested:
///
///          - All public functions which take a pointer as an argument are tested with a nullptr and a valid pointer.
///          - All public functions which take a size as an argument are tested with 0 and a SIZE_MAX.
///          - All public functions which take a size up to a certain value are tested with a value within the allowed range,
///            at the limit of the allowed range and above the allowed range.
///
///      **Test Cases:**
///
///         .. doxygenpage:: SafeMemRes_UT_Test_Cases
///            :project: ara-core
///
/// @endverbatim
/// @}

template <typename MemoryResource>
class SafeResourceTest : public ::testing::Test {
   protected:
    void SetUp(void) {
        signal(SIGABRT, &abort_handler);
        memory = std::malloc(memory_size);
        res = new MemoryResource(memory, memory_size);
        std::size_t fl, sl;
        mapping_insert(memory_size - 2 * USED_BLOCK_HEADER_SIZE, fl, sl);
        set_first_block(fl, sl);
        if (first_block == nullptr) {
            ara::core::Abort("SetUp(): Could not find initial free block in linked list");
        }
        mem_mock = std::make_unique<MemoryMock>();
    }

    // Necessary because we access a private member of the memory resource which is different for the two types
    template <typename U = MemoryResource,
              typename std::enable_if<std::is_same<U, ara::core::pmr::safe_memory_resource>::value>::type* = nullptr>
    void set_first_block(std::size_t fl, std::size_t sl) {
        first_block = res->ctrl_.free_blocks_[fl][sl];
    }

    template <
        typename U = MemoryResource,
        typename std::enable_if<std::is_same<U, ara::core::pmr::thread_safe_memory_resource>::value>::type* = nullptr>
    void set_first_block(std::size_t fl, std::size_t sl) {
        first_block = res->encapsulated_resource_.ctrl_.free_blocks_[fl][sl];
    }

    void TearDown(void) {
        mem_mock.reset();
        delete res;
       std::free(memory);
    }
    void* memory;
    Block* first_block;
    MemoryResource* res;
    std::size_t memory_size = 512;
    std::size_t initial_fl, initial_sl;
};

using MemoryResources = ::testing::Types<safe_memory_resource, thread_safe_memory_resource>;
TYPED_TEST_SUITE(SafeResourceTest, MemoryResources);

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the program aborts if nullptr is passed to (thread-)safe_memory_resource
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Pass nullptr to memory resource type constructor                                            | ara::core::Abort() is called                                                    |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, SafeMemoryResource_PassNullptr_ProgramAborts) {
    ASSERT_DEATH(TypeParam(nullptr, 0),
                 "\\[core-types\\]\\[pmr::safe_memory_resource<T>\\]\\[FATAL\\] Constructor - nullptr passed");
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that calling the allocate function of the (thread-)safe_memory_resource with zero properly allocates
///
/// *Test Strategy:* This is a Requirements and Boundary value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call allocate(0) on the memory resource type instance                                       | Memory is allocated and a pointer returned                                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Check the size of the first block of the TLSF control                                       | The block has the size :ref:`SMALLEST_BLOCK_SIZE <tlsf_internal_constants>`     |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, Allocate_ZeroBytes_AllocatesSmallestBlockSizeBytes) {
    auto p = this->res->allocate(0);
    EXPECT_EQ(this->first_block->get_size(), SMALLEST_BLOCK_SIZE);

    this->res->deallocate(p, SMALLEST_BLOCK_SIZE, 1);
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the allocate function of the (thread-)safe_memory_resource uses the TLSF resource to allocate memory
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call allocate on the memory resource type instance                                          | Memory is allocated and a pointer returned                                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Check the size of the first block of the TLSF control                                       | The block has the size requested earlier                                        |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Call allocate with the maximum number of bytes the pool can return                          | Memory is allocated and a pointer returned                                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    4     | Check the size of the first block of the TLSF control                                       | The block has the size requested earlier                                        |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, Allocate_FewBytes_DoesNotCallOperatorNew) {
    auto p = this->res->allocate(10);
    EXPECT_EQ(this->first_block->get_size(), SMALLEST_BLOCK_SIZE);
    this->res->deallocate(p, 10, 1);

    std::size_t nr_free_bytes = this->res->unused_memory() - USED_BLOCK_HEADER_SIZE;

    p = this->res->allocate(nr_free_bytes);
    EXPECT_EQ(this->first_block->get_size(), nr_free_bytes);
    this->res->deallocate(p, nr_free_bytes, 1);
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the allocate function of the (thread-)safe_memory_resource aborts if more bytes than the currently available free memory are requested
///
/// *Test Strategy:* This is a Requirements, Fault injection and Boundary Value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call allocate for one more byte than the pool can return                                    | ara::core::Abort() is called                                                    |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, Allocate_OneTooManyBytes_Aborts) {
    std::size_t nr_free_bytes = this->res->unused_memory() - USED_BLOCK_HEADER_SIZE;

    EXPECT_DEATH(
        this->res->allocate(nr_free_bytes + 1),
        "\\[core-types\\]\\[pmr::TLSF\\]\\[FATAL\\] malloc\\(\\) - The request exceeds memory managed by the control structure");
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the deallocate function of the (thread-)safe_memory_resource uses the TLSF resource to deallocate memory
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call allocate on the memory resource type instance, then deallocate                         | Memory is allocated, deallocated and returned to the memory pool                |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Check the size of the first block of the TLSF control                                       | The whole memory pool is one free block                                         |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, Deallocate_AfterAlloc_DoesNotCallOperatorDelete) {
    EXPECT_NE(this->res, nullptr);

    auto p = this->res->allocate(10, 1);
    this->res->deallocate(p, 10, 1);

    EXPECT_EQ(this->first_block->get_size(), this->memory_size - 2 * USED_BLOCK_HEADER_SIZE);
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that Abort is called if deallocate is passed a pointer managed by a different memory resource
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create two memory resource type instances                                                   | The memory resources are successfully created                                   |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Allocate a memory block in the second memory resource                                       | The memory block is allocated and a pointer is returned                         |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Try to deallocate the pointer from step 2 in the first memory resource                      | ara::core::Abort() is called                                                    |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, Deallocate_WrongMemoryPool_Aborts) {
    auto test_memory = std::malloc(this->memory_size);
    auto test_res = new TypeParam(test_memory, this->memory_size);
    auto ptr = test_res->allocate(128);

    EXPECT_DEATH(
        this->res->deallocate(ptr, 128),
        "\\[core-types\\]\\[pmr::TLSF\\]\\[FATAL\\] free\\(\\) - Pointer to be freed is not managed by this memory pool");
    EXPECT_NO_FATAL_FAILURE(test_res->deallocate(ptr, 128));

    delete test_res;
    std::free(test_memory);
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that a (thread-)safe_memory_resource created without a memory pointer will fetch its own memory
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Construct a memory resource type instance without providing a memory pool                   | The resource will get its own memory by calling MemoryAllocate                  |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Construct a memory resource type instance of the smallest possible size (16 for overhead +  | The resource will get its own memory by calling MemoryAllocate                  |
/// |          | 32 for smallest block size + 16 for stop block = 64) without providing a memory pool        |                                                                                 |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, Constructor_WithoutMemory_AllocatesNewMemory) {
    EXPECT_CALL(*mem_mock, MemoryAllocate(::testing::_)).WillRepeatedly(::testing::Return(this->memory));
    EXPECT_CALL(*mem_mock, MemoryDeallocate(::testing::_)).Times(2);

    { TypeParam other_res(this->memory_size); }
    // Smallest possible pool size
    { TypeParam other_res(64); }
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that Abort() is called when the (thread-)safe_memory_resource cannot fetch its own memory
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Construct a memory resource type instance without providing a memory pool                   | MemoryAllocate returns a nullptr and Abort() will be called                     |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, Constructor_WithoutMemoryAllocateFails_Aborts) {
    ON_CALL(*mem_mock, MemoryAllocate).WillByDefault([](std::size_t) { return nullptr; });

    EXPECT_DEATH(
        { TypeParam other_res(this->memory_size); },
        "\\[core-types\\]\\[pmr::safe_memory_resource<T>\\]\\[FATAL\\] Constructor - failed to allocate requested memory size");
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that Abort() is called when the (thread-)safe_memory_resource is constructed with size zero
///
/// *Test Strategy:* This is a Requirements and Boundary value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Construct a memory resource type instance of size zero without providing a memory pool      | The program aborts                                                              |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, Constructor_SizeZeroWithoutMemory_Aborts) {
    ON_CALL(*mem_mock, MemoryAllocate(::testing::_)).WillByDefault([this](std::size_t) { return this->memory; });

    EXPECT_DEATH(
        { TypeParam other_res(0); },
        "\\[core-types\\]\\[internal::TLSF::Control\\]\\[FATAL\\] initialize_memory\\(\\) - The memory area must have sufficient capacity to hold the required control structures");
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that instances of the (thread-)safe_memory_resource are only equal to themselves
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Construct as new memory resource type instance                                              | The new resource is not equal to the old resource                               |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, IsEqual_SafeMemoryResource_OnlyToItself) {
    void* other_mem = std::malloc(this->memory_size);
    TypeParam other_res(other_mem, this->memory_size);

    EXPECT_FALSE(this->res->is_equal(other_res));

    std::free(other_mem);
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that Abort is called if the pointer to memory is not properly aligned
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Construct a memory resource type instance from a pointer not aligned at max_align           | ara::core::Abort() is called                                                    |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, Constructor_ImproperlyAlignedResource_Aborts) {
    EXPECT_DEATH(
        {
            void* ptr = reinterpret_cast<void*>(13);
            TypeParam other_res(ptr, 4096);
        },
        ".*\\[core-types\\]\\[pmr::safe_memory_resource<T>\\]\\[FATAL\\] Constructor - Passed pointer to memory is improperly aligned*");
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``check_integrity()`` returns true if the memory is not corrupted
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`, :need:`SWS_AUTOSAR_CORETYPES_EXT_222823` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call allocate multiple times                                                                | New memory blocks are created for the allocated memory                          |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call check_integrity()                                                                      | check_integrity() returns true                                                  |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, CheckIntegrity_AllOk_ReturnsTrue) {
    for (int i = 0; i < 10; i++) {
        this->res->allocate(32);
    }
    EXPECT_TRUE(this->res->check_integrity());
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``check_integrity()`` returns false if the memory is corrupted
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`, :need:`SWS_AUTOSAR_CORETYPES_EXT_222823` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call allocate multiple times                                                                | New memory blocks are created for the allocated memory                          |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Corrupt the integrity tag of the first block                                                |                                                                                 |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Call check_integrity()                                                                      | check_integrity() returns false since an integrity tag is corrupted             |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, CheckIntegrity_TagCorrupted_ReturnsFalse) {
    for (int i = 0; i < 10; i++) {
        this->res->allocate(32);
    }
    this->first_block->integrity_tag_ = 0;
    EXPECT_FALSE(this->res->check_integrity());
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``unused_memory()`` returns the correct number of unused bytes
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`, :need:`SWS_AUTOSAR_CORETYPES_EXT_222823` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call unused_memory()                                                                        | The correct amount of free memory in the pool is returned                       |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call allocate()                                                                             | Memory is allocated, reducing the amount of free memory in the pool             |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Call unused_memory()                                                                        | The correct, reduced amount of free memory in the pool is returned              |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, UnusedMemory_Allocation_ReturnsCorrectValue) {
    EXPECT_EQ(this->res->unused_memory(), this->memory_size - USED_BLOCK_HEADER_SIZE);
    this->res->allocate(32);
    EXPECT_EQ(this->res->unused_memory(), this->memory_size - 2 * USED_BLOCK_HEADER_SIZE - 32);
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``memory_in_use()`` returns the correct number of used bytes
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`, :need:`SWS_AUTOSAR_CORETYPES_EXT_222823` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call memory_in_use()                                                                        | The correct amount of used memory in the pool is returned                       |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call allocate()                                                                             | Memory is allocated, reducing the amount of free memory in the pool             |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Call memory_in_use()                                                                        | The correct, reduced amount of used memory in the pool is returned              |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, MemoryInUse_Allocation_ReturnsCorrectValue) {
    EXPECT_EQ(this->res->memory_in_use(), 0);
    this->res->allocate(32);
    EXPECT_EQ(this->res->memory_in_use(), 32 + USED_BLOCK_HEADER_SIZE);
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``probe_allocation()`` returns ``true`` if an allocation request can be fulfilled and ``false`` if an allocation request cannot be fulfilled
///
/// *Test Strategy:* This is a Requirements and Equivalence class test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`, :need:`SWS_AUTOSAR_CORETYPES_EXT_222823` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222203`.
///
/// +----------+----------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                   |    Expected Result                                                              |
/// +==========+======================================================================================================================+=================================================================================+
/// |    1     | Call probe_allocation for a small amount of memory                                                                   | probe_allocation returns TRUE                                                   |
/// +----------+----------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Allocate that size of memory, then call probe_allocation for a large amount of memory                                | probe_allocation returns FALSE                                                  |
/// +----------+----------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call probe_allocation for a small amount of memory, lesser than :ref:`SMALLEST_BLOCK_SIZE <tlsf_internal_constants>` | probe_allocation returns TRUE                                                   |
/// +----------+----------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, ProbeAllocation_Allocation_OnlyPossibleIfSuitableBlocksAvailable) {
    std::size_t large_block = this->memory_size / 2;
    EXPECT_TRUE(this->res->probe_allocation(large_block));
    this->res->allocate(large_block);
    EXPECT_FALSE(this->res->probe_allocation(large_block));

    const std::size_t small_block = ara::core::tlsf::internal::SMALLEST_BLOCK_SIZE - 10;
    EXPECT_TRUE(this->res->probe_allocation(small_block));
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the ``safe_memory_Resource`` constructor aborts if the passed memory region is too large
///
/// *Test Strategy:* This is a Requirements, Boundary value and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Construct a safe_memory_resource with a memory region that is too large                     | ara::core::Abort() is called                                                    |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, Constructor_MemoryTooLarge_Aborts) {
    EXPECT_DEATH(
        { TypeParam res(std::numeric_limits<std::size_t>::max()); },
        ".*\\[core-types\\]\\[pmr::safe_memory_resource<T>\\]\\[FATAL\\] Constructor - Memory size is too large*");
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``probe_allocation()`` returns false for very large allocation requests.
///
/// *Test Strategy:* This is a Requirements, Interface and Boundary value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222823`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call probe_allocation for a very large amount of memory                                     | probe_allocation returns false                                                  |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, ProbeAllocation_VeryLargeAllocation_ReturnsFalse) {
    EXPECT_FALSE(this->res->probe_allocation(std::numeric_limits<std::size_t>::max()));
}

struct alignas(8) S8A8 {
    std::uint8_t i = 8;
};

struct S24A8 {
    S8A8 a{24};
    S8A8 b{8};
    uint8_t c{1};
};

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``calculate_map_capacity_in_bytes()`` returns the correct capacity for the requested number of Map elements.
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222233`
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call calculate_map_capacity_in_bytes to calculate the space needed for a map                | The correct capacity is returned                                                |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, CalculateMapCapacityInBytes_SmallStruct_ReturnsCorrectValue) {
    using Key = std::size_t;
    using Type = S8A8;
    std::size_t cap = ara::core::pmr::calculate_map_capacity_in_bytes<Key, Type>(100);
    EXPECT_EQ(cap, 6416);
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``calculate_vector_capacity_in_bytes()`` returns the correct capacity for a type which has identical alignment and size
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222233`
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call calculate_vector_capacity_in_bytes to calculate the space needed for a vector          | The correct capacity is returned. Since the required size is less than 1024,    |
/// |          |                                                                                             | it does not have to be rounded to take into account the fact that the           |
/// |          |                                                                                             | size ranges of the second level indices are aligned to a value larger than 16   |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, CalculateVectorCapacityInBytes_NoSpecialSpacing_ReturnsCorrectValue) {
    using Type = S8A8;
    std::size_t cap = ara::core::pmr::calculate_vector_capacity_in_bytes<Type>(100);
    EXPECT_EQ(cap, 832);
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``calculate_vector_capacity_in_bytes()`` returns the correct capacity for a type which has a larger size than alignment
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222233`
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call calculate_vector_capacity_in_bytes to calculate the space needed for a vector          | The correct capacity is returned. Since the required size is greater than 1024, |
/// |          |                                                                                             | it has to be rounded to take into account the fact that the size ranges of the  |
/// |          |                                                                                             | second level indices are aligned to a value larger than 16 (here 32)            |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, CalculateVectorCapacityInBytes_SpecialSpacing_ReturnsCorrectValue) {
    using Type = S24A8;
    std::size_t cap = ara::core::pmr::calculate_vector_capacity_in_bytes<Type>(100);
    EXPECT_EQ(cap, 2464);
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``get_storage_requirement_of_promise()`` returns the correct capacity for a type for which spacing does not have to be adjusted
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222233`
///
/// +----------+-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                            |    Expected Result                                                              |
/// +==========+===============================================================================================+=================================================================================+
/// |    1     | Call get_storage_requirement_of_promise to calculate the space needed for a promise           | The correct capacity is returned. Since the required size is less than 1024,    |
/// |          |                                                                                               | it does not have to be rounded to take into account the fact that the           |
/// |          |                                                                                               | size ranges of the second level indices are aligned to a value larger than 16   |
/// +----------+-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, GetStorageRequirementsOfPromise_NoSpecialSpacing_ReturnsCorrectValue) {
    using Type = S8A8;
    std::size_t cap = ara::core::pmr::get_storage_requirement_of_promise<Type>();
    #if defined(__QNX__)
    // 208 bytes for promise + 16 bytes (size is rounded up to multiples of 16) for Type + 0 bytes to get to multiple of spacing (which is 32) + 16 bytes stop block
    EXPECT_EQ(cap, 240);
    #else
    // 288 bytes for promise + 16 bytes (size is rounded up to multiples of 16) for Type + 0 bytes to get to multiple of spacing (which is 32) + 16 bytes stop block
    EXPECT_EQ(cap, 320);
    #endif
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``get_storage_requirement_of_promise()`` returns the correct capacity for a type for which spacing has to be adjusted
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222233`
///
/// +----------+-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                            |    Expected Result                                                              |
/// +==========+===============================================================================================+=================================================================================+
/// |    1     | Call get_storage_requirement_of_promise to calculate the space needed for a promise           | The correct capacity is returned. Since the required size is greater than 1024, |
/// |          |                                                                                               | it has to be rounded to take into account the fact that the size ranges of the  |
/// |          |                                                                                               | second level indices are aligned to a value larger than 16 (here 32)            |
/// +----------+-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, GetStorageRequirementsOfPromise_SpecialSpacing_ReturnsCorrectValue) {
    using Type = std::int8_t[1016];
    std::size_t cap = ara::core::pmr::get_storage_requirement_of_promise<Type>();
    // 208 bytes for promise + 1024 bytes (size is rounded up to multiples of 16) for Type + 16 bytes to get to multiple of spacing (which is 32) + 16 bytes stop block
    #if defined(__QNX__)
    EXPECT_EQ(cap, 1264);
    #else
    // 288 bytes for promise + 1024 bytes (size is rounded up to multiples of 16) for Type + 16 bytes to get to multiple of spacing (which is 32) + 16 bytes stop block
    EXPECT_EQ(cap, 1328);
    #endif
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``get_storage_requirement_of_promise()`` returns the correct capacity for a ``Promise<void>`` instance.
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222233`
///
/// +----------+----------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                 |    Expected Result                                                              |
/// +==========+====================================================================================================+=================================================================================+
/// |    1     | Call get_storage_requirement_of_promise to calculate the memory needed for a void promise instance | The correct capacity is returned                                                |
/// +----------+----------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, GetStorageRequirementsOfPromise_VoidType_ReturnsCorrectValue) {
    using Type = void;
    std::size_t cap = ara::core::pmr::get_storage_requirement_of_promise<Type>();
    #if defined(__QNX__)
    // 208 bytes for promise + 16 bytes (size is rounded up to multiples of 16) for Type + 0 bytes to get to multiple of spacing (which is 32) + 16 bytes stop block
    EXPECT_EQ(cap, 240);
    #else
    // 288 bytes for promise + 16 bytes (size is rounded up to multiples of 16) for Type + 0 bytes to get to multiple of spacing (which is 32) + 16 bytes stop block
    EXPECT_EQ(cap, 320);
    #endif
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``get_storage_requirement_of_callable()`` returns the correct capacity for a type for which spacing has to be adjusted
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222233`
///
/// +----------+-------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                              |    Expected Result                                                              |
/// +==========+=================================================================================================+=================================================================================+
/// |    1     | Call get_storage_requirement_of_callable to calculate the space needed for a callable instance  | The correct capacity is returned. Since the required size is greater than 1024, |
/// |          |                                                                                                 | it has to be rounded to take into account the fact that the size ranges of the  |
/// |          |                                                                                                 | second level indices are aligned to a value larger than 16 (here 32)            |
/// +----------+-------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, GetStorageRequirementsOfCallable_SpecialSpacing_ReturnsCorrectValue) {
    using Type = std::int8_t[1000];
    std::size_t cap = ara::core::pmr::get_storage_requirement_of_callable<Type>();
    #if defined(__QNX__)
    // 1344 Bytes (344 Bytes for the lambda + 1000 bytes for the Type) (rounded up to multiples of 16) + 0 bytes to get to multiple of spacing (which is 32) + 16 bytes overhead for the stop block
    EXPECT_EQ(cap, 1360);
#else
    // 1472 Bytes (472 Bytes for the lambda + 1000 bytes for the Type) (rounded to multiples of 16) + 0 bytes to get to multiple of spacing (which is 32) + 16 bytes overhead for the stop block
    EXPECT_EQ(cap, 1488);
#endif
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``get_storage_requirement_of_callable()`` returns the correct capacity for a type for which spacing does not have to be adjusted
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222233`
///
/// +----------+-------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                              |    Expected Result                                                              |
/// +==========+=================================================================================================+=================================================================================+
/// |    1     | Call get_storage_requirement_of_callable to calculate the space needed for a callable instance  | The correct capacity is returned. Since the required size is less than 1024,    |
/// |          |                                                                                                 | it does not have to be rounded to take into account the fact that the           |
/// |          |                                                                                                 | size ranges of the second level indices are aligned to a value larger than 16   |
/// +----------+-------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, GetStorageRequirementsOfCallable_NoSpecialSpacing_ReturnsCorrectValue) {
    using Type = S8A8;
    std::size_t cap = ara::core::pmr::get_storage_requirement_of_callable<Type>();
    #if defined(__QNX__)
    // 352 Bytes for the lambda (containing a Promise + some overhead) + 16 bytes for the Type (rounded up to multiples of 16) + 0 bytes to get to multiple of spacing (which is 16)
    EXPECT_EQ(cap, 368);
    #else
    // 480 Bytes for the lambda (containing a Promise + some overhead) + 16 bytes for the Type (rounded up to multiples of 16) + 0 bytes to get to multiple of spacing (which is 16)
    EXPECT_EQ(cap, 496);
    #endif
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``get_size_of_promise_instance()`` returns the size in bytes needed by a single ``ara::core::Promise`` instance
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222233`
///
/// +----------+---------------------------------------------------------------------------------------------------+-------------------------------------+
/// |Test Step |        Description                                                                                |    Expected Result                  |
/// +==========+===================================================================================================+=====================================+
/// |    1     | Call get_size_of_promise_instance to calculate the memory needed by a ara::core::Promise instance | The correct capacity is returned    |
/// +----------+---------------------------------------------------------------------------------------------------+-------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, GetSizeOfPromiseInstance_SmallType_ReturnsCorrectValue) {
    using Type = S8A8;
    std::size_t cap = ara::core::pmr::get_size_of_promise_instance<Type>();
    #if defined(__QNX__)
    // subtraction of internal overheads which need to be considered. 208U is the promise internal overhead size on QNX.
    cap = cap - (208U - ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE);
    EXPECT_EQ(cap, sizeof(Type));
    #else
    // subtraction of internal overheads which need to be considered. 288U is the promise internal overhead size on Linux.
    cap = cap - (288U - ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE);
    EXPECT_EQ(cap, sizeof(Type));
    #endif
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``get_size_of_callable_instance()`` returns the size in bytes as required by a single continuation instance
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222233`
///
/// +----------+---------------------------------------------------------------------------------------------------+-------------------------------------+
/// |Test Step |        Description                                                                                |    Expected Result                  |
/// +==========+===================================================================================================+=====================================+
/// |    1     | Call get_size_of_callable_instance to calculate the memory needed to store a continuation         | The correct capacity is returned    |
/// +----------+---------------------------------------------------------------------------------------------------+-------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, GetSizeOfCallableInstance_SmallType_ReturnsCorrectValue) {
    int i = 0, j = 1, k = 2, l = 3;
    auto lambda = [i, j, k, l]() { return i + j + k + l; };
    using Type = decltype(lambda);
    std::size_t cap = ara::core::pmr::get_size_of_callable_instance<Type>();
#if defined(__QNX__)
    // subtraction of internal overheads which need to be considered. 344UL is the callable internal overhead size on QNX.
    cap = cap - (344UL - ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE);
    EXPECT_EQ(cap, sizeof(Type));
#else
    // subtraction of internal overheads which need to be considered. 472UL is the callable internal overhead size on Linux.
    cap = cap - (472UL - ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE);
    EXPECT_EQ(cap, sizeof(Type));
#endif
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``calculate_map_capacity_in_bytes()`` returns ``SIZE_MAX`` if the resulting Map is too large.
///
/// *Test Strategy:* This is a Requirements, Interface and boundary-value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222233`
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call calculate_map_capacity_in_bytes for a map that is too large                            | SIZE_MAX is returned                                                            |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, CalculateMapCapacityInBytes_TypeTooLarge_ReturnsSizeMax) {
    using Key = char;
    using Type = char;
    std::size_t element_size{ara::core::tlsf::internal::round_up_size(ara::core::pmr::map_node_size<Key, Type>())};
    element_size += ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
    std::size_t nr_elements = std::numeric_limits<std::uint64_t>::max() / element_size + 1;
    const auto func = ara::core::pmr::calculate_map_capacity_in_bytes<Key, Type>;

    EXPECT_EQ(func(nr_elements), std::numeric_limits<std::size_t>::max());
}

/// @page SafeMemRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``calculate_vector_capacity_in_bytes()`` returns ``SIZE_MAX`` if the resulting Vector is too large.
///
/// *Test Strategy:* This is a Requirements, Interface and boundary-value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222233`
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call calculate_vector_capacity_in_bytes for a vector that is too large                      | SIZE_MAX is returned                                                            |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(SafeResourceTest, CalculateVectorCapacityInBytes_TypeTooLarge_ReturnsSizeMax) {
    using Type = std::size_t;
    std::size_t element_size{sizeof(Type)};
    std::size_t nr_elements = std::numeric_limits<std::uint64_t>::max() / element_size + 1;
    const auto func = ara::core::pmr::calculate_vector_capacity_in_bytes<Type>;

    EXPECT_EQ(func(nr_elements), std::numeric_limits<std::size_t>::max());
}

class MP_TAG {};

using G_MP = ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>;

/// @brief Unit-Tests of the Global memory pool
///
/// @page GlobalMemPool_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MemPoolTest
///     :id: TS_UT_GLOBALMEMPOOL
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_SAFEMEMRES
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222213, SWS_AUTOSAR_CORETYPES_EXT_222823
///     :tags: test_req_based, test_interface, test_boundary, test_equi_class
///
///      **Test Goal:**
///
///          - Verify the behaviour of the global safe memory pool.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Tested equivalence classes:**
///
///          The following equivalence classes are tested:
///
///          - All public functions which take a pointer as an argument are tested with a nullptr and a valid pointer.
///          - All public functions which take a size up to a certain value are tested with a value within the allowed range,
///            at the limit of the allowed range and above the allowed range.
///
///      **Test Cases:**
///
///         .. doxygenpage:: GlobalMemPool_UT_Test_Cases
///            :project: ara-core
///
/// @endverbatim
/// @}

class MemPoolTest : public ::testing::Test {
   protected:
    void SetUp(void) {
        signal(SIGABRT, &abort_handler);
        memory = std::malloc(memory_size);
        mem_mock = std::make_unique<MemoryMock>();
        EXPECT_CALL(*mem_mock,
                    MemoryAllocate(::testing::_))
            .WillOnce(::testing::Return(memory));
        ASSERT_FALSE(G_MP::get().is_initialized());
        G_MP::get().initialize(4096);
        ASSERT_TRUE(G_MP::get().is_initialized());
        res = G_MP::get().get_memory_resource();
    }

    void TearDown(void) {
        EXPECT_CALL(*mem_mock, MemoryDeallocate(::testing::_));
        ASSERT_TRUE(G_MP::get().is_initialized());
        G_MP::get().deinitialize();
        ASSERT_FALSE(G_MP::get().is_initialized());
        mem_mock.reset();

        std::free(memory);
    }
    void* memory;
    std::size_t memory_size = 4096;
    memory_resource* res;
};

/// @page GlobalMemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``allocate()`` and ``deallocate()`` APIs of the ``global_safe_memory_resource`` return and free memory respectively.
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call allocate()                                                                             | A memory pointer is allocated and the memory is usable                          |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call deallocate()                                                                           | The memory pointer is correctly deallocated                                     |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, AllocateDeallocate_ReturnsPtr_DeallocatesPorperly) {
    EXPECT_EQ(G_MP::get().memory_in_use(), 0);
    auto ptr = res->allocate(32);
    EXPECT_EQ(G_MP::get().memory_in_use(), 32 + USED_BLOCK_HEADER_SIZE);
    EXPECT_NE(ptr, nullptr);

    EXPECT_NO_FATAL_FAILURE(res->deallocate(ptr, 32));
    EXPECT_EQ(G_MP::get().memory_in_use(), 0);
}

class MP_TAG2 {};
/// @page GlobalMemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``is_equal()`` differentiates between different instances of ``global_safe_memory_resource`` based on their tag.
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a second global_safe_memory_resource instance with the same tag                      | The instance is successfully created                                            |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call is_equal()                                                                             | The two instances are equal                                                     |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Create a second global_safe_memory_resource instance with a different tag                   | The instance is successfully created                                            |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    4     | Call is_equal()                                                                             | The two instances are not equal                                                 |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, IsEqual_NewInstance_ReturnsTrue) {
    auto res2 = G_MP::get().get_memory_resource();

    EXPECT_TRUE(res->is_equal(*res2));

    auto res3 = ara::core::pmr::GlobalSafeMemoryPool<MP_TAG2>::get().get_memory_resource();

    EXPECT_FALSE(res->is_equal(*res3));
}

/// @page GlobalMemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``memory_in_use()`` returns the correct number of used bytes for the ``global_safe_memory_resource``
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222823`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call memory_in_use()                                                                        | The correct amount of used memory in the pool is returned                       |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call allocate()                                                                             | Memory is allocated, reducing the amount of free memory in the pool             |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Call memory_in_use()                                                                        | The correct, reduced amount of used memory in the pool is returned              |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, MemoryInUse_Allocation_ReturnsCorrectValue) {
    EXPECT_EQ(G_MP::get().memory_in_use(), 0);
    res->allocate(32);
    EXPECT_EQ(G_MP::get().memory_in_use(), 32 + USED_BLOCK_HEADER_SIZE);
}

/// @page GlobalMemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``unused_memory()`` returns the correct number of unused bytes for the ``global_safe_memory_resource``
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222823`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call unused_memory()                                                                        | The correct amount of free memory in the pool is returned                       |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call allocate()                                                                             | Memory is allocated, reducing the amount of free memory in the pool             |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Call unused_memory()                                                                        | The correct, reduced amount of free memory in the pool is returned              |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, UnusedMemory_Allocation_ReturnsCorrectValue) {
    EXPECT_EQ(G_MP::get().unused_memory(),
              memory_size - USED_BLOCK_HEADER_SIZE);
    res->allocate(32);
    EXPECT_EQ(G_MP::get().unused_memory(),
              memory_size - 2 * USED_BLOCK_HEADER_SIZE - 32);
}

/// @page GlobalMemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``probe_allocation()`` for the ``global_safe_memory_resource`` returns ``true`` if an allocation request can be fulfilled, otherwise ``false``.
///
/// *Test Strategy:* This is a Requirements and equivalence class test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222823`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call probe_allocation for a large amount of memory                                          | probe_allocation returns true                                                   |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Allocate the large amount of memory                                                         | The free space in the memory pool is now less than the probed size              |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Call probe_allocation for a large amount of memory                                          | probe_allocation returns false                                                  |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, ProbeAllocation_Allocation_OnlyPossibleIfSuitableBlocksAvailable) {
    std::size_t large_block = memory_size / 2;
    EXPECT_TRUE(G_MP::get().probe_allocation(large_block));
    res->allocate(large_block);
    EXPECT_FALSE(G_MP::get().probe_allocation(large_block));
}

/// @page GlobalMemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``check_integrity()`` for the ``global_safe_memory_resource`` returns ``true`` if the memory is not corrupted
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222823`.
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call allocate multiple times                                                                | New memory blocks are created for the allocated memory                          |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call check_integrity()                                                                      | check_integrity() returns true                                                  |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, CheckIntegrity_AllOk_ReturnsTrue) {
    for (int i = 0; i < 10; i++) {
        res->allocate(32);
    }
    EXPECT_TRUE(G_MP::get().check_integrity());
}

}  // namespace core_ut_saferesource
