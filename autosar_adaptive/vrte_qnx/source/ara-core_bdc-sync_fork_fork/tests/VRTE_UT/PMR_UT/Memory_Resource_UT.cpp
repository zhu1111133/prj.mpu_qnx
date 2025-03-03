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
EXCLUDE_COVERAGE_END

#undef USE_ARA_CORE
#define USE_ARA_CORE true

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnonnull"

#if USE_ARA_CORE
#include <ara/core/pmr/memory_resource.h>
using memory_resource = ara::core::pmr::memory_resource;
#else
#include <experimental/memory_resource>
using memory_resource = std::experimental::pmr::memory_resource;
#endif

#pragma GCC diagnostic pop

namespace core_memoryresource_ut {

/// @brief Unit-Tests of the Memory Resource class
///
/// @page MemoryResource_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MemoryResourceTest
///     :id: TS_UT_MEMORYRESOURCETEST
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_MEMORYRESOURCETEST
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222223
///     :tags: test_req_based, test_interface, test_boundary, test_equi_class
///
///      **Test Goal:**
///
///          Verify the behaviour of the classes/units that implement the polymorphic allocator, memory_resource and its
///          specializations together with the TLSF algorithm.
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
///         .. doxygenpage:: MemoryResourceTest_UT_Test_Cases
///            :project: ara-core
///
/// @endverbatim
/// @}

std::size_t bytes_allocated = 0;
std::size_t bytes_deallocated = 0;
bool my_equal_called = false;
bool too_many_bytes = false;
bool correct_dtor_called = false;
class MemoryResourceTest : public ::testing::Test {
   protected:
    virtual void SetUp() {
        bytes_allocated = 0;
        bytes_deallocated = 0;
        my_equal_called = false;
        too_many_bytes = false;
        correct_dtor_called = false;
    }
};

struct TestResource : memory_resource {
   protected:
    void* do_allocate(std::size_t bytes, std::size_t) noexcept override {
        if (bytes >= 100) {
            too_many_bytes = true;
            return nullptr;
        }
        bytes_allocated += bytes;
        return ::operator new(bytes);
    }

    void do_deallocate(void* p, std::size_t bytes, std::size_t) noexcept override {
        bytes_deallocated += bytes;
        ::operator delete(p, bytes);
    }

    bool do_is_equal(const memory_resource& other) const noexcept override {
        my_equal_called = true;
        return this == &other;
    }

