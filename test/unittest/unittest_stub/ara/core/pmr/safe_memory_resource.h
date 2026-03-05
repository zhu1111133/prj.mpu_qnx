//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2023-2025] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file safe_memory_resource.h
/// @brief Provides a memory_resource wrapper around the TLSF allocator.
// =================================================================================================

#ifndef ARA_CORE_PMR_SAFE_MEMORY_RESOURCE_H_
#define ARA_CORE_PMR_SAFE_MEMORY_RESOURCE_H_

#include <cstdint>
#include <cstdlib>

#include "ara/core/abort.h"
#include "ara/core/extension/mutex.h"
#include "ara/core/internal/MemoryOperations.h"
#include "ara/core/pmr/internal/new_delete_memory_resource.h"
#include "ara/core/pmr/internal/tlsf.h"
#include "ara/core/pmr/memory_resource.h"
#include "ara/core/vector.h"
// ara::core::map is included since it is a wrapper around std::map, which defines the tree_node type used in map_node_size()
#include "ara/core/map.h"

namespace ara {
namespace core {
namespace pmr {

namespace {

/// @brief Returns the size of the type if it is not void, and BLOCK_ALIGN otherwise
/// @tparam T
/// @return size of type or BLOCK_ALIGN
template <typename T, typename std::enable_if<!std::is_void<T>::value, int>::type* = nullptr>
// coverity[autosar_cpp14_a2_10_4_violation] SFINAE is used to ensure that only one of the two overloads is selected
constexpr std::size_t get_size() {
    return sizeof(T);
}

/// @brief Returns the size of the type if it is not void, and BLOCK_ALIGN otherwise
/// @tparam T
/// @return size of type or BLOCK_ALIGN
template <typename T, typename std::enable_if<std::is_void<T>::value, int>::type* = nullptr>
// coverity[autosar_cpp14_a2_10_4_violation] SFINAE is used to ensure that only one of the two overloads is selected
constexpr std::size_t get_size() {
    // The size of void is not defined by the C++ standard, but BLOCK_ALIGN is enough for the purpose of this function
    return ara::core::tlsf::internal::BLOCK_ALIGN;
}

/// @brief The constant ``promise_internal_overhead`` is determined by instantiating a ``Promise``
///        using the ``safe_memory_resource`` as allocator for types of different sizes. The constant
///        is then adjusted so that no unused memory remains in the ``safe_memory_resource`` instance.
///        The constant results from allocations of ``std::promise``, an extra shared-state and the
///        overhead that ``TLSF`` requires for each allocation and initial state.

/// @brief The constant ``callable_internal_overhead`` is determined by calling ``Future.then()`` API
///        using ``safe_memory_resource``as allocator with callables of different sizes. The constant
///        is adjusted so that no unused memory remains in the ``safe_memory_resource`` instance.
///        The constant results from allocations of ``ara::core::Promise``, an additional shared-state for
///        storing the callable and overhead that ``TLSF`` requires for each allocation and initial state.
#if defined(__x86_64__) && !defined(__QNX__)
constexpr std::size_t promise_internal_overhead{288UL};
constexpr std::size_t callable_internal_overhead{176UL};
#elif defined(__aarch64__) && !defined(__QNX__)
constexpr std::size_t promise_internal_overhead{304UL};
constexpr std::size_t callable_internal_overhead{184UL};
#elif defined(__QNX__)
// The constants are estimated to be the same for both x86 and aarch64 variants on QNX
constexpr std::size_t promise_internal_overhead{208UL};
constexpr std::size_t callable_internal_overhead{144UL};
#else
static_assert(
    false,
    "ara::core::pmr::promise_internal_overhead/callable_internal_overhead - constants being compiled for an unsupported target platform!");
#endif

}  // namespace

/// @brief This function should be used when calling ``ara::core::pmr::safe_memory_resource::probe_allocation`` to check whether
///        there is enough free memory to allocate another promise instance. Returns the
///        storage required by one ``ara::core::Promise`` instance if
///        ``ara::core::pmr::safe_memory_resource`` is being used as allocator
///
/// @warning Only use this function in combination with ``ara::core::pmr::safe_memory_resource::probe_allocation``
///
/// @tparam Type  the type of the Promise value element
///
/// @returns the memory required to allocate one ara::core::Promise instance
template <typename Type>
constexpr std::size_t get_size_of_promise_instance() {
    return get_size<Type>() + promise_internal_overhead - ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
}

/// @brief Returns the storage required by N instances of ``ara::core::Promise`` if
///        ``ara::core::pmr::safe_memory_resource`` is being used as allocator
///
/// @tparam Type  the type of the Promise value element
/// @tparam N     the number of elements
///
/// @note Do not use this function to calculate size required for one instance
///
/// @returns the total required memory/storage in bytes
template <typename Type, std::size_t N = 1UL>
constexpr std::size_t get_storage_requirement_of_promise() {
    constexpr std::size_t element_size = get_size<Type>() + promise_internal_overhead;
    constexpr std::size_t elements = N;

    static_assert(
        (element_size * elements) < (std::numeric_limits<std::size_t>::max() - ara::core::tlsf::internal::BLOCK_ALIGN),
        "Size of the type is too large");

    // round_up_size is required because tlsf::malloc returns pointers to memory areas
    // whose sizes are integral multiples of ara::core::tlsf::internal::BLOCK_ALIGN.
    std::size_t cap = ara::core::tlsf::internal::round_up_size(element_size);

    // All possible ranges of memory block sizes are enumerated
    // Block sizes on the boundary of a range need to be treated separately
    // The ranges have the following spacing:
    std::size_t spacing = (1UL << ara::core::tlsf::internal::generic_fls(cap)) / ara::core::tlsf::internal::MAX_SLI;

    // spacing - (cap % spacing) is added to cap so that the next bigger range is used
    if (cap % spacing != 0UL) {
        // round up the capacity to next multiple of spacing
        cap += spacing - (cap % spacing);
    }

    // Plus ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE for the stop block
    return cap * elements + ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
}

/// @brief This function should be used when calling ``ara::core::pmr::safe_memory_resource::probe_allocation`` to check whether
///        there is enough free memory to allocate another callable instance. Returns the
///        storage required by one ``ara::core::Future::then(const Alloc& alloc, F&& func)`` instance if
///        ``ara::core::pmr::safe_memory_resource`` is being used as allocator
///
/// @warning Only use this function in combination with ``ara::core::pmr::safe_memory_resource::probe_allocation``
///
/// @tparam Type the type of the callable which will be passed to ``then``
/// @return the memory required to allocate one ``ara::core::Future::then(const Alloc& alloc, F&& func)`` instance
template <typename Type>
constexpr std::size_t get_size_of_callable_instance() {
    std::size_t sz = sizeof(Type);
#ifdef __QNX__
    if (sz == 1UL) {
        sz = 0UL;
    }
#endif
    std::size_t cap = sz + callable_internal_overhead - ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
    cap = ara::core::tlsf::internal::round_up_size(cap);
    std::size_t spacing = (1UL << ara::core::tlsf::internal::generic_fls(cap)) / ara::core::tlsf::internal::MAX_SLI;
    if (cap % spacing != 0UL) {
        cap += spacing - (cap % spacing);
    }

    return cap + promise_internal_overhead;
}

/// @brief Returns the storage required by ``ara::core::Future::then(const Alloc& alloc, F&& func)``
///        for N instances of func if ``ara::core::pmr::safe_memory_resource`` is being used as the allocator
///
/// @tparam Type  the type of the value element contained the returned Future
///
/// @note This function can return values which are slightly too small if the callable is very large
///       (approximately 1kb). In such a case, consider using a callable which captures fewer variables
///       by value or manually add the number of bytes required to make it work again. This is due to the
///       way the TLSF algorithm works and will be fixed by WI #71053.
///
/// @returns the total required memory/storage in bytes
template <typename Type, std::size_t N = 1UL>
constexpr std::size_t get_storage_requirement_of_callable() {
    // TODO Fix this function to take into account that when calling then(), multiple allocations
    // with separate rounding steps occur. See WI #71053
    constexpr std::size_t element_size =
        get_size_of_callable_instance<Type>() + ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;

    static_assert(
        (element_size * N) < (std::numeric_limits<std::size_t>::max() - ara::core::tlsf::internal::BLOCK_ALIGN),
        "Size of the type is too large");

    return element_size * N + ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
}

/// @brief Returns the size of a map node
/// @tparam Key  key type
/// @tparam Type  mapped type
/// @return size of a map node
template <typename Key, typename Type>
constexpr std::size_t map_node_size() {
#if defined(__QNX__)
    return sizeof(std::__tree_node<std::pair<const Key, Type>, void*>);
#else  // gcc is assumed here
    return sizeof(std::_Rb_tree_node<std::pair<const Key, Type>>);
#endif
}

/// @brief calculates the required storage capacity of Map in bytes
/// @tparam Key  key type
/// @tparam Type  mapped type
/// @param elements number of elements to be inserted into the Map
/// @return required storage in bytes, or SIZE_MAX if the required number of bytes would exceed that
template <typename Key, typename Type>
std::size_t calculate_map_capacity_in_bytes(const std::size_t elements) {
    std::size_t cap = 0UL;

    // round_up_size is required because tlsf::malloc returns
    // pointers to memory areas whose sizes are integral multiples of ara::core::tlsf::internal::BLOCK_ALIGN.
    std::size_t element_size{ara::core::tlsf::internal::round_up_size(map_node_size<Key, Type>())};

    // overhead of ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE
    element_size += ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;

    if (std::numeric_limits<std::size_t>::max() / element_size <
        ara::core::tlsf::internal::round_up_size(elements) + ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE) {
        return std::numeric_limits<std::size_t>::max();
    }

    cap = elements * element_size;

    // an additional ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE needs to be considered to
    // mark the end of the memory pool
    return ara::core::tlsf::internal::round_up_size(cap) + ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
}

/// @brief calculates the required storage capacity of Vector in bytes
/// @attention ara::core::Vector::reserve has to be called before inserting
///            the first element
/// @tparam Type
/// @param elements number of elements to be inserted into the Vector
/// @return required storage in bytes, or SIZE_MAX if the required number of bytes would exceed that
template <typename Type>
std::size_t calculate_vector_capacity_in_bytes(const std::size_t elements) {
    std::size_t element_size = sizeof(Type);

    if (elements > std::numeric_limits<std::size_t>::max() / element_size) {
        return std::numeric_limits<std::size_t>::max();
    }

    // round_up_size is required because tlsf::malloc returns
    // pointers to memory areas whose sizes are integral multiples of ara::core::tlsf::internal::BLOCK_ALIGN.
    std::size_t cap = ara::core::tlsf::internal::round_up_size(elements * element_size);

    if (cap < ara::core::tlsf::internal::SMALLEST_BLOCK_SIZE) {
        cap = ara::core::tlsf::internal::SMALLEST_BLOCK_SIZE;
    }

    // All possible ranges of memory block sizes are enumerated.
    // Block sizes on the boundary of a range need to be treated separately.
    // The ranges have a spacing of:
    std::size_t spacing = (1UL << ara::core::tlsf::internal::generic_fls(cap)) / ara::core::tlsf::internal::MAX_SLI;

    // spacing - (cap % spacing) is added to cap so that the next bigger range is used
    if (cap % spacing != 0UL) {
        // round up the capacity to next mulitble of spacing
        cap += spacing - (cap % spacing);
    }

    // each memory block returned by tslf::malloc has the additional
    // overhead of ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE
    // an additional ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE needs to be considered to
    // mark the end of the memory pool
    return cap + 2U * ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
}

/// @brief Calculates the number of bytes that will not be needed when using
///        ``calculate_vector_capacity_in_bytes()`` to calculate the capacity needed
///        for nested vectors
/// @param elements Total number of vectors in the inner layer
/// @return Amount of overhead that has to be subtracted from the total capacity
constexpr std::size_t calculate_vector_surplus(const std::size_t elements) {
    if (elements == 0UL) {
        return 0UL;
    }
    return (elements - 1UL) * ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
}

/// @brief Calculates the number of bytes that will actually be allocated by the safe memory resource
/// @warning Use only for single allocations!
/// @param bytes number of bytes that will be requested for 1 allocation
/// @return number of bytes that will be actually allocated
constexpr std::size_t calculate_memory_for_allocation(std::size_t bytes) {
    if (bytes < ara::core::tlsf::internal::SMALLEST_BLOCK_SIZE) {
        return ara::core::tlsf::internal::SMALLEST_BLOCK_SIZE + ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
    }
    std::size_t cap = ara::core::tlsf::internal::round_up_size(bytes);

    std::size_t spacing = (1UL << ara::core::tlsf::internal::generic_fls(cap)) / ara::core::tlsf::internal::MAX_SLI;

    if (cap > ara::core::tlsf::internal::SMALL_BLOCK_SIZE && cap % spacing != 0UL) {
        cap += spacing - (cap % spacing);
    }

    return cap + ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
}

/// @brief Calculates the required pool size for the safe memory resource given a list of sizes
/// @note  Intended to be used for multiple allocations!
/// @param sizes list of sizes in bytes of multiple allocations
/// @return required pool size in bytes
template <typename Container = std::initializer_list<std::size_t>>
constexpr std::size_t get_required_pool_size(const Container& sizes) {
    std::size_t required_size = 0UL;
    for (const auto& size : sizes) {
        required_size += calculate_memory_for_allocation(size);
    }
    return required_size + ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
}

/// @brief safe_memory_resource inherits from the base memory_resource class
///        and uses the TLSF algorithm for allocation and deallocation
///
/// @attention Not thread-safe!
class safe_memory_resource final : public memory_resource {
   public:
    safe_memory_resource() = delete;
    safe_memory_resource(const safe_memory_resource&) = delete;
    safe_memory_resource& operator=(const safe_memory_resource&) = delete;
    safe_memory_resource(safe_memory_resource&& other) = delete;
    safe_memory_resource& operator=(safe_memory_resource&&) = delete;
    ~safe_memory_resource() override {
        if (mem_ != nullptr) {
            ara::core::internal::MemoryDeallocate(mem_);
        }
    }

