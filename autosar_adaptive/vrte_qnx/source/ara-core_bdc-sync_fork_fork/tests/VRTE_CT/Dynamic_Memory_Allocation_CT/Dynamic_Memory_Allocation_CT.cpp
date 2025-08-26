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

#include <chrono>
#include <cstring>
#include <iostream>
#include <random>

#include "ara/core/map.h"
#include "ara/core/pmr/memory_resource.h"
#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/vector.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using std::chrono::duration;
using std::chrono::steady_clock;

template <typename T>
using PmrVector = ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>;

template <typename Key, typename T>
using PmrMap = ara::core::Map<Key, T, std::less<Key>, ara::core::pmr::polymorphic_allocator<std::pair<const Key, T>>>;

std::size_t operator_new_count = 0UL;
std::size_t operator_delete_count = 0UL;
bool custom_destructor_called = false;

#if  __cplusplus > 201402L
#pragma message "Add new and delete operators introduced in C++ 17"
#endif

// Global replacements of all operator new and operator delete as per C++ 14
void* operator new(std::size_t size) {
    operator_new_count++;
    return std::malloc(size);
}

void* operator new[](std::size_t size) {
    return ::operator new(size);
}

void* operator new(std::size_t size, const std::nothrow_t&) noexcept {
    return ::operator new(size);
}

void* operator new[](std::size_t size, const std::nothrow_t&) noexcept {
    return ::operator new(size);
}

void operator delete(void* ptr) noexcept {
    operator_delete_count++;
    std::free(ptr);
}

void operator delete[](void* ptr) noexcept {
    ::operator delete(ptr);
}

void operator delete[](void* ptr, std::size_t) noexcept {
    ::operator delete[](ptr);
}

void operator delete(void* ptr, std::size_t) noexcept {
    ::operator delete(ptr);
}

void operator delete(void* ptr, const std::nothrow_t&) noexcept {
    ::operator delete(ptr);
}

void operator delete[](void* ptr, const std::nothrow_t&) noexcept {
    ::operator delete[](ptr);
}

struct CustomResource : ara::core::pmr::memory_resource {
   private:
    void* do_allocate(std::size_t size, std::size_t) noexcept override {
        custom_allocation_count_++;
        return std::malloc(size);
    }

    void do_deallocate(void* ptr, std::size_t, std::size_t) noexcept override {
        custom_deallocation_count_++;
        std::free(ptr);
    }

    bool do_is_equal(const memory_resource& other) const noexcept override {
        return this == &other;
    }

   public:
    ~CustomResource() {
        custom_destructor_called = true;
    }
    std::size_t custom_allocation_count_ = 0UL;
    std::size_t custom_deallocation_count_ = 0UL;
};

/// @brief Component/Binary Tests of the polymorphic_allocator class
///
/// @defgroup PolymorphicAllocator_Component_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: PolymorphicAllocator_CT
///     :id: TS_CT_TS_BT_POLYMORPHIC_ALLOCATOR
///     :status: accepted
///     :satisfied_by: CT_TESTFILE_Dynamic_Memory_Allocation
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222323, SWS_AUTOSAR_CORETYPES_EXT_222123, SB_CORETYPES, SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE
///     :tags: test_req_based, test_interface
///
///     **Test Goal:**
///
///         This component test is focused on the polymorphic allocator component.
///         Construction of container classes using PMR, as well as successful allocation and out-of-memory scenarios are tested.
///
///     **Test Design:**
///         The polymorphic_allocator and new_delete_memory_resource components are used without modifications.
///         A child class of the memory resource component is used.
///
///     **Test Environment/Preparation:**
///
///         A clean image of all supported Operating Systems is used as the base, onto which all tests that are expected to be executed
///         and their respective dependencies (in this case, the GoogleTest libraries) are copied onto. For source-code instrumentation
///         in order to generate code coverage reports, the CTC++ tool library is also deployed on the test image. The JSPL tooling scripts
///         are used to achieve this, via the pytatoo framework.
///
///     **Test Strategies:**
///
///         Described in the individual test cases below.
///
///     **Test Cases:**
///
///     .. doxygengroup:: PolymorphicAllocator_CT_Test_Cases
///        :project: ara-core
///
/// @endverbatim

class PolymorphicAllocator_CT : public ::testing::Test {
   protected:
    void SetUp() override {
        operator_new_count = 0UL;
        operator_delete_count = 0UL;
    }

