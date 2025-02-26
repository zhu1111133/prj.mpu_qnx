#ifndef COMMON_STANDARD_HELPER_H
#define COMMON_STANDARD_HELPER_H

#include <functional>
#include <type_traits>

namespace tests
{

template <typename F, typename... Args>
struct is_invocable
    : std::is_constructible<std::function<void(Args...)>, std::reference_wrapper<typename std::remove_reference<F>::type>>
{ };

template <typename... Ts>
struct make_void
{
    typedef void type;
};

template <typename... Ts>
using void_t = typename make_void<Ts...>::type;

template <template <typename...> class T, typename AlwaysVoid, typename... Ts>
struct is_template_instantiable : std::false_type
{ };

template <template <typename...> class T, typename... Ts>
struct is_template_instantiable<T, void_t<T<Ts...>>, Ts...> : std::true_type
{ };

}  // namespace tests

#endif  //COMMON_STANDARD_HELPER_H