    /// @brief Initializes the TLSF control structure using memory_ptr
    /// @note The memory pointed to by memory_ptr is not freed.
    /// @param memory_ptr Pointer to the memory area to be used
    /// @param memory_size Size of the memory area
    safe_memory_resource(void* memory_ptr, std::size_t memory_size) : memory_resource{}, mem_size_{memory_size} {
        if (memory_ptr == nullptr) {
            Abort("[core-types][pmr::safe_memory_resource<T>][FATAL] Constructor - nullptr passed");
        }
        // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "Casting void* to uintptr_t is well-defined", true)
        if (reinterpret_cast<std::uintptr_t>(memory_ptr) % ara::core::tlsf::internal::BLOCK_ALIGN != 0UL) {
            Abort(
                "[core-types][pmr::safe_memory_resource<T>][FATAL] Constructor - Passed pointer to memory is improperly aligned");
        }
        ctrl_.initialize_memory(memory_ptr, memory_size);
    }

    /// @brief Allocates memory and initializes the TLSF control structure
    /// @note MemoryAllocate is used to allocate additional memory to the process. Destruction releases
    ///       the memory.
    /// @param memory_size Size of the memory area to be allocated
    explicit safe_memory_resource(std::size_t memory_size) : memory_resource{}, mem_size_{memory_size} {
        if (memory_size >= (std::numeric_limits<std::size_t>::max() - ara::core::tlsf::internal::BLOCK_ALIGN)) {
            Abort("[core-types][pmr::safe_memory_resource<T>][FATAL] Constructor - Memory size is too large");
        }

        std::size_t rounded_size{ara::core::tlsf::internal::round_up_size(memory_size)};
        mem_ = ara::core::internal::MemoryAllocate(rounded_size);
        if (mem_ == nullptr) {
            Abort(
                "[core-types][pmr::safe_memory_resource<T>][FATAL] Constructor - failed to allocate requested memory size");
        }

        ctrl_.initialize_memory(mem_, rounded_size);
    }