    void TearDown() override {
        operator_new_count = 0UL;
        operator_delete_count = 0UL;
    }

   public:
    CustomResource mock_res_;
};

/// @addtogroup PolymorphicAllocator_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify successful construction and destruction of pmr container objects when no polymorphic_allocator instance is specified.
///
///     **Test Strategy:**
///
///         This is a Requirements and Interface test, that verifies the functionality of the polymorphic allocator APIs.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1     | Construct instances of the ara::core::pmr::Vector and     | The containers are constructed with the new_delete_resource
///               | ara::core::pmr::Map classes without specifying a          | as their memory resource.
///               | polymorphic_allocator object                              |
///         2     | Add elements to the containers                            | Operator new is called to obtain memory for the newly added
///               |                                                           | elements
///         3     | Destroy the containers                                    | Operator delete is called to destroy elements
///     ========= =========================================================== =============================================================
///
/// @endverbatim

TEST_F(PolymorphicAllocator_CT, PMRContainers_DefaultPolymorphicAllocator_UsesNewDeleteResource) {
    EXPECT_EQ(operator_new_count, 0);
    EXPECT_EQ(operator_delete_count, 0);
    {
        PmrVector<int> vec{1, 2, 3};
        EXPECT_EQ(operator_new_count, 1);
    }
    EXPECT_EQ(operator_delete_count, 1);
    operator_new_count = 0UL;
    operator_delete_count = 0UL;
    {
        PmrMap<int, int> map{{1, 2}, {3, 4}, {5, 6}};
        EXPECT_EQ(operator_new_count, 3);
    }
    EXPECT_EQ(operator_delete_count, 3);
}

/// @addtogroup PolymorphicAllocator_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify successful construction and destruction of pmr container objects from a user-defined memory resource.
///
///     **Test Strategy:**
///
///         This is a Requirements and Interface test, that verifies the functionality of the polymorphic allocator APIs.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1     | Construct a polymorphic_allocator instance from a         | A polymorphic allocator is created which uses the supplied
///               | user-defined memory_resource                              | memory_resource to obtain dynamic memory.
///         2     | Check the resource of the polymorphic_allocator for       | The two resources are identical
///               | equality with the supplied memory_resource                |
///         3     | Construct instances of the ara::core::pmr::Vector and     | The containers are constructed with the user-defined
///               | ara::core::pmr::Map classes using the specified           | resource as their memory resource.
///               | polymorphic_allocator object                              |
///         4     | Add elements to the containers                            | Operator new is not called to obtain memory for the newly
///               |                                                           | added elements
///         5     | Destroy the containers                                    | Operator delete is not called to destroy elements
///     ========= =========================================================== =============================================================
///
/// @endverbatim

TEST_F(PolymorphicAllocator_CT, PMRContainers_CustomPolymorphicAllocator_UsesCustomResource) {
    ara::core::pmr::polymorphic_allocator<int> alloc(&mock_res_);
    auto resource = reinterpret_cast<CustomResource*>(alloc.resource());

    EXPECT_TRUE(mock_res_.is_equal(*resource));
    EXPECT_EQ(operator_new_count, 0);
    EXPECT_EQ(operator_delete_count, 0);
    {
        PmrVector<int> vec{alloc};
        vec = {1, 2, 3};
        EXPECT_EQ(resource->custom_allocation_count_, 1);
        EXPECT_EQ(operator_new_count, 0);
    }
    EXPECT_EQ(resource->custom_deallocation_count_, 1);
    EXPECT_EQ(operator_delete_count, 0);

    resource->custom_allocation_count_ = 0UL;
    resource->custom_deallocation_count_ = 0UL;
    {
        PmrMap<int, int> map{alloc};
        map = {{1, 2}, {3, 4}, {5, 6}};
        EXPECT_EQ(resource->custom_allocation_count_, 3);
        EXPECT_EQ(operator_new_count, 0);
    }
    EXPECT_EQ(resource->custom_deallocation_count_, 3);
    EXPECT_EQ(operator_delete_count, 0);
}

