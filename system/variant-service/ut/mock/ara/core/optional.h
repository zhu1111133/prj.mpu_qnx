//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// (c) [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/// @file optional.h
//==============================================================================

#ifndef ARA_CORE_OPTIONAL_H_
#define ARA_CORE_OPTIONAL_H_

#include <functional>
#include <initializer_list>
#include <memory>
#include <type_traits>
#include <utility>

#include "ara/core/optional_error.h"
#include "ara/core/utility.h"

namespace ara {
namespace core {

/// optional for object types
template <class T>
class Optional;

/// @brief Indicator of a valueless condition
struct nullopt_t {
    struct placeholder {};
    explicit constexpr nullopt_t(placeholder) {
    }
};

constexpr nullopt_t nullopt{nullopt_t::placeholder()};

/// @brief helper for details of the Optional implementation
namespace {  // NOLINT (build/namespaces_headers)

template <typename T>
struct is_optional : std::false_type {};
template <typename T>
struct is_optional<Optional<T>> : std::true_type {};

template <typename U, typename T>
using EnableIfConvertible = typename std::enable_if_t<std::is_convertible<U, T>::value>;
template <typename T>
using EnableIfCopyConstructible = typename std::enable_if_t<std::is_copy_constructible<T>::value>;
template <typename T>
using EnableIfMoveConstructible = typename std::enable_if_t<std::is_move_constructible<T>::value>;
template <typename T>
using EnableIfNotOptional = typename std::enable_if_t<!is_optional<typename std::decay<T>::type>::value>;
template <typename T>
using EnableIfLValueReference = typename std::enable_if_t<std::is_lvalue_reference<T>::value>;
template <typename T>
using EnableIfNotLValueReference = typename std::enable_if_t<!std::is_lvalue_reference<T>::value>;
template <typename T, typename... Args>
using EnableIfConstructible = typename std::enable_if_t<std::is_constructible<T, Args...>::value>;
}  // namespace

/// @brief Optional is container with at most one element. The storage of the element is contained and it's lifetime is
/// managed.
///
/// @traceidSWS_CORE_01033}
template <class T>
class Optional {
   public:
    typedef T value_type;

    /// @brief Constexpr constructor
    constexpr Optional() noexcept : contained_empty() {
    }

    /// @brief Constexpr constructor for nullopt_t
    constexpr Optional(nullopt_t) noexcept : contained_empty() {  // NOLINT (runtime/explicit)
    }

    /// @brief Copy constructor for volatile optional is deleted
    /// @attention Deleting the predefined copy-constructor (for volatile, since we don't need it).
    /// Doing so prevents another copy constructor from being implicitly declared.
    /// This will allow us to SFINAE-in the copy-constructor when needed.
    Optional(const volatile Optional&) = delete;

    /// @brief Copy constructor
    /// @throws Any exception thrown by the selected constructor of T.
    template <typename T_ = T, typename = EnableIfCopyConstructible<T_>>
    Optional(const Optional<T>& other) : init(other.init) {
        if (other.init) {
            construct(other.contained_value);
        }
    }

    /// @brief Move constructor for volatile optional is deleted
    /// @attention Delete the predefined move-constructor (for volatile, since we don't need it).
    /// Doing so prevents another move constructor from being implicitly declared.
    /// This will allow us to SFINAE-in the move-constructor when needed.
    Optional(volatile Optional&&) = delete;

    /// @brief Move constructor
    /// @throws May throw, depending on properties of T.
    template <typename T_ = T, typename = EnableIfMoveConstructible<T_>>
    Optional(Optional<T>&& other) noexcept(std::is_nothrow_move_constructible<T>::value)
        : init(other.init) {  // NOLINT (runtime/explicit)
        if (other.init) {
            construct(std::move(other.contained_value));
            other.init = false;
        }
    }

    /// @brief Copy constructor for const volatile T is deleted
    /// @attention Delete the predefined copy-constructor (for volatile, since we don't need it).
    /// Doing so prevents another copy constructor from being implicitly declared.
    /// This will allow us to SFINAE-in the copy-constructor when needed.
    Optional(const volatile T&) = delete;  // NOLINT (runtime/explicit)

    /// @brief Copy constructor for T
    /// @throws Any exception thrown by the copy copy constructor of T.
    template <typename T_ = T, typename = EnableIfCopyConstructible<T_>>
    constexpr Optional(const T& v) : contained_value(v), init(true) {  // NOLINT (runtime/explicit)
    }

    /// @brief Move constructor for volatile T is deleted
    /// @attention The predefined move-constructor (for volatile, since we don't need it).
    /// Doing so prevents another move constructor from being implicitly declared.
    /// This will allow us to SFINAE-in the move-constructor when needed.
    Optional(volatile T&&) = delete;  // NOLINT (runtime/explicit)
    template <typename T_ = T, typename = EnableIfMoveConstructible<T_>>
    constexpr Optional(T&& v) : contained_value(std::forward<T>(v)), init(true) {  // NOLINT (runtime/explicit)
    }