    /// @brief  Returns the amount of unused memory available for allocation in bytes
    /// @return unused memory in bytes
    std::size_t unused_memory() const {
        return mem_size_ - mem_in_use_ - ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
    }

    /// @brief Returns the amount of used memory in bytes
    /// @return used memory in bytes
    std::size_t memory_in_use() const {
        return mem_in_use_;
    }

    /// @brief Tests whether the allocation will be successful or not
    /// @param size bytes to allocate
    /// @return true if the allocation will be successful, otherwise false
    bool probe_allocation(std::size_t size) const {
        if (size >= (std::numeric_limits<std::size_t>::max() - ara::core::tlsf::internal::BLOCK_ALIGN)) {
            return false;
        }

        size = size < ara::core::tlsf::internal::SMALLEST_BLOCK_SIZE ? ara::core::tlsf::internal::SMALLEST_BLOCK_SIZE
                                                                     : ara::core::tlsf::internal::round_up_size(size);

        std::size_t fl{0UL};
        std::size_t sl{0UL};
        ara::core::tlsf::internal::mapping_search(size, fl, sl);
        ara::core::tlsf::internal::Block* blk{ctrl_.find_suitable_block(fl, sl)};
        if (blk == nullptr) {
            return false;
        }
        return true;
    }

    /// @brief checks if the managed memory has been corrupted
    /// @return false if the memory is corrupted, otherwise true
    bool check_integrity() const {
        return ctrl_.all_memory_blocks_intact();
    }