/// @addtogroup PolymorphicAllocator_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify using the Polymorphic Allocator to allocate/deallocate memory and construct/destroy objects.
///
///     **Test Strategy:**
///
///         This is a Requirements and Interface test, that verifies the functionality of the polymorphic allocator APIs.
///
///     ========= =========================================================== ================================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== ================================================================
///         1     | Create an instance of the polymorphic_allocator class     | The allocator is successfully constructed
///               | using the new delete resource                             |
///         2     | Use the polymorphic allocator to allocate memory          | Memory is successfully allocated and a pointer is returned
///         3     | Construct a String in the allocated memory                | The String is constructed using operator new and its
///               |                                                           | elements can be accessed
///         4     | Destroy the String instance                               | The String is destroyed using operator delete
///         5     | Deallocate the allocated memory                           | The memory is successfully deallocated and can be re-used
///     ========= =========================================================== ================================================================
///
/// @endverbatim

TEST_F(PolymorphicAllocator_CT, PolymorphicAllocator_AllocateDeallocate_ContructObjectsInMemory) {
    auto pool = ara::core::pmr::get_new_delete_resource();
    ara::core::pmr::polymorphic_allocator<std::string> allocator(pool);

    auto allocated_str = allocator.allocate(1);
    EXPECT_EQ(operator_new_count, 1);
    allocator.construct(allocated_str, "Test");
    EXPECT_EQ(operator_new_count, 1);
    EXPECT_EQ(allocated_str->length(), 4);

    allocator.destroy(allocated_str);
    EXPECT_EQ(operator_delete_count, 0);

    allocator.deallocate(allocated_str, 1);
    EXPECT_EQ(operator_delete_count, 1);
}

/// @brief Component/Binary Test of the Default Memory Resource Mechanism
///
/// @defgroup DefaultMemoryResource_Component_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DefaultMemoryResource_CT
///     :id: TS_CT_TS_BT_MEMORY_RESOURCE
///     :status: accepted
///     :satisfied_by: CT_TESTFILE_Dynamic_Memory_Allocation
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222523, SB_CORETYPES, SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE
///     :tags: test_req_based, test_interface
///
///     **Test Goal:**
///
///         This component test is focused on the default memory resource functionality. Creating a default memory resource,
///         using it to allocate memory for containers, and destroying the default memory resource are tested.
///         Testing this functionality relies on polymorphism, so this also indirectly tests the abstract memory_resource base class.
///
///     **Test Design:**
///
///         The memory_resource and polymorphic_allocator components are used without modifications
///
///     **Test Cases:**
///
///     .. doxygengroup:: DefaultMemoryResource_CT_Test_Cases
///        :project: ara-core
///
/// @endverbatim

class DefaultMemoryResource_CT : public ::testing::Test {
   protected:
    void SetUp() override {
        ara::core::pmr::create_default_memory_resource<CustomResource>();
        operator_new_count = 0UL;
        operator_delete_count = 0UL;
        custom_destructor_called = false;
    }

    void TearDown() override {
        EXPECT_FALSE(custom_destructor_called);
        ara::core::pmr::destroy_default_memory_resource();
        EXPECT_TRUE(custom_destructor_called);
        operator_new_count = 0UL;
        operator_delete_count = 0UL;
    }
};

/// @addtogroup DefaultMemoryResource_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify that a user-defined default memory resource can be used for container allocation.
///
///     **Test Strategy:**
///
///         This is a Requirements and Interface test, that verifies the functionality of the default memory resource APIs.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1     | Define a class which inherits from memory_resource and    |
///               | implements the allocation and deallocation functionality  |
///         2     | Use create_default_resource to construct an               | The default memory resource for all pmr containers
///               | instance of this class as the default resource            | is the newly-constructed resource instance
///         3     | Create an instance of ara::core::pmr::Vector and Map      |
///         4     | Add elements to the newly created containers              | The new default memory resource is used to dynamically
///               |                                                           | allocate memory
///         5     | Destroy the containers                                    | The new default memory resource is used to dynamically
///               |                                                           | deallocate memory
///         6     | Call destroy_default_resource                             | The default resource is destroyed
///     ========= =========================================================== =============================================================
///
/// @endverbatim

