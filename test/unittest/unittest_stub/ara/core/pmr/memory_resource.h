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

/// @file memory_resource.h
/// @brief Provides a standardized interface for custom memory allocation.
// =============================================================================================

#ifndef ARA_CORE_PMR_MEMORY_RESOURCE_H_
#define ARA_CORE_PMR_MEMORY_RESOURCE_H_

#include <cstddef>
#include <limits>
#include <memory>
#include <mutex>
#include <type_traits>

#include "ara/core/abort.h"
#include "ara/core/extension/mutex.h"

namespace ara {
namespace core {
namespace pmr {

/// @brief The class memory_resource is an abstract that encapsulate memory resources.
///
/// It provides an interface for allocating and deallocating memory, as well as comparing two memory resources for equality.
/// Custom memory allocators can be implemented by deriving from this class and overriding its virtual member functions.
class memory_resource {
   public:
    /// @brief Default constructor.
    memory_resource() = default;

    /// @brief Destructor.
    virtual ~memory_resource() = default;

    /// @brief Allocate memory.
    ///
    /// @param[in] bytes  The number of bytes to allocate.
    /// @param[in] alignment  The alignment of the allocated memory.
    /// @return A pointer to the allocated memory, or nullptr if the allocation fails.
    void* allocate(std::size_t bytes, std::size_t alignment = alignof(std::max_align_t)) {
        return do_allocate(bytes, alignment);
    }

    /// @brief Deallocate memory.
    ///
    /// @param[in] p  A pointer to the memory to deallocate.
    /// @param[in] bytes  The number of bytes to deallocate.
    /// @param[in] alignment  The alignment of the memory to deallocate.
    void deallocate(void* p, std::size_t bytes, std::size_t alignment = alignof(std::max_align_t)) {
        return do_deallocate(p, bytes, alignment);
    }

    /// @brief Check whether two memory resources are equal.
    ///
    /// @param[in] other  The memory resource to compare to.
    /// @return True if the two memory resources are equal, false otherwise.
    bool is_equal(const memory_resource& other) const noexcept {
        return do_is_equal(other);
    }

   protected:
    /// @brief Copy constructor.
    ///
    /// @param[in] other  The memory resource to be copied.
    memory_resource(const memory_resource&) = default;

    /// @brief Move constructor
    ///
    /// @param[in] other  The memory resource to be copied.
    memory_resource(memory_resource&&) = default;

    /// @brief Copy assignment operator.
    ///
    /// @param[in] other  The memory resource to be copied.
    /// @return A reference to this memory resource.
    memory_resource& operator=(const memory_resource&) = default;

    /// @brief Move assignment operator
    ///
    /// @param[in] other  The memory resource to be moved.
    /// @return A reference to this memory resource.
    memory_resource& operator=(memory_resource&&) = default;

   private:
    /// @brief Allocate memory.
    /// @attention The implementer of this function guarantees
    ///            that ara::core::Abort is called in case of an
    ///            exception. A failed allocation attempt is
    ///            considered to be an exception.
    ///            See [SWS_CORE_00023][SWS_CORE_00040]
    ///
    /// @param[in] bytes  The number of bytes to allocate.
    /// @param[in] alignment  The alignment of the allocated memory.
    /// @return A pointer to the allocated memory.
    virtual void* do_allocate(std::size_t bytes, std::size_t alignment) noexcept = 0;

    /// @brief Deallocate memory.
    /// @attention The implementer of this function guarantees
    ///            that ara::core::Abort is called in case of an
    ///            exception. A failed de-allocation attempt is
    ///            considered to be an exception.
    ///            See [SWS_CORE_00023][SWS_CORE_00040]
    ///
    /// @param[in] p  A pointer to the memory to deallocate.
    /// @param[in] bytes  The number of bytes to deallocate.
    /// @param[in] alignment  The alignment of the memory to deallocate.
    virtual void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) noexcept = 0;

