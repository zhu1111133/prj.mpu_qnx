/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef MEMORY_MAKE_SHARED_H
#define MEMORY_MAKE_SHARED_H

#include "memory_resource.h"

#include <cstddef>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

namespace memory
{

/// @brief Creates shared_ptr as if by shared_ptr{::new (nothrow) T{args...}}
/// @return Nullptr on failure instead of exception
template <class T, class... Args, std::enable_if_t<std::is_nothrow_constructible<T, Args...>::value, int> = 0>
// coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
[[nodiscard]] __inline std::shared_ptr<T> makeSharedNothrow(Args&&... args) noexcept
{
    T* ptr = new (std::nothrow) T { std::forward<Args>(args)... };
    if (!ptr)
    {
        return nullptr;
    }

    concurrent_unique_resource<64U> resource;
    polymorphic_dangling_fallback_allocator<T> alloc { &resource };
    std::shared_ptr<T> sp { ptr, default_delete_nothrow<T> {}, alloc };

    if (resource.in_use())
    {
        // sp destructor will delete ptr
        return nullptr;
    }
    else
    {
        return sp;
    }
}

/// @brief Creates shared_ptr as if by shared_ptr{ptr, d}
/// @return Nullptr on failure instead of exception, in which case ptr is deleted with Delete param
template <class T, class Delete, std::enable_if_t<std::is_nothrow_copy_constructible<Delete>::value, int> = 0>
// coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
[[nodiscard]] __inline std::shared_ptr<T> makeSharedNothrow(T* ptr, Delete d) noexcept
{
    concurrent_unique_resource<64U + sizeof(Delete)> resource {};
    polymorphic_dangling_fallback_allocator<T> alloc { &resource };
    std::shared_ptr<T> sp { ptr, d, alloc };

    if (resource.in_use())
    {
        // sp destructor will delete ptr
        return nullptr;
    }
    else
    {
        return sp;
    }
}

/// @brief Creates shared_ptr as if by shared_ptr{ptr}
/// @return Nullptr on failure instead of exception, in which case ptr is deleted
template <class T>
// coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
[[nodiscard]] __inline std::shared_ptr<T> makeSharedNothrow(T* ptr) noexcept
{
    concurrent_unique_resource<64U> resource;
    polymorphic_dangling_fallback_allocator<T> alloc { &resource };
    std::shared_ptr<T> sp { ptr, std::default_delete<T> {}, alloc };

    if (resource.in_use())
    {
        // sp destructor will delete ptr
        return nullptr;
    }
    else
    {
        return sp;
    }
}

/// @brief Creates null shared_ptr
/// @return Nullptr
template <class T, class Delete, std::enable_if_t<std::is_nothrow_copy_constructible<Delete>::value, int> = 0>
// coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
[[nodiscard]] __inline std::shared_ptr<T> makeSharedNothrow(std::nullptr_t, Delete) noexcept
{
    // no need to actually pass deleter since shared_ptr will never need it
    return nullptr;
}

/// @brief Creates null shared_ptr
/// @return Nullptr
template <class T>
// coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
[[nodiscard]] __inline std::shared_ptr<T> makeSharedNothrow(std::nullptr_t) noexcept
{
    return nullptr;
}

} // namespace memory

#endif // MEMORY_MAKE_SHARED_H
