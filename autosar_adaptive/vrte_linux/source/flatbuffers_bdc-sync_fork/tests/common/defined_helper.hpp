/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef COMMON_DEFINED_HELPER_HPP
#define COMMON_DEFINED_HELPER_HPP

#include "preprocessor_helper.hpp"

#include <gtest/gtest.h>

#include <type_traits>
#include <utility>

namespace tests
{
namespace common
{

    /// @brief   Utility structure to check if the given class T is defined.
    /// @details Picked by the compiler if sizeof(T) is ill-formed.
    template <class T, class = void>
    struct is_defined_class
    {
        static const bool value;  // defined below
    };

    // out of line definition because inline variables are C++17
    template <class T, class U>
    constexpr bool is_defined_class<T, U>::value = false;

    /// @brief   Utility structure to check if the given class T is defined.
    /// @details Member value is true if T is defined (i.e. not an incomplete type).
    ///          Relies on sizeof(T) being ill-formed for an incomplete T (n4140 expr.sizeof#1).
    ///          If T is incomplete, sizeof(T) being ill-formed will make this specialisation also
    ///          ill-formed, forcing the compiler to use the one above (where member value is false).
    template <class T>
    struct is_defined_class<T, std::enable_if_t<(sizeof(T) > 0)>>
    {
        static const bool value;  // defined below
    };

    // out of line definition because inline variables are C++17
    template <class T>
    constexpr bool is_defined_class<T, std::enable_if_t<(sizeof(T) > 0)>>::value = true;

    /// @brief   Utility structure to check if the given function F is a member function of class C.
    /// @details Picked by the compiler if F is not a function reference type.
    template <const char *N, class C, class F>
    struct is_defined_member_fn
    {
        static_assert(
            std::integral_constant<F, false>::value,
            "Second template parameter needs to be of function type"
        );
    };

    /// @brief   Utility structure to check if the given function F is a member function of class C.
    /// @details Picked by the compiler if F is not a function reference type.
    template <const char *N, class C, class F>
    struct is_defined_static_member_fn
    {
        static_assert(
            std::integral_constant<F, false>::value,
            "Second template parameter needs to be of function type"
        );
    };

}  // namespace common
}  // namespace tests

