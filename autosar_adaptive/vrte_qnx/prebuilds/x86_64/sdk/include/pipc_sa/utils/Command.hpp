//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_UTILS_COMMAND_HPP
#define PIPC_SA_UTILS_COMMAND_HPP

#include <functional>
#include <type_traits>

namespace pipc_sa
{
namespace utils
{
namespace internal
{
/**
 * @brief Struct for using reinterpret_cast, static_cast or no cast depending on the type of value, used in the casting
 *        of the parameter packs in Command.
 *
 * Following rules are applied:
 *  - for T   -> T  : nothing is done (no cast needed)
 *  - for T&  -> U& or T&& -> U&& : a reinterpret_cast is performed
 *  - for T*  -> U* : a static_cast is performed
 *  - for T&& -> T  : implicit conversion is performed
 *  - for T   -> T&&: std::move is performed
 *  - for T&  -> T  : implicit conversion is performed
 *  - for const T& -> T : implicit conversion is performed
 *
 * @tparam T        Type from which to convert from
 * @tparam U        Type to which to convert to
 */
template<typename T, typename U, typename = void>
struct reinterpret;

template<typename T>
struct reinterpret<T, T, void>
{
    static inline constexpr T value(T t)
    {
        return t;
    }
};

template<typename T>
struct reinterpret<T&&, T&&, void>
{
    template<typename Q>
    static inline constexpr T&& value(Q&& t)
    {
        return std::move(std::forward<Q>(t));
    }
};

template<typename T, typename U>
struct reinterpret<T&, U&, typename std::enable_if<!std::is_same<T, U>::value>::type>
{
    static inline constexpr U& value(T& t)
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Helper function. The argument is casted to the generic type or casted back to the original type in the call() method of Command", true) */
        // clang-format on
        return reinterpret_cast<U&>(t);
    }
};

template<typename T, typename U>
struct reinterpret<T&&, U&&, typename std::enable_if<!std::is_same<T, U>::value>::type>
{
    template<typename Q>
    static inline constexpr U&& value(Q&& t)
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Helper function. The argument is casted to the generic type or casted back to the original type in the call() method of Command", true) */
        // clang-format on
        return reinterpret_cast<U&&>(std::forward<Q>(t));
    }
};

template<typename T, typename U>
struct reinterpret<T&&, U, typename std::enable_if<std::is_same<T, U>::value>::type>
{
    template<typename Q>
    static inline constexpr U value(Q&& t)
    {
        return std::forward<Q>(t);
    }
};

template<typename T, typename U>
struct reinterpret<T&, U, typename std::enable_if<std::is_same<T, U>::value>::type>
{
    template<typename Q>
    static inline constexpr U value(Q&& t)
    {
        return std::forward<Q>(t);
    }
};

template<typename T, typename U>
struct reinterpret<const T&, U, typename std::enable_if<std::is_same<T, U>::value>::type>
{
    template<typename Q>
    static inline constexpr U value(Q&& t)
    {
        return std::forward<Q>(t);
    }
};

template<typename T, typename U>
struct reinterpret<T, U&&, typename std::enable_if<std::is_same<T, U>::value>::type>
{
    template<typename Q>
    static inline constexpr U&& value(Q&& t)
    {
        return std::move(std::forward<Q>(t));
    }
};

template<typename T, typename U>
struct reinterpret<T*, U*, typename std::enable_if<!std::is_same<T, U>::value>::type>
{
    static inline constexpr U* value(T* t)
    {
        return static_cast<U*>(t);
    }
};
} // namespace internal

struct CreateWithLambda
{
};

