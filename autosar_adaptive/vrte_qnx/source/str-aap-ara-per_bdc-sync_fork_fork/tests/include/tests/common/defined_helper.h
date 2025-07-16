#ifndef COMMON_DEFINED_HELPER_HPP
#define COMMON_DEFINED_HELPER_HPP

#include <gtest/gtest.h>

#include <type_traits>

namespace tests
{
namespace common
{

/// @brief   Utility structure to check if the given class T is defined
/// @details Picked by the compiler if sizeof(T) is ill-formed.
template <class T, class = void>
struct is_defined
{
    static constexpr bool value = false;
};

/// @brief   Utility structure to check if the given class T is defined
/// @details Member value is true if T is defined (i.e. not an incomplete type).
///          Relies on sizeof(T) being ill-formed for an incomplete T (n4140 expr.sizeof#1).
///          If T is incomplete, sizeof(T) being ill-formed will make this specialisation also
///          ill-formed, forcing the compiler to use the one above (where member value is false).
template <class T>
struct is_defined<T, std::enable_if_t<(sizeof(T) > 0)>>
{
    static constexpr bool value = true;
};

#ifdef __cpp_inline_variables
/// @brief Helper variable template equivalent to is_defined<T>::value (requires C++17)
template <class T>
inline constexpr bool is_defined_v = is_defined<T>::value;
#endif

/// @brief   Utility structure to check if the type T has a member
/// @details Picked by the compiler if T::member is not well-formed
template <const char* N, class T, class = void>
struct is_defined_member : std::false_type
{ };

}  // namespace common
}  // namespace tests

/// @brief Must be called in global scope before using EXPECT / ASSERT_(UN)DEFINED_MEMBER with mem_name
#define DEFINED_GLOBAL_SETUP_MEMBER(mem_name)                                                               \
    namespace tests                                                                                         \
    {                                                                                                       \
    namespace common                                                                                        \
    {                                                                                                       \
    namespace _names_mem                                                                                    \
    {                                                                                                       \
    constexpr const char mem_name[] = #mem_name;                                                            \
    }                                                                                                       \
    template <class T>                                                                                      \
    struct is_defined_member<_names_mem::mem_name, T, decltype((void)T::mem_name, void())> : std::true_type \
    { };                                                                                                    \
    }                                                                                                       \
    }                                                                                                       \
    static_assert(true, "")

/// @brief Helper for EXPECT/ASSERT_(UN)DEFINED macros
/// @note  Look at EXPECT/ASSERT macros for more information on usage
#define IS_DEFINED_MEMBER(type, mem_name) \
    (::tests::common::is_defined_member<::tests::common::_names_mem::mem_name, type>::value)

/// @brief EXPECT/ASSERT_DEFINED_MEMBER(std::true_type, value)
/// @warning DEFINED_GLOBAL_SETUP_MEMBER must be called before calling this
#define EXPECT_DEFINED_MEMBER(type, mem_name) EXPECT_TRUE(IS_DEFINED_MEMBER(type, mem_name))
#define ASSERT_DEFINED_MEMBER(type, mem_name) ASSERT_TRUE(IS_DEFINED_MEMBER(type, mem_name))

/// @brief EXPECT/ASSERT_UNDEFINED(std::false_type, value)
/// @warning DEFINED_GLOBAL_SETUP_MEMBER must be called before calling this
#define EXPECT_UNDEFINED_MEMBER(type, mem_name) EXPECT_FALSE(IS_DEFINED_MEMBER(type, mem_name))
#define ASSERT_UNDEFINED_MEMBER(type, mem_name) ASSERT_FALSE(IS_DEFINED_MEMBER(type, mem_name))

#endif  // COMMON_DEFINED_HELPER_HPP
