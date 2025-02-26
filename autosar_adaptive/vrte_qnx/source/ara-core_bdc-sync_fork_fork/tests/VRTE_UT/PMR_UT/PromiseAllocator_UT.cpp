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
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>

#include "ara/core/pmr/memory_resource.h"

using ara::core::pmr::get_default_resource;
using ara::core::pmr::memory_resource;
using ara::core::pmr::polymorphic_allocator;

using ara::core::Future;
using ara::core::Promise;
using ara::core::String;

template <typename T>
using PmrVector = ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>;

// 1 or 2 allocations from std::promise (THIS IS IMPLEMENTATION DEPENDENT) plus 1 from State
// Value of EXP_ALLO is defined in CMakeLists.txt and depends on the target
constexpr std::size_t EXPECTED_NR_ALLOCS = EXP_ALLO;

// Global variables instead of static variables in a fixture since Gtest calls new/delete during setup
// and teardown, so we cannot set these variables inside the test fixture
std::size_t allocation_count = 0;
std::size_t deallocation_count = 0;
std::size_t operator_new_count = 0;
std::size_t operator_delete_count = 0;

namespace core_ut_promisallocator {

/// @brief Unit-Tests of the Promise/Future classes together with a custom allocator
///
/// @page PromiseAllocator_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: PromiseFutureTest
///     :id: TS_UT_PROMISEALLOCATOR
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_PROMISE_ALLOCATOR
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222423
///     :tags: test_req_based, test_interface, test_boundary, test_equi_class
///
///      **Test Goal:**
///
///          Verify the behaviour of Promise/Future pairs when used together with a custom allocator instance.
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
///         .. doxygenpage:: PromiseAllocator_UT_Test_Cases
///            :project: ara-core
///
/// @endverbatim
/// @}

template <typename T>
class PromiseFutureTest : public ::testing::Test {
    void SetUp() {
        // The first call to get_default_resource will allocate memory,
        // so we do this to ensure that the default_resource is properly initialized
        // and the operators are called the expected number of times
        auto x = get_default_resource();
        (void)x;
    }
};

// Custom allocator to track allocations and deallocations

class TrackingResource : public memory_resource {
    // Override the allocate function
    void* do_allocate(std::size_t bytes, std::size_t) noexcept override {
        ++allocation_count;
        ++internal_allocation_count;
        return std::malloc(bytes);
    }

    // Override the deallocate function
    void do_deallocate(void* ptr, std::size_t, std::size_t) noexcept override {
        ++deallocation_count;
        ++internal_deallocation_count;
        std::free(ptr);
    }

    bool do_is_equal(const memory_resource& other) const noexcept override {
        return this == &other;
    }

