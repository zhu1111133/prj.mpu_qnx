/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LOAN_SAMPLEPTR_HPP
#define PIPC_LOAN_SAMPLEPTR_HPP

#include "LoanId.hpp"
#include "pipc/ReturnCode.hpp"

#include <memory>

namespace pipc
{
namespace loan
{
namespace internal
{
/** @brief Forward declaration of SampleDeleter. */
template<typename T>
class SampleDeleter;

/**
 * @brief An untyped deleter for a sample.
 *
 * Functor object, which wraps the call to push a sample slot index back to the free list.
 */
class SampleDeleterUntyped
{
public:
    /**
     * @brief Default constructor.
     */
    SampleDeleterUntyped() = default;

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
    SampleDeleterUntyped(ReturnCode (*fnc)(U*, SampleId), V* obj, SampleId sampleId)
        : fnc_(reinterpret_cast<ReturnCode (*)(void*, SampleId)>(reinterpret_cast<void*>(fnc))),
          obj_(obj),
          sampleId_(sampleId)
    {
        static_assert(std::is_base_of<U, V>::value, "U must be a base of V.");
    }

    /**
     * @brief Conversion function to a typed sample deleter.
     * 
     * @tparam T Type managed by the deleter.
     * @return SampleDeleter<T> & Reference to this object as a typed sample deleter.
     */
    template<typename T>
    operator SampleDeleter<T> &()
    {
        return (*reinterpret_cast<SampleDeleter<T>*>(this));
    }

    /**
     * @brief Get the underlying sample id.
     * 
     * @return SampleId The sample id.
     */
    SampleId getSampleId() const
    {
        return sampleId_;
    }

    /**
     * @brief Call operator.
     * 
     * Invokes the static function wrapper with the stored sample id.
     */
    void operator()() const
    {
        static_cast<void>((*fnc_)(obj_, sampleId_));
    };

private:
    /** @brief The static function wrapper. */
    ReturnCode (*fnc_)(void*, SampleId) = nullptr;
    /** @brief The object used by the static function wrapper. */
    void* obj_;
    /** @brief The sample id. */
    SampleId sampleId_;
};

/**
 * @brief Typed sample deleter.
 * 
 * The typed sample deleter is required to be API-compatible with std::unique_ptr.
 * 
 * @tparam T The type managed by the sample deleter.
 */
template<typename T>
class SampleDeleter : public SampleDeleterUntyped
{
    using BaseClass = SampleDeleterUntyped;

public:
    using BaseClass::BaseClass;

    /**
     * @brief Delete the sample.
     *
     * Since the sample pointer is used within shared memory and supports only trivial types, 
     * the destructor call of the underlying type is omitted.
     */
    void operator()(T*) const
    {
        // TODO:
        // Cannot do static_assert due to hack in ara::com
        // (same SamplePtr type for both non-serialized and serialized samples)
        // static_assert(std::is_trivially_destructible<T>::value, "T must be trivially destructable.");
        BaseClass::operator()();
    };
};

} // namespace internal

/**
 * @brief Pointer to a sample of a sample pool.
 *
 * A Sample Pointer is similar to a unique pointer, but it additionally contains
 * a sample ID, which is equal to the index of the sample's slot index in its
 * SamplePool. The index can be used for O(1) restitutions in the loan
 * management logic as well as a O(1) reconstruction of the sample's
 * address at the receiver side.
 */
template<typename T>
class SamplePtr : public std::unique_ptr<T, internal::SampleDeleter<T>>
{
    using BaseClass = std::unique_ptr<T, internal::SampleDeleter<T>>;

public:
    using BaseClass::BaseClass;

    /** @brief Return the sample ID. */
    SampleId getSampleId() const
    {
        return this->get_deleter().getSampleId();
    }

    /**
     * @brief Convert the SamplePtr to a different type.
     *
     * @todo
     * Limit cast operator to T<->Placeholder, so we can't do a direct
     * T1<->T2?
     */
    template<typename U>
    constexpr operator SamplePtr<U> &()
    {
        return *reinterpret_cast<SamplePtr<U>*>(this);
    }
};

} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_SAMPLEPTR_HPP