    /// @brief Check whether two memory resources are equal.
    /// @note For most classes derived from memory_resource, do_is_equal
    ///       will return exactly this == &other. I.e. most memory
    ///       resources are only the same if they are the same object.
    /// @param[in] other  The memory resource to compare to.
    /// @return True if the two memory resources are equal, false otherwise.
    virtual bool do_is_equal(const memory_resource& other) const noexcept = 0;
};

namespace internal {

/// @brief The class DefaultMemoryResourceStorage is an internal helper class for managing global state of the default memory resource
///
/// It is implemented as a singleton and provides a mutex and resource pointer for protected access to the default memory resource
class DefaultMemoryResourceStorage final {
   public:
    DefaultMemoryResourceStorage(const DefaultMemoryResourceStorage&) = delete;
    DefaultMemoryResourceStorage(DefaultMemoryResourceStorage&&) = delete;
    DefaultMemoryResourceStorage& operator=(const DefaultMemoryResourceStorage&) = delete;
    DefaultMemoryResourceStorage& operator=(DefaultMemoryResourceStorage&&) = delete;

    static DefaultMemoryResourceStorage& GetInstance();
    memory_resource* GetResource();
    void DestroyResource();

    template <class T, class... Args, std::enable_if_t<std::is_base_of<memory_resource, T>::value, bool> = true>
    void CreateDefaultMemoryResource(Args&&... args) noexcept(std::is_nothrow_constructible<T, Args...>::value) {
        std::lock_guard<extension::Mutex> guard(mutex_);
        resource_.reset(new T(std::forward<Args>(args)...));
    }

   private:
    DefaultMemoryResourceStorage() : mutex_{}, resource_{} {
    }
    ~DefaultMemoryResourceStorage() = default;

    extension::Mutex mutex_;
    std::unique_ptr<memory_resource> resource_;
};

}  // namespace internal

/// @brief Compare two memory resources for equality.
///
/// @param[in] a  The first memory resource to compare.
/// @param[in] b  The second memory resource to compare.
/// @return True if the two memory resources are equal, false otherwise.
inline bool operator==(const memory_resource& a, const memory_resource& b) noexcept {
    return (&a == &b) || a.is_equal(b);
}

/// @brief Compare two memory resources for inequality.
///
/// @param[in] a  The first memory resource to compare.
/// @param[in] b  The second memory resource to compare.
/// @return True if the two memory resources are not equal, false otherwise.
inline bool operator!=(const memory_resource& a, const memory_resource& b) noexcept {
    return !(a == b);
}

///  @brief Returns a pointer to a memory resource that uses the global non-throwing operator new and delete.
///
///  The returned memory resource is a static storage duration object derived from ara::core::pmr::memory_resource.
///  It allocates memory using ::operator new and deallocates memory using ::operator delete.
///  The is_equal() function of the returned resource returns true only if compared with the same resource pointer.
///
///  @return A pointer to a memory_resource that uses the global operator new and delete.
///
///  @note The same value is returned every time this function is called.
memory_resource* get_new_delete_resource() noexcept;

/// @brief Returns a pointer to a memory resource that always returns nullptr when memory is allocated.
///
/// The returned memory resource is a static storage duration object derived from ara::core::pmr::memory_resource.
/// It always returns nullptr when memory is allocated and ignores deallocation requests.
/// The is_equal() function of the returned resource returns true only if compared with the same resource pointer.
///
/// @return A pointer to a memory resource that always returns nullptr when memory is allocated.
///
/// @note The same value is returned every time this function is called.
memory_resource* get_null_memory_resource() noexcept;

/// @brief Gets the default memory resource pointer.
///
/// The default memory resource pointer is used by certain facilities when an explicit memory resource is not supplied.
/// The initial default memory resource pointer is the return value of ara::core::::pmr::get_new_delete_resource.
///
/// @return The value of the default memory resource pointer.
memory_resource* get_default_resource() noexcept;

/// @brief Creates the process's global default memory resource
/// @attention This function shall be called before any usage of pmr.
///            Non-compliance can lead to misplaced deallocations,
///            abnormal process termination or segmentation faults.
///            Can be called multiple times, previously created
///            default memory resource is destroyed.
///            This function shall be called before “kRunning” is reported
///            to Execution management.
///
/// @tparam T   type of memory resource
/// @tparam ...Args type of arguments
/// @param[in]  ...args arguments
template <class T, class... Args, std::enable_if_t<std::is_base_of<memory_resource, T>::value, bool> = true>
void create_default_memory_resource(Args&&... args) noexcept(std::is_nothrow_constructible<T, Args...>::value) {
    internal::DefaultMemoryResourceStorage::GetInstance().CreateDefaultMemoryResource<T>(std::forward<Args>(args)...);
}

/// @brief Destroys the default memory resource
/// @attention The user must ensure that the all the memory
///            allocated with the default_memory_resource is
///            released before this function can be called safely.
///            Non-compliance can lead to memory leaks,
///            abnormal process termination or segmentation faults.
/// @note After this function is called get_default_resource returns
///       the pointer to new delete resource.
void destroy_default_memory_resource() noexcept;

/// @brief Allocator which exhibits different allocation behavior depending
///        upon the ara::core::pmr::memory_resource from which it is constructed.
///        All specializations of polymorphic_allocator have to meet the
///        Allocator completeness requirements.
///
/// @attention construct method overloads for std::pair do not exist in his implementation of polymorphic_allocator.
///
/// @tparam T
template <class T>
class polymorphic_allocator {
   public:
    using value_type = T;