   private:
    /// @brief Allocates memory of the specified size.
    ///
    /// This function is called to allocate memory of the specified size.
    ///
    /// @param[in]  bytes  The number of bytes to allocate.
    /// @param[in]  alignment  not used
    /// @return A pointer to the allocated memory
    void* do_allocate(std::size_t bytes, std::size_t alignment) noexcept override {
        (void)alignment;
        // coverity[autosar_cpp14_a15_5_2_violation] expected behavior
        void* ptr{ara::core::tlsf::malloc(bytes, ctrl_)};

        ara::core::tlsf::internal::Block* blk{static_cast<ara::core::tlsf::internal::Block*>(
            static_cast<void*>(static_cast<std::uint8_t*>(ptr) - ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE))};
        std::size_t mem_alloc{blk->get_size() + ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE};
        mem_in_use_ += mem_alloc;
        return ptr;
    }

    /// @brief Deallocates the previously allocated memory.
    ///
    /// This function is called to deallocate the previously allocated memory.
    ///
    /// @param[in]  p  A pointer to the memory to deallocate.
    /// @param[in]  bytes  not used
    /// @param[in]  alignment  not used
    void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) noexcept override {
        (void)bytes;
        (void)alignment;

        ara::core::tlsf::internal::Block* blk{static_cast<ara::core::tlsf::internal::Block*>(
            static_cast<void*>(static_cast<std::uint8_t*>(p) - ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE))};
        std::size_t mem_dealloc{blk->get_size() + ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE};
        mem_in_use_ -= mem_dealloc;
        // coverity[autosar_cpp14_a15_5_2_violation] expected behavior
        ara::core::tlsf::free(p, ctrl_);
    }

