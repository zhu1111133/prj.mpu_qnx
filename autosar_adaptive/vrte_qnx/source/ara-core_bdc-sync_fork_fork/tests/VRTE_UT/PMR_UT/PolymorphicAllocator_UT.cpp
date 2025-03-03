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

#include <deque>
#include <list>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <vector>
EXCLUDE_COVERAGE_END

#include "ara/core/pmr/memory_resource.h"
#include "ara/core/pmr/internal/new_delete_memory_resource.h"
using ara::core::pmr::create_default_memory_resource;
using ara::core::pmr::get_new_delete_resource;
using ara::core::pmr::memory_resource;
using ara::core::pmr::internal::new_delete_memory_resource;
using ara::core::pmr::polymorphic_allocator;

namespace core_polymorphicallocator_ut {

/// @brief Unit-Tests of the Polymorphic Allocator class
///
/// @page PolymorphicAllocator_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: PolymorphicAllocatorTest
///     :id: TS_UT_POLYMORPHICALLOCATORTEST
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_POLYMORPHICALLOCATORTEST
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222123, SWS_AUTOSAR_CORETYPES_EXT_222323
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
///         .. doxygengroup:: PolymorphicAllocatorTest_Test_Cases
///            :project: ara-core
///
/// @endverbatim
/// @}

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}
class PolymorphicAllocatorTest : public ::testing::Test {
   protected:
    void SetUp(void) {
        signal(SIGABRT, &abort_handler);
    }
    void TearDown(void) {
    }
};

struct TestMemRes : memory_resource {
    void* do_allocate(std::size_t size, std::size_t align) noexcept override {
        (void)size;
        (void)align;
        return nullptr;
    }

    void do_deallocate(void* ptr, std::size_t size, std::size_t align) noexcept override {
        (void)ptr;
        (void)size;
        (void)align;
        do_deallocate_was_called = true;
    }

    bool do_is_equal(const memory_resource& other) const noexcept override {
        (void)other;
        return this == &other;
    }

    bool do_deallocate_was_called{false};
};

struct MemResWithState : memory_resource {
    void* do_allocate(std::size_t size, std::size_t align) noexcept override {
        (void)size;
        (void)align;
        return nullptr;
    }

    void do_deallocate(void* ptr, std::size_t size, std::size_t align) noexcept override {
        (void)ptr;
        (void)size;
        (void)align;
    }

    bool do_is_equal(const memory_resource& other) const noexcept override {
        (void)other;
        return this == &other;
    }

    bool state{true};
};