TEST_F(DefaultMemoryResource_CT, CreateDefaultResource_CustomResource_OperatorNewDeleteNotUsed) {
    auto default_resource = reinterpret_cast<CustomResource*>(ara::core::pmr::get_default_resource());

    EXPECT_EQ(operator_new_count, 0);
    EXPECT_EQ(operator_delete_count, 0);
    {
        PmrVector<int> vec{1, 2, 3};
        EXPECT_EQ(default_resource->custom_allocation_count_, 1);
        EXPECT_EQ(operator_new_count, 0);
    }
    EXPECT_EQ(default_resource->custom_deallocation_count_, 1);
    EXPECT_EQ(operator_delete_count, 0);

    default_resource->custom_allocation_count_ = 0UL;
    default_resource->custom_deallocation_count_ = 0UL;
    {
        PmrMap<int, int> map{{1, 2}, {3, 4}, {5, 6}};
        EXPECT_EQ(default_resource->custom_allocation_count_, 3);
        EXPECT_EQ(operator_new_count, 0);
    }
    EXPECT_EQ(default_resource->custom_deallocation_count_, 3);
    EXPECT_EQ(operator_delete_count, 0);
}

/// @brief Component/Binary Test of classes safe_memory_resource and thread_safe_memory_resource
///
/// @defgroup SafeMemoryResource_Component_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SafeMemoryResource_CT
///      :id: TS_CT_TS_BT_SAFE_MEMORY_RESOURCE
///      :status: accepted
///      :satisfied_by: CT_TESTFILE_Dynamic_Memory_Allocation
///      :tests: SWS_AUTOSAR_CORETYPES_EXT_222023, SWS_AUTOSAR_CORETYPES_EXT_222423, SB_CORETYPES, SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE
///      :tags: test_req_based, test_interface, test_boundary, test_equi_class
///
///      **Test Goal:**
///
///          This component test is focused on the safe_memory_resource and thread_safe_memory_resource. Allocation/Deallocation of memory,
///          construction of memory resources, and allocation failures are tested.
///
///      **Test Design:**
///
///          The safe_memory_resource, thread_safe_memory_resource and the polymorphic_allocator components are used without modifications
///
///      **Test Cases:**
///
///      .. doxygengroup:: SafeMemoryResourceTest_CT_Test_Cases
///        :project: ara-core
///
/// @endverbatim

template <typename MemoryResource>
class SafeMemoryResource_CT : public ::testing::Test {
   protected: 
    void SetUp() override {
        operator_new_count = 0UL;
        operator_delete_count = 0UL;
        custom_destructor_called = false;
    }

    void TearDown() override {
        operator_new_count = 0UL;
        operator_delete_count = 0UL;
    }
};

struct TestParameterSet {
    std::size_t nr_iterations;
    std::size_t nr_slots;
    std::size_t min_block_size;
    std::size_t max_block_size;
};

/// @brief Allocation slot for the load tester. If the slot is occupied, memory_ptr
/// points to the allocated memory and nr_bytes denotes the allocated size.
struct Slot {
    Slot() : memory_ptr(nullptr), nr_bytes(0), is_occupied(false) {
    }
    void* memory_ptr;
    std::size_t nr_bytes;
    bool is_occupied;
};

/// @brief This class performs a Monte Carlo simulation to allocate and deallocate memory using the given memory_resource
/// following the procedure described here: http://ithare.com/testing-memory-allocators-ptmalloc2-tcmalloc-hoard-jemalloc-while-trying-to-simulate-real-world-loads/
/// Both the sizes of allocated blocks as well as their lifetime are drawn from distributions supposed to be close to observations
/// from real world code, specifically that most objects will be comparatively small and short-lived. After allocation and before deallocation,
/// memory will be set and read, respectively, in order to simulate memory access.
class AllocationTester {
   public:
    AllocationTester(const TestParameterSet& param, ara::core::pmr::memory_resource* rsrc)
        : memory_slots_(param.nr_slots, Slot{}),
          rsrc_(rsrc),
          random_generator_(random_device_()),
          uniform_distribution_(0.0, 1.0),
          parameters_(param),
          // Use nr_slots+1 since we cant draw from the range [0,nr_slots), so we add 1 here and subtract it after the random number is generated
          nr_slots_to_the_power_alpha_(std::pow(static_cast<double>(param.nr_slots + 1), kAlpha)) {
        garbage_bin_ = std::malloc(param.max_block_size);
        initialize_memory();
    }