   public:
    // Ensure that stateful resource also works
    std::size_t internal_allocation_count = 0;
    std::size_t internal_deallocation_count = 0;
};

TrackingResource res{};

using Types = testing::Types<bool, char, std::uint8_t, int, long, long long, unsigned long, unsigned long long, float,
                             double, long double>;

TYPED_TEST_CASE(PromiseFutureTest, Types);

/// @page PromiseAllocator_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that memory is allocated for the shared state of the Promise & Future using custom allocator
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`
///
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                       |    Expected Result                                                              |
/// +==========+==========================================================================================+=================================================================================+
/// |    1     | Create a promise using a polymorphic_allocator that does not use new_delete_resource     | Operator new is not called                                                      |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Set the value of the promise                                                             | Operator new is not called                                                      |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Get the associated future                                                                | Operator new is not called                                                      |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    4     | Let the promise go out of scope                                                          | Operator delete is not called                                                   |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(PromiseFutureTest, Promise_SharedStateAllocation_UsesCustomAllocator) {
    allocation_count = 0;
    deallocation_count = 0;
    operator_new_count = 0;
    operator_delete_count = 0;
    res.internal_allocation_count = 0;
    res.internal_deallocation_count = 0;
    polymorphic_allocator<TypeParam> allocator(&res);
    const TypeParam value = static_cast<TypeParam>(1);

    {
        EXPECT_EQ(0, allocation_count);
        Promise<TypeParam> p(std::allocator_arg, allocator);

        EXPECT_EQ(EXPECTED_NR_ALLOCS, allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, res.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);

        p.set_value(value);

        EXPECT_EQ(EXPECTED_NR_ALLOCS, allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, res.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);

        EXPECT_EQ(0, deallocation_count);
        auto fut = p.get_future();
        EXPECT_EQ(value, fut.get());
    }

    EXPECT_EQ(EXPECTED_NR_ALLOCS, deallocation_count);
    EXPECT_EQ(EXPECTED_NR_ALLOCS, res.internal_deallocation_count);
    EXPECT_EQ(0, operator_delete_count);
}

/// @page PromiseAllocator_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that memory for an ara::core::String is allocated for the shared state of the Promise & Future using custom allocator
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a string promise using a polymorphic_allocator that does not use new_delete_resource | Operator new is not called                                                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Set the value of the promise                                                                | Operator new is not called                                                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Get the associated future                                                                   | Operator new is not called                                                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    4     | Let the promise go out of scope                                                             | Operator delete is not called                                                   |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(PromiseFutureTest, Promise_FromString_UsesCustomAllocator) {
    allocation_count = 0;
    deallocation_count = 0;
    operator_new_count = 0;
    operator_delete_count = 0;
    res.internal_allocation_count = 0;
    res.internal_deallocation_count = 0;
    polymorphic_allocator<String> allocator(&res);
    const String value = "TEST";

    {
        EXPECT_EQ(0, allocation_count);
        Promise<String> p(std::allocator_arg, allocator);

        EXPECT_EQ(EXPECTED_NR_ALLOCS, allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, res.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);

        p.set_value(value);

        EXPECT_EQ(EXPECTED_NR_ALLOCS, allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, res.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);

        EXPECT_EQ(0, deallocation_count);
        auto fut = p.get_future();
        EXPECT_EQ(value, fut.get());
    }

    EXPECT_EQ(EXPECTED_NR_ALLOCS, deallocation_count);
    EXPECT_EQ(EXPECTED_NR_ALLOCS, res.internal_deallocation_count);
    EXPECT_EQ(0, operator_delete_count);
}

/// @page PromiseAllocator_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that heap memory is allocated for the shared state of the Promise & Future when NOT using custom allocator
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`
///
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                       |    Expected Result                                                              |
/// +==========+==========================================================================================+=================================================================================+
/// |    1     | Create a promise without specifying the allocator                                        | Operator new is called                                                          |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Let the promise go out of scope                                                          | Operator delete is called                                                       |
/// +----------+------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(PromiseFutureTest, Promise_SharedStateAllocation_UsesDefaultAllocator) {
    allocation_count = 0;
    deallocation_count = 0;
    operator_new_count = 0;
    operator_delete_count = 0;
    {
        Promise<TypeParam> p;

        EXPECT_EQ(0, allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, operator_new_count);
    }

    EXPECT_EQ(0, deallocation_count);
    EXPECT_EQ(EXPECTED_NR_ALLOCS, operator_delete_count);
}

/// @page PromiseAllocator_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that heap memory for an ara::core::String is allocated for the shared state of the Promise & Future when NOT using custom allocator
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a string promise without specifying the allocator                                     | Operator new is called                                                         |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Set the value of the promise                                                                | Operator new is not called                                                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Get the associated future                                                                   | Operator new is not called                                                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    4     | Let the promise go out of scope                                                             | Operator delete is called                                                       |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(PromiseFutureTest, Promise_FromString_UsesDefaultAllocator) {
    allocation_count = 0;
    deallocation_count = 0;
    operator_new_count = 0;
    operator_delete_count = 0;
    const String value = "TEST";

    {
        EXPECT_EQ(0, allocation_count);
        Promise<String> p;

        EXPECT_EQ(0, allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, operator_new_count);

        p.set_value(value);

        EXPECT_EQ(0, allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, operator_new_count);

        EXPECT_EQ(0, deallocation_count);
        Future<String> fut = p.get_future();
        EXPECT_EQ(value, fut.get());
    }

    EXPECT_EQ(0, deallocation_count);
    EXPECT_EQ(EXPECTED_NR_ALLOCS, operator_delete_count);
}

