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

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <thread>

#include "alloc_helpers.h"
#include "ara/core/map.h"
#include "ara/core/pmr/internal/tlsf.h"
#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "test_types.h"

using ara::core::Vector;
using ara::core::pmr::calculate_map_capacity_in_bytes;
using ara::core::pmr::calculate_vector_capacity_in_bytes;
using ara::core::pmr::map_node_size;
using ara::core::pmr::polymorphic_allocator;
using ara::core::pmr::safe_memory_resource;
using ara::core::pmr::thread_safe_memory_resource;
using ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;

/// @brief Custom Memory Allocator Binary-Test

/// @page SafeMemoryResourceTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: VRTE_BT.PMR_BT.test_pmr
///      :id: TS_BT_SAFE_MEMORY_RESOURCE
///      :status: accepted
///      :satisfied_by: BT_TESTFILE_PMR
///      :tests: SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE, SWS_AUTOSAR_CORETYPES_EXT_222123,
///              SWS_AUTOSAR_CORETYPES_EXT_222223, SWS_AUTOSAR_CORETYPES_EXT_222423, SWS_AUTOSAR_CORETYPES_EXT_222623, SWS_AUTOSAR_CORETYPES_EXT_222823,
///              SB_CORE-TYPES-LIB, DD_SW_DMA
///
///      **Test Scope:**
///
///          This Binary Test aims to validate the following points:
///
///          - The ``safe_memory_resource`` and ``thread_safe_memory_resource`` are suitable to pre-allocate memory for
///            an instance of ``ara::core::Map`` or ``ara::core::Vector`` containers.
///
///          - The number of elements which can be placed in a Map or Vector container is limited by the amount of memory
///             managed by the ``memory_resource``.
///
///          - A container element can be of any type, which means that any size and alignment must be supported by the
///            custom memory allocator implementation.
///
///          - Since it is not pragmatic to test for any and all possible types, POD structs are defined to test sizes in
///            the range of 1 to 512 bytes and alignments in the range of 1 to 512.
///
///          - To cover more complex types, ``Vector<Vector<std::uint16_t>>`` and ``Map<String, Vector<std::uint8_t>>``
///            container instances are used.
///
///      **Test Design:**
///
///          - The GoogleTest Framework's TYPED_TEST() mechanism is used for testing.
///
///          - The memory allocation size cannot be smaller than 1. An upper size of ``512 bytes`` was chosen to test
///            allocation of large objects.
///
///          - The range of alignments chosen to check alignments is larger than the strictest (largest) fundamental alignment
///            of any type, the alignment of ``max_align_t``, to validate that over-aligned types are also supported.
///
///          - The types-under-test together with the custom allocator were chosen to be ``ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>``
///            with ``T = ara::core::Vector<std::uint16_t, ara::core::pmr::polymorphic_allocator<std::uint16_t>>`` and
///            ``ara::core::Map<Key, T, Compare, ara::core::polymorphic_allocator<std::pair<const Key, T>>>`` with ``Key = std::uint16_t``
///            and ``T = ara::core::Vector<std::uint16_t, ara::core::pmr::polymorphic_allocator<std::uint16_t>>``.
///
///          - This was specifically done to prove that the ``memory_resource`` is passed down to ``T`` and ``Key`` respectively.
///
///      **Test Environment:**
///
///          A clean image of all supported Operating Systems (QNX, Linux) is used as the base, onto which this test binary
///          together with the :need:`SB_CORE-TYPES-LIB` and the GoogleTest shared libraries are copied. The ``pytatoo``
///          testing framework is used to execute the tests remotely, after which the test-result files are copied back
///          to the host machine and generated into the HTML product documentation for this module.
///
///      **Test Steps/Cases:**
///
///          .. doxygenpage:: SafeMemoryResourceTestCases
///             :project: ara-core
///
/// @endverbatim
/// @}
namespace core_pmr_bt {

/// @page SafeMemoryResourceTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test case:** Verify that the ``(thread_)safe_memory_resource`` can be used to pre-allocate heap and limit the capacity for a ara::core::Map instance.
///
///     ========= =========================================================== ==========================================================================
///     Test Step Description                                                 Expected Result
///     ========= =========================================================== ==========================================================================
///         1     | Calculate the required Map capacity in bytes.             |
///         2     | Instantiate memory resource type instance using the       | Program does not abort.
///               | calculated capacity.                                      |
///         3     | Instantiate polymorphic_allocator using the               | Program does not abort.
///               | memory resource type instance.                            |
///         4     | Inject the memory resource type instance by means of      | Program does not abort.
///               | the polymorphic_allocator instance into the Map by        |
///               | construction.                                             |
///         5     | Emplace a fixed number of elements into the Map and       | The check whether it is possible to allocate an additional element is
///               | check before inserting an element, if the memory          | successful. The construction of the element is successful.
///               | resource has sufficient memory for the operation.         |
///         6     | Iterate over the Map and check each element.              | Each element is equal to a default constructed Type.
///         7     | Check that the memory resource is exhausted, by           | The check whether it is possible to allocate an additional element is
///               | emplacing one too many element.                           | unsuccessful. The applications dies.
///         8     | Check that the memory is released after the destruction   | The memory managed by the memory resource type instance
///               | of the Map instance.                                      | is marked as unused
///     ========= =========================================================== ==========================================================================
///
/// @endverbatim
/// @}

using TestTypes = testing::Types<S1A1, S2A2, S4A4, S8A8, S16A16, S32A32, S64A64, S128A128, S256A256, S512A512, S2A1,
                                 S4A1, S5A1, S10A1, S6A2, S16A4, S24A8, S32A16, S48A8, S96A8, S160A16>;

template <typename T>
class TypedFixtureMap : public ::testing::Test {};

TYPED_TEST_CASE(TypedFixtureMap, TestTypes);

template <typename MapType, typename Key, typename Type, typename MemRes>
void map_test_runner(std::size_t elements, MemRes& smr) {
    polymorphic_allocator<std::pair<const Key, Type>> pmr(&smr);
    MapType map(pmr);
    // inserting elements into the map
    for (std::size_t i = 0UL; i < elements; ++i) {
        auto alloc_req_is_ok = smr.probe_allocation(map_node_size<Key, Type>());
        ASSERT_TRUE(alloc_req_is_ok);
        map.emplace(i, Type{});
    }

    // check if the elements are inserted correctly
    for (std::size_t i = 0; i < elements; ++i) {
        ASSERT_EQ(map[i], Type{});
    }

    auto alloc_req_is_ok = smr.probe_allocation(map_node_size<Key, Type>());
    ASSERT_FALSE(alloc_req_is_ok);
    ASSERT_EQ(smr.unused_memory(), 0UL);
    ASSERT_DEATH(map.emplace(map.size() + 1, Type{}), "");
}

TYPED_TEST(TypedFixtureMap, safe_memory_resource_owns_memory) {
    using Key = std::size_t;
    using Type = TypeParam;

    using MapType = ara::core::Map<Key, Type, std::less<Key>, polymorphic_allocator<std::pair<const Key, Type>>>;

    // Number of elements can be set at runtime
    std::size_t elements = 100;
    std::size_t cap = calculate_map_capacity_in_bytes<Key, Type>(elements);

    safe_memory_resource smr(cap);

    map_test_runner<MapType, Key, Type>(elements, smr);

    // memory is released back to smr;
    ASSERT_EQ(smr.memory_in_use(), 0UL);
    ASSERT_TRUE(smr.check_integrity());
}

TYPED_TEST(TypedFixtureMap, thread_safe_memory_resource_owns_memory) {
    using Key = std::size_t;
    using Type = TypeParam;

    using MapType = ara::core::Map<Key, Type, std::less<Key>, polymorphic_allocator<std::pair<const Key, Type>>>;

    // Number of elements can be set at runtime
    std::size_t elements = 100;
    std::size_t cap = calculate_map_capacity_in_bytes<Key, Type>(elements);

    thread_safe_memory_resource smr(cap);

    map_test_runner<MapType, Key, Type>(elements, smr);

    // memory is released back to smr;
    ASSERT_EQ(smr.memory_in_use(), 0UL);
    ASSERT_TRUE(smr.check_integrity());
}

/// @page SafeMemoryResourceTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test case:** Verify that the ``(thread_)safe_memory_resource`` can be used to manage a user-defined memory pool limiting the capacity for a ``ara::core::Map`` instance.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1     | Define the required Map capacity in bytes.                | The user did the calculation correctly.
///         2     | Instantiate memory resource type instance using the       | Program does not abort.
///               | pointer to the memory pool and capacity.                  |
///         3     | Instantiate polymorphic_allocator using the               | Program does not abort.
///               | memory resource type instance.                            |
///         4     | Inject the memory resource type instance by means of      | Program does not abort.
///               | the polymorphic_allocator instance into a Map by          |
///               | construction.                                             |
///         5     | Emplace a fixed number of elements into the Map and       | The check whether it is possible to allocate an additional
///               | check before inserting an element, if the memory          | element is successful. The construction of the element
///               | resource has sufficient memory for the operation.         | is successful.
///         6     | Iterate over the Map and check each element.              | Each element is equal to a default constructed Type.
///         7     | Check that the memory resource is exhausted, by           | The check whether it is possible to allocate an additional
///               | emplacing one too many element.                           | element is unsuccessful. The applications dies.
///         8     | Check that the memory is released after the destruction   | The memory managed by the memory resource type instance
///               | of the Map instance.                                      | is marked as unused
///     ========= =========================================================== =============================================================
///
/// @endverbatim
/// @}

template <typename MemoryResource>
class Map : public ::testing::Test {};

using MemoryResources = ::testing::Types<safe_memory_resource, thread_safe_memory_resource>;
TYPED_TEST_SUITE(Map, MemoryResources);

TYPED_TEST(Map, safe_memory_resource_gets_pointer_to_memory_pool) {
    using Key = std::size_t;
    using Type = S16A4;

    using MapType = ara::core::Map<Key, Type, std::less<Key>, polymorphic_allocator<std::pair<const Key, Type>>>;

    constexpr std::size_t cap = 8016UL;
    alignas(ara::core::tlsf::internal::BLOCK_ALIGN) std::uint8_t buffer[cap];

    TypeParam smr(static_cast<void*>(buffer), cap);

    std::size_t elements = 100;
    map_test_runner<MapType, Key, Type>(elements, smr);

    // memory is released back to smr;
    ASSERT_EQ(smr.memory_in_use(), 0UL);
    ASSERT_TRUE(smr.check_integrity());
}

/// @page SafeMemoryResourceTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test case:** Verify that the ``(thread_)safe_memory_resource`` can be used to pre-allocate heap and limit the capacity for a ``ara::core::Vector`` instance.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1     | Calculate the required Vector capacity in bytes.          |
///         2     | Instantiate memory resource type instance using the       | Program does not abort.
///               | calculated capacity.                                      |
///         3     | Instantiate polymorphic_allocator using the               | Program does not abort.
///               | memory resource type instance.                            |
///         4     | Inject the memory resource type instance by means of      | Program does not abort.
///               | the polymorphic_allocator instance into the Vector by     |
///               | construction.                                             |
///         5     | Use the Vector::reserve function to request capacity      | Program does not abort.
///               | for a fixed size of elements.                             |
///         6     | Insert a fixed number of elements into the Vector.        | The construction of the element is successful.
///         7     | Iterate over the Vector and check each element.           | Each element is equal to a default constructed Type.
///         8     | Check that the memory resource is exhausted, by           | The check whether it is possible to allocate an additional
///               | emplacing one too many element.                           | element is unsuccessful. The applications dies.
///         9     | Check that the memory is released after the destruction   | The memory managed by the memory resource type instance
///               | of the Map instance.                                      | is marked as unused.
///     ========= =========================================================== =============================================================
///
/// @endverbatim
/// @}

template <typename T>
class TypedFixtureVector : public ::testing::Test {};

TYPED_TEST_CASE(TypedFixtureVector, TestTypes);

template <typename VectorType, typename Type, typename MemRes>
void vector_test_runner(std::size_t elements, MemRes& smr) {
    polymorphic_allocator<Type> pmr(&smr);
    VectorType vec(pmr);
    ASSERT_TRUE(smr.probe_allocation(elements * sizeof(Type)));
    vec.reserve(elements);  // pre allocates the memroy
    // inserting elements into the map
    for (std::size_t i = 0; i < elements; ++i) {
        ASSERT_TRUE(vec.size() < vec.capacity());
        vec.insert(vec.end(), Type{});
    }

    // check if the elements are inserted correctly
    for (std::size_t i = 0; i < elements; ++i) {
        ASSERT_EQ(vec[i], Type{});
    }

    ASSERT_EQ(vec.capacity(), vec.size());
    ASSERT_TRUE(smr.memory_in_use() > 0UL);
    // Vector will try to double its capacity
    // The provided storage pool is not large enough
    // ara::core::Abort is called
    ASSERT_DEATH(vec.insert(vec.end(), Type{}), "");
}

TYPED_TEST(TypedFixtureVector, safe_memory_resource_owns_memory_requested_with_MemoryAllocate) {
    using Type = TypeParam;
    using VecType = ara::core::Vector<Type, polymorphic_allocator<Type>>;

    // Number of elements can be set at runtime
    std::size_t elements = 100;
    std::size_t cap = calculate_vector_capacity_in_bytes<Type>(elements);
    safe_memory_resource smr(cap);

    vector_test_runner<VecType, Type>(elements, smr);

    // memory is released back to smr;
    ASSERT_EQ(smr.memory_in_use(), 0UL);
    ASSERT_TRUE(smr.check_integrity());
}

TYPED_TEST(TypedFixtureVector, thread_safe_memory_resource_owns_memory_requested_with_MemoryAllocate) {
    using Type = TypeParam;
    using VecType = ara::core::Vector<Type, polymorphic_allocator<Type>>;

    // Number of elements can be set at runtime
    std::size_t elements = 100;
    std::size_t cap = calculate_vector_capacity_in_bytes<Type>(elements);
    thread_safe_memory_resource smr(cap);

    vector_test_runner<VecType, Type>(elements, smr);

    // memory is released back to smr;
    ASSERT_EQ(smr.memory_in_use(), 0UL);
    ASSERT_TRUE(smr.check_integrity());
}

/// @page SafeMemoryResourceTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test case:** Verify that the ``(thread_)safe_memory_resource`` can be used to mange a user-defined memory pool limiting the capacity of a ``ara::core::Vector`` instance.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1     | Define the required Vector capacity in bytes.             | The user did the calculation correctly.
///         2     | Instantiate memory resource type instance using the       | Program does not abort.
///               | pointer to the memory pool and capacity.                  |
///         3     | Instantiate polymorphic_allocator using the               | Program does not abort.
///               | memory resource type instance.                            |
///         4     | Inject the memory resource type instance by means of the  | Program does not abort.
///               | polymorphic_allocator instance into the Vector by         |
///               | construction.                                             |
///         5     | Use the Vector::reserve function to request capacity      | Program does not abort.
///               | for a fixed size of elements.                             |
///         6     | Insert a fixed number of elements into the Vector.        | The construction of the element is successful.
///         7     | Iterate over the Vector and check each element.           | Each element is equal to a default constructed Type.
///         8     | Check that the memory resource is exhausted, by           | The check whether it is possible to allocate an additional
///               | emplacing one too many element.                           | element is unsuccessful. The applications dies.
///         9     | Check that the memory is released after the destruction   | The memory managed by the memory resource type instance
///               | of the Vector instance.                                   | is marked as unused.
///     ========= =========================================================== =============================================================
///
/// @endverbatim
/// @}

template <typename MemoryResource>
class Vector : public ::testing::Test {};

TYPED_TEST_SUITE(Vector, MemoryResources);

TYPED_TEST(Vector, safe_memory_resource_gets_pointer_to_memory_pool) {
    using Type = S16A4;
    using VecType = ara::core::Vector<Type, polymorphic_allocator<Type>>;

    constexpr std::size_t cap = 1632UL;
    alignas(ara::core::tlsf::internal::BLOCK_ALIGN) std::uint8_t buff[cap];

    std::size_t elements = 100;
    TypeParam smr(static_cast<void*>(buff), cap);

    vector_test_runner<VecType, Type>(elements, smr);
    // memory is released back to smr;
    ASSERT_EQ(smr.memory_in_use(), 0UL);
    ASSERT_TRUE(smr.check_integrity());
}

/// @page SafeMemoryResourceTestcases
/// @{
///     @verbatim embed:rst:leading-slashes
///     **Test case: Verify that the ``(thread_)safe_memory_resource`` can be used to manage a user defined memory pool for a ara::core::Vector<ara::core::Vector<std::uint16_t>> instance**
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1     | Define the required capacity in bytes.                    | Done by the implementer correctly
///         2     | Instantiate memory resource type instance using the       | Program does not abort.
///               | pointer to the memory pool and capacity.                  |
///         3     | Instantiate polymorphic_allocator using the               | Program does not abort.
///               | memory resource type instance.                            |
///         4     | Inject the memory resource type instance by means of      | Program does not abort.
///               | the polymorphic_allocator instance into the Vector by     |
///               | construction.                                             |
///         5     | Insert a fixed number of elements into the Vector.        | The construction of the element is successful.
///         6     | Iterate over the Vector and check each element.           | The elements have the correct value.
///         7     | Check calls to operator new and operator delete           | No calls to operator new and operator delete occurred
///     ========= =========================================================== =============================================================
///
/// @endverbatim
/// @}

template <typename MemoryResource>
class NewDeleteCallCounterFixture : public ::testing::Test {
   protected:
    void SetUp() override {
        NewDeleteCallCounter::Get().ResetCounter();
    }

