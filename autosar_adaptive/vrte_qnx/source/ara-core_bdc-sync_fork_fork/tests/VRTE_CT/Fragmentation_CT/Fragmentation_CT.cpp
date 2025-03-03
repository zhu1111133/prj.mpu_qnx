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

#include <ara/core/pmr/safe_memory_resource.h>
#include <malloc.h>
#include <sys/procmgr.h>
#include <sys/resource.h>
#include <unistd.h>

#include <cmath>
#include <iostream>
#include <random>
#include <vector>

using namespace std;

extern struct malloc_stats _malloc_stats;
constexpr size_t max_nr_pointers = 2000;

/// @brief Component-Test to evaluate the memory efficiency of the safe memory resource against the heap manager
///
/// @defgroup Fragmentation_Component_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Fragmentation_CT.test_fragmentation
///     :id: TS_CT_FRAGMENTATION
///     :status: accepted
///     :satisfied_by: CT_TESTFILE_Fragmentation
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222623, DD_SW_DMA, SB_CORETYPES, SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE
///     :tags: test_equi_class, test_resource, test_interface, test_operational, test_req_based
///
///     **Test Goal:**
///
///         This component test is focused on memory efficiency and consequently memory fragmentation analysis.
///         It compares the performance of the heap manager against the safe memory resource in handling different kinds of allocation requests.
///
///     **Test Design:**
///
///         The safe_memory_resource component is used without modifications.
///         A resource limit is set to prevent the heap manager from mapping more memory from the OS than what is mapped upon program start.
///
///     **Test Environment & Preparation:**
///
///         Standalone tests compiled as a separate test-binary, with its individual FAILURE/SUCCESS definitions are implemented.
///         This offers the flexibility of treating this test both as a Binary as well as Component Test. Since CORE does is a standalone SW module
///         and has no other dependencies, the ComponentTest image is set up using the base BSP image for the respective target platform (QNX, Linux & their variants).
///         The test binaries & the core-types libraries are copied onto the image, after which the test image is booted and the tests executed remotely
///         using the pytatoo test execution framework. The generated test result xml files and the test execution log files are copied back to the host machine,
///         and rendered into the HTML documentation as proof of test execution & validation.
///
///     **Test Strategies:**
///
///         Described in the individual test cases below.
///
///     **Test Cases:**
///
///     .. doxygengroup:: Fragmentation_CT_Test_Cases
///        :project: ara-core
///
/// @endverbatim

/// @brief Helper function to ensure that allocated memory areas are used. This is to prevent malloc from being optimized away
/// @param ptrs vector of pointers to allocated memory areas
void use_pointers(vector<void*> ptrs, vector<size_t> mem_sizes) {
    uint64_t i = 0;
    for (auto ptr : ptrs) {
        if (mem_sizes[i] > 64) {
            auto x = new (ptr) std::vector<uint64_t>{i, 2 * i, 3 * i, 4 * i};
            x->~vector();
        }
        i++;
    }
}

/// @brief Get free heap memory
/// @return
size_t free_size() {
    return _malloc_stats.m_small_freemem + _malloc_stats.m_freemem;
}

/// @brief Get memory used by the small block allocator
/// @return
size_t small_alloc_used() {
    return _malloc_stats.m_small_allocmem + _malloc_stats.m_small_overhead;
}

/// @brief Get memory used by the large block allocator
/// @return
size_t large_alloc_used() {
    return _malloc_stats.m_allocmem + _malloc_stats.m_overhead;
}