    /// @brief Compares whether this memory resource is equal to another.
    ///
    /// This function is called to compare whether this memory resource is equal to another.
    ///
    /// @param[in]  other  The other memory resource to compare to.
    /// @return true if the memory resources are equal, false otherwise.
    bool do_is_equal(const memory_resource& other) const noexcept override {
        return this == &other;
    }
    void* mem_{nullptr};
    std::size_t mem_size_;
    std::size_t mem_in_use_{0UL};
    ara::core::tlsf::Control ctrl_{};
};

/// @brief A thread safe global memory pool using TLSF
/// @tparam Tag  Tag type for the specific function cluster
/// @note The memory pool is to be initialized by the
///       individual FC initialization function
/// @attention GlobalSafeMemoryPool has static storage duration
///            and internal linkage. A pool instance is visible
///            within the same translation unit only.
template <typename Tag>
class GlobalSafeMemoryPool {
   public:
    /// @brief Getter to the instance of GlobalSafeMemoryPool<FCTag>.
    ///        The instance is created on first call (lazy initialization).
    /// @return reference to created instance
    /// @note Hint for usage:
    ///       using G_MP_<Tag> = your::namespace::GlobalSafeMemoryPool<<Tag>>;
    ///       G_MP_<Tag>::get().function();
    static GlobalSafeMemoryPool& get() {
        static GlobalSafeMemoryPool instance{};
        return instance;
    }

    /// @brief Hands out storage from the memory pool
    /// @param size Number of bytes to be allocated
    /// @return pointer to memory area
    void* allocate(std::size_t size) {
        const std::lock_guard<extension::Mutex> guard(lock_);  // TODO: make compile-time switchable
        if (is_initialized_) {
            return res_ptr_->allocate(size);
        } else {
            Abort(
                "[core-types][pmr::GlobalSafeMemoryPool<T>][FATAL] allocate() - MemoryPool is not initialized, call initialize() first!");
        }
    }

    /// @brief Hands back storage to the memory pool
    /// @param ptr Memory to be deallocated
    void deallocate(void* ptr) {
        const std::lock_guard<extension::Mutex> guard(lock_);  // TODO: make compile-time switchable
        if (is_initialized_) {
            // The safe_memory_resource does not use the size argument in the deallocate function, but it is required
            // by the memory_resource interface
            res_ptr_->deallocate(ptr, 0UL);
        } else {
            Abort("[core-types][pmr::GlobalSafeMemoryPool<T>][FATAL] deallocate() - MemoryPool was never initialized");
        }
    }

