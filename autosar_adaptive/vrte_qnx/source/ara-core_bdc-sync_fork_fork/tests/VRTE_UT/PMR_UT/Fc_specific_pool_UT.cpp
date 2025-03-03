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
#define private public
#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/pmr/internal/tlsf.h"
#undef private

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "mocks/include/MemoryMock.h"
EXCLUDE_COVERAGE_END

std::unique_ptr<MemoryMock> mem_mock;

namespace core_fcspecificpool_ut {

/// @brief Unit-Tests of the Global safe memory pool
///
/// @page MemPool_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MemPoolTest
///     :id: TS_UT_MEMPOOL
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_MEMORYPOOLTEST
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222213, SWS_AUTOSAR_CORETYPES_EXT_222823
///     :tags: test_req_based, test_interface, test_boundary, test_equi_class
///
///      **Test Goal:**
///
///          Verify the behaviour of the class that implements the static memory pool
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
///         .. doxygenpage:: MemPool_UT_Test_Cases
///            :project: ara-core
///
/// @endverbatim
/// @}

class MP_TAG {};
class MP_TAG2 {};

extern "C" void abort_handler(int signo) {
    mem_mock.reset();
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

class MemPoolTest : public ::testing::Test {
   protected:
    void SetUp(void) {
        signal(SIGABRT, &abort_handler);
        memory = std::malloc(memory_size);
        mem_mock = std::make_unique<MemoryMock>();
    }

    void TearDown(void) {
        if (ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().is_initialized_) {
            EXPECT_CALL(*mem_mock, MemoryDeallocate(::testing::_));
            ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().deinitialize();
        }
        mem_mock.reset();

        std::free(memory);
    }
    void* memory;
    std::size_t memory_size = 4096;
};

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that calling get() on the global pool returns a unique singleton for each tag class
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare the addresses of the pools returned  The pointers are not identical
///           by two calls to get with different tags
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, Get_DifferentTagTypes_ReturnsDifferentSingletons) {
    auto& pool1 = ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get();
    auto& pool2 = ara::core::pmr::GlobalSafeMemoryPool<MP_TAG2>::get();

    EXPECT_NE(static_cast<void*>(&pool1), static_cast<void*>(&pool2));
}

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that calling get() on the global pool returns a unique singleton for each tag class
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare the addresses of the pools returned  The pointers are identical
///           by two calls to get with the same tags
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, Get_SameTagType_ReturnsSameSingletons) {
    auto& pool1 = ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get();
    auto& pool2 = ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get();

    EXPECT_EQ(&pool1, &pool2);
}

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that initialize and deinitialize correctly (de)initialize the global memory pool
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// ========= ============================================ ======================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ======================================
///     1     Initialize a global memory pool              The pool is initialized successfully
///     2     Deinitialize the global memory pool          The pool is deinitialized successfully
/// ========= ============================================ ======================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, InitializeDeinitialize_CalledInCorrectOrder_Succeeds) {
    EXPECT_CALL(*mem_mock, MemoryAllocate(::testing::_))
        .WillOnce(::testing::Return(memory));
    EXPECT_CALL(*mem_mock, MemoryDeallocate(::testing::_));

    EXPECT_NO_FATAL_FAILURE(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().initialize(memory_size));
    EXPECT_TRUE(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().is_initialized_);
    EXPECT_EQ(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().res_ptr_->mem_in_use_, 0UL);

    EXPECT_NO_FATAL_FAILURE(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().deinitialize());
    EXPECT_FALSE(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().is_initialized_);
    EXPECT_EQ(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().res_ptr_->mem_in_use_, 0UL);
}

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that Abort is called when initialize() is called multiple times with different sizes
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// ========= ============================================== ======================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ======================================
///     1     Initialize a global memory pool                The pool is initialized successfully
///     2     Call initialize() again with the same size     Abort is not called
///     3     Call initialize() again with a different size  Abort is called
/// ========= ============================================== ======================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, Initialize_CalledMultipleTimes_Aborts) {
    EXPECT_CALL(*mem_mock, MemoryAllocate(::testing::_))
        .WillOnce(::testing::Return(memory));
    ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().initialize(memory_size);
    EXPECT_NO_FATAL_FAILURE(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().initialize(memory_size));
    EXPECT_DEATH(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().initialize(memory_size+1),
                 "\\[core-types\\]\\[pmr::GlobalSafeMemoryPool<T>\\]\\[FATAL\\] initialize\\(\\) - MemoryPool has already been initialized with a different capacity");
}

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that Abort is called if MemoryAllocate fails in the initialization call
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// ========= ============================================== ====================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ====================================
///     1     Set up MemoryAllocate to fail on the next call
///     2     Call initialize                                The program aborts
/// ========= ============================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, Initialize_MemoryAllocateFails_Aborts) {
    EXPECT_DEATH(
        {
            EXPECT_CALL(*mem_mock,
                        MemoryAllocate(::testing::_))
                .WillOnce(::testing::Return(nullptr));
            ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().initialize(memory_size);
        },
        "\\[core-types\\]\\[pmr::safe_memory_resource<T>\\]\\[FATAL\\] Constructor - failed to allocate requested memory size");
}

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that calling deinitialize before initialize leads to a call to Abort
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Call deinitialize before calling initialize  A warning is printed to stderr
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, Deinitialize_IsNotInitialized_PrintsWarning) {
    testing::internal::CaptureStderr();
    
    ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().deinitialize();

    EXPECT_EQ(testing::internal::GetCapturedStderr(),
              "[core-types][GlobalSafeMemoryPool][WARN] deinitialize(): Pool is not initialized\n");
}

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that calling allocate after initialize is successful
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// ========= ============================================ ================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ================================================
///     1     Call initialize                              The pool is initialized successfully
///     2     Call allocate                                Memory is allocated and a valid pointer returned
/// ========= ============================================ ================================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, Allocate_IsInitialized_Successful) {
    EXPECT_CALL(*mem_mock, MemoryAllocate(::testing::_))
        .WillOnce(::testing::Return(memory));
    ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().initialize(memory_size);

    auto ptr = ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().allocate(100);
    EXPECT_NE(ptr, nullptr);
}

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that Abort() is called when allocate() is called before initialize()
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// ========= ============================================ ================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ================================================
///     1     Without initialization, call allocate()      The test-case execution aborts with a message
/// ========= ============================================ ================================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, Allocate_IsNotInitialized_Aborts) {
    EXPECT_DEATH(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().allocate(100),
                 "\\[core-types\\]\\[pmr::GlobalSafeMemoryPool<T>\\]\\[FATAL\\] allocate\\(\\) - MemoryPool is not initialized, call initialize\\(\\) first!");
}

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that calling allocate and then deallocate after initialize is successful
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// ========= ============================================ =====================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =====================================================
///     1     Call initialize                              The pool is initialized successfully
///     2     Call allocate                                Memory is allocated and a valid pointer returned
///     3     Call deallocate                              The memory is deallocated, the program does not abort
/// ========= ============================================ =====================================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, Deallocate_IsInitialized_Successful) {
    EXPECT_CALL(*mem_mock, MemoryAllocate(::testing::_))
        .WillOnce(::testing::Return(memory));
    ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().initialize(memory_size);

    auto ptr = ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().allocate(100);
    EXPECT_NE(ptr, nullptr);
    EXPECT_NO_FATAL_FAILURE(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().deallocate(ptr));
}

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that Abort() is called when deallocate() is called before initialize()
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// ========= ============================================ ================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ================================================
///     1     Without initialization, call deallocate()    The test-case execution aborts with a message
/// ========= ============================================ ================================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, Deallocate_IsNotInitialized_Aborts) {
    EXPECT_DEATH(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().deallocate(memory),
                 "\\[core-types\\]\\[pmr::GlobalSafeMemoryPool<T>\\]\\[FATAL\\] deallocate\\(\\) - MemoryPool was never initialized");
}

