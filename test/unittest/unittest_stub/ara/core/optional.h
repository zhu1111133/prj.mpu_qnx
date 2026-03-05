//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2021-2025] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file optional.h
//==============================================================================================

#ifndef ARA_CORE_OPTIONAL_H_
#define ARA_CORE_OPTIONAL_H_

#include "ara/core/abort.h"
#include "ara/core/internal/optional_internal.h"

namespace ara {
namespace core {

/// @brief Placeholder for empty optionals
class nullopt_t {
   public:
    class placeholder {};
    constexpr explicit nullopt_t(placeholder) {
    }
};

/// @brief Singleton instance of the placeholder for empty optionals
constexpr nullopt_t nullopt{nullopt_t::placeholder()};

/// @brief Re-implementation of the C++17 Optional class. It manages optional values, i.e. values that
/// may or may not be present. The existence can be evaluated during both compile-time and runtime.
///
/// @tparam T The type wrapped in the optional
///
/// @traceid{SWS_CORE_01033}
template <typename T>
class Optional final : private internal::OptionalAssignmentsBase<T>,
                       private internal::DisableCopy<T>,
                       private internal::DisableCopyAssign<T>,
                       private internal::DisableMove<T>,
                       private internal::DisableMoveAssign<T> {
    static_assert(!std::is_same<std::decay_t<T>, in_place_t>::value, "Cannot construct optional from in_place_t");
    static_assert(!std::is_same<std::decay_t<T>, nullopt_t>::value, "Cannot construct optional from nullopt_t");
    static_assert(!std::is_reference<T>::value, "Cannot construct optional from references");
    static_assert(std::is_object<T>::value, "T should be an object type");
    static_assert(std::is_destructible<T>::value, "T should be destructible");

    /// @brief Type alias for the optional base class
    using Base = internal::OptionalAssignmentsBase<T>;

   public:
    /// @brief Type alias for the contained type T
    using value_type = T;

    // Constructors

    /// @brief Default constructor for Optional
    ///
    /// @returns An empty Optional
    constexpr Optional() noexcept = default;

    /// @brief Constructor for Optional from nullopt
    ///
    /// @returns An empty Optional
    // RULECHECKER_comment(1, 1, check_non_explicit_non_fundamental_constructor, "This constructor is not explicit as per AUTOSAR Adaptive Standard.", true)
    constexpr Optional(nullopt_t) noexcept {
    }

    /// @brief Copy-construct an Optional from another instance.
    /// Constructor is constexpr if std::is_trivially_copy_constructible<T>
    ///
    /// @param other the other Optional
    ///
    /// @throws Any exception thrown by the selected constructor of T
    constexpr Optional(const Optional& /* other */) = default;

    /// @brief Move-construct an Optional from another instance.
    /// Constructor is constexpr if std::is_trivially_move_constructible<T>
    ///
    /// @param other the other Optional
    ///
    /// @throws Any exception thrown by the selected constructor of T. Is noexcept if T is nothrow move constructible.
    constexpr Optional(Optional&& /* other */) = default;

    /// @brief Constructor initializing Optional from value as if direct-non-list-initializing
    ///
    /// @tparam Args...  the types of arguments given to this function
    ///
    /// @param in_place Tag signifying that the value should be in-place constructed
    /// @param args Variadic arguments passed to the constructor of T
    ///
    /// @throws Any exception thrown by the selected constructor of T
    template <class... Args, class = std::enable_if_t<std::is_constructible<T, Args...>::value>>
    constexpr explicit Optional(in_place_t, Args&&... args) : Base(in_place, std::forward<Args>(args)...) {
    }

    /// @brief Constructor initializing Optional from value as if direct-list-initializing
    ///
    /// @tparam Args...  the types of arguments given to this function
    /// @tparam U type of the values in the initializer list
    ///
    /// @param in_place Tag signifying that the value should be in-place constructed
    /// @param il initializer list passed to the constructor of T
    /// @param args Variadic arguments passed to the constructor of T
    ///
    /// @throws Any exception thrown by the selected constructor of T
    template <class U, class... Args,
              class = std::enable_if_t<std::is_constructible<T, std::initializer_list<U>&, Args...>::value>>
    constexpr explicit Optional(in_place_t, std::initializer_list<U> il, Args&&... args)
        : Base(in_place, il, std::forward<Args>(args)...) {
    }

    /// @brief Conditionally explicit constructor initializing Optional from value as if direct-non-list-initializing
    ///
    /// @tparam U type from which T can be constructed
    ///
    /// @param u Value from which the Optional is constructed
    ///
    /// @throws Any exception thrown by the selected constructor of T
    template <class U = T,
              typename std::enable_if_t<
                  std::is_constructible<T, U&&>::value && !std::is_same<std::decay_t<U>, in_place_t>::value &&
                      !std::is_same<std::decay_t<U>, Optional<T>>::value && !std::is_convertible<U&&, T>::value,
                  bool> = false>
    explicit constexpr Optional(U&& u) : Base(in_place, std::forward<U>(u)) {
    }

    /// @brief Conditionally explicit constructor initializing Optional from value as if direct-non-list-initializing
    ///
    /// @tparam U type from which T can be constructed
    ///
    /// @param u Value from which the Optional is constructed
    ///
    /// @throws Any exception thrown by the selected constructor of
    // RULECHECKER_comment(1, 6, check_non_explicit_non_fundamental_constructor, "This constructor is not explicit as per AUTOSAR Adaptive Standard.", true)
    template <class U = T,
              typename std::enable_if_t<
                  std::is_constructible<T, U&&>::value && !std::is_same<std::decay_t<U>, in_place_t>::value &&
                      !std::is_same<std::decay_t<U>, Optional<T>>::value && std::is_convertible<U&&, T>::value,
                  bool> = false>
    constexpr Optional(U&& u) : Base(in_place, std::forward<U>(u)) {
    }

    /// @brief Conditionally explicit converting copy constructor
    ///
    /// @tparam U type from which T can be constructed
    ///
    /// @param other Optional<U> where T can be constructed from U
    ///
    /// @throws Any exception thrown by the selected constructor of T
    template <class U, typename std::enable_if_t<std::is_constructible<T, const U&>::value &&
                                                     !internal::ConstructibleFrom<T, Optional<U>>::value &&
                                                     !std::is_convertible<const U&, T>::value,
                                                 bool> = false>
    explicit Optional(const Optional<U>& other) {
        if (other) {
            static_cast<void>(emplace(*other));
        }
    }

    /// @brief Conditionally explicit converting copy constructor
    ///
    /// @tparam U type from which T can be constructed
    ///
    /// @param other Optional<U> where T can be constructed from U
    ///
    /// @throws Any exception thrown by the selected constructor of T
    // RULECHECKER_comment(1, 5, check_non_explicit_non_fundamental_constructor, "This constructor is not explicit as per AUTOSAR Adaptive Standard.", true)
    template <class U, typename std::enable_if_t<std::is_constructible<T, const U&>::value &&
                                                     !internal::ConstructibleFrom<T, Optional<U>>::value &&
                                                     std::is_convertible<const U&, T>::value,
                                                 bool> = false>
    Optional(const Optional<U>& other) {
        if (other) {
            static_cast<void>(emplace(*other));
        }
    }

    /// @brief Conditionally explicit converting move constructor
    ///
    /// @tparam U type from which T can be constructed
    ///
    /// @param other Optional<U> where T can be constructed from U
    ///
    /// @throws Any exception thrown by the selected constructor of T
    template <class U, typename std::enable_if_t<std::is_constructible<T, U&&>::value &&
                                                     !internal::ConstructibleFrom<T, Optional<U>>::value &&
                                                     !std::is_convertible<U&&, T>::value,
                                                 bool> = false>
    explicit Optional(Optional<U>&& other) {
        if (other) {
            static_cast<void>(emplace(std::forward<U>(*other)));
        }
    }

    /// @brief Conditionally explicit converting move constructor
    ///
    /// @tparam U type from which T can be constructed
    ///
    /// @param other Optional<U> where T can be constructed from U
    ///
    /// @throws Any exception thrown by the selected constructor of T
    // RULECHECKER_comment(1, 5, check_non_explicit_non_fundamental_constructor, "This constructor is not explicit as per AUTOSAR Adaptive Standard.", true)
    template <class U, typename std::enable_if_t<std::is_constructible<T, U&&>::value &&
                                                     !internal::ConstructibleFrom<T, Optional<U>>::value &&
                                                     std::is_convertible<U&&, T>::value,
                                                 bool> = false>
    Optional(Optional<U>&& other) {
        if (other) {
            static_cast<void>(emplace(std::forward<U>(*other)));
        }
    }

    /// @brief Destructor.
    ///
    /// The destructor is trivial if std::is_trivially_destructible<T>
    ///
    /// @throws May throw, depending on properties of T
    ~Optional() = default;

    // Assignments

    /// @brief Assignment to nullopt
    ///
    /// @attention The contained value is destroyed
    ///
    /// @returns *this, an empty Optional
    Optional& operator=(nullopt_t) noexcept {
        reset();
        return *this;
    }

    /// @brief Copy-assign other Optional to this instance
    ///
    /// @param other The other Optional
    ///
    /// @throws Any exception thrown by the selected constructor of T
    ///
    /// @returns *this, containing the contents of @a other
    Optional& operator=(const Optional& /* other */) = default;

    /// @brief Move-assign other Optional to this instance
    ///
    /// @param other The other Optional
    ///
    /// @throws Any exception thrown by the selected constructor of T. Is noexcept if T is nothrow move assignable and
    /// constructible
    ///
    /// @returns *this, containing the contents of @a other
    Optional& operator=(Optional&& /* other */) = default;

    /// @brief Move-assign value to this instance
    ///
    /// @tparam U type from which T can be assigned and constructed
    ///
    /// @param other new value for optional. If this contains a value, assign other to the contained value,
    /// otherwise construct contained value from other.
    ///
    /// @throws Any exception thrown by the selected constructor of T. Is noexcept if T is nothrow move assignable and
    /// constructible
    ///
    /// @returns *this, containing the contents of @a other
    template <class U = T,
              class = std::enable_if_t<!std::is_same<Optional<T>, std::decay_t<U>>::value &&
                                       !(std::is_scalar<T>::value && std::is_same<T, std::decay_t<U>>::value) &&
                                       std::is_constructible<T, U>::value && std::is_assignable<T&, U>::value>>
    Optional& operator=(U&& other) {
        if (this->data_.is_initialized()) {
            **this = std::forward<U>(other);
        } else {
            this->data_.construct(std::forward<U>(other));
        }
        return *this;
    }

    /// @brief Copy-assign other Optional to this instance
    ///
    /// @tparam U type from which T can be assigned and constructed
    ///
    /// @param other Optional<U> where U can be converted to T
    ///
    /// @throws Any exception thrown by the selected constructor of T
    ///
    /// @returns *this, containing the contents of @a other
    template <class U, class = std::enable_if_t<std::is_constructible<T, const U&>::value &&
                                                std::is_assignable<T&, const U&>::value &&
                                                !internal::ConstructibleFrom<T, Optional<U>>::value &&
                                                !internal::AssignableFrom<T, Optional<U>>::value>>
    Optional& operator=(const Optional<U>& other) {
        if (other) {
            if (this->data_.is_initialized()) {
                **this = *other;
            } else {
                this->data_.construct(*other);
            }
        } else {
            this->reset();
        }
        return *this;
    }

    /// @brief Move-assign other Optional to this instance
    ///
    /// @tparam U type from which T can be assigned and constructed
    ///
    /// @param other Optional<U> where U can be converted to T
    ///
    /// @throws Any exception thrown by the selected constructor of T
    ///
    /// @returns *this, containing the contents of @a other
    template <class U,
              class = std::enable_if_t<std::is_constructible<T, U>::value && std::is_assignable<T&, U>::value &&
                                       !internal::ConstructibleFrom<T, Optional<U>>::value &&
                                       !internal::AssignableFrom<T, Optional<U>>::value>>
    Optional& operator=(Optional<U>&& other) {
        if (other) {
            if (this->data_.is_initialized()) {
                **this = std::move(*other);
            } else {
                this->data_.construct(std::move(*other));
            }
        } else {
            this->reset();
        }
        return *this;
    }

    /// @brief Put a new value into this instance, constructed in-place from the given arguments.
    ///
    /// @tparam Args...  the types of arguments given to this function
    ///
    /// @param args  the arguments used for constructing the value
    ///
    /// @throws Any exception thrown by the selected constructor of T
    template <class... Args, typename std::enable_if_t<std::is_constructible<T, Args&&...>::value, bool> = true>
    T& emplace(Args&&... args) {
        *this = nullopt;
        this->data_.construct(std::forward<Args>(args)...);
        return **this;
    }

    /// @brief Put a new value into this instance, constructed in-place from the given arguments.
    ///
    /// @tparam U type of the values contained in the initializer list
    /// @tparam Args...  the types of arguments given to this function
    ///
    /// @param Initializer list used to construct value
    /// @param args  the arguments used for constructing the value
    ///
    /// @throws Any exception thrown by the selected constructor of T
    template <
        class U, class... Args,
        typename std::enable_if_t<std::is_constructible<T, std::initializer_list<U>&, Args&&...>::value, bool> = true>
    T& emplace(std::initializer_list<U> il, Args&&... args) {
        *this = nullopt;
        this->data_.construct(il, std::forward<Args>(args)...);
        return **this;
    }

    // Swap

    /// @brief Swaps contained value and initialization status with those of @a other
    ///
    /// @param other other Optional instance
    void swap(Optional& other) noexcept(std::is_nothrow_move_constructible<T>::value &&
                                        is_nothrow_swappable<T>::value) {
        using std::swap;
        if (this->data_.is_initialized() && other.data_.is_initialized()) {
            swap(**this, *other);
        } else if (other.data_.is_initialized()) {
            this->data_.construct(std::move(*other));
            other.reset();
        } else if (this->data_.is_initialized()) {
            other.data_.construct(std::move(**this));
            this->reset();
        } else {
            return;
        }
    }

    // Observers

    /// @brief Address of contained value
    ///
    /// @attention Using this operator will lead to an abort if *this does not contain a value
    ///
    /// @returns a pointer to the contained value
    constexpr const T* operator->() const {
        if (!this->data_.is_initialized()) {
            ara::core::Abort(
                "[core-types][Optional<T>][FATAL] const operator->() called on uninitialized Optional instance");
        }
        return std::addressof(this->data_.get());
    }

    /// @brief Address of contained value
    ///
    /// @attention Using this operator will lead to an abort if *this does not contain a value
    ///
    /// @returns a pointer to the contained value
    constexpr T* operator->() {
        if (!this->data_.is_initialized()) {
            ara::core::Abort("[core-types][Optional<T>][FATAL] operator->() called on uninitialized Optional instance");
        }
        return std::addressof(this->data_.get());
    }

    /// @brief Access the contained value
    ///
    /// @attention Using this operator will lead to an abort if *this does not contain a value
    ///
    /// @returns a const reference to the contained value
    constexpr const T& operator*() const& {
        if (!this->data_.is_initialized()) {
            ara::core::Abort(
                "[core-types][Optional<T>][FATAL] const lval operator*() called on uninitialized Optional instance");
        }
        return this->data_.get();
    }

    /// @brief Access the contained value
    ///
    /// @attention Using this operator will lead to an abort if *this does not contain a value
    ///
    /// @returns a reference to the contained value
    constexpr T& operator*() & {
        if (!this->data_.is_initialized()) {
            ara::core::Abort(
                "[core-types][Optional<T>][FATAL] lval operator*() called on uninitialized Optional instance");
        }
        return this->data_.get();
    }

    /// @brief Access the contained value
    ///
    /// @attention Using this operator will lead to an abort if *this does not contain a value
    ///
    /// @returns an rvalue reference to the contained value
    constexpr T&& operator*() && {
        if (!this->data_.is_initialized()) {
            ara::core::Abort(
                "[core-types][Optional<T>][FATAL] rval operator*() called on uninitialized Optional instance");
        }
        return std::move(this->data_.get());
    }

    /// @brief Access the contained value
    ///
    /// @attention Using this operator will lead to an abort if *this does not contain a value
    ///
    /// @returns a const rvalue reference to the contained value
    constexpr const T&& operator*() const&& {
        if (!this->data_.is_initialized()) {
            ara::core::Abort(
                "[core-types][Optional<T>][FATAL] const rval operator*() called on uninitialized Optional instance");
        }
        return std::move(this->data_.get());
    }

    /// @brief Check whether the Optional contains a value
    ///
    /// @returns true if Optional contains a value, false otherwise
    constexpr explicit operator bool() const noexcept {
        return this->has_value();
    }

    /// @brief Check whether the Optional contains a value
    ///
    /// @returns true if Optional contains a value, false otherwise
    constexpr bool has_value() const noexcept {
        return this->data_.is_initialized();
    }

    /// @brief Returns the contained value or the given default value.
    ///
    /// If the Optional contains a value, it is returned. Otherwise, the specified
    /// default value is returned, static_casted to T.
    ///
    /// @tparam U  the type of @a val
    ///
    /// @param val  the value to use if *this does not contain a value
    ///
    /// @throws May throw, depending on properties of T.
    ///
    /// @returns Either the contained value or the given default value
    template <class U>
    constexpr T value_or(U&& val) const& {
        static_assert(std::is_copy_constructible<T>::value && std::is_convertible<U&&, T>::value,
                      "Cannot construct T from U");
        return this->data_.is_initialized() ? **this : static_cast<T>(std::forward<U>(val));
    }

    /// @brief Returns the contained value or the given default value.
    ///
    /// If the Optional contains a value, it is returned. Otherwise, the specified
    /// default value is returned, static_casted to T.
    ///
    /// @tparam U  the type of @a val
    ///
    /// @param val  the value to use if *this does not contain a value
    ///
    /// @throws May throw, depending on properties of T.
    ///
    /// @returns Either the contained value or the given default value
    template <class U>
    constexpr T value_or(U&& val) && {
        static_assert(std::is_move_constructible<T>::value && std::is_convertible<U&&, T>::value,
                      "Cannot construct T from U");
        return this->data_.is_initialized() ? std::move(**this) : static_cast<T>(std::forward<U>(val));
    }

    /// @brief Destroys the contained value and sets optional to empty
    constexpr void reset() noexcept {
        this->data_.internal_reset();
    }
};

// Relational operators

/// @brief Compare two Optional instances for equality
///
/// Two Optionals are equal if either both are empty or
/// if both contain the same value
///
/// @tparam T type contained in Optional x
/// @tparam U type contained in Optional y
///
/// @param x left hand side of the comparison
/// @param y right hand side of the comparison
///
/// @returns true if the Optionals are equal, false otherwise
template <class T, class U>
constexpr bool operator==(const Optional<T>& x, const Optional<U>& y) {
    return static_cast<bool>(x) == static_cast<bool>(y) ? (!static_cast<bool>(x) || (*x == *y)) : false;
}

/// @brief Compare two Optional instances for inequality
///
/// Two Optionals are not equal if only one of them contains a value
/// or if both contain values AND their contained values are different
///
/// @tparam T type contained in Optional x
/// @tparam U type contained in Optional y
///
/// @param x left hand side of the comparison
/// @param y right hand side of the comparison
///
/// @returns true if the Optionals are equal, false otherwise
template <class T, class U>
constexpr bool operator!=(const Optional<T>& x, const Optional<U>& y) {
    return static_cast<bool>(x) != static_cast<bool>(y) ? true : (static_cast<bool>(x) && (*x != *y));
}

/// @brief Compare whether the left-hand Optional is smaller than the right-hand Optional
///
/// Optional x is smaller than y if both contain a value and the contained
/// value in x is smaller than that in y
///
/// @tparam T type contained in Optional x
/// @tparam U type contained in Optional y
///
/// @param x left hand side of the comparison
/// @param y right hand side of the comparison
///
/// @returns true if x is smaller than y, false otherwise
template <class T, class U>
constexpr bool operator<(const Optional<T>& x, const Optional<U>& y) {
    return static_cast<bool>(y) ? (!static_cast<bool>(x) || (*x < *y)) : false;
}

/// @brief Compare whether the left-hand Optional is greater than the right-hand Optional
///
/// Optional x is greater than y if x contains a value and y is either empty
/// or the value contained in y is smaller than that in x
///
/// @tparam T type contained in Optional x
/// @tparam U type contained in Optional y
///
/// @param x left hand side of the comparison
/// @param y right hand side of the comparison
///
/// @returns true if x is greater than y, false otherwise
template <class T, class U>
constexpr bool operator>(const Optional<T>& x, const Optional<U>& y) {
    return static_cast<bool>(x) ? (!static_cast<bool>(y) || (*x > *y)) : false;
}

/// @brief Compare whether the left-hand Optional is smaller than or equal to the right-hand Optional
///
/// Optional x is smaller than or equal to y if either x is empty
/// or if both contain values and the value in x is smaller than or equal to that in y
///
/// @tparam T type contained in Optional x
/// @tparam U type contained in Optional y
///
/// @param x left hand side of the comparison
/// @param y right hand side of the comparison
///
/// @returns true if x is smaller than or equal to y, false otherwise
template <class T, class U>
constexpr bool operator<=(const Optional<T>& x, const Optional<U>& y) {
    return static_cast<bool>(x) ? (static_cast<bool>(y) && (*x <= *y)) : true;
}

/// @brief Compare whether the left-hand Optional is greater than or equal to the right-hand Optional
///
/// Optional x is greater than or equal to y if y is empty
/// or if both contain values and the value in x is greater than or equal to that in y
///
/// @tparam T type contained in Optional x
/// @tparam U type contained in Optional y
///
/// @param x left hand side of the comparison
/// @param y right hand side of the comparison
///
/// @returns true if x is greater than or equal to y, false otherwise
template <class T, class U>
constexpr bool operator>=(const Optional<T>& x, const Optional<U>& y) {
    return static_cast<bool>(y) ? (static_cast<bool>(x) && (*x >= *y)) : true;
}

// Comparison with nullopt

/// @brief Compare whether the left hand Optional is equal to nullopt
/// An Optional is equal to nullopt if it does not contain a value
///
/// @tparam T type contained in the left hand Optional
///
/// @param x left hand side of the comparison
/// @param nullopt right hand side of comparison
///
/// @returns true if x is equal to nullopt, false otherwise
template <class T>
constexpr bool operator==(const Optional<T>& x, nullopt_t) noexcept {
    return !static_cast<bool>(x);
}

/// @brief Compare whether the right hand Optional is equal to nullopt
/// An Optional is equal to nullopt if it does not contain a value
///
/// @tparam T type contained in the right hand Optional
///
/// @param nullopt left hand side of comparison
/// @param x right hand side of the comparison
///
/// @returns true if x is equal to nullopt, false otherwise
template <class T>
constexpr bool operator==(nullopt_t, const Optional<T>& x) noexcept {
    return !static_cast<bool>(x);
}

/// @brief Compare whether the left hand Optional is not equal to nullopt
/// An Optional is not equal to nullopt if it contains a value
///
/// @tparam T type contained in the left hand Optional
///
/// @param x left hand side of the comparison
/// @param nullopt right hand side of comparison
///
/// @returns true if the x is not equal to nullopt, false otherwise
template <class T>
constexpr bool operator!=(const Optional<T>& x, nullopt_t) noexcept {
    return static_cast<bool>(x);
}

/// @brief Compare whether the right hand Optional is not equal to nullopt
/// An Optional is not equal to nullopt if it contains a value
///
/// @tparam T type contained in the right hand Optional
///
/// @param nullopt left hand side of comparison
/// @param x right hand side of the comparison
///
/// @returns true if x is not equal to nullopt, false otherwise
template <class T>
constexpr bool operator!=(nullopt_t, const Optional<T>& x) noexcept {
    return static_cast<bool>(x);
}

/// @brief Compare whether the left hand Optional is smaller than nullopt
/// An Optional is never smaller than nullopt
///
/// @tparam T type contained in the right hand Optional
///
/// @param x left hand side of the comparison
/// @param nullopt right hand side of comparison
///
/// @returns false
template <class T>
constexpr bool operator<(const Optional<T>& /* x */, nullopt_t) noexcept {
    return false;
}

/// @brief Compare whether nullopt is smaller than the right hand Optional
/// nullopt is smaller than any Optional which contains a value
///
/// @tparam T type contained in the right hand Optional
///
/// @param nullopt left hand side of comparison
/// @param x right hand side of the comparison
///
/// @returns true if nullopt is smaller than x, false otherwise
template <class T>
constexpr bool operator<(nullopt_t, const Optional<T>& x) noexcept {
    return static_cast<bool>(x);
}

/// @brief Compare whether the left hand Optional is smaller than or equal to nullopt
/// An Optional is smaller than or equal to nullopt if it is empty
///
/// @tparam T type contained in the left hand Optional
///
/// @param x left hand side of the comparison
/// @param nullopt right hand side of comparison
///
/// @returns true if x is smaller than or equal to nullopt, false otherwise
template <class T>
constexpr bool operator<=(const Optional<T>& x, nullopt_t) noexcept {
    return !static_cast<bool>(x);
}

/// @brief Compare whether nullopt is smaller than or equal to the right hand Optional
/// nullopt is always smaller than or equal to any Optional
///
/// @tparam T type contained in the right hand Optional
///
/// @param nullopt left hand side of comparison
/// @param x right hand side of the comparison
///
/// @returns true
template <class T>
constexpr bool operator<=(nullopt_t, const Optional<T>& /* x */) noexcept {
    return true;
}

/// @brief Compare whether the left hand Optional is greater than nullopt
/// An Optional is greater than nullopt if it contains a value
///
/// @tparam T type contained in the left hand Optional
///
/// @param x left hand side of the comparison
/// @param nullopt right hand side of comparison
///
/// @returns true if x is greater than nullopt, false otherwise
template <class T>
constexpr bool operator>(const Optional<T>& x, nullopt_t) noexcept {
    return static_cast<bool>(x);
}

/// @brief Compare whether nullopt is greater than the right hand Optional
/// nullopt is never greater than any Optional
///
/// @tparam T type contained in the right hand Optional
///
/// @param nullopt left hand side of comparison
/// @param x right hand side of the comparison
///
/// @returns false
template <class T>
constexpr bool operator>(nullopt_t, const Optional<T>& /* x */) noexcept {
    return false;
}

/// @brief Compare whether the left hand Optional is greater than or equal to nullopt
/// Any Optional is always greater than or equal to nullopt
///
/// @tparam T type contained in the left hand Optional
///
/// @param x left hand side of the comparison
/// @param nullopt right hand side of comparison
///
/// @returns true
template <class T>
constexpr bool operator>=(const Optional<T>& /* x */, nullopt_t) noexcept {
    return true;
}

/// @brief Compare whether nullopt is greater than or equal to the right hand Optional
/// nullopt is greater than or equal to nay empty Optional
///
/// @tparam T type contained in the right hand Optional
///
/// @param nullopt left hand side of comparison
/// @param x right hand side of the comparison
///
/// @returns true if nullopt is greater than or equal to x, false otherwise
template <class T>
constexpr bool operator>=(nullopt_t, const Optional<T>& x) noexcept {
    return !static_cast<bool>(x);
}

// Comparison with T

/// @brief Compare an Optional to a value for equality
///
/// An Optional is equal to a value @a v if it contains a value
/// and the contained value is equal to @a v
///
/// @tparam T type contained in the Optional x
/// @tparam U type of the value v
///
/// @param x left hand side Optional
/// @param v right hand side value
///
/// @returns true if x is equal to v, false otherwise
template <class T, class U>
constexpr bool operator==(const Optional<T>& x, const U& v) {
    return static_cast<bool>(x) ? *x == v : false;
}

/// @brief Compare a value to an Optional for equality
///
/// An Optional is equal to a value @a v if it contains a value
/// and the contained value is equal to @a v
///
/// @tparam T type contained in the Optional x
/// @tparam U type of the value v
///
/// @param v left hand side value
/// @param x right hand side Optional
///
/// @returns true if v is equal to x, false otherwise
template <class T, class U>
constexpr bool operator==(const U& v, const Optional<T>& x) {
    return static_cast<bool>(x) ? v == *x : false;
}

/// @brief Compare an Optional to a value for inequality
///
/// An Optional is not equal to a value @a v if it is empty
/// or if the contained value is not equal to @a v
///
/// @tparam T type contained in the Optional x
/// @tparam U type of the value v
///
/// @param x left hand side Optional
/// @param v right hand side value
///
/// @returns true if x is not equal to v, false otherwise
template <class T, class U>
constexpr bool operator!=(const Optional<T>& x, const U& v) {
    return static_cast<bool>(x) ? *x != v : true;
}

/// @brief Compare a value to an Optional for inequality
///
/// An Optional is not equal to a value @a v if it is empty
/// or if the contained value is not equal to @a v
///
/// @tparam T type contained in the Optional x
/// @tparam U type of the value v
///
/// @param v left hand side value
/// @param x right hand side Optional
///
/// @returns true if v is not equal to x, false otherwise
template <class T, class U>
constexpr bool operator!=(const U& v, const Optional<T>& x) {
    return static_cast<bool>(x) ? v != *x : true;
}

/// @brief Compare whether the left-hand Optional is smaller than the right-hand value
///
/// Optional x is smaller than @a v if it is empty or if the contained
/// value in x is smaller than @a v
///
/// @tparam T type contained in Optional x
/// @tparam U type of the value v
///
/// @param x left hand side of the comparison
/// @param v right hand side of the comparison
///
/// @returns true if x is smaller than v, false otherwise
template <class T, class U>
constexpr bool operator<(const Optional<T>& x, const U& v) {
    return static_cast<bool>(x) ? *x < v : true;
}

/// @brief Compare whether the left-hand value is smaller than the right-hand Optional
///
/// v is smaller than Optional x and v is smaller than the value contained in Optional x
///
/// @tparam T type contained in Optional x
/// @tparam U type of the value v
///
/// @param v left hand side of the comparison
/// @param x right hand side of the comparison
///
/// @returns true if v is smaller than x, false otherwise
template <class T, class U>
constexpr bool operator<(const U& v, const Optional<T>& x) {
    return static_cast<bool>(x) ? v < *x : false;
}

/// @brief Compare whether the left-hand Optional is smaller than or equal to the right-hand value
///
/// Optional x is smaller than or equal to v if either x is empty
/// or if the value in x is smaller than or equal to v
///
/// @tparam T type contained in Optional x
/// @tparam U type of the value v
///
/// @param x left hand side of the comparison
/// @param v right hand side of the comparison
///
/// @returns true if x is smaller than or equal to v, false otherwise
template <class T, class U>
constexpr bool operator<=(const Optional<T>& x, const U& v) {
    return static_cast<bool>(x) ? *x <= v : true;
}

/// @brief Compare whether the left-hand value is smaller than or equal to the right-hand Optional
///
/// Value @a v is smaller than or equal to @a x if x contains a value
/// and v is smaller than or equal to the value contained in x
///
/// @tparam T type contained in Optional x
/// @tparam U type of the value v
///
/// @param v left hand side of the comparison
/// @param x right hand side of the comparison
///
/// @returns true if v is smaller than or equal to x, false otherwise
template <class T, class U>
constexpr bool operator<=(const U& v, const Optional<T>& x) {
    return static_cast<bool>(x) ? v <= *x : false;
}

/// @brief Compare whether the left-hand Optional is greater than the right-hand value
///
/// Optional x is greater than v if x contains a value and
/// the value contained in x is greater than v
///
/// @tparam T type contained in Optional x
/// @tparam U type of the value v
///
/// @param x left hand side of the comparison
/// @param v right hand side of the comparison
///
/// @returns true if x is greater than v, false otherwise
template <class T, class U>
constexpr bool operator>(const Optional<T>& x, const U& v) {
    return static_cast<bool>(x) ? *x > v : false;
}

/// @brief Compare whether the left-hand value is greater than the right-hand Optional
///
/// Value v is greater than x if x is empty or
/// if v is greater than the value contained in x
///
/// @tparam T type contained in Optional x
/// @tparam U type of the value v
///
/// @param v left hand side of the comparison
/// @param x right hand side of the comparison
///
/// @returns true if v is greater than x, false otherwise
template <class T, class U>
constexpr bool operator>(const U& v, const Optional<T>& x) {
    return static_cast<bool>(x) ? v > *x : true;
}

/// @brief Compare whether the left-hand Optional is greater than or equal to the right-hand value
///
/// Optional x is greater than or equal to v if x contains a value
/// and the value contained in x is greater than or equal to v
///
/// @tparam T type contained in Optional x
/// @tparam U type of the value v
///
/// @param x left hand side of the comparison
/// @param v right hand side of the comparison
///
/// @returns true if x is greater than or equal to v, false otherwise
template <class T, class U>
constexpr bool operator>=(const Optional<T>& x, const U& v) {
    return static_cast<bool>(x) ? *x >= v : false;
}

/// @brief Compare whether the left-hand value is greater than or equal to the right-hand Optional
///
/// Value v is greater than or equal to x if x is empty
/// or if v is greater than or equal to the value contained in x
///
/// @tparam T type contained in Optional x
/// @tparam U type of the value v
///
/// @param v left hand side of the comparison
/// @param x right hand side of the comparison
///
/// @returns true if v is greater than or equal to x, false otherwise
template <class T, class U>
constexpr bool operator>=(const U& v, const Optional<T>& x) {
    return static_cast<bool>(x) ? v >= *x : true;
}

// Specialized algorithms

/// @brief Swaps contained value and initialization status of two optionals
///
/// @param lhs One Optional instance
/// @param rhs Another Optional instance
///
/// @traceid{SWS_CORE_01096}
template <class T,
          typename std::enable_if_t<std::is_move_constructible<T>::value && is_swappable<T>::value, bool> = true>
inline void swap(Optional<T>& lhs, Optional<T>& rhs) noexcept(noexcept(lhs.swap(rhs))) {
    lhs.swap(rhs);
}

template <class T,
          typename std::enable_if_t<!(std::is_move_constructible<T>::value && is_swappable<T>::value), bool> = true>
void swap(Optional<T>& lhs, Optional<T>& rhs) = delete;

/// @brief Create an Optional object from a value
///
/// @tparam T Type of the value contained in the resulting Optional
///
/// @param v value from Which Optional is constructed
///
/// @returns Optional instance containing v
template <class T>
constexpr Optional<std::decay_t<T>> make_optional(T&& v) {
    return Optional<std::decay_t<T>>(std::forward<T>(v));
}

/// @brief In-place construct an Optional<T> from the given arguments
///
/// @tparam T type of the value contained in the resulting Optional
/// @tparam ...Args the types of arguments given to this function
///
/// @param ...args Arguments form which an object of type T is constructed
///
/// @returns Optional instance containing an object of type T
template <class T, class... Args>
constexpr Optional<T> make_optional(Args&&... args) {
    return Optional<T>(in_place, std::forward<Args>(args)...);
}

/// @brief In-place construct an Optional<T> from the given arguments
///
/// @tparam T type of the value contained in the resulting Optional
/// @tparam ...Args the types of arguments given to this function
/// @tparam U Type of the values contained in the initializer list
///
/// @param il Initializer list
/// @param ...args other arguments
///
/// @returns Optional instance containing an object of type T
template <class T, class U, class... Args>
constexpr Optional<T> make_optional(std::initializer_list<U> il, Args&&... args) {
    return Optional<T>(in_place, il, std::forward<Args>(args)...);
}
}  // namespace core
}  // namespace ara

/// @brief specializes the hash algorithm
template <class T>
// RULECHECKER_comment(1, 1, check_template_specialization_location, "Template struct cannot be defined in the same file with the hash struct. This is defined in the functional C++ header.", true)
class std::hash<ara::core::Optional<T>> {
   public:
    std::size_t operator()(const ara::core::Optional<T>& o) const noexcept {
        using std::hash;
        if (static_cast<bool>(o)) {
            return hash<std::remove_const_t<T>>()(*o);
        }
        return static_cast<size_t>(0);
    }
};

#endif  // ARA_CORE_OPTIONAL_H_