    /// @brief Runs the allocation/deallocation simulation for nr_iterations steps
    void simulate() {
        for (std::size_t i = 0; i < parameters_.nr_iterations; i++) {
            // Pick a random memory slot
            auto slot = get_slot_from_bounded_pareto_dist();
            auto& block = memory_slots_[slot];
            // If the chosen slot is occupied, free the associated memory. If not, allocate a new randomly sized block
            // Use memset/memcpy to simulate memory access
            if (block.is_occupied) {
                std::memcpy(block.memory_ptr, garbage_bin_, block.nr_bytes);
                rsrc_->deallocate(block.memory_ptr, block.nr_bytes);
                block.is_occupied = false;
            } else {
                std::size_t nr_bytes = get_size_from_reciprocal_dist();
                block.memory_ptr = rsrc_->allocate(nr_bytes);
                std::memset(block.memory_ptr, static_cast<int>(i), nr_bytes);

                block.is_occupied = true;
                block.nr_bytes = nr_bytes;
            }
        }
    }

    ~AllocationTester() {
        std::free(garbage_bin_);
        for (auto& block : memory_slots_) {
            if (block.is_occupied) {
                rsrc_->deallocate(block.memory_ptr, block.nr_bytes);
            }
        }
    }

   private:
    /// @brief To initialize the memory, half of the blocks will be allocated
    /// Otherwise initially most of the simulation steps would be allocations
    /// The Monte Carlo simulation should always start from more or less an equilibrium state
    void initialize_memory() {
        for (std::size_t i = 0; i < parameters_.nr_slots; i++) {
            if (uniform_distribution_(random_generator_) < 0.5) {
                auto& block = memory_slots_[i];
                std::size_t nr_bytes = get_size_from_reciprocal_dist();
                block.memory_ptr = rsrc_->allocate(nr_bytes);
                std::memset(block.memory_ptr, static_cast<int>(i), nr_bytes);

                block.is_occupied = true;
                block.nr_bytes = nr_bytes;
            }
        }
    }
    /// @brief Transforms a uniformly drawn random number in the range [0,1) to an integer drawn from the bounded "80-20" Pareto distribution in the range [1, nr_slots+1)
    /// The Pareto distribution initially decreases more quickly than the reciprocal distribution, but tapers off very slowly.
    /// The number is drawn from the range [1,nr_slots+1) and then 1 is subtracted in order to avoid division by zero.
    /// Calculated according to https://en.wikipedia.org/wiki/Pareto_distribution#Generating_bounded_Pareto_random_variables.
    /// @return Random integer in the range [0,nr_slots) drawn from the Pareto distribution
    std::size_t get_slot_from_bounded_pareto_dist() {
        double rnd = uniform_distribution_(random_generator_);
        // f(U) = (-(U*H^alpha - U*L^alpha - H^alpha)/(H^alpha * L^alpha))^(-1/alpha) with L=1, H=nr_slots+1
        return static_cast<std::size_t>(
                   std::pow(-(rnd * nr_slots_to_the_power_alpha_ - rnd - nr_slots_to_the_power_alpha_) /
                                nr_slots_to_the_power_alpha_,
                            kNegInvAlpha)) -
               1;
    }

    /// @brief Transforms a uniformly drawn random number in the range [0,1) to an integer drawn from the reciprocal distribution in the range [min_block_size, max_block_size)
    /// This distribution is chosen so that small blocks are more likely than large blocks
    /// The corresponding function is obtained by calculating the inverse of the CDF of the reciprocal distribution, ln(x/a)/ln(b/a) (Inverse transform sampling)
    /// @return Random integer in the range [min_block_size, max_block_size) drawn from a reciprocal distribution
    std::size_t get_size_from_reciprocal_dist() {
        double rnd = uniform_distribution_(random_generator_);
        // f(U) = L^(1-U) * H^U with L=min_block_size, H=max_block_size
        return static_cast<std::size_t>(std::pow(static_cast<double>(parameters_.min_block_size), 1.0 - rnd) *
                                        std::pow(static_cast<double>(parameters_.max_block_size), rnd));
    }
    std::vector<Slot> memory_slots_;
    ara::core::pmr::memory_resource* rsrc_;
    std::random_device random_device_;
    std::mt19937 random_generator_;
    std::uniform_real_distribution<> uniform_distribution_;
    TestParameterSet parameters_;
    void* garbage_bin_;
    // Exponent of the 80-20 Pareto distribution, equal to log(5)/log(4)
    const double kAlpha = 1.1609640474436811739351597147446950879324156965122903060273781979;
    const double kNegInvAlpha = -1.0 / kAlpha;
    double nr_slots_to_the_power_alpha_;
};

using MemoryResources =
    ::testing::Types<ara::core::pmr::safe_memory_resource, ara::core::pmr::thread_safe_memory_resource>;
