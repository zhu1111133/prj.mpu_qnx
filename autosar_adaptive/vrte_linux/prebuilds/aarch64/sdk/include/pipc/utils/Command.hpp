/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_UTILS_COMMAND_HPP
#define PIPC_UTILS_COMMAND_HPP

#include <cstddef>
#include <cstring>
#include <functional>
#include <utility>

namespace pipc
{
namespace utils
{
/**
 * @brief Base class for the command pattern.
 *
 * Commands are functors with configurable state (see Command Pattern).
 * They are like a minimal heap-free implementation of a combination of
 * std::function and std::bind.
 *
 * @tparam Param Type of the embedded parameter.
 * @tparam FncParam Type of the function argument for the embedded parameter.
 * @tparam Signature Type of the function.
 */
template<typename Param = void, typename FncParam = void, typename Signature = void>
class Command;

/**
 * @brief A command without parameters.
 *
 * This command acts in the same way as a function pointer.
 *
 * @tparam Ret Return type of the function.
 * @tparam Args Arguments of the function.
 */
template<typename Ret, typename... Args>
class Command<Ret(Args...)>
{
public:
    /** @brief Check if a command is stored. */
    explicit operator bool() const noexcept
    {
        return function_ != nullptr;
    }

    /** @brief Call operator. */
    Ret operator()(Args... args) const
    {
        return (*function_)(std::forward<Args>(args)...);
    }

    /** @brief Set to a function. */
    void set(Ret (*fnc)(Args...))
    {
        function_ = fnc;
    }

private:
    /** @brief Pointer to the static function. */
    Ret (*function_)(Args... args){nullptr};
};

/**
 * @brief A command with one parameter.
 *
 * The type Param is embedded into the command's storage and
 * given to the function via type FncParam upon invocation.
 * FncParam must be the same basic type as Param.
 * It can be a lvalue, lvalue reference or a pointer.
 *
 * @tparam Param Type of the embedded parameter.
 * @tparam FncParam Type of the function argument.
 * @tparam Ret Return type of the function.
 * @tparam Args Arguments of the function.
 */
template<typename Param, typename FncParam, typename Ret, typename... Args>
class Command<Param, Ret(FncParam, Args...)>
{
    static_assert(std::is_same<Param, typename std::decay<FncParam>::type>::value,
                  "Param and FncParam must be of the same type.");

public:
    /** @brief Default constructor. */
    Command() = default;

    /**
     * @brief Constructor with a lambda.
     *
     * @tparam TLambda Type of the lambda.
     * @param lambda The lambda.
     */
    template<typename TLambda,
             typename = typename std::enable_if<std::is_convertible<TLambda, std::function<Ret(Args...)>>::value>::type>
    Command(TLambda&& lambda)
    {
        set(std::forward<TLambda>(lambda));
    }

    /**
     * @brief Constructor with a member function wrapper, object as pointer.
     *
     * @tparam T The type of the class' object.
     * @tparam P The type of the class' object (could be a base class).
     * @param fnc The static function wrapper.
     * @param obj Pointer to the object.
     */
    template<typename T, typename P>
    Command(Ret (*fnc)(T*, Args...), P* obj)
    {
        set(fnc, obj);
    }

    /**
     * @brief Check if a command is stored.
     *
     * @return bool Whether a command is stored.
     */
    explicit operator bool() const noexcept
    {
        return function_ != nullptr;
    }

    /**
     * @brief Call operator.
     *
     * @param args The arguments of the function.
     * @return Ret The return value of the function.
     */
    Ret operator()(Args... args)
    {
        return (*function_)(param_, std::forward<Args>(args)...);
    }

    /**
     * @brief Call operator.
     *
     * @param args The arguments of the function.
     * @return Ret The return value of the function.
     */
    Ret operator()(Args... args) const
    {
        return (*function_)(param_, std::forward<Args>(args)...);
    }

    /** @brief Reset the command. */
    void reset()
    {
        function_ = nullptr;
    }

    /**
     * @brief Set to another command.
     *
     * @param other The other command.
     */
    void set(const Command& other)
    {
        function_ = other.function_;
        param_    = other.param_;
    }

    /**
     * @brief Set to another command.
     *
     * @todo
     * Required as an overload because we cannot identify lambdas with 100%
     * accuracy.
     *
     * @param other The other command.
     */
    void set(Command& other)
    {
        function_ = other.function_;
        param_    = other.param_;
    }

    /** @brief Set to a static function without params. */
    // TODO: Doesn't work
    // void set(Ret (*fnc)(Args...))
    // {
    //     function_ = static_cast<Ret (*)(void*, Args...)>(&Call);
    //     param_    = fnc;
    // }

    /**
     * @brief Set to a static function with one param.
     *
     * @param fnc The static function.
     * @param param The parameter's value.
     */
    void set(Ret (*fnc)(FncParam, Args...), Param param)
    {
        function_ = fnc;
        param_    = param;
    }

    /**
     * @brief Set to a member function wrapper, object as pointer.
     *
     * @tparam T The type of the class' object.
     * @tparam P The type of the class' object (could be a base class).
     * @param fnc The static function wrapper.
     * @param obj Pointer to the object.
     */
    template<typename T, typename P>
    void set(Ret (*fnc)(T*, Args...), P* obj)
    {
        static_assert((std::is_same<void*, Param>::value || std::is_same<size_t, Param>::value),
                      "Param must be a void pointer or size_t type to instantiate "
                      "a member function wrapper.");
        static_assert((std::is_base_of<T, P>::value),
                      "Function argument and given pointer must belong to the same class.");
        function_ = reinterpret_cast<Ret (*)(FncParam, Args... args)>(reinterpret_cast<void*>(fnc));
        param_    = obj;
    }

