/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef MEMORY_MEMORY_RESOURCE_H
#define MEMORY_MEMORY_RESOURCE_H

/// @note Naming convention follows C++ standard library naming conventions rather than Bosch/Google naming conventions.
///       This is intentionally done for the following reasons:
///       - some parts of this code need to interact with the standard library, which expects standard naming
///       conventions
///       - C++17 versions of these classes are now drop in replacements, with no refactoring required

#include "ara/core/abort.h"

#include <atomic>
#include <cassert>
#include <cstddef>
#include <limits>
#include <memory>
#include <mutex>
#include <new>
#include <type_traits>

namespace memory
{

///
/// @brief Polymorphic memory resource abstract base class
///
/// @details Modelled on std::pmr::memory_resource with a few key differences:
///          - copy/move construction/assignment member functions are deleted
///          - all member functions are noexcept (allocate returns nullptr on failure)
///
class memory_resource
{
public:
    /// @brief Default constructor (no-op)
    constexpr memory_resource() noexcept = default;

    /// @brief Default virtual destructor (no-op)
    virtual ~memory_resource() noexcept = default;

    /// @brief Memory resources should not be copyable or movable
    memory_resource(const memory_resource&) = delete;
    memory_resource(memory_resource&&) = delete;

    /// @brief Memory resources should not be copy or move assignable
    memory_resource& operator=(const memory_resource&) = delete;
    memory_resource& operator=(memory_resource&&) = delete;

    /// @brief Allocates storage (defers to do_allocate)
    /// @return Pointer to suitable storage, or nullptr on failure
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] void* allocate(std::size_t bytes, std::size_t align = alignof(std::max_align_t)) noexcept
    {
        return do_allocate(bytes, align);
    }

    /// @brief Deallocates storage (defers to do_deallocate)
    /// @warning May assert on invalid input
    void deallocate(void* ptr, std::size_t bytes, std::size_t align = alignof(std::max_align_t)) noexcept
    {
        return do_deallocate(ptr, bytes, align);
    }

    /// @brief Checks if pointer is currently allocated from this resource
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] bool owns(const void* ptr) const noexcept { return do_owns(ptr); }

    /// @brief Checks if other resource can deallocate this resource's memory
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] bool is_equal(const memory_resource& other) const noexcept { return do_is_equal(other); }

    /// @brief Equality comparison operator, equivalent to is_equal
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] friend bool operator==(const memory_resource& lhs, const memory_resource& rhs) noexcept
    {
        return lhs.is_equal(rhs);
    }

    /// @brief Inequality comparison operator, equivalent to !is_equal
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] friend bool operator!=(const memory_resource& lhs, const memory_resource& rhs) noexcept
    {
        return !lhs.is_equal(rhs);
    }

protected:
    /// @brief Allocates storage with size bytes, aligned to at least align
    /// @return Pointer to suitable storage, or nullptr on failure
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] virtual void* do_allocate(std::size_t bytes, std::size_t align) noexcept = 0;

    /// @brief Deallocates storage pointed to by ptr
    /// @warning May assert on invalid input
    virtual void do_deallocate(void* ptr, std::size_t bytes, std::size_t align) noexcept = 0;

    /// @brief Checks if pointer is currently allocated from this resource
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] virtual bool do_owns(const void* ptr) const noexcept = 0;

    /// @brief Checks if other resource can deallocate this resource's memory
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] virtual bool do_is_equal(const memory_resource& other) const noexcept = 0;
};

///
/// @brief Memory resource that can only perform a single allocation at once, thread-safe
///
/// @tparam Bytes maximum storage size supported in bytes
/// @tparam Align maximum storage alignment supported
///
/// @details Can be used to allocate storage for any object where sizeof(obj) <= Bytes
///          and alignof(obj) <= Align. After allocate is called and succeeds once,
///          it will fail on subsequent calls until deallocate is called.
///
template <std::size_t Bytes, std::size_t Align = alignof(std::max_align_t)>
class concurrent_unique_resource final : public memory_resource
{
public:
    /// @brief Checks if resource is in use (i.e. allocate would fail)
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] bool in_use() const noexcept { return m_in_use.load(std::memory_order_acquire); }

