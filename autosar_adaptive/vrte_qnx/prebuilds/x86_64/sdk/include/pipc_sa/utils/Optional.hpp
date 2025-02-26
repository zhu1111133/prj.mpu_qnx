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

#ifndef PIPC_SA_UTILS_OPTIONAL_HPP
#define PIPC_SA_UTILS_OPTIONAL_HPP

#include <memory>

namespace pipc_sa
{
namespace utils
{
namespace internal
{
/**
 * @brief Class representing the void type.
 */
class Void
{
public:
    /**
     * @brief Get the singleton instance.
     * @return The single existing instance.
     */
    static Void& get() noexcept
    {
        static Void instance;
        return instance;
    }

private:
    /**
     * @brief The private constructor.
     */
    Void() = default;
};

/**
 * @brief Class used to abstract away the storage of an optional.
 * @tparam T Type to store.
 */
template<typename T>
class OptionalStorage
{
public:
    /**
     * @brief Type behind reference that is returned via value().
     */
    using Value         = T;
    /**
     * @brief Type for copy constructions and assignments.
     */
    using CopyInitValue = const T&;
    /**
     * @brief Type for move constructions and assignments.
     */
    using MoveInitValue = T&&;

    /**
     * @brief Construct a value in the storage with the given constructor
     *        arguments.
     * @tparam Args Argument types.
     * @param args Arguments that are forwarded to the constructor.
     * @return true if the storage contains a valid value after this call.
     */
    template<typename... Args>
    bool construct(Args&&... args) noexcept(std::is_nothrow_constructible<T, Args&&...>::value)
    {
        new (&storage_) T(std::forward<Args>(args)...);
        return true;
    }

    /**
     * @brief Emplace a value in the storage with the given constructor
     *        arguments.
     * @tparam Args Argument types.
     * @param args Arguments that are forwarded to the constructor.
     * @return true if the storage contains a valid value after this call.
     */
    template<typename... Args>
    bool emplace(Args&&... args) noexcept(std::is_nothrow_constructible<T, Args&&...>::value)
    {
        new (&storage_) T(std::forward<Args>(args)...);
        return true;
    }

    /**
     * @brief Copy construct the contained value from another storage instance.
     * @param src The source storage.
     */
    void copyConstruct(const OptionalStorage& src) noexcept(std::is_nothrow_copy_constructible<T>::value)
    {
        new (&storage_) T(src.value());
    }

    /**
     * @brief Move construct the contained value from another storage instance.
     * @param src The source storage.
     */
    void moveConstruct(OptionalStorage& src) noexcept(std::is_nothrow_move_constructible<T>::value)
    {
        new (&storage_) T(std::move(src.value()));
    }

    /**
     * @brief Copy assign a value to the contained value.
     * @param src The source value.
     * @return true if the storage contains a valid value after this call.
     */
    bool copyAssign(const T& src) noexcept(std::is_nothrow_copy_assignable<T>::value)
    {
        value() = src;
        return true;
    }

    /**
     * @brief Copy assign a value of another storage instance to the contained
     *        value.
     * @param src The source storage.
     */
    void copyAssign(const OptionalStorage& src) noexcept(std::is_nothrow_copy_assignable<T>::value)
    {
        value() = src.value();
    }

    /**
     * @brief Move assign a value to the contained value.
     * @param src The source value.
     */
    void moveAssign(T&& src) noexcept(std::is_nothrow_move_assignable<T>::value)
    {
        value() = std::move(src);
    }

    /**
     * @brief Move assign a value of another storage instance to the contained
     *        value.
     * @param src The source storage.
     */
    void moveAssign(OptionalStorage& src) noexcept(std::is_nothrow_move_assignable<T>::value)
    {
        value() = std::move(src.value());
    }

    /**
     * @brief Release the contained value.
     */
    void release() noexcept
    {
        value().~T();
    }