    /// @brief The global default memory resource is used as the underlying memory resource.
    polymorphic_allocator() noexcept : memory_rsrc_(get_default_resource()) {
    }

    /// @brief Copy constructor
    /// @param[in]  other  polymorphic_allocator
    polymorphic_allocator(const polymorphic_allocator&) = default;

    /// @brief Move constructor
    /// @param[in]  other  polymorphic_allocator
    polymorphic_allocator(polymorphic_allocator&&) = default;

    /// @brief Copy assignment operator is deleted
    /// @param[in]  other
    /// @return polymorphic_allocator&
    polymorphic_allocator& operator=(const polymorphic_allocator&) = delete;

    /// @brief move assignment operator
    /// @param[in]  other
    /// @return polymorphic_allocator&
    polymorphic_allocator& operator=(polymorphic_allocator&&) = default;

    /// @brief destructor
    virtual ~polymorphic_allocator() = default;

    /// @brief Construction using other.resource() as the underlying memory resource.
    /// @tparam U
    /// @param[in]  other  polymorphic_allocator
    template <class U>
    // RULECHECKER_comment(1, 1, check_non_explicit_non_fundamental_constructor, "This constructor relies on implicit conversion", true)
    polymorphic_allocator(const polymorphic_allocator<U>& other) noexcept : memory_rsrc_(other.resource()) {
    }

    /// @brief Construction using r as the underlying memory resource.
    /// @param[in]  r memory resource
        // RULECHECKER_comment(1, 1, check_non_explicit_non_fundamental_constructor, "This constructor relies on implicit conversion", true)
    polymorphic_allocator(memory_resource* r) : memory_rsrc_(r) {
        if (r == nullptr) {
            Abort("[core-types][pmr::polymorphic_allocator<T>][FATAL] Constructor - Invalid memory resource passed");
        }
    }

    /// @brief Uses the underlying memory resource to allocate storage for
    /// n objects of type T
    /// @param[in]  n the number of objects storage is allocated for
    /// @attention terminates the program if n > (std::numeric_limits<std::size_t>::max() / sizeof(value_type))
    /// @return pointer to the allocated storage
    value_type* allocate(std::size_t n) const {
        if (n > (std::numeric_limits<std::size_t>::max() / sizeof(value_type))) {
            Abort(
                "[core-types][pmr::polymorphic_allocator<T>][FATAL] allocate() - Requested memory exceeds numeric constraints, equivalent to std::bad_alloc");
        }
        return static_cast<value_type*>(memory_rsrc_->allocate(n * sizeof(value_type), alignof(value_type)));
    }

    /// @brief Deallocates the storage allocated by allocate(size_t n).
    /// @param[in]  p  pointer returned allocate(size_t n)
    /// @param[in]  n  number of objects previously passed to allocate(size_t n).
    void deallocate(T* p, std::size_t n) const {
        memory_rsrc_->deallocate(p, n * sizeof(value_type), alignof(value_type));
    }

    /// @brief Constructs an object in the allocated but not initialised memory.
    /// @tparam U   type
    /// @tparam ...Args argument types
    /// @param[in]  p    pointer to allocated, but not initialized storage
    /// @param[in]  ...args  arguments
    template <class U, class... Args>
    static void construct(U* p, Args&&... args) {
        if (p == nullptr) {
            Abort("[core-types][pmr::polymorphic_allocator<T>][FATAL] construct() - nullptr passed");
        }
        ::new (p) U(std::forward<Args>(args)...);
    }