protected:
    /// @brief Allocates storage with size bytes, aligned to Align
    /// @return Pointer to suitable storage, or nullptr on failure
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] void* do_allocate(std::size_t bytes, std::size_t align) noexcept final
    {
        // lock access to members
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #54006: Because the constructor and destructor control exclusivity
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #54006: Because the constructor and destructor control exclusivity
        const std::lock_guard<std::mutex> lock { m_mut };
        // clang-format on

        // ensure not already in use
        if (m_in_use.load(std::memory_order_relaxed) == true)
        {
            return nullptr;
        }

        // check align is valid (i.e. a power of 2)
        if ((align == 0U) || ((align & (align - 1U)) != 0U))
        {
            return nullptr;
        }

        // check storage meets requirements
        if ((bytes > Bytes) || (align > Align))
        {
            return nullptr;
        }

        // perform allocation
        m_bytes = bytes;
        m_align = align;
        m_in_use.store(true, std::memory_order_relaxed);
        return m_data;
    }

    /// @brief Deallocates storage pointed to by ptr
    /// @warning May assert on invalid input
    void do_deallocate(void* ptr, std::size_t bytes, std::size_t align) noexcept final
    {
        // lock access to members
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #54006: Because the constructor and destructor control exclusivity
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #54006: Because the constructor and destructor control exclusivity
        const std::lock_guard<std::mutex> lock { m_mut };
        // clang-format on

        // this is our only way of reporting an error
        if (m_in_use.load(std::memory_order_relaxed) == false && ptr == m_data)
        {
            ara::core::Abort("Double free attempted with concurrent_unique_resource<>::do_deallocate(...)");
        }
        if (ptr != m_data)
        {
            ara::core::Abort("Unknown pointer passed to concurrent_unique_resource<>::do_deallocate(...)");
        }
        if (bytes != m_bytes)
        {
            ara::core::Abort("Incorrect size passed to concurrent_unique_resource<>::do_deallocate(...)");
        }
        if (align != m_align)
        {
            ara::core::Abort("Incorrect alignment passed to concurrent_unique_resource<>::do_deallocate(...)");
        }

        // perform deallocation
        m_in_use.store(false, std::memory_order_relaxed);
    }

    /// @brief Checks if pointer is currently allocated from this resource
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] bool do_owns(const void* ptr) const noexcept final
    {
        // lock access to members
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #54006: Because the constructor and destructor control exclusivity
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #54006: Because the constructor and destructor control exclusivity
        const std::lock_guard<std::mutex> lock { m_mut };
        // clang-format on

        // check ownership
        return (m_in_use.load(std::memory_order_relaxed) == true) && (ptr == m_data);
    }

    /// @brief Checks if other resource can deallocate this resource's memory
    /// @note Always false unless same object
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] bool do_is_equal(const memory_resource& other) const noexcept final
    {
        // lock access to members
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #54006: Because the constructor and destructor control exclusivity
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #54006: Because the constructor and destructor control exclusivity
        const std::lock_guard<std::mutex> lock { m_mut };
        // clang-format on

        // check equality
        return &other == this;
    }

private:
    // data members
    alignas(Align) unsigned char m_data[Bytes] {};
    mutable std::mutex m_mut {};
    std::size_t m_bytes = 0;
    std::size_t m_align = 0;
    std::atomic_bool m_in_use {}; // = false
};

///
/// @brief Noexcept allocator using ::new(nothrow), falling back to user provided
///        memory resource on failure
///
/// @tparam T type of object(s) for which to allocate storage
///
/// @details Modelled on std::pmr::polymorphic_allocator with a few key differences:
///          - if first allocation since construction fails, will fall back to user
///            provided memory resource, in which case future allocations can also
///            use fallback
///          - if first allocation since construction succeeds, user provided memory
///            resource will be discarded, preventing future allocations from using
///            it as a fallback
///          - this lets the user dangle the provided memory resource pointer after
///            the first allocation if it succeeded without using it as a fallback
///          - A<T>::rebind<U>::other is a proxy type, which will dangle if it
///            outlives the object it was created from
///
/// @warning Take care to ensure dangling only happens when the guarantees of this
///          class make it safe to do so
///
template <class T>
class polymorphic_dangling_fallback_allocator
{
public:
    // RULECHECKER_comment(1, 2,  check_friend_declaration, "friend ourselves to enable templated copy constructor and comparison", true)
    template <class U>
    friend class polymorphic_dangling_fallback_allocator;