    /**
     * @brief Get the contained value.
     * @return Reference to the contained value.
     */
    T& value() noexcept
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The type of the member variables 'storage_' contains the type 'std::aligned_storage<sizeof(T),
        alignof(T)>::type'. The aligned memory is created to match the template type 'T'. Therefore, it is not a problem
        to interpret the content of 'storage_' as type 'T'. Therefore, the following reinterpret cast should not lead to
        any problems.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "A pointer to aligned_storage is converted to the pointer of the optional type T, see additional informations.", true) */
        // clang-format on
        return *reinterpret_cast<T*>(&storage_);
    }

    /**
     * @brief Get the contained value.
     * @return Const reference to the contained value.
     */
    const T& value() const noexcept
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The type of the member variables 'storage_' contains the type 'std::aligned_storage<sizeof(T),
        alignof(T)>::type'. The aligned memory is created to match the template type 'T'. Therefore, it is not a problem
        to interpret the content of 'storage_' as type 'T'. Therefore, the following reinterpret cast should not lead to
        any problems.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "A pointer to aligned_storage is converted to the pointer of the optional type T, see additional informations.", true) */
        // clang-format on
        return *reinterpret_cast<const T*>(&storage_);
    }

    /**
     * @brief Compare two storages for equality.
     * @param other The other storage.
     * @return true if both storages contain equal values.
     */
    bool equal(const OptionalStorage& other) const noexcept
    {
        return value() == other.value();
    }

    /**
     * @brief Compare the value in this storage with another value for equality.
     * @param val The other value.
     * @return true if both values are equal.
     */
    bool equal(const T& val) const noexcept
    {
        return value() == val;
    }

private:
    /**
     * @brief Aligned storage that is able to store a value of type T.
     */
    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "No possible workaround for not using this type of struct.", true)
    // clang-format on
    typename std::aligned_storage<sizeof(T), alignof(T)>::type storage_{};
};

/**
 * @brief Class used to abstract away the storage of an optional (void
 *        specialization).
 */
template<>
class OptionalStorage<void>
{
public:
    /**
     * @brief Type behind reference that is returned via value().
     */
    using Value         = Void;
    /**
     * @brief Type for copy constructions and assignments.
     */
    using CopyInitValue = bool;
    /**
     * @brief Type for move constructions and assignments.
     */
    using MoveInitValue = Void&&;

    /**
     * @brief Construct a value in the storage.
     * @tparam Args Unused.
     * @param hasValue true if the storage shall contain a value.
     * @return true if the storage contains a valid value after this call.
     */
    template<typename... Args>
    bool construct(bool hasValue) noexcept
    {
        return hasValue;
    }

    /**
     * @brief Emplace a value in the storage.
     * @tparam Args Unused.
     * @param hasValue true if the storage shall contain a value.
     * @return true if the storage contains a valid value after this call.
     */
    template<typename... Args>
    bool emplace(bool hasValue) noexcept
    {
        return hasValue;
    }

    /**
     * @brief Copy assign a value to the contained value.
     * @param hasValue true if the storage shall contain a value.
     * @return true if the storage contains a valid value after this call.
     */
    bool copyAssign(bool hasValue) noexcept
    {
        return hasValue;
    }

    /**
     * @brief Release the contained value.
     */
    // clang-format off
    // coverity[autosar_cpp14_m0_1_8_violation] OptionalStorage<void> is a class template OptionalStorage<T> specialised to void. OptionalStorage<void> does not construct storage, so there is no storage to be released by release().
    void release() noexcept
    // clang-format on
    {
    }

    /**
     * @brief Get the contained value.
     * @return Reference to the contained value.
     */
    Void& value() noexcept
    {
        return Void::get();
    }

    /**
     * @brief Get the contained value.
     * @return Const reference to the contained value.
     */
    const Void& value() const noexcept
    {
        return Void::get();
    }

    /**
     * @brief Compare two storages for equality.
     * @return true if both storages contain equal values.
     */
    bool equal(const OptionalStorage&) const noexcept
    {
        return true;
    }
};

/**
 * @brief Optional class with API similar to C++17's std::optional.
 *        This class does not contain copy, move constructors, destructors or
 *        copy, move assignment operators to be trivially copyable and
 *        destructible.
 *
 * @tparam T The type to be wrapped into the Optional.
 */