    /// @brief Destroys the object by calling the destructor
    /// @tparam U type of object
    /// @param[in]  p  pointer to the object to destroy
    template <class U>
    static void destroy(U* p) {
        if (p == nullptr) {
            Abort("[core-types][pmr::polymorphic_allocator<T>][FATAL] destroy() - nullptr passed");
        }
        p->~U();
    }

    /// @brief A default-constructed polymorphic_allocator object is returned
    /// @return  A default-constructed polymorphic_allocator object.
    static polymorphic_allocator select_on_container_copy_construction() {
        return polymorphic_allocator();
    }

    /// @brief The memory resource pointer used by this polymorphic allocator is returned.
    /// @return pointer to memory resource
    memory_resource* resource() const {
        return memory_rsrc_;
    }

   private:
    memory_resource* memory_rsrc_{nullptr};
};

/// @brief Compares two polymorphic allocators for equality
/// @tparam T1
/// @tparam T2
/// @param[in] lhs
/// @param[in] rhs
/// @return *lhs.resource() == *rhs.resource()
template <typename T1, typename T2>
inline bool operator==(const polymorphic_allocator<T1>& lhs, const polymorphic_allocator<T2>& rhs) noexcept {
    return *lhs.resource() == *rhs.resource();
}

/// @brief Compares two polymorphic allocators for inequality
/// @tparam T1
/// @tparam T2
/// @param[in] lhs
/// @param[in] rhs
/// @return !(lhs == rhs)
template <typename T1, typename T2>
inline bool operator!=(const polymorphic_allocator<T1>& lhs, const polymorphic_allocator<T2>& rhs) noexcept {
    return !(lhs == rhs);
}

namespace {
/// @brief Round up the size to the next multiple of the alignment
/// @param size allocation size
/// @param alignment alignment
/// @return size rounded up to the next multiple of alignment
constexpr inline std::size_t round_up_size(std::size_t size, std::size_t alignment) {
    return (size + alignment - 1UL) & ~(alignment - 1UL);
}

}  // namespace
namespace internal {
/// @brief Helper struct for managing initial buffer of monotonic_buffer_resource
struct initial_buffer {
    void* start_{nullptr};
    std::size_t current_capacity_{0UL};
    std::size_t size_{0UL};

    /// @brief Try to allocate memory from the buffer
    /// @param bytes number of bytes to allocate
    /// @param alignment alignment
    /// @return pointer to allocated memory or nullptr if allocation failed
    void* try_allocate(std::size_t bytes, std::size_t alignment) {
        if (current_capacity_ < bytes) {
            return nullptr;
        }
        void* current_ptr = static_cast<void*>(static_cast<std::uint8_t*>(start_) + (size_ - current_capacity_));
        void* aligned_ptr = std::align(alignment, bytes, current_ptr, current_capacity_);
        if (aligned_ptr != nullptr) {
            current_capacity_ -= bytes;
        }
        return aligned_ptr;
    }
};

/// @brief Header struct for buffers allocated by monotonic_buffer_resource
struct mbr_header {
    mbr_header* previous_block_{nullptr};
    std::size_t current_capacity_{0UL};
    std::size_t size_{0UL};
    std::size_t align_{0UL};

    /// @brief Initialize members and return pointer to start of usable memory area
    /// @param previous pointer to previous buffer
    /// @param s usable size of the buffer
    /// @param a alignment
    /// @return pointer to start of usable memory area
    mbr_header* setup(mbr_header* previous, std::size_t size, std::size_t alignment) {
        previous_block_ = previous;
        current_capacity_ = size;
        size_ = size;
        align_ = alignment;
        return this;
    }

    /// @brief Try to allocate memory from the buffer
    /// @param bytes number of bytes to allocate
    /// @param alignment alignment
    /// @return pointer to allocated memory or nullptr if allocation failed
    void* try_allocate(std::size_t bytes, std::size_t alignment) {
        if (current_capacity_ < bytes) {
            return nullptr;
        }
        void* current_ptr = static_cast<void*>(static_cast<std::uint8_t*>(static_cast<void*>(this)) +
                                               sizeof(mbr_header) + (size_ - current_capacity_));
        void* aligned_ptr = std::align(alignment, bytes, current_ptr, current_capacity_);
        if (aligned_ptr != nullptr) {
            current_capacity_ -= bytes;
        }
        return aligned_ptr;
    }
};
}  // namespace internal

/// @brief A memory resource that allocates memory from a fixed-size buffer.
///        If the current buffer is exhausted, a new buffer is allocated from the upstream memory resource.
///        Memory will be deallocated when the resource is destroyed or when release() is called.
///        The deallocate function is a no-op.
class monotonic_buffer_resource final : public memory_resource {
   public:
    /// @brief Default constructor
    ///        The default memory resource is used as the upstream memory resource and no initial buffer is provided.
    monotonic_buffer_resource() : monotonic_buffer_resource(nullptr, initial_buffer_size_, get_default_resource()) {
    }