/// @brief   Must be called in global scope before using ASSERT/EXPECT_(UN)DEFINED_CLASS with class_name
/// @note    This is added just for uniformity with the member_fn equivalent, and so we don't need to write an
///          explanatory comment every time we pre-declare a possibly existing class for this tests
/// @warning This will not compile on msvc (specifically the ##)
#define DEFINED_GLOBAL_SETUP_CLASS(class_name, ...)                      \
    PP_CAT(PP_NS_OPEN_, PP_NARG(class_name,## __VA_ARGS__))(__VA_ARGS__) \
    struct class_name;                                                   \
    PP_CAT(PP_NS_CLOSE_, PP_NARG(class_name,## __VA_ARGS__))(__VA_ARGS__)\
    static_assert(true, "")

/// @brief Must be called in global scope before using ASSERT/EXPECT_(UN)DEFINED_MEMBER_FN with mem_fn_name
#define DEFINED_GLOBAL_SETUP_MEMBER_FN(mem_fn_name)                                       \
    namespace tests                                                                       \
    {                                                                                     \
    namespace common                                                                      \
    {                                                                                     \
        namespace _names_mem_fn                                                           \
        {                                                                                 \
            constexpr const char mem_fn_name[] = #mem_fn_name;                            \
        }                                                                                 \
                                                                                          \
        template <class C, class Ret, class... Args>                                      \
        struct is_defined_member_fn<_names_mem_fn::mem_fn_name, C, Ret(Args...)>          \
        {                                                                                 \
        private:                                                                          \
            template <class T>                                                            \
            static constexpr auto check(T*)                                               \
                -> typename std::is_same<                                                 \
                        decltype(std::declval<T>().mem_fn_name(std::declval<Args>()...)), \
                        Ret                                                               \
                    >::type;                                                              \
                                                                                          \
            template <typename>                                                           \
            static constexpr std::false_type check(...);                                  \
                                                                                          \
        public:                                                                           \
                                                                                          \
            static const bool value;  /* defined below */                                 \
        };                                                                                \
                                                                                          \
        /* out of line definition because inline variables are C++17 */                   \
        template <class C, class Ret, class... Args>                                      \
        constexpr bool is_defined_member_fn<_names_mem_fn::mem_fn_name, C, Ret(Args...)>::value \
            = decltype(check<C>(nullptr))::value;                                         \
    }                                                                                     \
    }                                                                                     \
    static_assert(true, "")

/// @brief Must be called in global scope before using ASSERT/EXPECT_(UN)DEFINED_STATIC_MEMBER_FN with mem_fn_name
#define DEFINED_GLOBAL_SETUP_STATIC_MEMBER_FN(mem_fn_name)                                     \
    namespace tests                                                                            \
    {                                                                                          \
    namespace common                                                                           \
    {                                                                                          \
        namespace _names_static_mem_fn                                                         \
        {                                                                                      \
            constexpr const char mem_fn_name[] = #mem_fn_name;                                 \
        }                                                                                      \
                                                                                               \
        template <class C, class Ret, class... Args>                                           \
        struct is_defined_static_member_fn<_names_static_mem_fn::mem_fn_name, C, Ret(Args...)> \
        {                                                                                      \
        private:                                                                               \
            template <class T>                                                                 \
            static constexpr auto check(T*)                                                    \
                -> typename std::is_same<                                                      \
                        decltype(T::mem_fn_name(std::declval<Args>()...)),                     \
                        Ret                                                                    \
                    >::type;                                                                   \
                                                                                               \
            template <typename>                                                                \
            static constexpr std::false_type check(...);                                       \
                                                                                               \
        public:                                                                                \
                                                                                               \
            static const bool value;  /* defined below */                                      \
        };                                                                                     \
                                                                                               \
        /* out of line definition because inline variables are C++17 */                        \
        template <class C, class Ret, class... Args>                                           \
        constexpr bool is_defined_static_member_fn<_names_static_mem_fn::mem_fn_name, C, Ret(Args...)>::value \
            = decltype(check<C>(nullptr))::value;                                              \
    }                                                                                          \
    }                                                                                          \
    static_assert(true, "")

/// @brief Helpers for EXPECT/ASSERT_(UN)DEFINED macros
/// @note  Look at EXPECT/ASSERT macros for more information on usage
#define IS_DEFINED_CLASS(type) \
    (::tests::common::is_defined_class<type>::value)
#define IS_DEFINED_MEMBER_FN(type, mem_fn_name, mem_fn_type) \
    (::tests::common::is_defined_member_fn<::tests::common::_names_mem_fn::mem_fn_name, type, mem_fn_type>::value)
#define IS_DEFINED_STATIC_MEMBER_FN(type, mem_fn_name, mem_fn_type) \
    (::tests::common::is_defined_static_member_fn<::tests::common::_names_static_mem_fn::mem_fn_name, type, mem_fn_type>::value)

/// @example EXPECT/ASSERT_DEFINED_CLASS(std::string)
/// @warning DEFINED_GLOBAL_SETUP_CLASS must be called before calling this.
#define EXPECT_DEFINED_CLASS(type) \
    EXPECT_TRUE(IS_DEFINED_CLASS(type))
#define ASSERT_DEFINED_CLASS(type) \
    ASSERT_TRUE(IS_DEFINED_CLASS(type))

/// @example EXPECT/ASSERT_UNDEFINED_CLASS(std::string)
/// @warning DEFINED_GLOBAL_SETUP_CLASS must be called before calling this.
#define EXPECT_UNDEFINED_CLASS(type) \
    EXPECT_FALSE(IS_DEFINED_CLASS(type))
#define ASSERT_UNDEFINED_CLASS(type) \
    ASSERT_FALSE(IS_DEFINED_CLASS(type))

/// @example EXPECT/ASSERT_DEFINED_MEMBER_FN(const std::string, data, const char*())
/// @note    Make the type const or volatile if you need to test that the member function is qualified.
/// @warning DEFINED_GLOBAL_SETUP_MEMBER_FN must be called before calling this.
#define EXPECT_DEFINED_MEMBER_FN(type, mem_fn_name, mem_fn_type) \
    EXPECT_TRUE(IS_DEFINED_MEMBER_FN(type, mem_fn_name, mem_fn_type))
#define ASSERT_DEFINED_MEMBER_FN(type, mem_fn_name, mem_fn_type) \
    ASSERT_TRUE(IS_DEFINED_MEMBER_FN(type, mem_fn_name, mem_fn_type))

/// @example EXPECT/ASSERT_UNDEFINED_MEMBER_FN(const std::string, data, const char*())
/// @note    Make the type const or volatile if you need to test that the member function is qualified.
/// @warning DEFINED_GLOBAL_SETUP_MEMBER_FN must be called before calling this.
#define EXPECT_UNDEFINED_MEMBER_FN(type, mem_fn_name, mem_fn_type) \
    EXPECT_FALSE(IS_DEFINED_MEMBER_FN(type, mem_fn_name, mem_fn_type))
#define ASSERT_UNDEFINED_MEMBER_FN(type, mem_fn_name, mem_fn_type) \
    ASSERT_FALSE(IS_DEFINED_MEMBER_FN(type, mem_fn_name, mem_fn_type))

/// @example EXPECT/ASSERT_DEFINED_STATIC_MEMBER_FN(std::allocator_traits<T>, max_size, size_type(const T&))
/// @warning DEFINED_GLOBAL_SETUP_STATIC_MEMBER_FN must be called before calling this.
#define EXPECT_DEFINED_STATIC_MEMBER_FN(type, mem_fn_name, mem_fn_type) \
    EXPECT_TRUE(IS_DEFINED_STATIC_MEMBER_FN(type, mem_fn_name, mem_fn_type))
#define ASSERT_DEFINED_STATIC_MEMBER_FN(type, mem_fn_name, mem_fn_type) \
    ASSERT_TRUE(IS_DEFINED_STATIC_MEMBER_FN(type, mem_fn_name, mem_fn_type))

/// @example EXPECT/ASSERT_UNDEFINED_STATIC_MEMBER_FN(std::allocator_traits<T>, max_size, size_type(const T&))
/// @warning DEFINED_GLOBAL_SETUP_STATIC_MEMBER_FN must be called before calling this.
#define EXPECT_UNDEFINED_STATIC_MEMBER_FN(type, mem_fn_name, mem_fn_type) \
    EXPECT_FALSE(IS_DEFINED_STATIC_MEMBER_FN(type, mem_fn_name, mem_fn_type))
#define ASSERT_UNDEFINED_STATIC_MEMBER_FN(type, mem_fn_name, mem_fn_type) \
    ASSERT_FALSE(IS_DEFINED_STATIC_MEMBER_FN(type, mem_fn_name, mem_fn_type))

#endif  // COMMON_DEFINED_HELPER_HPP