    void TearDown() override {
        NewDeleteCallCounter::Get().ResetCounter();
    }
};

TYPED_TEST_SUITE(NewDeleteCallCounterFixture, MemoryResources);

TYPED_TEST(NewDeleteCallCounterFixture, NewDeleteCallCounter) {
    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), 0UL);
    ASSERT_EQ(NewDeleteCallCounter::Get().DeallocationCount(), 0UL);

    auto ptr = new int;
    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), 1UL);
    delete ptr;
    ASSERT_EQ(NewDeleteCallCounter::Get().DeallocationCount(), 1UL);

    auto ar = new int[123];
    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), 2UL);
    delete[] ar;
    ASSERT_EQ(NewDeleteCallCounter::Get().DeallocationCount(), 2UL);

    NewDeleteCallCounter::Get().ResetCounter();

    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), 0UL);
    ASSERT_EQ(NewDeleteCallCounter::Get().DeallocationCount(), 0UL);
}

TYPED_TEST(NewDeleteCallCounterFixture, vector_of_vector) {
    using T = ara::core::Vector<std::uint16_t, ara::core::pmr::polymorphic_allocator<std::uint16_t>>;
    using Vec = ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>;

    constexpr std::size_t cap = 2048UL;
    alignas(ara::core::tlsf::internal::BLOCK_ALIGN) std::uint8_t buff[cap];

    TypeParam smr(static_cast<void*>(buff), cap);
    ara::core::pmr::polymorphic_allocator<std::uint16_t> inner_alloc(&smr);
    ara::core::pmr::polymorphic_allocator<T> outer_alloc(&smr);
    Vec vec(outer_alloc);

    vec.emplace(vec.end(), T{{0}, inner_alloc});
    vec.emplace(vec.end(), T{{1, 2}, inner_alloc});
    vec.emplace(vec.end(), T{{3, 4, 5}, inner_alloc});
    vec.emplace(vec.end(), T{{6, 7, 8, 9, 10}, inner_alloc});

    std::size_t counter = 0UL;
    for (auto outer_it = vec.begin(); outer_it < vec.end(); ++outer_it) {
        for (auto innter_it = outer_it->begin(); innter_it < outer_it->end(); ++innter_it) {
            ASSERT_EQ(*innter_it, counter);
            ++counter;
        }
    }

    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), 0UL);
    ASSERT_EQ(NewDeleteCallCounter::Get().DeallocationCount(), 0UL);
}

