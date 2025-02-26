//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_LOAN_LOANEDSAMPLEPTR_HPP
#define PIPC_LOAN_LOANEDSAMPLEPTR_HPP

#include "LoanId.hpp"

#include <memory>

namespace pipc
{
namespace loan
{
namespace internal
{
/**
 * @brief An untyped deleter for a loaned sample.
 *
 * Functor object, which wraps the call to send a restitution.
 */
class LoanedSampleDeleterUntyped
{
public:
    /**
     * @brief Default constructor.
     */
    LoanedSampleDeleterUntyped() = default;

    /**
     * @brief Constructor for a static function wrapper.
     *
     * @tparam U Original type of the object called with the static function wrapper.
     * @tparam V Actual type of the object with the static function wrapper.
     * @param fnc The static function.
     * @param obj The object.
     * @param sampleId The sample id.
     */
    template<typename U, typename V>
    // clang-format off
    /* RULECHECKER_comment(4, 1, check_reinterpret_cast, "The cast ensure C++ Standard conformity. See rationale.", true) */
    /* RULECHECKER_comment(3, 1, check_function_pointer_cast, "The cast ensure C++ Standard conformity. See rationale.", true) */
    // clang-format on
    LoanedSampleDeleterUntyped(void (*fnc)(U*, LoanId), V* obj, LoanId loanId)
        : fnc_(reinterpret_cast<void (*)(void*, LoanId)>(fnc)), obj_(obj), loanId_(loanId)
    {
        static_assert(std::is_base_of<U, V>::value, "U must be a base of V.");
    }

    /**
     * @brief Get the underlying loan id.
     *
     * @return LoanId The loan id.
     */
    LoanId getLoanId() const
    {
        return loanId_;
    }

    /**
     * @brief Call operator.
     *
     * Invokes the static function wrapper with the stored loan id.
     */
    template<typename U>
    void operator()() const
    { /*
         Rationale for RULECHECKER_comment check_reinterpret_cast and check_function_pointer_cast below:
         Given the expression of the C++ Stadard [expr.reinterpret.cast] number 6:
         [expr.reinterpret.cast] A function pointer can be explicitly converted to a function pointer of a different
         type. [Note: The effect of calling a function through a pointer to a function type (9.2.3.5) that is not the
         same as the type used in the definition of the function is undefined. — end note] Except that converting a
         prvalue of type “pointer to T1” to the type “pointer to T2” (where T1 and T2 are function types) and back to
         its original type yields the original pointer value, the result of such a pointer conversion is unspecified.
         [Note: See also 7.3.11 for more details of pointer conversions. — end note].
         Say, the original fnc pointer void (*fnc)(U*, LoanId) is given as T1. T1 is casted to void (*fnc)(void*,
         LoanId), given as T2. With the reinterpret_cast using U* (T1), the call operator ensures that the function
         pointer is called with the original type before the cast to T2. Therewith the reinterpret_cast expression is
         fullfilled and prevents the undefined behaviour from [expr.reinterpret.cast] if the underlying type of U of the
         constructor is equal to the underlying type of U of the call operator. Thus the LoanedSampleDeleterUntyped call
         operator is just allowed to be called via the LoanedSampleDeleter call operator or with the correct underlying
         type of U.
         */
        // clang-format off
        /* RULECHECKER_comment(3, 1, check_reinterpret_cast, "The cast ensure C++ Standard conformity. See rationale.", true) */
        /* RULECHECKER_comment(2, 1, check_function_pointer_cast, "The cast ensure C++ Standard conformity. See rationale.", true) */
        // clang-format on
        static_cast<void>(reinterpret_cast<void (*)(U*, LoanId)>(fnc_)(reinterpret_cast<U*>(obj_), loanId_));
    }

private:
    /** @brief The static function wrapper. */
    void (*fnc_)(void*, LoanId) = {nullptr};
    /** @brief The object used by the static function wrapper. */
    void* obj_{nullptr};
    /** @brief The loan id. */
    LoanId loanId_{0};
};

/**
 * @brief Typed loaned sample deleter.
 *
 * The typed loaned sample deleter is required to be API-compatible with std::unique_ptr.
 *
 * @tparam T The type managed by the loaned sample deleter.
 */
template<typename T>
class LoanedSampleDeleter : public LoanedSampleDeleterUntyped
{
    using BaseClass = LoanedSampleDeleterUntyped;

public:
    using BaseClass::BaseClass;

    /**
     * @brief Delete the sample.
     *
     * Since a sample pointer is used within shared memory and support only trivial types, the destructor call
     * of the underlying type is omitted.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    void operator()(T*) const
    {
        BaseClass::operator()<T>();
    };
};

} // namespace internal

/**
 * @brief Loaned Sample Pointer.
 *
 * A loaned sample ptr represents access to a sample from the debitor's
 * perspective. It holds its assigned loan ID and triggers a function call
 * with it as argument upon destruction.
 */
template<typename T>
class LoanedSamplePtr : public std::unique_ptr<T, internal::LoanedSampleDeleter<const T>>
{
    using BaseClass = std::unique_ptr<T, internal::LoanedSampleDeleter<const T>>;

public:
    using BaseClass::BaseClass;

    /** @brief Return the loan ID. */
    LoanId getLoanId() const
    {
        return this->get_deleter().getLoanId();
    }
};

} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_LOANEDSAMPLEPTR_HPP