    /// @brief Constructor for non-list-initializing T
    /// @throws Any exception thrown by the selected constructor of T.
    template <class... Args, typename T_ = T, typename = EnableIfConstructible<T_, Args&&...>>
    constexpr explicit Optional(in_place_t, Args&&... args) : contained_value(std::forward<Args>(args)...), init(true) {
    }

    /// @brief Constructor for list-initializing T
    /// @throws Any exception thrown by the selected constructor of T.
    template <class U, class... Args, typename T_ = T,
              typename = EnableIfConstructible<T_, std::initializer_list<U>, Args&&...>>
    constexpr explicit Optional(in_place_t, std::initializer_list<U> il, Args&&... args)
        : contained_value(il, std::forward<Args>(args)...), init(true) {
    }

    /// @brief Destructor
    /// @throws Any exception thrown by the destructor of T.
    ~Optional() {
        if (init && !std::is_trivially_destructible<T>::value) {
            contained_value.~T();
        }
    }

    /// @brief Assignment to nullopt_t
    /// @attention The contained value is destroyed
    Optional<T>& operator=(nullopt_t) noexcept {
        reset();
        return *this;
    }

    /// @brief Copy assignment operator
    /// @throws May throw, depending on properties of T
    /// and the initialization status of *this and rhs.
    Optional<T>& operator=(const Optional<T>& rhs) {
        if (this == &rhs) {
            return *this;
        }
        if (std::is_assignable<T, T>::value && init && rhs.init) {
            contained_value = rhs.contained_value;
        } else {
            reset();
            if (rhs.init) {
                construct(rhs.contained_value);
            }
        }
        return *this;
    }

    /// @brief Move assignment operator
    /// @throws May throw, depending on properties of T
    /// and the initialization status of *this and rhs.
    Optional<T>& operator=(Optional<T>&& rhs) noexcept(
        std::is_nothrow_move_assignable<T>::value&& std::is_nothrow_move_constructible<T>::value) {
        if (std::is_move_assignable<T>::value && init && rhs.init) {
            contained_value = std::move(rhs.contained_value);
        } else {
            reset();
            if (rhs.init) {
                construct(std::move(rhs.contained_value));
                rhs.init = false;
            }
        }
        return *this;
    }

    /// @brief Assignment operator for contained value
    /// @throws May throw, depending on properties of T
    /// and the initialization status of *this.
    template <class U, typename = EnableIfNotOptional<U>>
    Optional<T>& operator=(U&& rhs) {
        if (std::is_assignable<T, U>::value && init) {
            contained_value = std::forward<U>(rhs);
        } else {
            reset();
            construct(std::forward<U>(rhs));
        }
        return *this;
    }

    /// @brief emplacement function for non-list-initializing T
    /// @throws Any exception thrown by the constructor of T.
    template <class... Args, typename T_ = T, typename = EnableIfConstructible<T_, Args&&...>>
    void emplace(Args&&... args) {
        reset();
        construct(std::forward<Args>(args)...);
    }

    /// @brief emplacement function for list-initializing T
    /// @throws Any exception thrown by the constructor of T.
    template <class U, class... Args, typename T_ = T,
              typename = EnableIfConstructible<T_, std::initializer_list<U>, Args&&...>>
    void emplace(std::initializer_list<U> il, Args&&... args) {
        reset();
        ::new (static_cast<void*>(const_cast<std::add_pointer_t<std::remove_const_t<T>>>(&contained_value)))
            T(il, std::forward<Args>(args)...);
        init = true;
    }

    /// @brief Assignment operator for contained value
    /// @throws May throw, depending on properties of T.
    template <typename T_ = T, typename = EnableIfMoveConstructible<T_>>
    void swap(Optional<T>& rhs) noexcept(
        std::is_nothrow_move_constructible<T>::value&& noexcept(std::swap(std::declval<T&>(), std::declval<T&>()))) {
        std::swap(contained_value, rhs.contained_value);
        std::swap(init, rhs.init);
    }

    /// @brief Destroys the contained value
    void reset() noexcept {
        if (init && !std::is_trivially_destructible<T>::value) {
            contained_value.~T();
        }
        init = false;
    }

    /// @brief Accesses the contained value
    /// @attention No check is performed whether the optional contains a value.
    /// @return Pointer to the contained value.
    constexpr T const* operator->() const {
        return &contained_value;
    }

    /// @brief Accesses the contained value
    /// @attention No check is performed whether the optional contains a value.
    /// @return Pointer to the contained value.
    T* operator->() {
        return &contained_value;
    }