TYPED_TEST_SUITE(SafeMemoryResource_CT, MemoryResources);

/// @addtogroup SafeMemoryResourceTest_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify successful allocation and deallocation of memory when constructing resources from a user-provided buffer.
///
///     **Test Strategy:**
///
///         This is a Requirements and Interface test, that verifies the functionality of the safe memory resource APIs.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1     | Reserve a memory area and use it to construct an          | The memory resource uses the given memory area as
///               | instance of (thread-)safe_memory_resource and a           | apool for the TLSF Control structure
///               | corresponding polymorphic_allocator                       |
///         2     | Create instances of ara::core::pmr::Map and               |
///               | ara::core::pmr::Vector using this allocator               |
///         3     | Add elements to the container instances                   | The memory resource instance is used to dynamically
///               |                                                           | allocate memory
///         4     | Destroy the containers                                    | Operator delete is not used to deallocate memory
///     ========= =========================================================== =============================================================
///
/// @endverbatim

TYPED_TEST(SafeMemoryResource_CT, PMRContainers_UserProvidedMemory_CanBeAppendedTo) {
    EXPECT_EQ(operator_new_count, 0);
    alignas(ara::core::tlsf::internal::BLOCK_ALIGN) std::uint8_t memory[8192];
    EXPECT_EQ(operator_new_count, 0);
    TypeParam res(memory, 8192);
    EXPECT_EQ(operator_new_count, 0);
    ara::core::pmr::polymorphic_allocator<int> alloc(&res);
    EXPECT_EQ(operator_new_count, 0);
    {
        PmrVector<int> test_vec(alloc);
        for (int i = 0; i < 100; i++) {
            test_vec.push_back(i);
        }
        EXPECT_EQ(test_vec.size(), 100);
        EXPECT_EQ(test_vec[99], 99);
        EXPECT_EQ(operator_new_count, 0);
    }
    EXPECT_EQ(operator_delete_count, 0);
    {
        PmrMap<int, double> test_map(alloc);
        for (int i = 0; i < 100; i++) {
            test_map.insert({i, (double)i});
        }
        EXPECT_EQ(test_map.size(), 100);
        EXPECT_EQ(test_map[23], 23.0);
        EXPECT_EQ(operator_new_count, 0);
    }
    EXPECT_EQ(operator_delete_count, 0);
}

/// @addtogroup SafeMemoryResourceTest_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify successful allocation and deallocation when no buffer is provided.
///
///     **Test Strategy:**
///
///         This is a Requirements and Interface test, that verifies the functionality of the safe memory resource APIs.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1     | Construct an instance of memory resource type (without    | The memory resource instance will dynamically allocate a
///               | supplying memory to be used) and a corresponding          | block of memory and use it as the pool for the TLSF Control
///               | polymorphic allocator                                     | structure
///         2     | Create instances of ara::core::pmr::Map and               |
///               | ara::core::pmr::Vector using this allocator               |
///         3     | Add elements to the container instances                   | The memory resource instance is used to dynamically
///               |                                                           | allocate memory
///         4     | Destroy containers                                        | Operator delete is not used to deallocate memory
///     ========= =========================================================== =============================================================
///
/// @endverbatim

TYPED_TEST(SafeMemoryResource_CT, PMRContainers_NoUserProvidedMemory_CanBeAppendedTo) {
    TypeParam res(16384);
    operator_new_count = 0; // above constructor will use void* operator new(std::size_t size, const std::nothrow_t&) once 
    ara::core::pmr::polymorphic_allocator<int> alloc(&res);
    {
        PmrVector<int> test_vec(alloc);
        for (int i = 0; i < 100; i++) {
            test_vec.push_back(i);
        }
        EXPECT_EQ(test_vec.size(), 100);
        EXPECT_EQ(test_vec[99], 99);
        EXPECT_EQ(operator_new_count, 0);
    }
    EXPECT_EQ(operator_delete_count, 0);
    {
        PmrMap<int, double> test_map(alloc);
        for (int i = 0; i < 100; i++) {
            test_map.insert({i, (double)i});
        }
        EXPECT_EQ(test_map.size(), 100);
        EXPECT_EQ(test_map[23], 23.0);
        EXPECT_EQ(operator_new_count, 0);
    }
    EXPECT_EQ(operator_delete_count, 0);
}