/// @page PromiseAllocator_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that continuations allocate heap memory using operator new if no allocator is specified
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a promise without specifying the allocator                                           | Operator new is called                                                          |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Get the associated future                                                                   | The future is returned                                                          |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Call then() to create a continuation for the future                                         | Operator new is called again to construct the continuation                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    4     | Let the promise go out of scope                                                             | Operator delete is called for the promise and the continuation                  |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(PromiseFutureTest, FutureThen_Int_UsesDefaultAllocator) {
    allocation_count = 0;
    deallocation_count = 0;
    operator_new_count = 0;
    operator_delete_count = 0;
    res.internal_allocation_count = 0;
    res.internal_deallocation_count = 0;
    int value = 23;

    {
        EXPECT_EQ(0, operator_new_count);

        Promise<int> p;

        EXPECT_EQ(0, allocation_count);
        EXPECT_EQ(0, res.internal_allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, operator_new_count);

        Future<int> p_future = p.get_future();
        p.set_value(value);
        int y = 0;
        int z = 0;

        Future<int> end_result = p_future.then([&](Future<int> f) {
            y += 1;
            z += 1;
            return f.get() + 1;
        });

        EXPECT_EQ(y, 1);
        EXPECT_EQ(z, 1);
        EXPECT_EQ(0, allocation_count);
        EXPECT_EQ(0, res.internal_allocation_count);
        EXPECT_EQ(2 * EXPECTED_NR_ALLOCS + 1, operator_new_count);
    }
    EXPECT_EQ(0, deallocation_count);
    EXPECT_EQ(2 * EXPECTED_NR_ALLOCS + 1, operator_delete_count);
}

/// @page PromiseAllocator_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that continuations do NOT allocate heap memory when using a custom allocator
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a promise using a custom polymorphic allocator                                       | Operator new is not called                                                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Get the associated future                                                                   | The future is returned                                                          |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Call then() to create a continuation for the future                                         | Operator new is not called to construct the continuation                        |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    4     | Let the promise go out of scope                                                             | Operator delete is not called for the promise and the continuation              |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(PromiseFutureTest, FutureThen_Int_UsesCustomAllocator) {
    allocation_count = 0;
    deallocation_count = 0;
    operator_new_count = 0;
    operator_delete_count = 0;
    res.internal_allocation_count = 0;
    res.internal_deallocation_count = 0;
    int value = 23;

    polymorphic_allocator<int> allocator(&res);
    {
        EXPECT_EQ(0, allocation_count);

        Promise<int> p(std::allocator_arg, allocator);

        EXPECT_EQ(EXPECTED_NR_ALLOCS, allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, res.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);

        auto p_future = p.get_future();
        p.set_value(value);
        int y = 0;
        int z = 0;

        auto end_result = p_future.then(allocator, [&](Future<int> f) {
            y += 1;
            z += 1;
            return f.get() + 1;
        });

        EXPECT_EQ(y, 1);
        EXPECT_EQ(z, 1);
        EXPECT_EQ(2 * EXPECTED_NR_ALLOCS + 1, allocation_count);
        EXPECT_EQ(2 * EXPECTED_NR_ALLOCS + 1, res.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);
    }
    EXPECT_EQ(2 * EXPECTED_NR_ALLOCS + 1, deallocation_count);
    EXPECT_EQ(2 * EXPECTED_NR_ALLOCS + 1, res.internal_deallocation_count);
    EXPECT_EQ(0, operator_delete_count);
}

/// @page PromiseAllocator_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that continuations do NOT allocate heap memory for promises with a container when using a custom allocator
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a promise for a container using a custom polymorphic allocator                       | Operator new is not called                                                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Get the associated future                                                                   | The future is returned                                                          |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Call then() to create a continuation for the future                                         | Operator new is not called to construct the continuation                        |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    4     | Let the promise go out of scope                                                             | Operator delete is not called for the promise and the continuation              |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(PromiseFutureTest, FutureThen_Container_UsesCustomAllocator) {
    allocation_count = 0;
    deallocation_count = 0;
    operator_new_count = 0;
    operator_delete_count = 0;
    res.internal_allocation_count = 0;
    res.internal_deallocation_count = 0;
    int value = 23;

    polymorphic_allocator<int> allocator(&res);
    {
        EXPECT_EQ(0, allocation_count);

        Promise<int> p(std::allocator_arg, allocator);

        EXPECT_EQ(EXPECTED_NR_ALLOCS, allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, res.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);

        auto p_future = p.get_future();
        p.set_value(value);
        int y = 0;
        int z = 0;

        auto end_result = p_future
                              .then(allocator,
                                    [&](Future<int> f) {
                                        y += 1;
                                        z += 1;
                                        return PmrVector<int>({f.get(), y, z}, allocator);
                                    })
                              .then(allocator, [](Future<PmrVector<int>> f) { return f.get()[0]; });

        EXPECT_EQ(y, 1);
        EXPECT_EQ(z, 1);
        EXPECT_EQ(end_result.get(), value);
        EXPECT_EQ(3 * EXPECTED_NR_ALLOCS + 3, allocation_count);
        EXPECT_EQ(3 * EXPECTED_NR_ALLOCS + 3, res.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);
    }
    EXPECT_EQ(3 * EXPECTED_NR_ALLOCS + 3, deallocation_count);
    EXPECT_EQ(3 * EXPECTED_NR_ALLOCS + 3, res.internal_deallocation_count);
    EXPECT_EQ(0, operator_delete_count);
}