    /**
     * @brief Set to a member function wrapper, object as reference.
     *
     * @tparam T The type of the class' object.
     * @tparam P The type of the class' object (could be a base class).
     * @param fnc The static function wrapper.
     * @param obj Pointer to the object.
     */
    template<typename T, typename P>
    void set(Ret (*fnc)(T&, Args...), P* obj)
    {
        auto tmp = reinterpret_cast<Ret (*)(T*, Args... args)>(reinterpret_cast<void*>(fnc));
        set(tmp, obj);
    }

    /**
     * @brief Set to a member function.
     *
     * @tparam T The type of the class' object.
     * @tparam (T::*fnc)(Args...) The member function.
     * @param obj Pointer to the object.
     */
    template<typename T, Ret (T::*fnc)(Args...)>
    void set(T* obj)
    {
        function_ = reinterpret_cast<Ret (*)(FncParam, Args... args)>(reinterpret_cast<void*>(&Call<T, fnc>));
        param_    = obj;
    }

    /**
     * @brief Helper function to create a command with a member function.
     *
     * The member function needs to be passed as template argument
     * and this is not possible with a constructor.
     * @tparam T The type of the class' object.
     * @tparam (T::*fnc)(Args...) The member function.
     * @param obj Pointer to the object.
     */
    template<typename T, Ret (T::*fnc)(Args...)>
    static Command Create(T* obj)
    {
        Command cmd;
        cmd.set<T, fnc>(obj);
        return cmd;
    }

    /**
     * @brief Set to a lambda.
     *
     * @todo
     * We don't have a 100% safe check that the variable passed is a lambda!
     *
     * @tparam TLambda Type of the lambda.
     * @param lambda
     */
    template<typename TLambda,
             typename = typename std::enable_if<std::is_convertible<TLambda, std::function<Ret(Args...)>>::value>::type>
    void set(TLambda&& lambda)
    {
        // Catch a false positive when a bind expression is passed.
        static_assert(!std::is_bind_expression<TLambda>::value, "Bind expressions are not supported.");
        static_assert(sizeof(lambda) == sizeof(size_t), "Only lambdas with exactly one capture arg are supported.");
        function_ = reinterpret_cast<Ret (*)(FncParam, Args... args)>(
            reinterpret_cast<void*>(&Call<typename std::decay<TLambda>::type>));

        // The lambda will be stored as void*, we need to type-pun it.
        std::memcpy(&param_, &lambda, sizeof(lambda));
    }

    /**
     * @brief Set to a std::function reference.
     *
     * @remark
     * The command stores only a reference to the std::function.
     * The lifetime of it lies in the responsibility of the user.
     *
     * @param fnc The function.
     */
    void set(std::function<Ret(Args...)>& fnc)
    {
        function_ = reinterpret_cast<Ret (*)(FncParam, Args... args)>(
            reinterpret_cast<void*>(static_cast<Ret (*)(const std::function<Ret(Args...)>*, Args...)>(&Call)));
        param_ = &fnc;
    }

    /** @brief Don't allow temporary values for setting to a std::function. */
    void set(std::function<Ret(Args...)>&& fnc) = delete;

private:
    // /**
    //  * @brief Static function wrapper to call a function without params.
    //  *
    //  * @tparam T The type of the class.
    //  * @tparam (T::*fnc)(Args...) The class' member function.
    //  * @param obj Pointer to the object.
    //  * @param args Arguments of the function.
    //  * @return Ret Return value of the function.
    //  */
    // TODO: Doesn't work
    // static Ret Call(Ret (*fnc)(Args...), Args... args)
    // {
    //     return (*fnc)(std::forward<Args>(args)...);
    // }

    /**
     * @brief Static function wrapper to call a member function.
     *
     * @tparam T The type of the class.
     * @tparam (T::*fnc)(Args...) The class' member function.
     * @param obj Pointer to the object.
     * @param args Arguments of the function.
     * @return Ret Return value of the function.
     */
    template<typename T, Ret (T::*fnc)(Args...)>
    static Ret Call(T* obj, Args... args)
    {
        return (obj->*(fnc))(std::forward<Args>(args)...);
    }

    /**
     * @brief Static function wrapper to call a lambda.
     *
     * @tparam TLambda The type of the lambda.
     * @param lambda The lambda (as pointer).
     * @param args Arguments of the function.
     * @return Ret Return value of the function.
     */
    template<typename TLambda>
    static Ret Call(void* lambda, Args... args)
    {
        // The lambda is stored as Param (void*), we need to type-pun it back.
        size_t tmp          = reinterpret_cast<size_t>(lambda);
        TLambda* realLambda = reinterpret_cast<TLambda*>(&tmp);
        return (*realLambda)(std::forward<Args>(args)...);
    }

    /**
     * @brief Static function wrapper to call a std::function.
     *
     * @param fnc Pointer to the function.
     * @param args Arguments of the function.
     * @return Ret Return value of the function.
     */
    static Ret Call(const std::function<Ret(Args...)>* fnc, Args... args)
    {
        return (*fnc)(std::forward<Args>(args)...);
    }

    /** @brief Pointer to the static function. */
    Ret (*function_)(FncParam, Args... args){nullptr};
    /** @brief Embedded parameter. */
    Param param_;
};

} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_COMMAND_HPP