/** @class Command
 * @brief The class `Command` can safely be used to store functions with arbitrary
 *        arguments (which are all pointers) into a function pointer with a different signature.
 *        The first parameter is bound at creation time and stored internally.
 *
 * Internally functions are casted and stored with the generic signature. A function with a different signature, but
 * having the same number of arguments, can be created. A wrapper is stored which 'remembers' the original signature.
 * In that way, each function can be casted back to its original signature before being called.
 *
 * Note: according the C++-standard, a function pointer of type A can be casted to a different function pointer type B,
 * but only if it is casted back to A it may be called.
 *
 * @remark: the `Command` only work with the following type of functions:
 *          - free functions
 *          - static member functions
 *          - function pointers
 *          - member functions
 *          - const member functions
 *          - lambdas without captures
 *          All other types are not supported, i.e. volatile member functions, reference member functions, lambdas
 *          with captures, pointers to member functions.
 *
 * Usage:
 * @code{.cpp}
 * void foo(int& a, int* b, int& c)
 * {
 *   PIPC_SA_LOG_DEBUG() << "foo: " << a << ", " << *b << ", " << *c ;
 * }
 * void bar(float& a, float* b, int& c)
 * {
 *   PIPC_SA_LOG_DEBUG() << "bar: " << a << ", " << *b << ", " << *c ;
 * }
 *
 * // create a callback that stores the function with void* arguments.
 * using Callback = Command<void(utils::Placeholder&, void*, utils::Placeholder&)>;
 *
 * int obj1; // bound variable for first argument
 * Callback c1 = Callback::create<decltype(&foo), &foo>(obj1);
 *
 * float obj2; // bound variable for first argument
 * Callback c2 = Callback::create<decltype(&bar), &bar>(obj2);
 *
 * // Callback can be called normally
 * int b, c;
 * float f;
 * c1(&b, c); // casts back to void(int&, int*, int&) internally
 * c2(&f, c); // casts back to void(float&, float*, int&) internally
 * @endcode
 */

template<typename Signature>
class Command;

template<typename ReturnType, typename GenericArg0, typename... GenericArgs>
class Command<ReturnType(GenericArg0&, GenericArgs...)>
{
public:
    /** @brief Generic type used for the function wrapper */
    using GenericFunctionType = ReturnType (*)(GenericArg0&, GenericArgs...);

    Command()               = default;
    Command(Command&)       = default;
    Command(const Command&) = default;
    Command(Command&&)      = default;
    Command& operator=(const Command&) = default;
    Command& operator=(Command&&) = default;

    /** @brief Instantiate a Command object containing a lambda without captures or a function pointer
     *
     * @remark The signature of the lambda or function pointer must exactly match the generic signature
     *
     * @param genericArg0 The argument to store to be passed as first parameter when the function is called
     */
    // clang-format off
        // Reinterpret cast is used for the arguments of the lambda construction to be converted to their base type so the command can be executed. arg needs to stand for the generic argument that is passed for the lambda,
        // as it is an abstract definition of running a particular lambda construction, with unknown argument types at this point.
        // Conversion of the args0 of type Arg to type GenericArg0 used in constructor of class Command performs the following conversions between the 2 types below:
        // - from Arg& to GenericArg0*
        // The element is converted to the original type in the call() method.
        /* RULECHECKER_comment(2, 6, check_reinterpret_cast, "Argument arg0 is casted to the generic type GenericArg0 used for the constructor of the class Command, it's casted back to the original type in the call() method.", true) */
    // clang-format on
    template<typename Lambda,
             typename Arg,
             std::enable_if_t<std::is_convertible<Lambda, GenericFunctionType>::value, bool> = true>
    Command(CreateWithLambda, Lambda&& lambda, Arg& arg0) : Command{reinterpret_cast<GenericArg0*>(&arg0), lambda}
    {
    }

    /** @brief Instantiate a Command object containing a lambda when the signature
     *         does not match the generic signature, with bound first parameter
     *
     * @param lambda The lambda
     * @param arg0   The argument to store to be passed as first parameter when the function is called
     */
    template<typename Lambda,
             typename Arg,
             std::enable_if_t<!std::is_convertible<Lambda, GenericFunctionType>::value
                                  && !std::is_convertible<Lambda, ReturnType (*)(GenericArgs...)>::value,
                              bool> = true>
    Command(CreateWithLambda, Lambda&& lambda, Arg& arg0)
        // clang-format off
        // Reinterpret cast is used for the arguments of the lambda construction to be converted to their base type so the command can be executed. arg needs to stand for the generic argument that is passed for the lambda,
        // as it is an abstract definition of running a particular lambda construction, with unknown argument types at this point.
        // Conversion of the args0 of type Arg to type GenericArg0 used in constructor of class Command performs the following conversions between the 2 types below:  
        // - from Arg& to GenericArg0*
        // The element is converted to the original type in the call() method.
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Argument arg0 is casted to the generic type GenericArg0 used for the constructor of the class Command, it's casted back to the original type in the call() method.", true) */
        // clang-format on
        : Command{reinterpret_cast<GenericArg0*>(&arg0), lambdaCallWithArg0(lambda, &Lambda::operator())}
    {
    }