/// @addtogroup Fragmentation_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify that the heap manager employs a reasonable good-fit strategy for allocations.
///
///     **Test Strategy:**
///
///         This is a Resource usage test that verifies the functionality of the QNX heap manager.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1      Setup the desired memory layout                             The layout is now: 1024 free bytes, 256 occupied, 960 free
///                                                                            256 occupied, rest of heap
///         2      Allocate 900 bytes                                          The memory slot with 960 free bytes is used for allocation
///         3      Allocate 1000 bytes                                         The memory slot with 1024 free bytes is used for allocation
///     ========= =========================================================== =============================================================
///
/// @endverbatim
void test_first_fit_algorithm() {
    std::cout << "# Test whether heap manager employs good-fit strategy" << std::endl;
    auto first_block = malloc(1024);
    auto buffer_block = malloc(256);  // Only used to prevent merging
    auto second_block = malloc(960);
    auto stop = malloc(256);  // Only used to prevent merging

    use_pointers({first_block, buffer_block, second_block, stop}, {1024, 256, 960, 256});
    free(second_block);
    free(first_block);

    // Memory layout is now | 1024 free | 256 occupied | 960 free | 256 occupied | Rest of heap...
    // Now we allocate 900 bytes. In order to reduce fragmentation, the 960 byte block should be used for this
    auto next_alloc = malloc(900);
    use_pointers({next_alloc}, {900});

    if ((next_alloc != first_block) && (next_alloc != second_block)) {
        std::cout << "Something went wrong" << std::endl;
    } else {
        // Now allocate 1000 bytes. If the block at first_block is free at this point, it should be used for this allocation
        auto last_alloc = malloc(1000);
        use_pointers({last_alloc}, {1000});

        std::cout << ((next_alloc == second_block) ? "Smaller" : "Larger")
                  << " possible allocation slot was used for first alloc" << std::endl;
        std::cout << ((first_block == last_alloc) ? "Previously deallocated" : "Newly allocated")
                  << " block was used for second alloc" << std::endl;
        if ((first_block == last_alloc) && (next_alloc == second_block)) {
            std::cout << "All allocations occurred as they should" << std::endl;
        }
        free(last_alloc);
    }
    free(next_alloc);
    free(buffer_block);
    free(stop);
}

/// @addtogroup Fragmentation_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Compare for allocation sizes from 16 to 16384 how many blocks of these sizes can be allocated for both the heap manager
///         and the safe memory resource. After the memory is completely filled, test how much memory can be allocated after two
///         consecutively allocated memory blocks are deallocated. This shows whether freed blocks are correctly merged.
///
///     **Test Strategy:**
///
///         This is an Equivalence class and operational test that compares the QNX heap manager functionality against the safe memory resource.
///         The equivalence class partitioning lies in the value range of [16, 16,384] bytes, with a step size/increment of 16 bytes.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1      Create a safe_memory_resource with the same amount of
///                memory as is currently free on the heap
///         2      In a loop, allocate 16 byte blocks using malloc until       No more memory of the requested size can be allocated
///                a nullptr is returned. Count number of allocations
///         3      Deallocate two consecutively allocated memory blocks.       The maximum size of allocation is determined. It is larger
///                In a loop, allocate and deallocate blocks of increasing     than 16 bytes if free blocks are immediately merged.
///                sizes until the allocation fails.
///         4      Multiply the allocation size by 2 and repeat steps 2 & 3.   For each of the tested sizes, it is measured how many blocks
///                Do this until size 16384 is reached                         of this size can be allocated.
///         5      Repeat steps 2-4, this time allocating memory from          In most scenarios, the safe memory resource should compare
///                the safe memory resource. For each of the tested sizes,     favorably to the heap manager.
///                the same observables are measured.
///     ========= =========================================================== =============================================================
///
/// @endverbatim
void max_nr_consecutive_allocations(ara::core::pmr::safe_memory_resource* res) {
    std::cout
        << "# Max. nr of consecutive allocations of same size and largest possible allocation after two block are freed\n# Allocation size TAB Heap allocation TAB Safe memory resource TAB Heap largest size after free TAB Safe allocator largest size after free"
        << std::endl;
    void* ptrs[max_nr_pointers] = {nullptr};

    for (std::size_t bytes = 16; bytes <= 16384; bytes *= 2) {
        size_t max_heap_allocs = 0;
        // Call malloc until a nullptr is returned
        while (max_heap_allocs < max_nr_pointers) {
            ptrs[max_heap_allocs] = malloc(bytes);

            if (ptrs[max_heap_allocs]) {
                memset(ptrs[max_heap_allocs], 0, bytes);
                max_heap_allocs++;
            } else {
                break;
            }
        }

        // Free the last two allocated blocks and check max. size of allocation that is now possible
        size_t heap_ins_size = bytes;
        if (max_heap_allocs > 1) {
            free(ptrs[max_heap_allocs - 1]);
            free(ptrs[max_heap_allocs - 2]);

            ptrs[max_heap_allocs - 2] = malloc(heap_ins_size);
            while (ptrs[max_heap_allocs - 2] != nullptr) {
                free(ptrs[max_heap_allocs - 2]);
                heap_ins_size++;
                ptrs[max_heap_allocs - 2] = malloc(heap_ins_size);
            }
            ptrs[max_heap_allocs - 1] = nullptr;
            ptrs[max_heap_allocs - 2] = nullptr;
        } else {
            heap_ins_size = 1;
        }

        for (size_t p = 0; p < max_nr_pointers; p++) {
            if (ptrs[p] != nullptr) {
                free(ptrs[p]);
                ptrs[p] = nullptr;
            }
        }

        // Repeat previous steps for the safe memory resource
        size_t max_safe_allocs = 0;
        while (max_safe_allocs < max_nr_pointers) {
            if (res->probe_allocation(bytes)) {
                ptrs[max_safe_allocs] = res->allocate(bytes);
                memset(ptrs[max_safe_allocs], 0, bytes);
                max_safe_allocs++;
            } else {
                break;
            }
        }

        std::size_t res_ins_size = bytes;
        if (ptrs[0] && ptrs[1]) {
            res->deallocate(ptrs[0], bytes);
            res->deallocate(ptrs[1], bytes);
            while (res->probe_allocation(res_ins_size)) {
                res_ins_size++;
            }
            ptrs[0] = nullptr;
            ptrs[1] = nullptr;
        } else {
            res_ins_size = 1;
        }
        for (size_t p = 0; p < max_nr_pointers; p++) {
            if (ptrs[p] != nullptr) {
                res->deallocate(ptrs[p], bytes);
                ptrs[p] = nullptr;
            }
        }
        std::cout << bytes << "\t" << max_heap_allocs << "\t" << max_safe_allocs << "\t" << heap_ins_size - 1 << "\t"
                  << res_ins_size - 1 << std::endl;
    }
    std::cout << std::endl;
}

