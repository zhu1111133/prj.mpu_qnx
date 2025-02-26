/// @copyright 2024 Robert Bosch GmbH. All rights reserved.

#ifndef TESTS_COMMON_CAST_HPP
#define TESTS_COMMON_CAST_HPP

#include <type_traits>

namespace tests {

template<class T> constexpr typename std::add_const<T>::type &
as_const(T &t) noexcept
{
  return t;
}

}  // namespace tests

#endif  // TESTS_COMMON_CAST_HPP