class DTOR_TAG {};

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the program does not abort when the pool is destroyed before deinitialize is called
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213`.
///
/// ========= ============================================ ==================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ==================================================
///     1     Call initialize                              The pool is initialized successfully
///     2     Call the destructor of the pool              The pool will be deinitialized before destruction.
///                                                        A warning is issued to stderr.
/// ========= ============================================ ==================================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, GlobalPoolDtor_DeinitializeNotCalled_CleansUpState) {
    testing::internal::CaptureStderr();
    EXPECT_CALL(*mem_mock, MemoryAllocate(::testing::_))
        .WillOnce(::testing::Return(memory));
    ara::core::pmr::GlobalSafeMemoryPool<DTOR_TAG>::get().initialize(memory_size);

    EXPECT_NO_FATAL_FAILURE({
        EXPECT_CALL(*mem_mock, MemoryDeallocate(::testing::_));
        // In user code, the private GlobalSafeMemoryPool destructor will be called after the main function.
        // For testing purposes this code is made available in this scope using #define private public
        ara::core::pmr::GlobalSafeMemoryPool<DTOR_TAG>::get().~GlobalSafeMemoryPool();
    });

    EXPECT_EQ(
        "[core-types][~GlobalSafeMemoryPool][WARN]: deinitialize has not been called before termination of the program\n",
        testing::internal::GetCapturedStderr());
    // Below line is required to set ara::core::pmr::GlobalSafeMemoryPool<DTOR_TAG> to 
    // an unproblematic state. ~GlobalSafeMemoryPool() will be called again after main,
    // which cannot happen in user code, but is required for this test.
    ara::core::pmr::GlobalSafeMemoryPool<DTOR_TAG>::get().is_initialized_ = false;
}

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that memory usage after allocate is correctly tracked
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222823`.
///
/// ========= ============================================ =======================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =======================================================
///     1     Call initialize                              The pool is initialized successfully. No memory is used
///     2     Call allocate                                Memory is allocated and a valid pointer returned.
///                                                        Memory usage is updated correctly
/// ========= ============================================ =======================================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, MemoryInUse_MultipleAllocations_ReturnsCorrectValues) {
    EXPECT_CALL(*mem_mock, MemoryAllocate(::testing::_))
        .WillOnce(::testing::Return(memory));
    ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().initialize(memory_size);

    std::size_t initial_unused = memory_size - ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
    EXPECT_EQ(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().unused_memory(), initial_unused);
    EXPECT_EQ(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().memory_in_use(), 0);
    ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().allocate(32);
    EXPECT_EQ(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().unused_memory(),
              initial_unused - 32 - ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE);
    EXPECT_EQ(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().memory_in_use(),
              32 + ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE);
}

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that ``probe_allocation()`` correctly returns whether allocation is possible or not based on the remaining available memory.
///
/// *Test Strategy:* This is a Requirements and Interface-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222823`.
///
/// ========= ============================================ ================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ================================================
///     1     Call initialize                              The pool is initialized successfully
///     2     Call probe_allocation with a small size      true is returned
///     3     Call probe_allocatoin with a too large size  false is returned
/// ========= ============================================ ================================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, ProbeAllocation_TooLargeAndOk_ReturnsCorrectly) {
    EXPECT_CALL(*mem_mock, MemoryAllocate(::testing::_))
        .WillOnce(::testing::Return(memory));
    ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().initialize(memory_size);

    EXPECT_TRUE(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().probe_allocation(32));
    EXPECT_FALSE(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().probe_allocation(memory_size));
}

/// @page MemPool_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that check_integrity calls the correct function
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222213` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222823`.
///
/// ========= ============================================ ================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ================================================
///     1     Call initialize                              The pool is initialized successfully
///     2     Call check_integrity                         true is returned
/// ========= ============================================ ================================================
///
/// @endverbatim
/// @}
TEST_F(MemPoolTest, CheckIntegrity_AllBlocksIntact_ReturnsTrue) {
    EXPECT_CALL(*mem_mock, MemoryAllocate(::testing::_))
        .WillOnce(::testing::Return(memory));

    ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().initialize(memory_size);
    EXPECT_TRUE(ara::core::pmr::GlobalSafeMemoryPool<MP_TAG>::get().check_integrity());
}
}  // namespace core_fcspecificpool_ut