/// @page SafeMemoryResourceTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test case:** Verify that the ``(thread_)safe_memory_resource`` can be used to manage a user-defined memory for a ``ara::core::Map<std::uint16_t, ara::core::Vector<std::uint16_t>>`` instance.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1     | Define the required capacity in bytes.                    | Done by the implementer correctly
///         2     | Instantiate memory resource type instance using the       | Program does not abort.
///               | pointer to the memory pool and capacity.                  |
///         3     | Instantiate polymorphic_allocator using the               | Program does not abort.
///               | memory resource type instance.                            |
///         4     | Inject the memory resource type instance by means of      | Program does not abort.
///               | the polymorphic_allocator instance into the Map by        |
///               | construction.                                             |
///         5     | Insert a fixed number of elements into the Map.           | The construction of the element is successful.
///         6     | Iterate over the Map and check each element.              | The elements have the correct value.
///         7     | Check calls to operator new and operator delete           | No calls to operator new and operator delete occurred
///     ========= =========================================================== =============================================================
///
/// @endverbatim
/// @}

TYPED_TEST(NewDeleteCallCounterFixture, Map_of_integer_and_vector) {
    using Key = std::uint16_t;
    using Compare = std::less<Key>;
    using T = ara::core::Vector<std::uint16_t, ara::core::pmr::polymorphic_allocator<std::uint16_t>>;
    using MapType = ara::core::Map<Key, T, Compare, ara::core::pmr::polymorphic_allocator<std::pair<const Key, T>>>;

    constexpr std::size_t cap = 2048UL;
    alignas(ara::core::tlsf::internal::BLOCK_ALIGN) std::uint8_t buff[cap];

    TypeParam smr(static_cast<void*>(buff), cap);
    ara::core::pmr::polymorphic_allocator<std::uint16_t> vector_alloc(&smr);
    ara::core::pmr::polymorphic_allocator<std::pair<const Key, T>> map_alloc(&smr);

    MapType map(map_alloc);

    map.insert(map.end(), {1, T{{1, 2}, vector_alloc}});
    map.insert(map.end(), {2, T{{3, 4, 5, 6, 7, 8}, vector_alloc}});
    map.insert(map.end(), {3, T{{9, 10, 11}, vector_alloc}});

    std::uint16_t counter{1U};
    for (std::uint16_t i = 1U; i <= 3; ++i) {
        for (const auto e : map[i]) {
            ASSERT_EQ(e, counter);
            ++counter;
        }
    }

    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), 0UL);
    ASSERT_EQ(NewDeleteCallCounter::Get().DeallocationCount(), 0UL);
    ASSERT_TRUE(smr.check_integrity());
}