    /// @brief Sets up the TLSF control structure and
    /// allocates memory space using MemoryAllocate
    /// @param capacity Size of the managed memory in bytes
    void initialize(std::size_t capacity) {
        const std::lock_guard<extension::Mutex> guard(lock_);  // TODO: make compile-time switchable
        if (!is_initialized_) {
            res_ptr_ = new (static_cast<void*>(std::addressof(safe_res_))) safe_memory_resource(capacity);
            is_initialized_ = true;
            mem_size_ = capacity;
        } else if (mem_size_ != capacity) {
            Abort(
                "[core-types][pmr::GlobalSafeMemoryPool<T>][FATAL] initialize() - MemoryPool has already been initialized with a different capacity");
        } else {
            std::fprintf(stderr,
                         "[core-types][GlobalSafeMemoryPool][WARN] initialize(): Pool has already been initialized\n");
            return;
        }
    }

    /// @brief Invalidates the control structure
    /// and deallocates the memory space
    void deinitialize() {
        const std::lock_guard<extension::Mutex> guard(lock_);  // TODO: make compile-time switchable
        if (is_initialized_) {
            res_ptr_->~safe_memory_resource();
            is_initialized_ = false;
            mem_size_ = 0UL;
        } else {
            std::fprintf(stderr, "[core-types][GlobalSafeMemoryPool][WARN] deinitialize(): Pool is not initialized\n");
        }
    }
    /// @brief  Returns the amount of unused memory available for allocation in bytes
    /// @return unused memory in bytes
    std::size_t unused_memory() const {
        const std::lock_guard<extension::Mutex> guard(lock_);  // TODO: make compile-time switchable
        return res_ptr_->unused_memory();
    }

    /// @brief Returns the amount of used memory in bytes
    /// @return used memory in bytes
    std::size_t memory_in_use() const {
        const std::lock_guard<extension::Mutex> guard(lock_);  // TODO: make compile-time switchable
        return res_ptr_->memory_in_use();
    }

    /// @brief Tests whether the allocation will be successful or not
    /// @param size bytes to allocate
    /// @return true if the allocation will be successful, otherwise false
    bool probe_allocation(std::size_t size) {
        const std::lock_guard<extension::Mutex> guard(lock_);  // TODO: make compile-time switchable
        return res_ptr_->probe_allocation(size);
    }

    /// @brief checks if the managed memory has been corrupted
    /// @return false if the memory is corrupted, otherwise true
    bool check_integrity() {
        const std::lock_guard<extension::Mutex> guard(lock_);  // TODO: make compile-time switchable
        return res_ptr_->check_integrity();
    }

    bool is_initialized() const {
        const std::lock_guard<extension::Mutex> guard(lock_);  // TODO: make compile-time switchable
        return is_initialized_;
    }

    memory_resource* get_memory_resource() {
        return global_safe_memory_resource::get();
    }

    GlobalSafeMemoryPool(const GlobalSafeMemoryPool&) = delete;
    GlobalSafeMemoryPool(GlobalSafeMemoryPool&&) = delete;

    GlobalSafeMemoryPool& operator=(const GlobalSafeMemoryPool&) = delete;
    GlobalSafeMemoryPool& operator=(GlobalSafeMemoryPool&&) = delete;

   private:
    class global_safe_memory_resource final : public memory_resource {
       public:
        static global_safe_memory_resource* get() {
            static global_safe_memory_resource instance{};
            return &instance;
        }

       private:
        void* do_allocate(std::size_t bytes, std::size_t alignment) noexcept override {
            (void)alignment;
            return GlobalSafeMemoryPool<Tag>::get().allocate(bytes);
        }

        void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) noexcept override {
            (void)bytes;
            (void)alignment;
            GlobalSafeMemoryPool<Tag>::get().deallocate(p);
        }

        bool do_is_equal(const memory_resource& other) const noexcept override {
            return typeid(*this) == typeid(other);
        }
    };

    GlobalSafeMemoryPool() = default;

