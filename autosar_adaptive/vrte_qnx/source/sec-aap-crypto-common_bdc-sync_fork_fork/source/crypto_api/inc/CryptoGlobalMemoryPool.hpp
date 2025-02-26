/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_INC_CRYPTO_GLOBAL_MEMORY_POOL_HPP
#define CRYPTO_API_INC_CRYPTO_GLOBAL_MEMORY_POOL_HPP

#include "ara/core/map.h"
#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"

namespace ara
{
namespace crypto
{

/// Tag for global memory pool
class GlobalMemoryPoolTag
{
};

/// Type alias for global memory pool
using GlobalMemoryPool = core::pmr::GlobalSafeMemoryPool<GlobalMemoryPoolTag>;

/// Type alias for ara::core::String type with polymorphic memory resource
using PmrString = core::BasicString<core::pmr::polymorphic_allocator<char>>;

/// Type alias for ara::core::Vector type with polymorphic memory resource
template<class T>
using PmrVector = core::Vector<T, core::pmr::polymorphic_allocator<T>>;

/// Type alias for ara::core::Map type with polymorphic memory resource
template<class Key, class T, class Compare = std::less<Key>>
using PmrMap =
    core::Map<Key, T, Compare, core::pmr::polymorphic_allocator<std::pair<const Key, T>>>;

} // namespace crypto
} // namespace ara

#endif