    /** @brief creates a Command object containing the wrapped function
     *
     * @param genericArg0 The argument to store to be passed as first parameter when the function is called
     */
    template<typename Function, Function fn, typename Arg>
    static Command create(Arg& arg0)
    {
        // clang-format off
        // Reinterpret cast is used for the arguments of the lambda construction to be converted to their base type so the command can be executed. arg needs to stand for the generic argument that is passed for the lambda,
        // as it is an abstract definition of running a particular lambda construction, with unknown argument types at this point.
        // Conversion of the args0 of type Arg to type GenericArg0 used in constructor of class Command performs the following conversions between the 2 types below: 
        // - from Arg& to GenericArg0*
        // The element is converted to the original type in the call() method.
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Argument arg0 is casted to the generic type GenericArg0 used for the constructor of the class Command, it's casted back to the original type in the call() method.", true) */
        // clang-format on
        return Command{reinterpret_cast<GenericArg0*>(&arg0), &FunctionWrapper<Arg&, Function, fn, Function>::call};
    }

    /** @brief creates a Command object containing a lambda without captures or a function pointer
     *
     * @remark The signature of the lambda or function pointer must exactly match the generic signature
     *
     * @param genericArg0 The argument to store to be passed as first parameter when the function is called
     */
    template<typename Lambda,
             typename Arg,
             std::enable_if_t<std::is_convertible<Lambda, GenericFunctionType>::value, bool> = true>
    static Command create(Lambda&& lambda, Arg& arg0)
    {
        // clang-format off
        // Reinterpret cast is used for the arguments of the lambda construction to be converted to their base type so the command can be executed. arg needs to stand for the generic argument that is passed for the lambda,
        // as it is an abstract definition of running a particular lambda construction, with unknown argument types at this point.
        // Conversion of the args0 of type Arg to type GenericArg0 used in constructor of class Command performs the following conversions between the 2 types below: 
        // - from Arg& to GenericArg0*
        // The element is converted to the original type in the call() method.
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Argument arg0 is casted to the generic type GenericArg0 used for the constructor of the class Command, it's casted back to the original type in the call() method.", true) */
        // clang-format on
        return Command{reinterpret_cast<GenericArg0*>(&arg0), lambda};
    }

    /** @brief creates a Command object containing a lambda when the signature
     *         does not match the generic signature, with bound first parameter
     *
     * @param lambda The lambda
     * @param arg0   The argument to store to be passed as first parameter when the function is called
     */
    template<typename Lambda,
             typename Arg,
             std::enable_if_t<!std::is_convertible<Lambda, GenericFunctionType>::value, bool> = true>
    static Command create(Lambda&& lambda, Arg& arg0)
    {
        // clang-format off
        // Reinterpret cast is used for the arguments of the lambda construction to be converted to their base type so the command can be executed. arg needs to stand for the generic argument that is passed for the lambda,
        // as it is an abstract definition of running a particular lambda construction, with unknown argument types at this point.
        // Conversion of the args0 of type Arg to type GenericArg0 used in constructor of class Command performs the following conversions between the 2 types below: 
        // - from Arg& to GenericArg0*
        // The element is converted to the original type in the call() method.
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Argument arg0 is casted to the generic type GenericArg0 used for the constructor of the class Command, it's casted back to the original type in the call() method.", true) */
        // clang-format on
        return Command{reinterpret_cast<GenericArg0*>(&arg0), lambdaCallWithArg0(lambda, &Lambda::operator())};
    }

    /** @brief Set a new function. */
    void set(Command functionCast)
    {
        *this = functionCast;
    }

    /**
     * @brief Check if a function is stored.
     */
    explicit operator bool() const noexcept
    {
        return isSet();
    }

    /** @brief Check whether a function has been stored or not */
    bool isSet() const noexcept
    {
        return (wrapper != nullptr);
    }

