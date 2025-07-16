#ifndef TYPE_TRAITS_UTILS_HPP_INCLUDED
#define TYPE_TRAITS_UTILS_HPP_INCLUDED

#include <type_traits>
#include <utility>

template< class T, class U >
constexpr bool is_same_v = std::is_same<T, U>::value;

template<typename T>
struct function_traits;

template<typename R, typename... Args>
struct function_traits<R(Args...)> // For normal functions
{
    typedef R return_type;
    const std::size_t NArgs = sizeof...(Args);
    template<std::size_t i>
    struct arg
    {
        typedef typename std::tuple_element<i, std::tuple<Args...>>::type type;
    };
};

template<typename R, typename C, typename... Args>
struct function_traits<R (C::*)(Args...)> // For class functions
{
    typedef R return_type;
    const std::size_t NArgs = sizeof...(Args);
    template<std::size_t i>
    struct arg
    {
        typedef typename std::tuple_element<i, std::tuple<Args...>>::type type;
    };
};

template<typename R, typename C, typename... Args>
struct function_traits<R (C::*)(Args...) const> // For class functions
{
    typedef R return_type;
    const std::size_t NArgs = sizeof...(Args);
    template<std::size_t i>
    struct arg
    {
        typedef typename std::tuple_element<i, std::tuple<Args...>>::type type;
    };
};

#if __cplusplus >= 201703L
template<typename R, typename C, typename... Args>
struct function_traits<R (C::*)(Args...) noexcept> // For noexcept class functions
{
    typedef R return_type;
    const std::size_t NArgs = sizeof...(Args);
    template<std::size_t Index>
    struct arg
    {
        typedef typename std::tuple_element<Index, std::tuple<Args...>>::type type;
    };
};

template<typename R, typename C, typename... Args>
struct function_traits<R (C::*)(Args...) const noexcept> // For noexcept class functions
{
    typedef R return_type;
    const std::size_t NArgs = sizeof...(Args);
    template<std::size_t Index>
    struct arg
    {
        typedef typename std::tuple_element<Index, std::tuple<Args...>>::type type;
    };
};

template<typename R, typename... Args>
struct function_traits<R(Args...) noexcept> // For noexcept normal functions
{
    typedef R return_type;
    const std::size_t NArgs = sizeof...(Args);
    template<std::size_t i>
    struct arg
    {
        typedef typename std::tuple_element<i, std::tuple<Args...>>::type type;
    };
};
#endif

#endif // TYPE_TRAITS_UTILS_HPP_INCLUDED