    /// @brief Accesses the contained value
    /// @attention No check is performed whether the optional contains a value.
    /// @return Reference to the contained value.
    constexpr T const& operator*() const {
        return contained_value;
    }

    /// @brief Accesses the contained value
    /// @attention No check is performed whether the optional contains a value.
    /// @return Reference to the contained value.
    T& operator*() {
        return contained_value;
    }

    /// @brief Checks whether *this contains a value
    constexpr bool has_value() const noexcept {
        return init;
    }

    /// @brief Checks whether *this contains a value
    constexpr explicit operator bool() const noexcept {
        return init;
    }

    /// @brief Checks whether *this contains a value, returns it or returns a default value
    /// @tparam U type of default value
    /// @tparam T return type
    /// @param v default value
    /// @return In *this contained value or a  default value
    template <class U, typename T_ = T, typename = EnableIfCopyConstructible<T_>,
              typename = EnableIfConvertible<U&&, T_>>
    constexpr T value_or(U&& v) const& {
        return static_cast<bool>(*this) ? **this : static_cast<T>(std::forward<U>(v));
    }

    /// @brief Checks whether *this contains a value, returns it or returns a default value
    /// @tparam U type of default value
    /// @tparam T return type
    /// @param v default value
    /// @return In *this contained value or a  default value
    template <class U, typename T_ = T, typename = EnableIfMoveConstructible<T_>,
              typename = EnableIfConvertible<U&&, T_>>
    T value_or(U&& v) && {
        return static_cast<bool>(*this) ? std::move(**this) : static_cast<T>(std::forward<U>(v));
    }

   private:
    /// @brief Construct the contained_value in place
    ///
    /// @attention This call is only valid if the contained_value is not active (init == false).
    template <class... Args>
    constexpr void construct(Args&&... args) {
        // TODO: const_cast is not allowed per AUTOSAR CPP14 guidelines. A fix or an excemption is needed.
        ::new (static_cast<void*>(const_cast<std::add_pointer_t<std::remove_const_t<T>>>(&contained_value)))
            T(std::forward<Args>(args)...);
        init = true;
    }

