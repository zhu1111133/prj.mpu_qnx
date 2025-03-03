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
    void CreateDefaultMemoryResource(Args&&... args) noexcept {
        std::lock_guard<extension::Mutex> guard(mutex_);
        resource_.reset(new T(std::forward<Args>(args)...));
    }

    private:
     DefaultMemoryResourceStorage() : mutex_{}, resource_{} {}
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
void create_default_memory_resource(Args&&... args) noexcept {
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
    polymorphic_allocator(const polymorphic_allocator<U>& other) noexcept : memory_rsrc_(other.resource()) {
    }

    /// @brief Construction using r as the underlying memory resource.
    /// @param[in]  r memory resource
    polymorphic_allocator(memory_resource* r) : memory_rsrc_(r) {
        if (r == nullptr) {
            Abort("[core-types][pmr::polymorphic_allocator<T>][FATAL] Constuctor - Invalid memory resource passed");
        }
    }

    /// @brief Uses the underlying memory resource to allocate storage for
    /// n objects of type T
    /// @param[in]  n the number of objects storage is allocated for
    /// @attention terminates the program if n > (std::numeric_limits<std::size_t>::max() / sizeof(value_type))
    /// @return pointer to the allocated storage
    value_type* allocate(std::size_t n) const {
        if (n > (std::numeric_limits<std::size_t>::max() / sizeof(value_type))) {
            Abort("[core-types][pmr::polymorphic_allocator<T>][FATAL] allocate() - Requested memory exceeds numeric constraints, equivalent to std::bad_alloc");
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

}  // namespace pmr
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_PMR_MEMORY_RESOURCE_H_
