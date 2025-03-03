/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
    LoanedSampleDeleterUntyped(void (*fnc)(U*, LoanId), V* obj, LoanId loanId)
        : fnc_(reinterpret_cast<void (*)(void*, LoanId)>(reinterpret_cast<void*>(fnc))),
          obj_(obj),
          loanId_(loanId)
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
    void operator()() const
    {
        static_cast<void>((*fnc_)(obj_, loanId_));
    };

private:
    /** @brief The static function wrapper. */
    void (*fnc_)(void*, LoanId) = nullptr;
    /** @brief The object used by the static function wrapper. */
    void* obj_;
    /** @brief The loan id. */
    LoanId loanId_;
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
    void operator()(T*) const
    {
        BaseClass::operator()();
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