/// @addtogroup Fragmentation_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Measure how much memory is actually allocated by an allocation of a given size.
///         We measure the equivalence partition size ranges 16-128 bytes (small block allocator) and 144-2184 bytes (large block allocator)
///
///     **Test Strategy:**
///
///         This is an interface and equivalence class test that compares the functionality of the QNX heap manager against the safe memory resource.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1      Create a safe_memory_resource with the same amount of
///                memory as is currently free on the heap
///         2      From 16 to 128 bytes, in steps of 1 byte, call malloc      In this size range, QNX will allocate memory from the small
///                with this size and then measure how much free memory was   block allocator. Overhead here should be marginal
///                actually used. Do the same for the safe memory resource
///         3      Repeat step 2, but for sizes from 144 to 2184 in steps     In this size range, QNX will use the large block allocator
///                of 16 bytes                                                which has a significant memory overhead
///     ========= =========================================================== =============================================================
///
/// @endverbatim
void requested_vs_actual(ara::core::pmr::safe_memory_resource* res) {
    std::cout << "# Requested memory vs actually allocated" << std::endl;
    std::cout << "# Requested TAB Heap allocator result TAB safe allocator result" << std::endl;
    for (int i = 16; i < 129; i++) {
        std::cout << i << "\t";
        volatile auto before = small_alloc_used();
        void* x = malloc(i);
        std::memset(x, 0, i);
        volatile auto after = small_alloc_used();
        std::cout << (after - before) << "\t";
        free(x);
        assert(small_alloc_used() == before);

        before = res->unused_memory();
        x = res->allocate(i);
        after = res->unused_memory();
        std::cout << (before - after) << std::endl;
        res->deallocate(x, i);
        assert(res->unused_memory() == before);
    }
    for (int i = 144; i < 2184; i += 16) {
        std::cout << i << "\t";
        volatile auto before = large_alloc_used();
        void* x = malloc(i);
        std::memset(x, 0, i);
        volatile auto after = large_alloc_used();
        std::cout << (after - before) << "\t";
        free(x);
        assert(large_alloc_used() == before);

        before = res->unused_memory();
        x = res->allocate(i);
        after = res->unused_memory();
        std::cout << (before - after) << std::endl;
        res->deallocate(x, i);
        assert(res->unused_memory() == before);
    }
}

/// @brief Wrapper class to return random values
class RandGen {
   public:
    RandGen() : random_generator_(random_device_()), uniform_distribution_(0.0, 1.0) {
    }
    std::size_t get_random_size_from_reciprocal_dist(std::size_t min_size, std::size_t max_size) {
        double rnd = uniform_distribution_(random_generator_);
        // f(U) = L^(1-U) * H^U with L=min_block_size, H=max_block_size
        return static_cast<std::size_t>(std::pow(static_cast<double>(min_size), 1.0 - rnd) *
                                        std::pow(static_cast<double>(max_size), rnd));
    }
    std::random_device random_device_;
    std::mt19937 random_generator_;
    std::uniform_real_distribution<> uniform_distribution_;
};