    /// @brief Initializes the memory resource with the given upstream memory resource.
    ///        No initial buffer is provided.
    /// @note Aborts the program if the upstream memory resource is nullptr.
    /// @param upstream The upstream memory resource.
    explicit monotonic_buffer_resource(memory_resource* upstream)
        : monotonic_buffer_resource(nullptr, initial_buffer_size_, upstream) {
    }

    /// @brief Initializes the memory resource with the default memory resource as the upstream memory resource.
    ///        Sets the size of the next allocated buffer to the given initial size.
    ///        No initial buffer is provided.
    /// @param initial_size The size of the initial buffer.
    explicit monotonic_buffer_resource(std::size_t initial_size)
        : monotonic_buffer_resource(nullptr, initial_size, get_default_resource()) {
    }

    /// @brief Initializes the memory resource with the given upstream memory resource and the given initial size.
    ///        Sets the size of the next allocated buffer to the given initial size.
    ///        No initial buffer is provided.
    /// @note Aborts the program if the upstream memory resource is nullptr.
    /// @param initial_size The size of the initial buffer.
    /// @param upstream The upstream memory resource.
    monotonic_buffer_resource(std::size_t initial_size, memory_resource* upstream)
        : monotonic_buffer_resource(nullptr, initial_size, upstream) {
    }

    /// @brief Initializes the memory resource with the given buffer and size.
    ///        The default memory resource is used as the upstream memory resource.
    /// @note No initial buffer is used if the buffer is nullptr.
    /// @param buffer Pointer to the initial buffer.
    /// @param buffer_size Size of the initial buffer.
    monotonic_buffer_resource(void* buffer, std::size_t buffer_size)
        : monotonic_buffer_resource(buffer, buffer_size, get_default_resource()) {
    }

    /// @brief Initializes the memory resource with the given buffer, size, and upstream memory resource.
    ///        The size of the next allocated buffer is set to the given initial size multiplied by an internal growth factor.
    /// @note Aborts the program if the upstream memory resource is nullptr.
    ///       No initial buffer is used if the buffer is nullptr.
    /// @param buffer Pointer to the initial buffer.
    /// @param buffer_size Size of the initial buffer.
    /// @param upstream The upstream memory resource.
    monotonic_buffer_resource(void* buffer, std::size_t buffer_size, memory_resource* upstream)
        : memory_resource{}, next_buffer_size_{buffer_size}, upstream_{upstream} {
        if (upstream_ == nullptr) {
            Abort("[core-types][pmr::monotonic_buffer_resource][FATAL] Constructor - Invalid memory resource passed");
        }
        if (next_buffer_size_ == 0UL) {
            next_buffer_size_ = initial_buffer_size_;
        }

        if (buffer != nullptr) {
            initial_buffer_.start_ = buffer;
            initial_buffer_.current_capacity_ = buffer_size;
            initial_buffer_.size_ = buffer_size;
            next_buffer_size_ *= growth_factor_;
        } else {
            initial_buffer_.start_ = nullptr;
            initial_buffer_.current_capacity_ = 0UL;
            initial_buffer_.size_ = 0UL;
        }
    }

    monotonic_buffer_resource(const monotonic_buffer_resource&) = delete;
    monotonic_buffer_resource& operator=(const monotonic_buffer_resource&) = delete;

    /// @brief Destructor
    ///        Deallocates all memory allocated by this resource.
    /// @note The destructor does not check whether the memory is still in use.
    ~monotonic_buffer_resource() {
        release();
    }