   public:
    ~TestResource() {
        correct_dtor_called = true;
    }
};

// Functions to check whether do_allocate, do_deallocate, and do_is_equal are public using SFINAE (They should be protected)
template <typename T>
constexpr auto check_do_allocate_public() -> decltype(std::declval<T>().do_allocate(10, 1), true) {
    return true;
}
template <typename T>
constexpr auto check_do_allocate_public() {
    return false;
}

template <typename T>
constexpr auto check_do_deallocate_public() -> decltype(std::declval<T>().do_deallocate(nullptr, 10, 10), true) {
    return true;
}
template <typename T>
constexpr auto check_do_deallocate_public() {
    return false;
}

template <typename T>
constexpr auto check_do_is_equal_public() -> decltype(std::declval<T>().do_is_equal(std::declval<T>()), true) {
    return true;
}
template <typename T>
constexpr auto check_do_is_equal_public(...) {
    return false;
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the right functions are not public
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |    1     |  Use SFINAE To check whether the functions          | The tested functions are not public.       |
/// |          |  do_allocate, do_deallocate, and do_is_equal are    |                                            |
/// |          |  accessible for the memory_resource class           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |    1     |  Use SFINAE To check whether the functions          | The tested functions are not public.       |
/// |          |  do_allocate, do_deallocate, and do_is_equal are    |                                            |
/// |          |  accessible for a child class of memory_resource    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, ProtectedFunctions_MemoryResource_NotAccessible) {
    ASSERT_FALSE(check_do_allocate_public<memory_resource>());
    ASSERT_FALSE(check_do_deallocate_public<memory_resource>());
    ASSERT_FALSE(check_do_is_equal_public<memory_resource>());

    ASSERT_FALSE(check_do_allocate_public<TestResource>());
    ASSERT_FALSE(check_do_deallocate_public<TestResource>());
    ASSERT_FALSE(check_do_is_equal_public<TestResource>());
}

// Functions to check whether allocate, deallocate, and is_equal are public using SFINAE (They should be public)
// This test will not compile if any of these three functions is not available
template <typename T>
constexpr auto check_allocate_public() -> decltype((void)std::declval<T>().allocate(10, 1), true) {
    return true;
}

template <typename T>
constexpr auto check_deallocate_public() -> decltype(std::declval<T>().deallocate(nullptr, 10, 10), true) {
    return true;
}

template <typename T>
constexpr auto check_is_equal_public() -> decltype(std::declval<T>().is_equal(std::declval<T>()), true) {
    return true;
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the right functions are  public
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |    1     |  Use SFINAE To check whether the functions          | The tested functions are public.           |
/// |          |  allocate, deallocate, and is_equal are             |                                            |
/// |          |  accessible for the memory_resource class           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |    1     |  Use SFINAE To check whether the functions          | The tested functions are public.           |
/// |          |  allocate, deallocate, and is_equal are             |                                            |
/// |          |  accessible for a child class of memory_resource    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, PublicFunctions_MemoryResource_Accessible) {
    ASSERT_TRUE(check_allocate_public<memory_resource>());
    ASSERT_TRUE(check_deallocate_public<memory_resource>());
    ASSERT_TRUE(check_is_equal_public<memory_resource>());

    ASSERT_TRUE(check_allocate_public<TestResource>());
    ASSERT_TRUE(check_deallocate_public<TestResource>());
    ASSERT_TRUE(check_is_equal_public<TestResource>());
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the memory_resource class is copy constructible
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |    1     | Check whether memory_resource is copy constructible | memory_resource is copy constructible.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, CopyConstructor_MemoryResource_IsAvailable) {
    TestResource r1;
    TestResource r2(r1);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the memory_resource is an abstract base class
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |    1     | Assert that memory_resource is abstract, has a      | All asserts pass.                          |
/// |          | virtual destructor, and is nothrow destructible     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, TypeTraits_MemoryResource_IsAbstractBaseClass) {
    static_assert(std::is_abstract<memory_resource>::value, "");
    static_assert(std::has_virtual_destructor<memory_resource>::value, "");
    static_assert(std::is_nothrow_destructible<memory_resource>::value, "");
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that allocate returns a void pointer
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |    1     | Compare the return type of allocate to void*        | The return type of allocate is void*.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, Allocate_ReturnType_isVoidPtr) {
    TestResource r;
    bool is_void = std::is_same<decltype(r.allocate(0, 0)), void*>::value;
    ASSERT_TRUE(is_void);

    bool is_void_single_arg = std::is_same<decltype(r.allocate(0)), void*>::value;
    ASSERT_TRUE(is_void_single_arg);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that deallocate returns void
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |    1     | Compare the return type of deallocate to void       | The return type of deallocate is void.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, Deallocate_ReturnType_isVoid) {
    TestResource r;
    void* p;
    bool is_void = std::is_same<decltype(r.deallocate(p, 10, 1)), void>::value;
    ASSERT_TRUE(is_void);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///
/// **Test case:** Verify that calling allocate on a nullptr aborts
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |    1     | Call the allocate function on a nullptr             | A segmentation fault occurs                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, Allocate_CalledOnNullptr_SegmentationFault) {
    TestResource* resptr = nullptr;

    ASSERT_DEATH((void)resptr->allocate(10, 1), ".*");
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that calling allocate with 0 is successful
///
/// *Test Strategy:* This is a Requirements and Boundary value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+-----------------------------------------------------+------------------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                                   |
/// +==========+=====================================================+======================================================+
/// |    1     | Create an instance of the TestResource class        | The instance is successfully created                 |
/// +----------+-----------------------------------------------------+------------------------------------------------------+
/// |    2     | Call allocate(0)                                    | Memory is allocated and a valid pointer is returned. |
/// +----------+-----------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, Allocate_ZeroBytes_Success) {
    TestResource resource;

    auto p = resource.allocate(0, 1);

    ASSERT_NE(p, nullptr);
    ASSERT_FALSE(too_many_bytes);
    ASSERT_EQ(bytes_allocated, 0);
    ASSERT_EQ(bytes_deallocated, 0);

    resource.deallocate(p, 0, 1);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that memory allocation is successful
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+-----------------------------------------------------+------------------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                                   |
/// +==========+=====================================================+======================================================+
/// |    1     | Create an instance of the TestResource class        | The instance is successfully created                 |
/// +----------+-----------------------------------------------------+------------------------------------------------------+
/// |    2     | Use this resource to allocate memory                | Memory is allocated and a valid pointer is returned. |
/// +----------+-----------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, Allocate_TenBytes_Success) {
    TestResource resource;

    auto p = resource.allocate(10, 1);

    ASSERT_NE(p, nullptr);
    ASSERT_FALSE(too_many_bytes);
    ASSERT_EQ(bytes_allocated, 10);
    ASSERT_EQ(bytes_deallocated, 0);

    resource.deallocate(p, 10, 1);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the allocate function returns a nullptr when memory is exhausted
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+------------------------------------------------------+------------------------------------------------------+
/// |Test Step |        Description                                   |    Expected Result                                   |
/// +==========+======================================================+======================================================+
/// |    1     | Create an instance of the TestResource class         | The instance is successfully created                 |
/// +----------+------------------------------------------------------+------------------------------------------------------+
/// |    2     | Try to allocate more memory than the resource allows | Allocate returns a nullptr                           |
/// +----------+------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, Allocate_TooManyBytes_ReturnNullptr) {
    TestResource resource;

    auto p = resource.allocate(1000, 1);

    ASSERT_EQ(p, nullptr);
    ASSERT_TRUE(too_many_bytes);
    ASSERT_EQ(bytes_allocated, 0);
    ASSERT_EQ(bytes_deallocated, 0);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that allocated memory can be deallocated
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+-----------------------------------------------------+------------------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                                   |
/// +==========+=====================================================+======================================================+
/// |    1     | Create an instance of the TestResource class        | The instance is successfully created                 |
/// +----------+-----------------------------------------------------+------------------------------------------------------+
/// |    2     | Allocate memory, then deallocate it                 | The Memory is succesfully deallocated.               |
/// +----------+-----------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, Deallocate_TenBytesAllocated_Success) {
    TestResource resource;

    auto p = resource.allocate(10, 1);
    resource.deallocate(p, 10, 1);

    ASSERT_NE(p, nullptr);
    ASSERT_EQ(bytes_allocated, 10);
    ASSERT_EQ(bytes_deallocated, 10);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the correct destructor is called
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+----------------------------------------------------------------------------+----------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                     |
/// +==========+============================================================================+========================================+
/// |    1     | Create a unique_ptr of type memory_resource to an instance of TestResource | The pointer is created                 |
/// +----------+----------------------------------------------------------------------------+----------------------------------------+
/// |    2     | Let the pointer go out of scope to destroy the resource                    | The TestResource destructor is called. |
/// +----------+----------------------------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, Destructor_PtrToBaseClass_CorrectDestructorIsCalled) {
    ASSERT_FALSE(correct_dtor_called);
    { auto resource = std::unique_ptr<memory_resource>(new TestResource()); }
    ASSERT_TRUE(correct_dtor_called);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the correct allocate function is called
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                            |
/// +==========+============================================================================+===============================================+
/// |    1     | Create a unique_ptr of type memory_resource to an instance of TestResource | The pointer is created                        |
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
/// |    2     | Use the pointer to allocate some memory                                    | The TestResource allocate function is called. |
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, Allocate_PtrToBaseClass_CorrectAllocateIsCalled) {
    auto resource = std::unique_ptr<memory_resource>(new TestResource());

    auto p = resource->allocate(10, 1);

    ASSERT_NE(p, nullptr);
    ASSERT_FALSE(too_many_bytes);
    ASSERT_EQ(bytes_allocated, 10);
    ASSERT_EQ(bytes_deallocated, 0);

    resource->deallocate(p, 10, 1);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the correct deallocate function is called
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Create a unique_ptr of type memory_resource to an instance of TestResource | The pointer is created                          |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    2     | Use the pointer to allocate and deallocate some memory                     | The TestResource deallocate function is called. |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, Deallocate_PtrToBaseClass_CorrectDeallocateIsCalled) {
    auto resource = std::unique_ptr<memory_resource>(new TestResource());

    auto p = resource->allocate(10, 1);
    resource->deallocate(p, 10, 1);

    ASSERT_NE(p, nullptr);
    ASSERT_FALSE(too_many_bytes);
    ASSERT_EQ(bytes_allocated, 10);
    ASSERT_EQ(bytes_deallocated, 10);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that a memory resource is equal to itself
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                            |
/// +==========+============================================================================+===============================================+
/// |    1     | Create an instance of the TestResource class                               | The instance is created                       |
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
/// |    2     | Use the is_equal function to compare this instance to itself               | The instance is equal to itself.              |
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, IsEqual_SameResource_DoIsEqualFunctionCalled) {
    TestResource resource;
    ASSERT_TRUE(resource.is_equal(resource));
    ASSERT_TRUE(my_equal_called);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that using the == operator does not call the is_equal function when comparing a memory resource to itself
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                            |
/// +==========+============================================================================+===============================================+
/// |    1     | Create an instance of the TestResource class                               | The instance is created                       |
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
/// |    2     | Use the == operator to compare this instance to itself                     | is_equal is not called.                       |
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, EqualityOperator_SameResource_DoIsEqualNotCalled) {
    TestResource resource;
    ASSERT_TRUE(resource == resource);
    ASSERT_FALSE(resource != resource);
    ASSERT_FALSE(my_equal_called);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that different memory resources are not equal to each other
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                            |
/// +==========+============================================================================+===============================================+
/// |    1     | Create two instances of the TestResource class                             | The instances are created                     |
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
/// |    2     | Use the == operator to compare the instances to each other                 | The instances are not equal to each other     |
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, Equality_DifferentResources_IsEqualFunctionCalledByOperator) {
    TestResource resource1, resource2;
    ASSERT_FALSE(resource1 == resource2);
    ASSERT_TRUE(resource1 != resource2);
    ASSERT_TRUE(my_equal_called);
}

/// @page MemoryResourceTest_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that two memory resources can be compared using is_equal
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222223`.
///
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                            |
/// +==========+============================================================================+===============================================+
/// |    1     | Create two instances of the TestResource class                             | The instances are created                     |
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
/// |    2     | Use the is_equal to compare the instances to each other                    | The instances are not equal to each other     |
/// +----------+----------------------------------------------------------------------------+-----------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MemoryResourceTest, Equality_DifferentResources_IsEqualFunctionCalled) {
    TestResource resource1, resource2;
    ASSERT_FALSE(resource1.is_equal(resource2));
    ASSERT_TRUE(my_equal_called);
}
}  // namespace core_memoryresource_ut