    // member type
    using value_type = T;

    // template member type
    template <class U>
    struct rebind
    {
        // RULECHECKER_comment(1, 2,  check_friend_declaration, "friend so that we can access allocator's private members", true)
        friend class other;

        /// @brief Proxy rebind allocator for enclosing allocator class
        /// @warning Will dangle if it outlives object passed to constructor
        class other
        {
        public:
            // member type
            using value_type = U;

            /// @brief Constructor saves pointer to allocator
            template <class V>
            explicit other(polymorphic_dangling_fallback_allocator<V>& alloc) noexcept
                : m_alloc { std::addressof(alloc) }
            {
            }

            /// @brief Copy/move construction is deleted due to complexity
            /// @note Technically breaks allocator requirements, but should be ok
            other(const other&) = delete;
            other(other&&) = delete;

            /// @brief Copy/move assignment is deleted due to complexity
            other& operator=(const other&) = delete;
            other& operator=(other&&) = delete;

            /// @brief Allocates uninitialised storage suitable for U[n]
            /// @return Pointer to suitable storage, or nullptr on failure
            // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
            [[nodiscard]] U* allocate(std::size_t n) noexcept
            {
                // create allocator for correct type
                polymorphic_dangling_fallback_allocator<U> alloc { *m_alloc };

                // perform allocation
                U* ret { alloc.allocate(n) };

                // copy state back to proxied allocator
                m_alloc->m_fallback = alloc.m_fallback;
                m_alloc->m_first_allocation_completed = alloc.m_first_allocation_completed;

                // complete allocation
                return ret;
            }

            /// @brief Deallocates storage pointed to by ptr
            /// @warning May assert on invalid input
            void deallocate(void* ptr, std::size_t n) noexcept
            {
                // create allocator for correct type
                polymorphic_dangling_fallback_allocator<U> alloc { *m_alloc };

                // perform deallocation
                alloc.deallocate(ptr, n);

                // no need to copy back state, since no state is modified here
            }

        private:
            // data member
            polymorphic_dangling_fallback_allocator<T>* m_alloc;
        };
    };

    /// @brief Constructor discards fallback memory resource
    explicit polymorphic_dangling_fallback_allocator(std::nullptr_t) noexcept
        : m_fallback { nullptr }, m_first_allocation_completed { true }
    {
    }

    /// @brief Constructor saves pointer to fallback memory resource
    /// @note Parameter fallback may be nullptr
    explicit polymorphic_dangling_fallback_allocator(memory_resource* fallback) noexcept
        : m_fallback { fallback }, m_first_allocation_completed { fallback == nullptr }
    {
    }

    /// @brief Copy constructs regardless of value_type
    template <class U>
    explicit polymorphic_dangling_fallback_allocator(const polymorphic_dangling_fallback_allocator<U>& other) noexcept
        : m_fallback { other.m_fallback }, m_first_allocation_completed { other.m_first_allocation_completed }
    {
    }

    /// @brief Assignment is deleted due to complexity
    template <class U>
    polymorphic_dangling_fallback_allocator& operator=(const polymorphic_dangling_fallback_allocator<U>&) noexcept
        = delete;