    /** @brief Calls the wrapped function with original arguments. If no function is stored, the behavior is undefined. */
    template<typename Q = ReturnType, typename... Args>
    typename std::enable_if<std::is_same<Q, void>::value, Q>::type operator()(Args&&... fnargs) const
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Specific arguments are casted to the generic type. They are casted back in the call() method", true) */
        // clang-format on
        wrapper(*arg0, internal::reinterpret<Args, GenericArgs>::value(std::forward<Args>(fnargs))...);
    }

    /** @brief Calls the wrapped function with original arguments. If no function is stored, the behavior is undefined. */
    template<typename Q = ReturnType, typename... Args>
    typename std::enable_if<!std::is_same<Q, void>::value, Q>::type operator()(Args&&... fnargs) const
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Specific arguments are casted to the generic type. They are casted back in the call() method", true) */
        // clang-format on
        return wrapper(*arg0, internal::reinterpret<Args, GenericArgs>::value(std::forward<Args>(fnargs))...);
    }

    /** @brief Resets the stored wrapper */
    void reset() noexcept
    {
        wrapper = nullptr;
    }

    /** @brief Check whether two Command objects are the same (needed for tests). */
    bool operator==(const Command& rhs) const
    {
        return (arg0 == rhs.arg0) && (wrapper == rhs.wrapper);
    }