    union {
        char contained_empty;
        T contained_value;
    };
    bool init{false};
};

/// @brief compares if rhs is equal to lhs
template <class T>
constexpr bool operator==(const Optional<T>& x, const Optional<T>& y) {
    if (static_cast<bool>(x) != static_cast<bool>(y)) {
        return false;
    } else if (!x) {
        return true;
    } else {
        return *x == *y;
    }
}

/// @brief compares if rhs is not equal to lhs
template <class T>
constexpr bool operator!=(const Optional<T>& x, const Optional<T>& y) {
    return !(x == y);
}

/// @brief compares if lhs is less then rhs
template <class T>
constexpr bool operator<(const Optional<T>& x, const Optional<T>& y) {
    if (!y) {
        return false;
    } else if (!x) {
        return true;
    } else {
        return std::less<T>{}(*x, *y);
    }
}

/// @brief compares if lhs is greater then rhs
template <class T>
constexpr bool operator>(const Optional<T>& x, const Optional<T>& y) {
    return !(x < y) && !(x == y);
}

/// @brief compares if lhs is less then or equal to rhs
template <class T>
constexpr bool operator<=(const Optional<T>& x, const Optional<T>& y) {
    return (x < y) || (x == y);
}

/// @brief compares if lhs is grater then or equal to rhs
template <class T>
constexpr bool operator>=(const Optional<T>& x, const Optional<T>& y) {
    return !(x < y);
}

/// @brief compares if lhs is equal to nullopt
template <class T>
constexpr bool operator==(const Optional<T>& x, nullopt_t) noexcept {
    return !static_cast<bool>(x);
}

/// @brief compares if rhs is equal to nullopt
template <class T>
constexpr bool operator==(nullopt_t, const Optional<T>& x) noexcept {
    return !static_cast<bool>(x);
}

/// @brief compares if lhs is not equal to nullopt
template <class T>
constexpr bool operator!=(const Optional<T>& x, nullopt_t) noexcept {
    return !(x == nullopt);
}

/// @brief compares if rhs is not equal to nullopt
template <class T>
constexpr bool operator!=(nullopt_t, const Optional<T>& x) noexcept {
    return !(nullopt == x);
}

/// @brief lhs less nullopt is always false
template <class T>
constexpr bool operator<(const Optional<T>&, nullopt_t) noexcept {
    return false;
}

/// @brief nullopt_t less rhs checks if rhs contains a value
template <class T>
constexpr bool operator<(nullopt_t, const Optional<T>& x) noexcept {
    return static_cast<bool>(x);
}

/// @brief checks if lhs is less then or equal to nullopt
template <class T>
constexpr bool operator<=(const Optional<T>& x, nullopt_t) noexcept {
    return (x < nullopt) || (x == nullopt);
}

/// @brief checks if nullopt is less then or equal to rhs
template <class T>
constexpr bool operator<=(nullopt_t, const Optional<T>& x) noexcept {
    return (nullopt < x) || (nullopt == x);
}

/// @brief checks if lhs is grater then nullopt
template <class T>
constexpr bool operator>(const Optional<T>& x, nullopt_t) noexcept {
    return !(x < nullopt) && !(x == nullopt);
}

/// @brief checks if nullopt is greater then rhs
template <class T>
constexpr bool operator>(nullopt_t, const Optional<T>& x) noexcept {
    return !(nullopt < x) && !(nullopt == x);
}

/// @brief checks if lhs greater then or equals to nullopt
template <class T>
constexpr bool operator>=(const Optional<T>& x, nullopt_t) noexcept {
    return !(x < nullopt);
}

/// @brief checks if nullopt greater then or equals to rhs
template <class T>
constexpr bool operator>=(nullopt_t, const Optional<T>& x) noexcept {
    return !(nullopt < x);
}

/// @brief checks if contained value in lhs is equals to rhs
template <class T>
constexpr bool operator==(const Optional<T>& x, const T& v) {
    return static_cast<bool>(x) ? *x == v : false;
}

/// @brief checks if contained value in rhs is equals to lhs
template <class T>
constexpr bool operator==(const T& v, const Optional<T>& x) {
    return static_cast<bool>(x) ? v == *x : false;
}

/// @brief checks if contained value in lhs is not equals to rhs
template <class T>
constexpr bool operator!=(const Optional<T>& x, const T& v) {
    return !(x == v);
}

/// @brief checks if contained value in rhs is not equals to lhs
template <class T>
constexpr bool operator!=(const T& v, const Optional<T>& x) {
    return !(v == x);
}

/// @brief checks if contained value in lhs is less then rhs
template <class T>
constexpr bool operator<(const Optional<T>& x, const T& v) {
    return static_cast<bool>(x) ? std::less<T>{}(*x, v) : true;
}

/// @brief checks if lhs is less then contained value in rhs
template <class T>
constexpr bool operator<(const T& v, const Optional<T>& x) {
    return static_cast<bool>(x) ? std::less<T>{}(v, *x) : false;
}

/// @brief checks if contained value in lhs is less then or equals to rhs
template <class T>
constexpr bool operator<=(const Optional<T>& x, const T& v) {
    return (x < v) || (x == v);
}

/// @brief checks if lhs is less then or equals to contained value in rhs
template <class T>
constexpr bool operator<=(const T& v, const Optional<T>& x) {
    return (v < x) || (v == x);
}

/// @brief checks if lhs contained value is less then rhs
template <class T>
constexpr bool operator>(const Optional<T>& x, const T& v) {
    return !(x < v) && !(x == v);
}

/// @brief checks if lhs is greater then lhs contained vlaue
template <class T>
constexpr bool operator>(const T& v, const Optional<T>& x) {
    return !(v < x) && !(v == x);
}

/// @brief checks if lhs contained value grater then or equals to rhs
template <class T>
constexpr bool operator>=(const Optional<T>& x, const T& v) {
    return !(x < v);
}

/// @brief checks if lhs is grater then or equals to contained value in rhs
template <class T>
constexpr bool operator>=(const T& v, const Optional<T>& x) {
    return !(v < x);
}

/// @brief swap function overload for Optional
/// @throws May throw, depending on properties of T.
/// @ref SWS_CORE_01096
template <class T>
void swap(Optional<T>& x, Optional<T>& y) noexcept(noexcept(x.swap(y))) {
    x.swap(y);
}

/// @brief creates an optional object
/// @throws Throws any exception thrown by the constructor of T.
template <class T, typename = EnableIfNotLValueReference<T>>
constexpr Optional<typename std::decay<T>::type> make_optional(T&& v) {
    return Optional<typename std::decay<T>::type>(std::forward<T>(v));
}

/// @brief creates an optional object
/// @throws Throws any exception thrown by the constructor of T.
template <class T, typename = EnableIfLValueReference<T>>
constexpr Optional<typename std::decay<T>::type> make_optional(typename std::remove_reference<T>::type&& v) {
    return Optional<typename std::decay<T>::type>(std::forward<typename std::remove_reference<T>::type>(v));
}

/// @brief forward declaration of hash
template <class T>
struct hash;

/// @brief specializes the hash algorithm
template <class T>
struct hash<Optional<T>> {
    std::size_t operator()(const Optional<T>& o) const {
        if (o) {
            return std::hash<T>()(*o);
        }
        return 0U;
    }
};

}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_OPTIONAL_H_