    /// @brief Allocates uninitialised storage suitable for T[n]
    /// @return Pointer to suitable storage, or nullptr on failure
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] T* allocate(std::size_t n) noexcept
    {
        // check n is valid
        if (array_size_would_overflow(n))
        {
            // counts as failure - keep fallback
            m_first_allocation_completed = true;
            return nullptr;
        }

        // attempt allocation
        void* ret { ::operator new(sizeof(T) * n, std::nothrow) };

        // attempt to use fallback on failure
        if ((ret == nullptr) && (m_fallback != nullptr))
        {
            ret = m_fallback->allocate(sizeof(T) * n, alignof(T));
        }

        // disable fallback if this was first allocation, and we succeeded without it
        else if (!m_first_allocation_completed)
        {
            m_fallback = nullptr;
        }

        // accept failure - keep fallback
        else
        {
        }

        // complete allocation
        m_first_allocation_completed = true;

        // clang-format off
        // RULECHECKER_comment(2, 1, check_cast_pointer_void, "resource must be untyped so void*, allocator must be typed so T*, need to cast", true);
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "resource must be untyped so void*, allocator must be typed so T*, conversion requires reinterpret_cast", true);
        return reinterpret_cast<T*>(ret);
        // clang-format on
    }

    /// @brief Deallocates storage pointed to by ptr
    /// @warning May assert on invalid input
    void deallocate(void* ptr, std::size_t n) noexcept
    {
        // only way we can report an error
        if (array_size_would_overflow(n))
        {
            ara::core::Abort("Size would overflow in polymorphic_dangling_fallback_allocator<>::deallocate(...)");
        }

        // check for nullptr - always ok
        if (ptr == nullptr)
        {
            return;
        }

        // attempt to deallocate with fallback
        else if ((m_fallback != nullptr) && m_fallback->owns(ptr))
        {
            m_fallback->deallocate(ptr, sizeof(T) * n, alignof(T));
        }

        // deallocate with delete
        else
        {
            ::operator delete(ptr, std::nothrow);
        }
    }

    /// @brief Checks if both allocators can deallocate memory from all combined
    ///        memory resources they have access to
    template <class U>
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] bool is_equal(const polymorphic_dangling_fallback_allocator<U>& other) const noexcept
    {
        return m_fallback == other.m_fallback;
    }

    /// @brief Equality comparison operator, equivalent to is_equal
    template <class U>
    // RULECHECKER_comment(2, 1, check_friend_declaration, "Non-member comparison functions are preferred, requiring friend.", true);
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] friend bool operator==(const polymorphic_dangling_fallback_allocator<T>& lhs,
                                         const polymorphic_dangling_fallback_allocator<U>& rhs) noexcept
    {
        return lhs.is_equal(rhs);
    }

    /// @brief Inequality comparison operator, equivalent to !is_equal
    template <class U>
    // RULECHECKER_comment(2, 1, check_friend_declaration, "Non-member comparison functions are preferred, requiring friend.", true);
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] friend bool operator!=(const polymorphic_dangling_fallback_allocator<T>& lhs,
                                         const polymorphic_dangling_fallback_allocator<U>& rhs) noexcept
    {
        return !lhs.is_equal(rhs);
    }

private:
    /// @brief Checks if sizeof(T[n]) would overflow std::size_t
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static bool array_size_would_overflow(std::size_t n) noexcept
    {
        return std::numeric_limits<std::size_t>::max() / sizeof(T) < n;
    }

    // data members
    memory_resource* m_fallback;
    bool m_first_allocation_completed;
};

/// @brief Allocator for T[] not currently supported (deleted constructor)
template <class T>
class polymorphic_dangling_fallback_allocator<T[]>
{
public:
    /// @brief Construction explicitly deleted - T[] not supported
    polymorphic_dangling_fallback_allocator() = delete;
};

/// @brief Nothrow equivalent to std::default_delete<T>
template <class T>
class default_delete_nothrow
{
public:
    /// @brief Default constructor
    constexpr default_delete_nothrow() noexcept = default;

// The copy constructor is being elided out by the compiler, and is therefore not caught in code coverage
#ifdef __CTC__
/* RULECHECKER_comment(1, 2, check_pragma_usage, "External tooling requires pragma.", true); */
#pragma CTC SKIP
#endif
    /// @brief Copy constructor templated to work with any convertible type
    template <class U, std::enable_if_t<std::is_convertible<U*, T*>::value, int> = 0>
    default_delete_nothrow(const default_delete_nothrow<U>&) noexcept
    {
    }
#ifdef __CTC__
/* RULECHECKER_comment(1, 2, check_pragma_usage, "External tooling requires pragma.", true); */
#pragma CTC ENDSKIP
#endif

    /// @brief Call operator destroys T, then calls ::operator delete(ptr, std::nothrow)
    void operator()(T* ptr) const noexcept
    {
        // ensure T is a complete type, otherwise UB
        static_assert(sizeof(T), "Cannot delete an incomplete type");

        // nothrow equivalent of ::delete
        std::allocator<T>().destroy(ptr);
        ::operator delete(ptr, std::nothrow);
    }
};

/// @brief Delete for T[] not supported (deleted constructor) - matching reference implementation not possible
template <class T>
class default_delete_nothrow<T[]>
{
public:
    /// @brief Construction explicitly deleted - T[] not supported
    default_delete_nothrow() = delete;
};

} // namespace memory

#endif // MEMORY_MEMORY_RESOURCE_H