/// @page PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that non-null pointer is returned on successful allocation
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                | The instance is created successfully            |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    2     | Call allocate                                                              | Allocate returns a non-null pointer             |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, Allocate_NewDeleteResourceIsUsed_Success) {
    // Arrange
    memory_resource* pool = get_new_delete_resource();
    polymorphic_allocator<int> allocator(pool);

    // Act
    int* p = allocator.allocate(10);

    // Assert
    EXPECT_TRUE(p != nullptr);

    allocator.deallocate(p, 10);
    SUCCEED();
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** do_deallocate() is called on successful deallocation
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Call a polymorphic_allocator with a TestResource                           | The instance is created successfully            |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    2     | Call deallocate                                                            | The do_deallocate function of the               |
/// |          |                                                                            | resource was called                             |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, Deallocate_CustomMemoryResource_CallsDoDeallocate) {
    // Arrange
    TestMemRes r;
    polymorphic_allocator<int> pa(&r);
    TestMemRes* memr = static_cast<TestMemRes*>(pa.resource());

    EXPECT_FALSE(memr->do_deallocate_was_called);

    int* deallocate_pr = static_cast<int*>(malloc(1));
    pa.deallocate(deallocate_pr, 10);

    EXPECT_TRUE(memr->do_deallocate_was_called);

    free((void*)deallocate_pr);
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that new objects are correctly constructed using the allocator
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                | The instance is created successfully            |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    2     | Allocate memory for a string                                               | The memory is allocated                         |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    3     | Call construct to create a string object in the allocated memory           | The string is successfully constructed          |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, Construct_PreviouslyAllocatedMemory_CorrectlyConstructsObject) {
    // Arrange
    memory_resource* pool = get_new_delete_resource();
    polymorphic_allocator<std::string> allocator(pool);

    // Act
    std::string* p = allocator.allocate(1);
    allocator.construct(p, "hello");

    // Assert
    EXPECT_EQ(*p, "hello");

    allocator.destroy(p);
    allocator.deallocate(p, 1);
    SUCCEED();
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the program aborts if ``construct()`` is called with a nullptr
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                | The instance is created successfully            |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    3     | Call construct with a nullptr                                              | The program aborts                              |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, Construct_Nullptr_Aborts) {
    // Arrange
    memory_resource* pool = get_new_delete_resource();
    polymorphic_allocator<std::string> allocator(pool);
    std::string* ptr = nullptr;

    EXPECT_DEATH({ allocator.construct(ptr, std::string("hello")); },
                 "\\[core-types\\]\\[pmr::polymorphic_allocator<T>\\]\\[FATAL\\] construct\\(\\) - nullptr passed");
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the construct function default initializes pairs when no arguments are given
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                | The instance is created successfully            |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    2     | Create a pair of integers with values                                      | The pair is created successfully                |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    3     | Call the construct function for the pair without additional arguments      | The pair now contains 0 as values               |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, Construct_EmptyPair_DefaultInitialized) {
    memory_resource* pool = get_new_delete_resource();
    polymorphic_allocator<int> allocator(pool);

    std::pair<int, int> pair = {1, 2};
    allocator.construct(&pair);

    ASSERT_EQ(pair.first, 0);
    ASSERT_EQ(pair.second, 0);
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the construct function correctly initializes pairs from rvalues
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                | The instance is created successfully            |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    2     | Create a pair of integers with values                                      | The pair is created successfully                |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    3     | Call the construct function for the pair with rvalue arguments             | The pair now contains the passed rvalues        |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, Construct_PairFromRValues_Success) {
    polymorphic_allocator<int> allocator;

    std::pair<int, int> pair = {1, 2};
    allocator.construct(&pair, 3, 4);

    ASSERT_EQ(pair.first, 3);
    ASSERT_EQ(pair.second, 4);
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that it is possible to construct a pair of values from another pair
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+----------------------------------------------------------------------------+------------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                                   |
/// +==========+============================================================================+======================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                | The instance is created successfully                 |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------------+
/// |    2     | Create a pair of integers with values                                      | The pair is created successfully                     |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------------+
/// |    3     | Call the construct function for the pair with another pair as argument     | The first pair contains the values of the second one |
/// +----------+----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, Construct_PairFromPair_Success) {
    memory_resource* pool = get_new_delete_resource();
    polymorphic_allocator<int> allocator(pool);

    std::pair<int, int> pair = {1, 2};
    std::pair<int, int> other = {3, 4};
    allocator.construct(&pair, other);

    ASSERT_EQ(pair.first, 3);
    ASSERT_EQ(pair.second, 4);
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that it is possible to construct a pair of values from an rvalue pair
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                | The instance is created successfully            |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    2     | Create a pair of integers with values                                      | The pair is created successfully                |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    3     | Call the construct function for the pair with an rvalue pair               | The pair now contains the values of the rvalue  |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, Construct_PairFromRValuePair_Success) {
    memory_resource* pool = get_new_delete_resource();
    polymorphic_allocator<int> allocator(pool);

    std::pair<int, int> pair = {1, 2};
    std::pair<int, int> other = {3, 4};
    allocator.construct(&pair, std::move(other));

    ASSERT_EQ(pair.first, 3);
    ASSERT_EQ(pair.second, 4);
}