/// @addtogroup Fragmentation_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Allocate blocks of random sizes between 16 and 1024 bytes in order to mimic realistic usage. Compare how long it takes
///         until no more memory can be allocated and how much memory has actually been requested at that point.
///
///     **Test Strategy:**
///
///         This is an operational and resource usage test that compares the functionality of the QNX heap manager against the safe memory resource.
///
///     ========= =========================================================== =============================================================
///     Test Step         Description                                                   Expected Result
///     ========= =========================================================== =============================================================
///         1      Create a safe_memory_resource with the same amount of
///                memory as is currently free on the heap
///         2      In a loop, generate random numbers in the range [16,1024]   A real-world scenario allocation profile is perfomed until
///                following a reciprocal distribution. Allocate that many     the first request fails
///                bytes using malloc until the allocation fails. Record
///                which sizes have been allocated and their total sum
///         3      Perform the previously recorded allocation profile on the   All allocations should be successful, since we expect the
///                safe memory resource. Check if any of those fails           safe resource to be more memory efficient
///         4      Continue allocating randomly sized blocks using the safe    The safe resource is able to use a significantly larger
///                resource until allocation fails. Continue recording the     amount of the memory than the heap manager
///                sum of successfully allocated block sizes
///     ========= =========================================================== =============================================================
///
/// @endverbatim
void fill_heap_randomly(RandGen* r, ara::core::pmr::safe_memory_resource* res) {
    std::cout << "# Allocate randomly sized blocks until heap is full, compare total requested memory" << std::endl;
    void* ptrs[max_nr_pointers] = {nullptr};
    std::size_t alloc_sizes[max_nr_pointers] = {0};

    size_t alloc_sum = 0UL;
    size_t i;
    for (i = 0; i < max_nr_pointers; i++) {
        auto sz = r->get_random_size_from_reciprocal_dist(16, 1024);
        auto ptr = malloc(sz);
        if (ptr != nullptr) {
            ptrs[i] = ptr;
            memset(ptrs[i], 0, sz);
            alloc_sizes[i] = sz;
            alloc_sum += sz;
        } else {
            alloc_sizes[i] = sz;  // Ensure that we also test the failing allocation on the safe resource
            break;
        }
    }

    for (size_t p = 0; p < max_nr_pointers; p++) {
        if (ptrs[p] != nullptr) {
            free(ptrs[p]);
            ptrs[p] = nullptr;
        }
    }

    size_t res_alloc_sum = 0UL;
    size_t k;
    for (k = 0; k < max_nr_pointers; k++) {
        auto sz = alloc_sizes[k];

        if (sz > 0 && res->probe_allocation(sz)) {
            ptrs[k] = res->allocate(sz);
            memset(ptrs[k], 0, sz);
            res_alloc_sum += sz;
        } else {
            break;
        }
    }

    while (k < max_nr_pointers) {
        auto sz = r->get_random_size_from_reciprocal_dist(16, 1024);
        if (res->probe_allocation(sz)) {
            ptrs[k] = res->allocate(sz);
            res_alloc_sum += sz;
            k++;
        } else {
            break;
        }
    }

    for (size_t p = 0; p < max_nr_pointers; p++) {
        if (ptrs[p] != nullptr) {
            res->deallocate(ptrs[p], alloc_sizes[p]);
            ptrs[p] = nullptr;
        }
    }

    std::cout << "\nAllocating blocks of random sizes between 16 and 1024\nHeap\t\t" << i << " blocks for total size "
              << alloc_sum << std::endl
              << "Safe res\t" << k << " blocks for total size " << res_alloc_sum << std::endl;

    if (res_alloc_sum > alloc_sum) {
        std::cout << "\nConclusion: Safe Memory Resource was able to allocate more blocks than heap manager!" << std::endl;
    }
}

int main() {
    std::cout << "Initialize stdout" << std::endl << std::endl;
    test_first_fit_algorithm();
    std::cout << std::endl;

    auto heap_size = free_size();
    std::cout << "Heap size: " << heap_size << std::endl << std::endl;
    ara::core::pmr::safe_memory_resource res(heap_size);

    // Prevent program from allocating more heap memory
    struct rlimit64 neww;
    neww.rlim_cur = _malloc_stats.m_heapsize;
    neww.rlim_max = _malloc_stats.m_heapsize;
    setrlimit64(RLIMIT_AS, &neww);

    RandGen r;
    max_nr_consecutive_allocations(&res);
    std::cout << std::endl;
    requested_vs_actual(&res);
    std::cout << std::endl;
    fill_heap_randomly(&r, &res);
}