    /// @brief Deallocates all memory allocated by this resource.
    /// @note This function does not check whether the memory is still in use.
    void release() {
        while (current_buffer_ != nullptr) {
            auto* previous = current_buffer_->previous_block_;
            upstream_->deallocate(current_buffer_, current_buffer_->size_ + sizeof(internal::mbr_header),
                                  current_buffer_->align_);
            current_buffer_ = previous;
        }
        current_buffer_size_ = 0UL;

        if (initial_buffer_.start_ != nullptr) {
            initial_buffer_.current_capacity_ = initial_buffer_.size_;
            next_buffer_size_ = initial_buffer_.size_ * growth_factor_;
        } else {
            next_buffer_size_ = initial_buffer_size_;
        }
    }

    /// @brief Returns the upstream memory resource.
    /// @return The upstream memory resource.
    memory_resource* upstream_resource() const noexcept {
        return upstream_;
    }

   private:
    /// @brief First try to allocate memory from the initial buffer. If no initial buffer is provided
    ///        or the initial buffer is exhausted, try to allocate memory from the current buffer.
    ///        If no current buffer is available or the current buffer is exhausted, allocate a new buffer
    ///        from the upstream memory resource and set it as the current buffer.
    ///        Try to allocate from the current buffer again. If the allocation fails, allocate a new buffer,
    ///        set it as the current buffer and allocate from it.
    void* do_allocate(std::size_t bytes, std::size_t alignment) noexcept override {
        if (alignment == 0UL || (alignment & (alignment - 1UL)) != 0UL) {
            Abort("[core-types][pmr::monotonic_buffer_resource][FATAL] do_allocate() - Alignment should be power of 2");
        }
        if (bytes >= std::numeric_limits<std::size_t>::max() - sizeof(internal::mbr_header)) {
            Abort(
                "[core-types][pmr::monotonic_buffer_resource][FATAL] do_allocate() - Requested memory exceeds numeric constraints");
        }
        if (initial_buffer_.start_ != nullptr) {
            void* ptr = initial_buffer_.try_allocate(bytes, alignment);
            if (ptr != nullptr) {
                return ptr;
            }
        }
        if (current_buffer_ == nullptr || current_buffer_size_ < bytes) {
            allocate_new_buffer(bytes, alignment);
        }
        void* ptr = current_buffer_->try_allocate(bytes, alignment);
        if (ptr == nullptr) {
            allocate_new_buffer(bytes, alignment);
            ptr = current_buffer_->try_allocate(bytes, alignment);
        }
        return ptr;
    }

    void do_deallocate(void*, std::size_t, std::size_t) noexcept override {
    }

    bool do_is_equal(const memory_resource& other) const noexcept override {
        return this == &other;
    }

    /// @brief Allocates a new buffer from the upstream memory resource and sets it as the current buffer.
    void allocate_new_buffer(std::size_t bytes, std::size_t alignment) {
        const std::size_t allocation_size = std::max(bytes, next_buffer_size_);
        if (alignment < alignof(std::max_align_t)) {
            alignment = alignof(std::max_align_t);
        }
        // Round up to the next multiple of the alignment to account for padding bytes
        // needed to align the memory after the header
        const std::size_t aligned_header_size = round_up_size(sizeof(internal::mbr_header), alignment);
        void* new_buffer = upstream_->allocate(allocation_size + aligned_header_size, alignment);
        if (new_buffer == nullptr) {
            Abort(
                "[core-types][pmr::monotonic_buffer_resource][FATAL] allocate_new_buffer() - Failed to allocate new buffer");
        }
        internal::mbr_header* header = static_cast<internal::mbr_header*>(new_buffer);

        // Adjust the buffer size to account for alignment padding bytes added to the header
        std::size_t adjusted_buffer_size = allocation_size + (aligned_header_size - sizeof(internal::mbr_header));
        current_buffer_ = header->setup(current_buffer_, adjusted_buffer_size, alignment);
        current_buffer_size_ = adjusted_buffer_size;
        current_buffer_capacity_ = adjusted_buffer_size;
        // Use allocation_size instead of adjusted_buffer_size because this is the actual usable size
        next_buffer_size_ = allocation_size * growth_factor_;
    }

    std::size_t current_buffer_size_{0UL};
    std::size_t current_buffer_capacity_{0UL};
    std::size_t next_buffer_size_{0UL};
    internal::mbr_header* current_buffer_{nullptr};
    memory_resource* upstream_{nullptr};
    internal::initial_buffer initial_buffer_{};

    static constexpr std::size_t initial_buffer_size_{1024UL};
    static constexpr std::size_t growth_factor_{2UL};
};

}  // namespace pmr
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_PMR_MEMORY_RESOURCE_H_