/// @page SafeMemoryResourceTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test case:** Verify that the ``(thread_)safe_memory_resource`` can be used to provide a user-defined memory resource for ``ara::core::internal::basic_string<char, std::char_traits<char>, ara::core::pmr::polymorphic_allocator<char>>`` instance.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1     | A ara::core::String is constructed using a long           | During creation there is a call to the operator new
///               | c-string to validate that short string optimization       | to request memory
///               | is not taking effect                                      |
///         2     | The long c-string is used to construct a                  | There is no call to operator new to request memory
///               | ara::core::pmr::String                                    |
///     ========= =========================================================== =============================================================
///
/// @endverbatim
/// @}

TYPED_TEST(NewDeleteCallCounterFixture, PmrString) {
    const char long_c_str[] = "A very long string so that short string optimization is not taking effect..";
    ara::core::String str(long_c_str);

    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), 1UL);
    ASSERT_EQ(NewDeleteCallCounter::Get().DeallocationCount(), 0UL);

    NewDeleteCallCounter::Get().ResetCounter();

    using PmrBasicString =
        ara::core::internal::basic_string<char, std::char_traits<char>, ara::core::pmr::polymorphic_allocator<char>>;
    using PmrString = PmrBasicString;  // ara::core::pmr::String

    constexpr std::size_t cap = 2048UL;  // capacity in bytes, number is bigger then required to hold long_c_str
    alignas(ara::core::tlsf::internal::BLOCK_ALIGN) std::uint8_t buff[cap];

    TypeParam smr(static_cast<void*>(buff), cap);
    ara::core::pmr::polymorphic_allocator<char> allocator(&smr);

    PmrString pmr_str(long_c_str, allocator);

    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), 0UL);
    ASSERT_EQ(NewDeleteCallCounter::Get().DeallocationCount(), 0UL);

    pmr_str.append("looks like its working. Hurray! 1234567890123456789012345678901234567890ßqawsedrftgzhujikolp");

    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), 0UL);
    ASSERT_EQ(NewDeleteCallCounter::Get().DeallocationCount(), 0UL);
    ASSERT_TRUE(smr.check_integrity());
}