/// @addtogroup SafeMemoryResourceTest_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify invocation of Abort() when (thread_)safe_memory_resource cannot provide enough memory.
///
///     **Test Strategy:**
///
///         This is a boundary-value test that verifies the safe memory allocator behavior when no more free memory is available.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1     | Reserve a very small memory area and use it to            | The memory resource instance uses the given memory area as
///               | construct an instance of memory resource type and a       | a pool for the TLSF Control structure
///               | corresponding polymorphic_allocator                       |
///         2     | Create instances of ara::core::pmr::Map and               |
///               | ara::core::pmr::Vector using this allocator               |
///         3     | Add elements to the container instances until the         | The memory resource instance is used to dynamically
///               | given memory area is exhausted                            | allocate memory until no more memory is available and
///               |                                                           | ara::core::Abort is called
///     ========= =========================================================== =============================================================
///
/// @endverbatim

TYPED_TEST(SafeMemoryResource_CT, PMRContainers_NotEnoughMemory_Aborts) {
    TypeParam res(80);
    ara::core::pmr::polymorphic_allocator<int> alloc(&res);
    PmrVector<int> vec(alloc);
    EXPECT_DEATH(vec.resize(20), "\\[core-types\\]\\[pmr::TLSF\\]\\[FATAL\\] malloc\\(\\) - The request exceeds memory managed by the control structure");

    PmrMap<int, int> map(alloc);
    EXPECT_DEATH(
        {
            for (int i = 0; i < 10; i++) {
                map.insert({i, i});
            }
        },
        "\\[core-types\\]\\[pmr::TLSF\\]\\[FATAL\\] malloc\\(\\) - No large enough memory block available to satisfy request");
}

/// @addtogroup SafeMemoryResourceTest_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify that many allocation/deallocation cycles which mimic typical use-cases do not lead to corrupted memory.
///
///     **Test Strategy:**
///
///         This is equivalence class test, that replicates expected allocator use-case scenarios over a Pareto distribution spread.
///         The derived equivalence classes are explained in greater detail below, as part of the test-case description.
///
///     ========= =================================================================== =============================================================
///     Test Step         Description                                                       Expected Result
///     ========= =================================================================== =============================================================
///         1     | Define test parameters:                                           |
///               |   - MIN_SIZE: Smallest size to be allocated                       |
///               |   - MAX_SIZE: Largest size to be allocated                        |
///               |   - NR_OBJECTS: Number of objects to be simulated. These can be   |
///               |                 either initialized or uninitialized               |
///               |   - NR_STEPS: Number of steps to simulate                         |
///         2     | Initialize an instance of the memory resource type                |
///         3     | Randomly initialize half of the objects                           |
///         4     | Perform the following procedure for NR_STEPS iterations:          | All allocations and deallocations are successful.
///               |   1) Draw a random number from the bounded Pareto distribution    | std::memset and std::memcpy can properly access the
///               |      in the range [0,NR_OBJECTS) to choose one of the objects     | allocated memory. The memory resource does not run out of
///               |   2) If the chosen object is uninitialized:                       | memory.
///               |        - Draw a random number N from the reciprocal distribution  |
///               |          in the range [MIN_SIZE, MAX_SIZE)                        |
///               |        - Allocate N bytes and use std::memset to simulate usage   |
///               |        - Set state of object to initialized                       |
///               |      Else if the object is initialized:                           |
///               |        - Use std::memcpy to simulate memory access                |
///               |        - Deallocate the memory associated with the object         |
///               |        - Set state of object to uninitialized                     |
///         5     | Check the boundary tags of all existing blocks                    | All boundary tags are intact
///     ========= =================================================================== =============================================================
///
/// @endverbatim

TYPED_TEST(SafeMemoryResource_CT, ManyAllocationsDeallocations_RealisticParameters_BoundaryTagsIntact) {
    TypeParam res(1UL << 26UL);  // Equivalent to 2^26 bytes
    TestParameterSet params{100000UL, 1000, 32, 1 << 18};

    AllocationTester tester(params, &res);
    EXPECT_NO_FATAL_FAILURE(tester.simulate());

    EXPECT_TRUE(res.check_integrity());
}