class TestClass {
   public:
    TestClass() {
        destroyed_flag = false;
    }
    ~TestClass() {
        destroyed_flag = true;
    }

    static bool destroyed_flag;
};

bool TestClass::destroyed_flag = false;

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that destroy() correctly destroys objects.
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                | The instance is created successfully            |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    2     | Call allocate()                                                            | Memory is successfully allocated                |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    3     | Call construct() to construct an object in the allocated memory            | The object is successfully constructed          |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    3     | Call destroy on the constructed object                                     | The destructor of the object is called          |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, Destroy_ValidObject_ObjectIsDestroyed) {
    // Arrange
    memory_resource* pool = get_new_delete_resource();
    polymorphic_allocator<TestClass> allocator(pool);

    TestClass* p = allocator.allocate(1);
    allocator.construct(p);

    // Act
    EXPECT_FALSE(TestClass::destroyed_flag);
    allocator.destroy(p);
    allocator.deallocate(p, 1);

    // Assert
    EXPECT_TRUE(TestClass::destroyed_flag);
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the program aborts if ``destroy()`` is passed a nullptr
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |Test Step |        Description                                                         |    Expected Result                              |
/// +==========+============================================================================+=================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                | The instance is created successfully            |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
/// |    2     | call destroy() with a nullptr                                              | The program aborts                              |
/// +----------+----------------------------------------------------------------------------+-------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, Destroy_Nullptr_ProgramAborts) {
    // Arrange
    memory_resource* pool = get_new_delete_resource();
    polymorphic_allocator<TestClass> allocator(pool);

    TestClass* p = nullptr;

    EXPECT_DEATH({ allocator.destroy(p); },
                 "\\[core-types\\]\\[pmr::polymorphic_allocator<T>\\]\\[FATAL\\] destroy\\(\\) - nullptr passed");
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the allocator can be changed upon container copy construction
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                       |    Expected Result                                                                                              |
/// +----------+------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    1     | Create two polymorphic_allocators with the new_delete_resource                           | The instances are created successfully                                                                          |
/// +----------+------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Create a vector using the first allocator                                                | The vector is created successfully                                                                              |
/// +----------+------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Copy construct a new vector using the first vector and the second allocator as arguments | The new vector contains the values of the first and has the same allocator, since that allocator is a singleton |
/// +----------+------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, SelectOnContainerCopyConstruction_NewAllocatorSelected) {
    // Arrange
    new_delete_memory_resource pool1;
    polymorphic_allocator<int> allocator1(&pool1);

    new_delete_memory_resource pool2;
    polymorphic_allocator<int> allocator2(&pool2);

    std::vector<int, polymorphic_allocator<int>> v1(allocator1);
    v1.reserve(10);
    for (int i = 0; i < 10; i++) {
        v1.push_back(i);
    }

    // Act
    std::vector<int, polymorphic_allocator<int>> v2(v1, allocator2);

    // Assert
    EXPECT_EQ(v1, v2);
    EXPECT_EQ(v1.get_allocator(), v2.get_allocator());
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that two vectors with the same allocator are equal
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                       |    Expected Result                                                              |
/// +==========+==========================================================================================+=================================================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                              | The instance is created successfully                                            |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Create two identical vectors for the allocator                                           | Two vectors are created successfully                                            |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Compare the vectors for equality                                                         | The vectors are equal                                                           |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, EqualityOperator_SameResource_AllocatorsAreEqual) {
    // Arrange
    memory_resource* pool = get_new_delete_resource();
    polymorphic_allocator<int> allocator1(pool);
    polymorphic_allocator<int> allocator2(pool);

    // Act
    bool result1 = allocator1 == allocator2;
    bool result2 = allocator1 != allocator2;

    // Assert
    EXPECT_TRUE(result1);
    EXPECT_FALSE(result2);
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the polymorphic_allocator is not copy assignable
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                       |    Expected Result                                                              |
/// +==========+==========================================================================================+=================================================================================+
/// |    1     | Check the whether polymorphic_allocator is copy assignable                               | The check returns false                                                         |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(PolymorphicAllocatorTest, Assignment_CopyAssignmentIsDeleted) {
    // Arrange, Act and Assert
    EXPECT_FALSE(std::is_copy_assignable<polymorphic_allocator<int>>::value);
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that resource() returns a pointer to the memory resource
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                       |    Expected Result                                                              |
/// +==========+==========================================================================================+=================================================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                              | The instance is created successfully                                            |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call the resource() function on the allocator                                            | Two resource is identical to the new_delete_resource                            |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(PolymorphicAllocatorTest, Resource_ReturnsCorrectMemoryResource) {
    // Arrange
    memory_resource* pool = get_new_delete_resource();
    polymorphic_allocator<int> allocator(pool);

    // Act
    memory_resource* mem_res = allocator.resource();

    // Assert
    EXPECT_EQ(mem_res, pool);
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that Abort is called when too much memory is allocated
///
/// *Test Strategy:* This is a Requirements and Boundary value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                       |    Expected Result                                                              |
/// +==========+==========================================================================================+=================================================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                              | The instance is created successfully                                            |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Try to allocate more memory than is possible with the new_delete_resource                | The allocation fails and Abort is called                                        |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(PolymorphicAllocatorTest, allocate_FailedAllocation_AbnormalProgramTermination) {
    // Arrange
    polymorphic_allocator<int> resource{};

    // Act + Assert
    ASSERT_DEATH((void)resource.allocate(std::numeric_limits<std::size_t>::max()),
                 "\\[core-types\\]\\[pmr::polymorphic_allocator<T>\\]\\[FATAL\\] allocate\\(\\) - Requested memory exceeds numeric constraints, equivalent to std::bad_alloc");
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that passing nullptr to polymorphic_allocator constructor calls ara::core::Abort
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123`.
///
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                       |    Expected Result                                                              |
/// +==========+==========================================================================================+=================================================================================+
/// |    1     | Create a polymorphic_allocator with a nullptr argument                                   | ara::core::Abort is called                                                      |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(PolymorphicAllocatorTest, ctor_FailedConstruction_AbnormalProgramTermination) {
    ASSERT_DEATH({ polymorphic_allocator<int> resource(nullptr); }, "\\[core-types\\]\\[pmr::polymorphic_allocator<T>\\]\\[FATAL\\] Constuctor - Invalid memory resource passed");
}

template <typename T>
class ContainersTypesFixture : public ::testing::Test {};

// Sequence containers
using T = int;
using Vector = std::vector<T, polymorphic_allocator<T>>;
using List = std::list<T, polymorphic_allocator<T>>;
//using Deque = std::deque<T, polymorphic_allocator<T>>; // Address Sanitizer reports error

// Associative containers
using Key = int;
using Compare = std::less<Key>;

using Set = std::set<Key, Compare, polymorphic_allocator<Key>>;
using Map = std::map<Key, T, Compare, polymorphic_allocator<std::pair<const Key, T>>>;
using Multiset = std::multiset<Key, Compare, polymorphic_allocator<Key>>;
using Multimap = std::multimap<Key, T, Compare, polymorphic_allocator<std::pair<const Key, T>>>;

// Unordered associative containers
using Hash = std::hash<Key>;
using Pred = std::equal_to<Key>;
using UnorderedSet = std::unordered_set<Key, Hash, Pred, polymorphic_allocator<Key>>;

using KeyEqual = std::equal_to<Key>;
using UnorderedMap = std::unordered_map<Key, T, Hash, KeyEqual, polymorphic_allocator<std::pair<const Key, T>>>;
using UnorderedMultiset = std::unordered_multiset<Key, Hash, Pred, polymorphic_allocator<Key>>;
using UnorderedMultimap = std::unordered_multimap<Key, T, Hash, Pred, polymorphic_allocator<std::pair<const Key, T>>>;

using ContainersTypes = testing::Types<Vector, List /*, Deque*/, Set, Map, Multiset, Multimap, UnorderedSet,
                                       UnorderedMultiset, UnorderedMultimap>;

TYPED_TEST_CASE(ContainersTypesFixture, ContainersTypes);

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that select_on_container_copy_construction is called by the copy constructors of all standard library containers
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222323`.
///
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                       |    Expected Result                                                              |
/// +==========+==========================================================================================+=================================================================================+
/// |    1     | Create a polymorphic_allocator with the new_delete_resource                              | The instance is created successfully                                            |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Set the default resource to a stateful resource                                          | The default resource is changed                                                 |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Create a container using the new_delete_resource                                         | The stateful resource is not used                                               |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    4     | Create a new container by copy construction                                              | The new container uses the stateful default resource                            |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(ContainersTypesFixture, SelectOnContainerCopyConstruction_CalledOnCopyConstruction_Success) {
    // Arrange
    using container = TypeParam;
    create_default_memory_resource<MemResWithState>();
    memory_resource* pool = get_new_delete_resource();

    // Act
    const container a(pool);
    container b(a);

    // Assert
    ASSERT_TRUE(static_cast<MemResWithState*>(b.get_allocator().resource())->state);
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the memory resource is propagated on move construction
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222323`.
///
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                       |    Expected Result                                                              |
/// +==========+==========================================================================================+=================================================================================+
/// |    1     | Create a container using a stateful resource                                             | The stateful resource is used to allocate the container                         |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Create a new container by move construction                                              | The new container also uses the stateful default resource                       |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(ContainersTypesFixture, MemoryResource_IsMovedOnMoveConstruction) {
    // Arrange
    using container = TypeParam;
    MemResWithState pool;

    // Act
    container a(&pool);
    container b(std::move(a));

    // Assert
    ASSERT_TRUE(static_cast<MemResWithState*>(b.get_allocator().resource())->state);
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the memory resource is propagated on move assignment
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222323`.
///
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                       |    Expected Result                                                              |
/// +==========+==========================================================================================+=================================================================================+
/// |    1     | Create a container using a stateful resource                                             | The stateful resource is used to allocate the container                         |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Create a new container by move assignment                                                | The new container also uses the stateful default resource                       |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(ContainersTypesFixture, MemoryResource_IsMovedOnMoveAssignment) {
    // Arrange
    using container = TypeParam;
    MemResWithState pool;

    // Act
    container a(&pool);
    container b = std::move(a);

    // Assert
    ASSERT_TRUE(static_cast<MemResWithState*>(b.get_allocator().resource())->state);
}

/// @addtogroup PolymorphicAllocatorTest_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the memory resource is not propagated on copy assignment
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222123` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222323`.
///
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                       |    Expected Result                                                              |
/// +==========+==========================================================================================+=================================================================================+
/// |    1     | Call create_default_memory_resource to create a stateful default resource                | The resource is constructed successfully                                        |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Construct a polymorphic_allocator instance using the new_delete_memory_resource          | The polymorphic_allocator is constructed successfully                           |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Create a new container using the polymorphic_allocator from step 2                       | The container is constructed using the new_delete_memory_resource               |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    4     | Create a new container by copy assignment                                                | The new container uses the stateful default resource                            |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(ContainersTypesFixture, MemoryResource_NotCopiedByCopyAssignment) {
    // Arrange
    using container = TypeParam;
    create_default_memory_resource<MemResWithState>();
    memory_resource* pool = get_new_delete_resource();

    // Act
    const container a(pool);
    container b = a;

    // Assert
    ASSERT_TRUE(static_cast<MemResWithState*>(b.get_allocator().resource())->state);
}
}  // namespace core_polymorphicallocator_ut
