#ifndef UTILS_ALLOCATOR_NORMALIZER_H
#define UTILS_ALLOCATOR_NORMALIZER_H

#include <ara/core/map.h>
#include <ara/core/pmr/memory_resource.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <set>

namespace utils
{
namespace pmr
{

using String = ara::core::BasicString<ara::core::pmr::polymorphic_allocator<char>>;

template <class T>
using Vector = ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>;

template <class K, class V>
using Map = ara::core::Map<K, V, std::less<K>, ara::core::pmr::polymorphic_allocator<std::pair<const K, V>>>;

}  //namespace pmr

}  //namespace utils

#endif  // UTILS_ALLOCATOR_NORMALIZER_H