template <typename MemoryResource>
void run_parallel_allocations() {
    using Key = std::size_t;
    using Type = S16A4;
    using MapType = ara::core::Map<Key, Type, std::less<Key>, polymorphic_allocator<std::pair<const Key, Type>>>;

    constexpr std::size_t num_threads = 10;
    constexpr std::size_t num_elements = 1000;
    std::size_t cap = num_threads * calculate_map_capacity_in_bytes<Key, Type>(num_elements);

    MemoryResource res(cap);
    polymorphic_allocator<std::pair<const Key, Type>> alloc(&res);

    std::vector<std::thread> threads;
    threads.reserve(num_threads);
    for (std::size_t i = 0; i < num_threads; ++i) {
        threads.emplace_back([&alloc, num_elements] {
            MapType map(alloc);
            for (std::size_t i = 0; i < num_elements; ++i) {
                map.insert({i, Type{}});
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    EXPECT_TRUE(res.check_integrity());
    EXPECT_EQ(res.memory_in_use(), 0UL);
}

/// @page SafeMemoryResourceTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test case:** Verify that the ``thread_safe_memory_resource`` is MT-safe.
///
///     ========= ============================================================ =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= ============================================================ =============================================================
///         1     | Create a thread_safe_memory_resource instance with enough  | Program does not abort.
///               | capacity for 10000 map items                               |
///         2     | Start 10 threads that each insert 1000 elements into       | Program does not abort.
///               | a map using the same memory resource instance              |
///     ========= ============================================================ =============================================================
///
/// @endverbatim
/// @}
TEST(ThreadSafeMemoryResource, ParallelAllocation) {
    // Calling run_parallel_allocations with a safe_memory_resource will abort the program in most 
    // executions of the test case, but not always, resulting in a failed test pipeline.
    // We leave the commented line to show that this test case was 
    // derived on the basis that the use of a non-MT-Safe memory 
    // resource can lead to a program abort if used in a multithreaded context. 
    // EXPECT_DEATH(run_parallel_allocations<safe_memory_resource>(), "");
    
    EXPECT_NO_FATAL_FAILURE(run_parallel_allocations<thread_safe_memory_resource>());
}

}  // namespace core_pmr_bt