template<typename T>
class Optional
{
    using Value         = typename internal::OptionalStorage<T>::Value;
    using CopyInitValue = typename internal::OptionalStorage<T>::CopyInitValue;
    using MoveInitValue = typename internal::OptionalStorage<T>::MoveInitValue;

public:
    /**
     * @brief Default constructor.
     */
    constexpr Optional() noexcept
    {
    }

    /**
     * @brief Copy constructor with a value.
     * @param val The source value.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    Optional(CopyInitValue val) noexcept(std::is_nothrow_copy_constructible<T>::value)
    {
        hasValue_ = storage_.construct(val);
    }

    /**
     * @brief Move constructor with a value.
     * @param val The source value.
     */
    Optional(MoveInitValue val) noexcept(std::is_nothrow_move_constructible<T>::value)
    {
        hasValue_ = storage_.construct(std::move(val));
    }

    /**
     * @brief Copy assignment with a value.
     * @param val The source value.
     * @return this
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    Optional& operator=(CopyInitValue val) noexcept(
        std::is_nothrow_copy_assignable<T>::value&& std::is_nothrow_copy_constructible<T>::value)
    {
        if (hasValue_)
        {
            hasValue_ = storage_.copyAssign(val);
        }
        else
        {
            hasValue_ = storage_.construct(val);
        }

        return *this;
    }

    /**
     * @brief Move assignment with a value.
     * @param val The source value.
     * @return this
     */
    Optional& operator=(MoveInitValue val) noexcept(
        std::is_nothrow_move_assignable<T>::value&& std::is_nothrow_move_constructible<T>::value)
    {
        if (hasValue_)
        {
            storage_.moveAssign(std::move(val));
        }
        else
        {
            hasValue_ = storage_.construct(std::move(val));
        }

        return *this;
    }

    /**
     * @brief Check if the optional contains a value.
     */
    explicit operator bool() const noexcept
    {
        return hasValue_;
    }

    /**
     * @brief Dereference the stored value.
     * @return A reference to the stored value.
     */
    Value& operator*() noexcept
    {
        return storage_.value();
    }

    /**
     * @brief Dereference the stored value.
     * @return A pointer to the stored value.
     */
    Value* operator->() noexcept
    {
        return &storage_.value();
    }

    /**
     * @brief Equal operator with instance.
     * @param other The other instance.
     * @return true if both optionals are equal.
     */
    bool operator==(const Optional& other) const noexcept
    {
        bool same = hasValue_ == other.hasValue_;
        if (same && hasValue_)
        {
            same &= storage_.equal(other.storage_);
        }
        return same;
    }

    /**
     * @brief Equal operator with value.
     * @param val The value to compare to.
     * @return true if the optional contains a value and the values are equal.
     */
    bool operator==(const Value& val) const noexcept
    {
        bool same = hasValue_;
        if (same)
        {
            same &= storage_.equal(val);
        }
        return same;
    }

    /**
     * @brief Unequal operator with instance.
     * @param other The other instance.
     * @return true if both optionals are NOT equal.
     */
    bool operator!=(const Optional& other) const noexcept
    {
        return !operator==(other);
    }

    /**
     * @brief Unequal operator with value.
     * @param val The value to compare to.
     * @return true if the optional does not contain a value or the values are
     *         NOT equal.
     */
    bool operator!=(const Value& val) const noexcept
    {
        return !operator==(val);
    }

    /**
     * @brief Emplace a value into the optional by calling the constructor.
     * @tparam Args Argument types.
     * @param args Arguments that are forwarded to the constructor. A bool for
     *             Optional<void> that determines if a value is contained after
     *             the call.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    template<typename... Args>
    void emplace(Args&&... args) noexcept(std::is_nothrow_constructible<T, Args&&...>::value)
    {
        if (hasValue_)
        {
            storage_.release();
        }

        hasValue_ = storage_.template emplace<Args...>(std::forward<Args>(args)...);
    }

    /**
     * @brief Check if the optional contains a value.
     * @return true if a value is contained.
     */
    bool hasValue() const noexcept
    {
        return hasValue_;
    }

    /**
     * @brief Reset the optional.
     */
    void reset() noexcept
    {
        if (hasValue_)
        {
            storage_.release();
            hasValue_ = false;
        }
    }