private:
    Command(GenericArg0* genericArg0, GenericFunctionType genericFunction) : arg0{genericArg0}, wrapper{genericFunction}
    {
    }

    template<typename BindArg0, typename Fn, Fn fn, typename Args>
    struct FunctionWrapper;

    // FunctionWrapper for free and static functions
    // Template parameter 3 must be the same as template parameter 1 and is just needed for destructuring template
    // parameter 1.
    template<typename BindArg0, typename Fn, Fn fn, typename Arg0, typename... Args>
    struct FunctionWrapper<BindArg0&, Fn, fn, ReturnType (*)(Arg0&, Args...)>
    {
        static_assert(std::is_same<Fn, ReturnType (*)(Arg0&, Args...)>::value,
                      "Template parameter 1 and 3 must be the same");
        static_assert(std::is_same<typename std::decay<BindArg0>::type, typename std::decay<Arg0>::type>::value,
                      "Type of first argument of function must match the type of the bound argument");

        // a wrapper around the original function fn with a generic signature
        static ReturnType call(GenericArg0& genericArg0, GenericArgs... genericArgs)
        {
            // clang-format off
            // The generic arguments (usually void* or utils::Placeholder&) are casted (back) to their original type.
            // This cast is well-defined in this context because we are simply reinterpreting the memory representation of the object, without modifying the actual data or violating any alignment requirements.
            // Conversion of the genericArg0 of type GenericArg0 to type Arg0& used in the function wrapper fn() performs the following conversions between the 2 types below:
            // - from GenericArg0 to Arg0&
            /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Generic arguments are casted back to their original type", true) */
            // clang-format on
            return fn(reinterpret_cast<Arg0&>(genericArg0),
                      internal::reinterpret<GenericArgs, Args>::value(genericArgs)...);
        }
    };

    // FunctionWrapper for member functions
    // Template parameter 3 must be the same as template parameter 1 and is just needed for destructuring template
    // parameter 1
    template<typename BindArg0, typename Fn, Fn fn, typename Arg0, typename... Args>
    struct FunctionWrapper<BindArg0&, Fn, fn, ReturnType (Arg0::*)(Args...)>
    {
        static_assert(std::is_same<Fn, ReturnType (Arg0::*)(Args...)>::value,
                      "Template parameter 1 and 3 must be the same");
        static_assert(std::is_same<typename std::decay<BindArg0>::type, typename std::decay<Arg0>::type>::value,
                      "Type of first argument of function must match the type of the bound argument");

        // a wrapper around the original function fn with a generic signature
        static ReturnType call(GenericArg0& genericArg0, GenericArgs... genericArgs)
        { // clang-format off
            // The generic arguments (usually void* or utils::Placeholder&) are casted (back) to their original type.
            // This cast is well-defined in this context because we are simply reinterpreting the memory representation of the object, without modifying the actual data or violating any alignment requirements.
            // Conversion of the (genericArg0).fn* of type Fn* to type Arg0& used as part of the return type uses the following conversions between the 2 types below:
            // - from Fn* to Arg0&
            /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Generic arguments are casted back to their original type", true) */
            // clang-format on
            return (reinterpret_cast<Arg0&>(genericArg0)
                    .*fn)(internal::reinterpret<GenericArgs, Args>::value(genericArgs)...);
        }
    };

    // FunctionWrapper for const member functions
    // Template parameter 3 must be the same as template parameter 1 and is just needed for destructuring template
    // parameter 1
    template<typename BindArg0, typename Fn, Fn fn, typename Arg0, typename... Args>
    struct FunctionWrapper<BindArg0&, Fn, fn, ReturnType (Arg0::*)(Args...) const>
    {
        static_assert(std::is_same<Fn, ReturnType (Arg0::*)(Args...) const>::value,
                      "Template parameter 1 and 3 must be the same");
        static_assert(std::is_same<typename std::decay<BindArg0>::type, typename std::decay<Arg0>::type>::value,
                      "Type of first argument of function must match the type of the bound argument");

        // a wrapper around the original function fn with a generic signature
        static ReturnType call(GenericArg0& genericArg0, GenericArgs... genericArgs)
        {
            // clang-format off
            // The generic arguments (usually void* or utils::Placeholder&) are casted (back) to their original type.
            // This cast is well-defined in this context because we are simply reinterpreting the memory representation of the object, without modifying the actual data or violating any alignment requirements.
            // - from Fn* to Arg0&
            /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Generic arguments are casted back to their original type", true) */
            // clang-format on
            return (reinterpret_cast<const Arg0&>(genericArg0)
                    .*fn)(internal::reinterpret<GenericArgs, Args>::value(genericArgs)...);
        }
    };

    /** @brief Static helper function for wrapping a lambda without captures that does not have the
     *         same signature as the generic signature
     *
     *  @param lambda    The lambda to wrap
     *  @param lambdaPtr A function pointer to the lambda operator()
     */
    template<typename LambdaType, typename Arg0, typename... Args>
    static GenericFunctionType lambdaCallWithArg0(LambdaType lambda,
                                                  ReturnType (LambdaType::*lambdaPtr)(Arg0, Args...) const)
    {
        static_assert(std::is_same<decltype(&LambdaType::operator()), decltype(lambdaPtr)>::value,
                      "Second argument must be the &operator() of the first argument");
        static_assert(std::is_convertible<LambdaType, ReturnType (*)(Arg0, Args...)>::value,
                      "Only lambdas without captures are supported");

        // Note: It may seem surprising to have a static variable holding the lambda here. But
        //       the static variable 'staticLambda' is unique for each lambda type - but as each lambda has
        //       its own unique type, every lambda generates a different 'lambdaCallWithArg0' and a different static
        //       variable.
        // clang-format off
        // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "Static initialisation is needed for the lambda function.", true)
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The static variable for which lambda is assigned is used for each lambda type (having its own unique type), thus every lambda generates a different, new static variable. See extended rational.
        static ReturnType (*staticLambda)(Arg0, Args...) = lambda;
        // clang-format on
        return [](GenericArg0& genericArg0, GenericArgs... genericArgs) -> ReturnType {
            // clang-format off
        // The generic arguments (usually void* or utils::Placeholder&) are casted (back) to their original type.
        // This cast is well-defined in this context because we are simply reinterpreting the memory representation of the object, without modifying the actual data or violating any alignment requirements.
        // Conversion of the genericArg0 of type GenericArg0 to type Arg0& used in the function staticLambda() performs the following conversions between the 2 types below:
        // - from GenericArg0 to Arg0&
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "Generic arguments are casted back to their original type", true) */
            // clang-format on
            return staticLambda(reinterpret_cast<Arg0&>(genericArg0),
                                internal::reinterpret<GenericArgs, Args>::value(genericArgs)...);
        };
    }

    /** @brief The first argument to be passed when calling the function */
    GenericArg0* arg0{nullptr};

    /** @brief The original function is wrapped into a function with generic signature and stored here */
    GenericFunctionType wrapper{nullptr};
};

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_COMMAND_HPP