/// @brief Component-Test of TLSF memory management algorithm
///
/// @defgroup TLSF_Component_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: TLSF_CT
///      :id: TS_CT_TLSF
///      :status: accepted
///      :satisfied_by: CT_TESTFILE_Dynamic_Memory_Allocation
///      :tests:  SWS_AUTOSAR_CORETYPES_EXT_222623, SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE
///      :tags: test_req_based, test_interface, test_boundary
///
///      **Test Goal:**
///
///          This component test is focused on the TLSF component. Construction of a control structure and
///          allocation/deallocation of memory are tested.
///
///      **Test Design:**
///
///         The TLSF Control structure is used without modifications
///
///      **Test Cases:**
///
///      .. doxygengroup:: TLSF_CT_Test_Cases
///         :project: ara-core
///
/// @endverbatim

class TLSF_CT : public ::testing::Test {
   public:
    TLSF_CT()
        : memory_area_{std::malloc(1UL << 21UL)},
          ctrl_{ara::core::tlsf::create_from_memory_pool(memory_area_, 1UL << 21UL)} {
    }
    ~TLSF_CT() {
        std::free(memory_area_);
    }

   public:
    void* memory_area_;
    ara::core::tlsf::Control& ctrl_;
};

/// @addtogroup TLSF_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify that memory allocation and deallocation are successful and allocated memory can be used.
///
///     **Test Strategy:**
///
///         This is a Requirements and Interface test, that verifies the functionality of the TLSF ``malloc()`` API.
///
///     ========= =========================================================================== =============================================================
///     Test Step         Description                                                             Expected Result
///     ========= =========================================================================== =============================================================
///         1     | Reserve a memory area and call ara::core::tlsf::create_from_memory_pool   | The TLSF allocator will be set up in the given
///               | to construct an instance of the TLSF allocator                            | memory area
///         2     | Call ara::core::tlsf::malloc to dynamically allocate memory               | The requested amount of memory is returned from the
///               |                                                                           | previously initialized pool
///         3     | Use placement new to construct an instance of ara::core::Vector in the    | The Vector is successfully constructed and none of the
///               | previously allocated memory area and add some elements                    | insertions fail
///         4     | Let the Vector go out of scope before the allocator, free the occupied    | The memory will be freed properly and can be re-used for
///               | memory and re-use the returned memory for similar tests on ara::core::Map | future allocations
///     ========= =========================================================================== =============================================================
///
/// @endverbatim

TEST_F(TLSF_CT, MallocFree_TLSFControl_AllocatedMemoryCanBeUsed) {
    void* test_area = ara::core::tlsf::malloc(100, ctrl_);
    {   
        using VecType = ara::core::Vector<int>;
        auto test_vec = ::new (test_area) VecType{1, 2, 3, 4};

        EXPECT_EQ((void*)test_vec, test_area);
        EXPECT_EQ(test_vec->size(), 4);
        EXPECT_EQ(test_vec->at(0), 1);

        test_vec->~VecType();
        ara::core::tlsf::free(test_area, ctrl_);
        EXPECT_NE(test_vec->size(), 4);
    }
    void* new_test_area = ara::core::tlsf::malloc(100, ctrl_);
    EXPECT_EQ(test_area, new_test_area);

    using MapType = ara::core::Map<int, int>;
    auto test_map = ::new (new_test_area) MapType{{1, 2}, {3, 4}};
    EXPECT_EQ(test_map->at(3), 4);
    test_map->~MapType();
}

/// @addtogroup TLSF_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify invocation of Abort() when TLSF control structure cannot provide enough memory.
///
///     **Test Strategy:**
///
///         This is a boundary-value test that verifies the TLSF algorithm behavior when no more free memory is available.
///
///     ========= =========================================================================== =============================================================
///     Test Step         Description                                                             Expected Result
///     ========= =========================================================================== =============================================================
///         1     | Reserve a memory area and call ara::core::tlsf::create_from_memory_pool   | The TLSF allocator will be set up in the given
///               | to construct an instance of the TLSF allocator                            | memory area
///         2     | Call ara::core::tlsf::malloc until the memory pool is exhausted           | The requested amount of memory is returned from the
///               |                                                                           | previously initialized pool until the pool is exhausted
///               |                                                                           | and ara::core::Abort() is called
///     ========= =========================================================================== =============================================================
/// @endverbatim

TEST_F(TLSF_CT, Malloc_NotEnoughMemory_Aborts) {
    EXPECT_DEATH({ ara::core::tlsf::malloc(1UL << 21UL, ctrl_); },
                 "\\[core-types\\]\\[pmr::TLSF\\]\\[FATAL\\] malloc\\(\\) - The request exceeds memory managed by the control structure");
}
