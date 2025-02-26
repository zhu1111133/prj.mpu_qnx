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
#include "ara/core/initialization.h"
EXCLUDE_COVERAGE_END

#include <memory>

#include "ara/core/pmr/memory_resource.h"
#include "ara/core/pmr/internal/new_delete_memory_resource.h"
using ara::core::pmr::create_default_memory_resource;
using ara::core::pmr::destroy_default_memory_resource;
using ara::core::pmr::get_default_resource;
using ara::core::pmr::get_new_delete_resource;
using ara::core::pmr::memory_resource;
using ara::core::pmr::internal::new_delete_memory_resource;

std::size_t allocation_count = 0;
std::size_t deallocation_count = 0;
std::size_t bytes_allocated = 0;
std::size_t bytes_deallocated = 0;
bool failed_allocation = false;

void* operator new(std::size_t count, const std::nothrow_t&) {
    if (!failed_allocation) {
        allocation_count += 1;
        return std::malloc(count);
    } else {
        return nullptr;
    }
}

void operator delete(void* ptr, const std::nothrow_t&) {
    if (!failed_allocation) {
        deallocation_count += 1;
        std::free(ptr);
    } else {
        // do nothing
    }
}

namespace core_ut_newdelres {

/// @brief Unit-Tests of the new_delete_memory_resource
///
/// @page NewDelRes_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: NewDeleteResourceTest
///     :id: TS_UT_NEWDELRES
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_NEW_DEL
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222523
///     :tags: test_req_based, test_interface, test_boundary, test_equi_class
///
///      **Test Goal:**
///
///          Verify the behaviour of the class that implements the New delete memory resource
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
///         .. doxygenpage:: NewDelRes_UT_Test_Cases
///            :project: ara-core
///
/// @endverbatim
/// @}

struct TestResource : memory_resource {
   private:
    void* do_allocate(std::size_t bytes, std::size_t) noexcept override {
        bytes_allocated += bytes;
        return ::operator new(bytes);
    }

    void do_deallocate(void* p, std::size_t bytes, std::size_t) noexcept override {
        bytes_deallocated += bytes;
        ::operator delete(p, bytes);
    }

    bool do_is_equal(const memory_resource& other) const noexcept override {
        return this == &other;
    }
};

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

class NewDeleteResourceTest : public ::testing::Test {
   protected:
    void SetUp(void) {
        signal(SIGABRT, &abort_handler);
        allocation_count = 0;
        deallocation_count = 0;
        failed_allocation = false;
        // guarantees that each testcase starts with the new delete memory resource (default behavior)
        destroy_default_memory_resource();
    }