class ContinuationHolder {
   public:
    bool function_called = false;
    int add_one(Future<int> f) {
        function_called = true;
        return f.get() + 1;
    }

    int operator()(Future<int> f) {
        return f.get() + 1;
    }

    static bool is_positive(Future<int> f) {
        return f.get() > 0;
    }
};

/// @page PromiseAllocator_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that multiple chained continuations do NOT allocate heap memory when using a custom allocator
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a promise using a custom polymorphic allocator                                       | Operator new is not called                                                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Get the associated future                                                                   | The future is returned                                                          |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Call then() multiple times for different types of continuations                             | Operator new is not called to construct the continuations                       |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(PromiseFutureTest, FutureThen_CustomAllocator_MultipleContinuations) {
    using namespace std::placeholders;
    allocation_count = 0;
    deallocation_count = 0;
    operator_new_count = 0;
    operator_delete_count = 0;
    res.internal_allocation_count = 0;
    res.internal_deallocation_count = 0;

    ContinuationHolder c{};
    int value = -2;

    polymorphic_allocator<int> allocator(&res);
    {
        EXPECT_EQ(0, allocation_count);

        Promise<int> p(std::allocator_arg, allocator);

        EXPECT_EQ(EXPECTED_NR_ALLOCS, allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, res.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);

        auto p_future = p.get_future();
        p.set_value(value);
        int y = 0;
        int z = 0;

        auto end_result = p_future
                              .then(allocator,
                                    [&](Future<int> f) {
                                        y += 1;
                                        z += 1;
                                        return f.get() + 1;
                                    })
                              .then(allocator, std::bind(&ContinuationHolder::add_one, &c, _1))
                              .then(allocator, ContinuationHolder())
                              .then(allocator, &ContinuationHolder::is_positive);

        EXPECT_EQ(y, 1);
        EXPECT_EQ(z, 1);
        EXPECT_TRUE(end_result.get());
        EXPECT_TRUE(c.function_called);
        EXPECT_EQ(5 * EXPECTED_NR_ALLOCS + 4, allocation_count);
        EXPECT_EQ(5 * EXPECTED_NR_ALLOCS + 4, res.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);
    }
    EXPECT_EQ(5 * EXPECTED_NR_ALLOCS + 4, deallocation_count);
    EXPECT_EQ(5 * EXPECTED_NR_ALLOCS + 4, res.internal_deallocation_count);
    EXPECT_EQ(0, operator_delete_count);
}

/// @page PromiseAllocator_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that continuations of type void do NOT allocate heap memory when using a custom allocator
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a promise using a custom polymorphic allocator                                       | Operator new is not called                                                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Get the associated future                                                                   | The future is returned                                                          |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    3     | Call then() to chain multiple continuations that return void                                | Operator new is not called during execution of the continuations                |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    4     | Let the promise go out of scope                                                             | Operator delete is not called for the promise and the continuation              |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(PromiseFutureTest, FutureThen_CustomAllocator_ReturnsVoid) {
    using namespace std::placeholders;
    allocation_count = 0;
    deallocation_count = 0;
    operator_new_count = 0;
    operator_delete_count = 0;
    res.internal_allocation_count = 0;
    res.internal_deallocation_count = 0;

    int val = 42;
    int x = 0;

    polymorphic_allocator<int> allocator(&res);
    {
        Promise<int> p(std::allocator_arg, allocator);

        EXPECT_EQ(EXPECTED_NR_ALLOCS, allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, res.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);

        auto p_future = p.get_future();
        p.set_value(val);
        auto result_future = p_future.then(allocator, [&](Future<int> fun) -> void { x = fun.get(); })
                                 .then(allocator,
                                       [&](Future<void> f) -> int {
                                           f.wait();
                                           return x + 1;
                                       })
                                 .then(allocator, [&](Future<int> f) -> void { x = f.get(); });

        EXPECT_EQ(x, val + 1);
        EXPECT_EQ(4 * EXPECTED_NR_ALLOCS + 3, allocation_count);
        EXPECT_EQ(4 * EXPECTED_NR_ALLOCS + 3, res.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);
    }
    EXPECT_EQ(4 * EXPECTED_NR_ALLOCS + 3, deallocation_count);
    EXPECT_EQ(4 * EXPECTED_NR_ALLOCS + 3, res.internal_deallocation_count);
    EXPECT_EQ(0, operator_delete_count);
}