    ~GlobalSafeMemoryPool() {
        // This destructor is thread safe because an instance can only be created as static object via the get() method
        //
        // Note: from  [basic.start.term] p1, C++ - Standard
        // "If the completion of the constructor or dynamic initialization of an object with static storage duration is
        // sequenced before that of another, the completion of the destructor of the second is sequenced
        // before the initiation of the destructor of the first. [ Note: This definition permits concurrent destruction. —end note ]
        // If an object is initialized statically, the object is destroyed in the same order as if the object was dynamically initialized."
        //
        if (is_initialized_) {
            std::fprintf(
                stderr,
                "[core-types][~GlobalSafeMemoryPool][WARN]: deinitialize has not been called before termination of the program\n");
            // the safe_memory_resource object was created with emplace new
            // the dtor has to be called explicitly
            res_ptr_->~safe_memory_resource();
        }
    }

    alignas(alignof(std::max_align_t)) std::uint8_t safe_res_[sizeof(safe_memory_resource)]{};
    safe_memory_resource* res_ptr_{nullptr};
    mutable extension::Mutex lock_{};
    bool is_initialized_{false};
    std::size_t mem_size_{0UL};
};

/// @brief A thread safe wrapper around the safe_memory_resource. Access to the TLSF
///        control structure is protected by a custom mutex type which prevents priority
///        inversion.
class thread_safe_memory_resource final : public memory_resource {
   public:
    thread_safe_memory_resource() = delete;
    thread_safe_memory_resource(const thread_safe_memory_resource&) = delete;
    thread_safe_memory_resource& operator=(const thread_safe_memory_resource&) = delete;
    thread_safe_memory_resource(thread_safe_memory_resource&& other) = delete;
    thread_safe_memory_resource& operator=(thread_safe_memory_resource&&) = delete;
    ~thread_safe_memory_resource() override = default;

    /// @brief Initializes the TLSF control structure using memory_ptr
    /// @note The memory pointed to by memory_ptr is not freed.
    /// @param memory_ptr Pointer to the memory area to be used
    /// @param memory_size Size of the memory area
    thread_safe_memory_resource(void* memory_ptr, std::size_t memory_size)
        : memory_resource{}, encapsulated_resource_{memory_ptr, memory_size}, mutex_{} {
    }

    /// @brief Allocates memory and initializes the TLSF control structure
    /// @note MemoryAllocate is used to allocate additional memory to the process. Destruction releases
    ///       the memory.
    /// @param memory_size Size of the memory area to be allocated
    explicit thread_safe_memory_resource(std::size_t capacity)
        : memory_resource{}, encapsulated_resource_{capacity}, mutex_{} {
    }

    /// @brief Returns the amount of unused memory available for allocation in bytes
    /// @return unused memory in bytes
    std::size_t unused_memory() const {
        // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs.
        const std::lock_guard<extension::Mutex> guard{mutex_};
        return encapsulated_resource_.unused_memory();
    }

    /// @brief Returns the amount of used memory in bytes
    /// @return used memory in bytes
    std::size_t memory_in_use() const {
        // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs.
        const std::lock_guard<extension::Mutex> guard{mutex_};
        return encapsulated_resource_.memory_in_use();
    }

    /// @brief Tests whether the allocation will be successful or not
    /// @param size bytes to allocate
    /// @return true if the allocation will be successful, otherwise false
    bool probe_allocation(std::size_t size) const {
        // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs.
        const std::lock_guard<extension::Mutex> guard{mutex_};
        return encapsulated_resource_.probe_allocation(size);
    }

    /// @brief checks if the managed memory has been corrupted
    /// @return false if the memory is corrupted, otherwise true
    bool check_integrity() const {
        // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs.
        const std::lock_guard<extension::Mutex> guard{mutex_};
        return encapsulated_resource_.check_integrity();
    }

   private:
    void* do_allocate(std::size_t bytes, std::size_t alignment) noexcept override {
        // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs.
        const std::lock_guard<extension::Mutex> guard{mutex_};
        return encapsulated_resource_.allocate(bytes, alignment);
    }

    void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) noexcept override {
        // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs.
        const std::lock_guard<extension::Mutex> guard{mutex_};
        encapsulated_resource_.deallocate(p, bytes, alignment);
    }

    bool do_is_equal(const memory_resource& other) const noexcept override {
        return this == &other;
    }

    safe_memory_resource encapsulated_resource_;
    mutable extension::Mutex mutex_;
};

}  // namespace pmr
}  // namespace core
}  // namespace ara
#endif