    void TearDown(void) {
        allocation_count = 0;
        deallocation_count = 0;
        failed_allocation = false;
    }
};

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_new_delete_resource returns a pointer to a memory resource
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                                  |
/// +==========+============================================================================+=====================================================+
/// |    1     | Call get_new_delete_resource                                               | The function returns a pointer to a memory_resource |
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, GetNewDeleteResource_ReturnType_IsMemoryResourcePtr) {
    bool correct_type = std::is_same<decltype(get_new_delete_resource()), memory_resource*>::value;
    ASSERT_TRUE(correct_type);
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_new_delete_resource is noexcept
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                            |
/// +==========+============================================================================+===============================================+
/// |    1     | Check whether get_new_delete_resource is noexcept                          | The check returns true                        |
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, GetNewDeleteResource_IsNoexcept) {
    ASSERT_TRUE(noexcept(get_new_delete_resource()));
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that calling the allocate function of the get_new_delete_resource for zero bytes works
///
/// *Test Strategy:* This is a Requirements and Boundary value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                             |
/// +==========+============================================================================+================================================+
/// |    1     | Call get_new_delete_resource                                               | An instance of new_delete_resource is returned |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |    2     | Call allocate on the resource for zero bytes                               | The correct operator new version is called     |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, Allocate_ZeroBytes_CallsOperatorNew) {
    auto res = get_new_delete_resource();

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(allocation_count, 0);

    auto p = res->allocate(0, 1);
    ASSERT_EQ(allocation_count, 1);

    res->deallocate(p, 0, 1);
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the allocate function of the get_new_delete_resource calls the correct aligned new operator
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                             |
/// +==========+============================================================================+================================================+
/// |    1     | Call get_new_delete_resource                                               | An instance of new_delete_resource is returned |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |    2     | Call allocate on the resource                                              | The correct operator new version is called     |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, Allocate_FewBytes_CallsOperatorNew) {
    auto res = get_new_delete_resource();

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(allocation_count, 0);

    auto p = res->allocate(10, 1);
    ASSERT_EQ(allocation_count, 1);

    res->deallocate(p, 10, 1);
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that calling the allocate() function of new_delete_memory_resource for ``SIZE_MAX`` leads to an abort because no current computer can provide this amount of memory
///
/// *Test Strategy:* This is a Requirements and Boundary value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                             |
/// +==========+============================================================================+================================================+
/// |    1     | Call get_new_delete_resource                                               | An instance of new_delete_resource is returned |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |    2     | Call allocate on the resource for SIZE_MAX bytes                           | The program aborts                             |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, Allocate_SIZEMAXBytes_Aborts) {
    auto res = get_new_delete_resource();

    EXPECT_DEATH(
        { res->allocate(std::numeric_limits<std::size_t>::max(), 1); },
        "\\[core-types\\]\\[pmr::new_delete_memory_resource<T>\\]\\[FATAL\\] do_allocate\\(\\) - allocation of requested memory failed");
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the deallocate function of the get_new_delete_resource calls the correct aligned delete operator
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                             |
/// +==========+============================================================================+================================================+
/// |    1     | Call get_new_delete_resource                                               | An instance of new_delete_resource is returned |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |    2     | Call allocate and deallocate on the resource                               | The correct operator delete version is called  |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, Deallocate_AfterAlloc_CallsOperatorDelete) {
    auto res = get_new_delete_resource();
    ASSERT_EQ(allocation_count, 0);
    ASSERT_EQ(deallocation_count, 0);

    auto p = res->allocate(10, 1);
    res->deallocate(p, 10, 1);

    ASSERT_EQ(allocation_count, 1);
    ASSERT_EQ(deallocation_count, 1);
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the allocate function aligns at max_align (16 bytes on 64-bit UNIX systems) if no alignment value is given
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                             |
/// +==========+============================================================================+================================================+
/// |    1     | Call get_new_delete_resource                                               | An instance of new_delete_resource is returned |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |    2     | Call allocate on the resource without specifying alignment                 | The returned pointer is aligned at max_align   |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, Allocate_NoAlignmentGiven_AllocatesAtMaxAlignment) {
    auto res = get_new_delete_resource();

    auto p = res->allocate(alignof(max_align_t));
    auto i = reinterpret_cast<std::uintptr_t>(p);

    ASSERT_EQ(i % alignof(max_align_t), 0);

    res->deallocate(p, alignof(max_align_t));
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_new_delete_resource function returns a pointer to a global instance
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                             |
/// +==========+============================================================================+================================================+
/// |    1     | Call get_new_delete_resource twice                                         | Two pointers are returned                      |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |    2     | Compare the returned pointers                                              | The pointers are identical                     |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, IsEqual_NewDeleteResource_IsGlobal) {
    auto res = get_new_delete_resource();
    auto other_res = get_new_delete_resource();

    ASSERT_EQ(res, other_res);
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_default_resource returns a pointer to a memory resource
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                             |
/// +==========+============================================================================+================================================+
/// |    1     | Call get_default_resource                                                  | A pointer to a memory_resource is returned     |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, GetDefaultResource_ReturnsMemoryResourcePtr) {
    bool correct_type = std::is_same<decltype(get_default_resource()), memory_resource*>::value;
    ASSERT_TRUE(correct_type);
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_default_resource returns a pointer to a global instance
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                             |
/// +==========+============================================================================+================================================+
/// |    1     | Call get_default_resource twice                                            | Two pointers are returned                      |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |    2     | Compare the returned pointers                                              | The pointers are identical                     |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, GetDefaultResource_ReturnValue_PointerToSingleton) {
    auto res = get_default_resource();
    auto other_res = get_default_resource();

    ASSERT_EQ(res, other_res);
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_default_resource returns the get_new_delete_resource when no resource is set
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                             |
/// +==========+============================================================================+================================================+
/// |    1     | Call get_new_delete_resource                                               | An instance of new_delete_resource is returned |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |    2     | Call get_default_resource                                                  | The default resource is returned               |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |    3     | Compare both pointers                                                      | The pointers are identical                     |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, GetDefaultResource_CreateResourceNotCalled_ReturnsNewDeleteResource) {
    auto res = get_default_resource();
    auto newdelres = get_new_delete_resource();

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res, newdelres);
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_default_resource allocates in the same way as get_new_delete_resource
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                             |
/// +==========+============================================================================+================================================+
/// |    1     | Call get_default_resource, use it to allocate and deallocate               | Operator new and delete are called             |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, AllocateDeallocate_OnDefaultResource_LikeNewDeleteResource) {
    ASSERT_EQ(allocation_count, 0);
    ASSERT_EQ(deallocation_count, 0);

    auto p = get_default_resource()->allocate(10, 1);
    get_default_resource()->deallocate(p, 10, 1);

    ASSERT_EQ(allocation_count, 1);
    ASSERT_EQ(deallocation_count, 1);
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that create_default_memory_resource changes the default memory resource
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Call create_default_resource to default construct a TestResource           | The default resource is the new TestResource    |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    2     | Call create_default_resource to default construct a new_delete_resource    | The default resource is the new_delete_resource |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    3     | Compare the stored pointers of both resources                              | The pointers are not identical                  |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, CreateDefaultMemoryResource_ChangesDefaultResource) {
    create_default_memory_resource<TestResource>();
    auto def_res_old = get_default_resource();

    create_default_memory_resource<new_delete_memory_resource>();

    auto def_res_new = get_default_resource();

    ASSERT_NE(def_res_old, def_res_new);
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that destroy_default_memory_resource destroys user defined default memory resource
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Call create_default_resource to default construct a TestResource           | The default resource is the new TestResource    |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    2     | Call destroy_default_resource                                              | The default resource is destroyed               |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    3     | Call get_default_resource                                                  | The new_delete_resource is the default again    |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, CreateDefaultMemoryResource_CalledMultipleTimes_FirstDefaultResourceIsDestroyed) {
    auto def_res = get_default_resource();
    create_default_memory_resource<TestResource>();
    auto def_res_new = get_default_resource();

    ASSERT_NE(def_res, def_res_new);

    destroy_default_memory_resource();
    auto def_res_old = get_default_resource();

    ASSERT_EQ(def_res, def_res_old);
}

/// @page NewDelRes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ara::core::Abort is called in case of a failed allocation
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222523`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Setup operator new to return a nullptr upon allocation                     | The call aborts due to a failed allocation      |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(NewDeleteResourceTest, Allocate_OperatorNewReturnsNullptr_Aborts) {
    new_delete_memory_resource resource;
    failed_allocation = true;
    ASSERT_DEATH((void)resource.allocate(1), "\\[core-types\\]\\[pmr::new_delete_memory_resource<T>\\]\\[FATAL\\] do_allocate\\(\\) - allocation of requested memory failed");
}
}  // namespace core_ut_newdelres