/// @page PromiseAllocator_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test case:** Verify that the right allocator is used if one is provided in the call to then()
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`
///
/// +----------+---------------------------------------------------------------------------------------------+-------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                          |
/// +==========+=============================================================================================+=============================================================+
/// |    1     | Create a promise using a custom polymorphic allocator                                       | Operator new is not called                                  |
/// +----------+---------------------------------------------------------------------------------------------+-------------------------------------------------------------+
/// |    2     | Call then() to create a continuation for the future using a second allocator                | The second allocator is used to construct the continuation  |
/// +----------+---------------------------------------------------------------------------------------------+-------------------------------------------------------------+
/// |    3     | Call then() to create a continuation for the future using a third allocator                 | The third allocator is used to construct the continuation   |
/// +----------+---------------------------------------------------------------------------------------------+-------------------------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(PromiseFutureTest, FutureThen_UseNewAllocator_AllocatesAllNewMemory) {
    operator_new_count = 0;
    operator_delete_count = 0;
    allocation_count = 0;
    deallocation_count = 0;
    TrackingResource res1;
    TrackingResource res2;
    TrackingResource res3;
    polymorphic_allocator<int> allocator1(&res1);
    polymorphic_allocator<int> allocator2(&res2);
    polymorphic_allocator<int> allocator3(&res3);

    {
        Promise<int> p(std::allocator_arg, allocator1);
        EXPECT_EQ(EXPECTED_NR_ALLOCS, res1.internal_allocation_count);
        EXPECT_EQ(0, operator_new_count);

        int i = 0;

        auto p1_future = p.get_future();

        auto p2_future = p1_future.then(allocator2, [&](Future<int> f) { return f.get() + 1; })
                             .then(allocator3, [&](Future<int> f) { i = f.get(); });

        EXPECT_EQ(EXPECTED_NR_ALLOCS, res1.internal_allocation_count);
        // 2 Allocations for promise + one for continuation
        EXPECT_EQ(EXPECTED_NR_ALLOCS + 1, res2.internal_allocation_count);
        EXPECT_EQ(EXPECTED_NR_ALLOCS + 1, res3.internal_allocation_count);
        EXPECT_EQ(3 * EXPECTED_NR_ALLOCS + 2, allocation_count);
        EXPECT_EQ(0, operator_new_count);
    }
    EXPECT_EQ(EXPECTED_NR_ALLOCS, res1.internal_deallocation_count);
    // 2 Allocations for promise + one for continuation
    EXPECT_EQ(EXPECTED_NR_ALLOCS + 1, res2.internal_deallocation_count);
    EXPECT_EQ(EXPECTED_NR_ALLOCS + 1, res3.internal_deallocation_count);
    EXPECT_EQ(3 * EXPECTED_NR_ALLOCS + 2, deallocation_count);
    EXPECT_EQ(0, operator_delete_count);
}
}  // namespace core_ut_promisallocator

void* operator new(std::size_t t) {
    operator_new_count++;
    return std::malloc(t);
}
void* operator new[](std::size_t t) {
    return ::operator new(t);
}
void* operator new(std::size_t t, const std::nothrow_t&) {
    return ::operator new(t);
}
void* operator new[](std::size_t t, const std::nothrow_t&) {
    return ::operator new(t);
}
void operator delete(void* ptr) noexcept {
    operator_delete_count++;
    std::free(ptr);
}
void operator delete[](void* ptr) noexcept {
    ::operator delete(ptr);
}
void operator delete(void* ptr, const std::nothrow_t&) noexcept {
    ::operator delete(ptr);
}
void operator delete[](void* ptr, const std::nothrow_t&) noexcept {
    ::operator delete(ptr);
}
void operator delete(void* ptr, std::size_t) noexcept {
    ::operator delete(ptr);
}
void operator delete[](void* ptr, std::size_t) noexcept {
    ::operator delete(ptr);
}