    /**
     * @brief Return the contained value.
     * @return A const reference to the contained value.
     *
     * @remark
     * Unlike the STL API, this one does NOT check whether the value really exists.
     */
    const Value& value() const noexcept
    {
        return storage_.value();
    }

    /**
     * @brief Return the contained value.
     * @return A reference to the contained value.
     *
     * @remark
     * Unlike the STL API, this one does NOT check whether the value really exists.
     * If value() is called without initialization, this leads to undefined behavior.
     */
    Value& value() noexcept
    {
        return storage_.value();
    }

protected:
    /** @brief Storage for the value. */
    internal::OptionalStorage<T> storage_{};
    /** @brief Flag whether the optional contains a value. */
    bool hasValue_{false};
};

/**
 * @brief Optional class with API similar to C++17's std::optional for non
 *        trivial types.
 *
 * @tparam T The type to be wrapped into the Optional.
 */
template<typename T>
class NonTrivialOptional final : public internal::Optional<T>
{
    using Base = internal::Optional<T>;

public:
    using Base::Base;

    /**
     * @brief Copy constructor.
     * @param other The source instance.
     */
    NonTrivialOptional(const NonTrivialOptional& other) noexcept(std::is_nothrow_copy_constructible<T>::value) : Base()
    {
        if (other.hasValue_)
        {
            this->storage_.copyConstruct(other.storage_);
            this->hasValue_ = true;
        }
    }

    /**
     * @brief Move constructor.
     * @param other The source instance.
     */
    NonTrivialOptional(NonTrivialOptional&& other) noexcept(std::is_nothrow_move_constructible<T>::value) : Base()
    {
        if (other.hasValue_)
        {
            this->storage_.moveConstruct(other.storage_);
            this->hasValue_ = true;
        }
    }

    /**
     * @brief Destructor.
     */
    ~NonTrivialOptional()
    {
        if (this->hasValue_)
        {
            this->storage_.release();
        }
    }

    using Base::operator=;

    /**
     * @brief Copy assignment.
     * @param other The source instance.
     * @return this
     */
    // clang-format off
    // RULECHECKER_comment(2, 23, check_inherited_member_function_hidden, "The method is being used in the base class.", true);
    // clang-format on
    NonTrivialOptional& operator=(const NonTrivialOptional& other) noexcept(
        std::is_nothrow_copy_assignable<T>::value&& std::is_nothrow_copy_constructible<T>::value)
    {
        if (other.hasValue_)
        {
            if (this->hasValue_)
            {
                this->storage_.copyAssign(other.storage_);
            }
            else
            {
                this->storage_.copyConstruct(other.storage_);
                this->hasValue_ = true;
            }
        }
        else if (this->hasValue_)
        {
            this->storage_.release();
            this->hasValue_ = false;
        }

        return *this;
    }

    /**
     * @brief Move assignment.
     * @param other The source instance.
     * @return this
     */
    // clang-format off
    // RULECHECKER_comment(2, 23, check_inherited_member_function_hidden, "The method is being used in the base class.", true);
    // clang-format on
    NonTrivialOptional& operator=(NonTrivialOptional&& other) noexcept(
        std::is_nothrow_move_assignable<T>::value&& std::is_nothrow_move_constructible<T>::value)
    {
        if (other.hasValue_)
        {
            if (this->hasValue_)
            {
                this->storage_.moveAssign(other.storage_);
            }
            else
            {
                this->storage_.moveConstruct(other.storage_);
                this->hasValue_ = true;
            }
        }
        else if (this->hasValue_)
        {
            this->storage_.release();
            this->hasValue_ = false;
        }

        return *this;
    }
};

} // namespace internal

/**
 * @brief Optional class with API similar to C++17's std::optional.
 *
 * @tparam T The type to be wrapped into the Optional.
 */
template<typename T>
using Optional = typename std::conditional<
    std::is_void<T>::value || (std::is_trivially_copyable<T>::value && std::is_trivially_destructible<T>::value),
    internal::Optional<T>,
    internal::NonTrivialOptional<T>>::type;

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_OPTIONAL_HPP
