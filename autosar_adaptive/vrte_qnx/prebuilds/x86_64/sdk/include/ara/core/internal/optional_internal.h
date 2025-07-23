//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file optional_internal.h
/// @brief Implementation details of the Optional type
//==============================================================================================

#ifndef ARA_CORE_INTERNAL_OPTIONAL_INTERNAL_H_
#define ARA_CORE_INTERNAL_OPTIONAL_INTERNAL_H_

#include "ara/core/utility.h"

namespace ara {
namespace core {
namespace internal {

namespace swap_helpers {
using std::swap;

/// @brief Helper struct for the implementation of the is_swappable type trait.
/// The test function will compile to return true type if a swap is possible for type T
/// and to false type otherwise
template <typename T>
struct swap_helper {
    template <typename TT = T>
    static constexpr auto test(std::int32_t) -> decltype(swap(std::declval<TT&>(), std::declval<TT&>()), std::true_type{});

    template <typename...>
    static constexpr auto test(...) -> std::false_type;

    static constexpr bool value() {
        return decltype(test(0))::value;
    }
};

/// @brief Helper struct for the implementation of the is_nothrow_swappable type trait.
/// The test function will compile to true type if swapping two values of type T is noexcept
/// and false otherwise. Should only be used for types for which are known to be swappable
template <typename T>
struct noexcept_helper {
    static constexpr bool value() {
        return noexcept(swap(std::declval<T&>(), std::declval<T&>()));
    }
};
}  // namespace swap_helpers

/// @brief Type trait to check whether a type is swappable
template <typename T>
using is_swappable = swap_helpers::swap_helper<T>;

/// @brief Type trait to check whether a type is nothrow swappable
template <typename T>
using is_nothrow_swappable =
    std::integral_constant<bool, is_swappable<T>::value() && swap_helpers::noexcept_helper<T>::value()>;

/// @brief Type trait to check whether T is constructible or convertible from O
template <class T, class O>
using ConstructibleFrom =
    disjunction<std::is_constructible<T, O&>, std::is_constructible<T, O const&>, std::is_constructible<T, O&&>,
                std::is_constructible<T, O const&&>, std::is_convertible<O&, T>, std::is_convertible<O const&, T>,
                std::is_convertible<O&&, T>, std::is_convertible<O const&&, T>>;

/// @brief Type trait to check whether T is assignable from O
template <class T, class O>
using AssignableFrom = disjunction<std::is_assignable<T, O&>, std::is_assignable<T, O const&>,
                                   std::is_assignable<T, O&&>, std::is_assignable<T, O const&&>>;

/// @brief Mixin class to conditionally disable copy constructor if T is not copy constructible
template <typename T, bool = std::is_copy_constructible<T>::value>
class DisableCopy {};

template <typename T>
class DisableCopy<T, false> {
   public:
    DisableCopy() = default;
    DisableCopy(const DisableCopy&) = delete;
    DisableCopy(DisableCopy&&) = default;
    DisableCopy& operator=(const DisableCopy&) = default;
    DisableCopy& operator=(DisableCopy&&) = default;

   protected:
    ~DisableCopy() = default;
};

/// @brief Mixin class to conditionally disable copy assignment if T is not copy assignable
template <typename T, bool = std::is_copy_constructible<T>::value&& std::is_copy_assignable<T>::value>
class DisableCopyAssign {};

template <typename T>
class DisableCopyAssign<T, false> {
   public:
    DisableCopyAssign() = default;
    DisableCopyAssign(const DisableCopyAssign&) = default;
    DisableCopyAssign(DisableCopyAssign&&) = default;
    DisableCopyAssign& operator=(const DisableCopyAssign&) = delete;
    DisableCopyAssign& operator=(DisableCopyAssign&&) = default;

   protected:
    ~DisableCopyAssign() = default;
};

/// @brief Mixin class to conditionally disable move constructor if T is not move constructible
template <typename T, bool = std::is_move_constructible<std::remove_const_t<T>>::value>
class DisableMove {};

template <typename T>
class DisableMove<T, false> {
   public:
    DisableMove() = default;
    DisableMove(const DisableMove&) = default;
    DisableMove(DisableMove&&) = delete;
    DisableMove& operator=(const DisableMove&) = default;
    DisableMove& operator=(DisableMove&&) = default;

   protected:
    ~DisableMove() = default;
};

/// @brief Mixin class to conditionally disable move assignment if T is not move assignable
template <typename T, bool = std::is_move_constructible<T>::value&& std::is_move_assignable<T>::value>
class DisableMoveAssign {};

template <typename T>
class DisableMoveAssign<T, false> {
   public:
    DisableMoveAssign() = default;
    DisableMoveAssign(const DisableMoveAssign&) = default;
    DisableMoveAssign(DisableMoveAssign&&) = default;
    DisableMoveAssign& operator=(const DisableMoveAssign&) = default;
    DisableMoveAssign& operator=(DisableMoveAssign&&) = delete;

   protected:
    ~DisableMoveAssign() = default;
};

/// @brief Base class to handle construction and destruction of the
/// value contained in the Optional class. Template specialization
/// occurs depending on whether the type is trivially destructible or not.
/// The default case is true.
template <typename T, bool = std::is_trivially_destructible<T>::value>
class OptionalBase final {
    using S = std::remove_const_t<T>;

   public:
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "Only one member of a union is active at any time, see PWI 60506.", false)
    constexpr OptionalBase() noexcept : empty_(), initialized_type_(OptionalBaseType::kEmpty) {
    }

    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Only one member of a union is active at any time, see PWI 60506.", false)
    template <typename... Args>
    constexpr OptionalBase(in_place_t, Args&&... args)
        : value_(std::forward<Args>(args)...), initialized_type_(OptionalBaseType::kValue) {
    }

    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Only one member of a union is active at any time, see PWI 60506.", false)
    template <typename U, typename... Args>
    constexpr OptionalBase(in_place_t, std::initializer_list<U> il, Args&&... args)
        : value_(il, std::forward<Args>(args)...), initialized_type_(OptionalBaseType::kValue) {
    }

    constexpr void internal_reset() noexcept {
        if (this->initialized_type_ == OptionalBaseType::kValue) {
            // A trivial destructor performs no action, so the following line does nothing.
            // Left here to make intent of function clear.
            this->value_.~S();
            this->initialized_type_ = OptionalBaseType::kEmpty;
        }
    }

    constexpr bool is_initialized() const noexcept {
        return (this->initialized_type_ == OptionalBaseType::kValue);
    }

    template <typename... Args>
    void construct(Args&&... args) noexcept(std::is_nothrow_constructible<S, Args...>::value) {
        ::new (static_cast<void*>(std::addressof(this->value_))) S(std::forward<Args>(args)...);
        this->initialized_type_ = OptionalBaseType::kValue;
    }

    constexpr S& get() & noexcept {
        return this->value_;
    }

    constexpr const S& get() const& noexcept {
        return this->value_;
    }

    constexpr S&& get() && noexcept {
        return std::move(this->value_);
    }

    constexpr const S&& get() const&& noexcept {
        return std::move(this->value_);
    }

   private:

    enum class OptionalBaseType : std::uint8_t {
        kEmpty = 0,
        kValue
    };

    // RULECHECKER_comment(2, 5, check_incomplete_data_member_construction, "Only one member of a union is active at any time, see PWI 60506.", false)
    // RULECHECKER_comment(1, 5, check_union, "union members are accessed using an enum variable, and only one member is accessed at a time, see PWI 60503.", false)
    union {
        char empty_;
        S value_;
    };

    OptionalBaseType initialized_type_;
};

template <typename T>
class OptionalBase<T, false> final {
    using S = std::remove_const_t<T>;

   public:
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "Only one member of a union is active at any time, see PWI 60506.", false)
    constexpr OptionalBase() noexcept : empty_(), initialized_type_(OptionalBaseType::kEmpty) {
    }
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "Only one member of a union is active at any time, see PWI 60506.", false)
    OptionalBase(const OptionalBase&) = default;

    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "Only one member of a union is active at any time, see PWI 60506.", false)
    OptionalBase(OptionalBase&&) = default;

    OptionalBase& operator=(const OptionalBase&) = default;

    OptionalBase& operator=(OptionalBase&&) = default;

    ~OptionalBase() {
        if (this->initialized_type_ == OptionalBaseType::kValue) {
            this->value_.~S();
        }
    }

    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Only one member of a union is active at any time, see PWI 60506.", false)
    template <typename... Args>
    constexpr OptionalBase(in_place_t, Args&&... args)
        : value_(std::forward<Args>(args)...), initialized_type_(OptionalBaseType::kValue) {
    }

    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Only one member of a union is active at any time, see PWI 60506.", false)
    template <typename U, typename... Args>
    constexpr OptionalBase(in_place_t, std::initializer_list<U> il, Args&&... args)
        : value_(il, std::forward<Args>(args)...), initialized_type_(OptionalBaseType::kValue) {
    }

    constexpr void internal_reset() noexcept {
        if (this->initialized_type_ == OptionalBaseType::kValue) {
            this->value_.~S();
            this->initialized_type_ = OptionalBaseType::kEmpty;
        }
    }

    constexpr bool is_initialized() const noexcept {
        return (this->initialized_type_ == OptionalBaseType::kValue);
    }

    template <typename... Args>
    void construct(Args&&... args) noexcept(std::is_nothrow_constructible<T, Args...>::value) {
        ::new (static_cast<void*>(std::addressof(this->value_))) S(std::forward<Args>(args)...);
        this->initialized_type_ = OptionalBaseType::kValue;
    }

    constexpr S& get() & noexcept {
        return this->value_;
    }

    constexpr const S& get() const& noexcept {
        return this->value_;
    }

    constexpr S&& get() && noexcept {
        return std::move(this->value_);
    }

    constexpr const S&& get() const&& noexcept {
        return std::move(this->value_);
    }

   private:

    enum class OptionalBaseType : std::uint8_t {
        kEmpty = 0,
        kValue
    };

    // RULECHECKER_comment(2, 5, check_incomplete_data_member_construction, "Only one member of a union is active at any time, see PWI 60506.", false)
    // RULECHECKER_comment(1, 5, check_union, "union members are accessed using an enum variable, and only one member is accessed at a time, see PWI 60503.", false)
    union {
        char empty_;
        S value_;
    };

    OptionalBaseType initialized_type_;
};

/// @brief Base class implementing constructors and assignment operators.
/// Template specialization occurs depending on whether T is trivially copy constructible and
/// whether T is trivially move constructible, in order for constructors to be constexpr if true.
/// The default case for template specialization is that is_trivially_copy_constructible and
/// is_trivially_move_constructible are both false.
template <typename T, bool = std::is_trivially_copy_constructible<T>::value,
          bool = std::is_trivially_move_constructible<T>::value>
class OptionalConstructorsBase {
   public:
    template <typename... Args>
    constexpr OptionalConstructorsBase(in_place_t, Args&&... args) : data_(in_place, std::forward<Args>(args)...) {
    }

    template <typename U, typename... Args>
    constexpr OptionalConstructorsBase(in_place_t, std::initializer_list<U> il, Args&&... args)
        : data_(in_place, il, std::forward<Args>(args)...) {
    }

    OptionalConstructorsBase() = default;

    OptionalConstructorsBase& operator=(const OptionalConstructorsBase& other) {
        if (other.data_.is_initialized()) {
            if (this->data_.is_initialized()) {
                this->data_.get() = other.data_.get();
            } else {
                this->data_.construct(other.data_.get());
            }
        } else {
            this->data_.internal_reset();
        }
        return *this;
    }

    OptionalConstructorsBase& operator=(OptionalConstructorsBase&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value&& std::is_nothrow_move_assignable<T>::value) {
        if (other.data_.is_initialized()) {
            if (this->data_.is_initialized()) {
                this->data_.get() = std::move(other.data_.get());
            } else {
                this->data_.construct(std::move(other.data_.get()));
            }
        } else {
            this->data_.internal_reset();
        }
        return *this;
    };

    OptionalConstructorsBase(OptionalConstructorsBase&& other) noexcept(std::is_nothrow_move_constructible<T>::value) {
        if (other.data_.is_initialized()) {
            this->data_.construct(std::move(other.data_.get()));
        }
    }

    OptionalConstructorsBase(const OptionalConstructorsBase& other) noexcept(
        std::is_nothrow_copy_constructible<T>::value) {
        if (other.data_.is_initialized()) {
            this->data_.construct(other.data_.get());
        }
    }

   protected:
    ~OptionalConstructorsBase() = default;

    OptionalBase<T> data_ = {};
};

template <typename T>
class OptionalConstructorsBase<T, false, true> {
   public:
    template <typename... Args>
    constexpr OptionalConstructorsBase(in_place_t, Args&&... args) : data_(in_place, std::forward<Args>(args)...) {
    }

    template <typename U, typename... Args>
    constexpr OptionalConstructorsBase(in_place_t, std::initializer_list<U> il, Args&&... args)
        : data_(in_place, il, std::forward<Args>(args)...) {
    }

    OptionalConstructorsBase() = default;

    OptionalConstructorsBase& operator=(const OptionalConstructorsBase& other) {
        if (other.data_.is_initialized()) {
            if (this->data_.is_initialized()) {
                this->data_.get() = other.data_.get();
            } else {
                this->data_.construct(other.data_.get());
            }
        } else {
            this->data_.internal_reset();
        }
        return *this;
    }

    OptionalConstructorsBase& operator=(OptionalConstructorsBase&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value&& std::is_nothrow_move_assignable<T>::value) {
        if (other.data_.is_initialized()) {
            if (this->data_.is_initialized()) {
                this->data_.get() = std::move(other.data_.get());
            } else {
                this->data_.construct(std::move(other.data_.get()));
            }
        } else {
            this->data_.internal_reset();
        }
        return *this;
    };

    OptionalConstructorsBase(const OptionalConstructorsBase& other) noexcept(
        std::is_nothrow_copy_constructible<T>::value) {
        if (other.data_.is_initialized()) {
            this->data_.construct(other.data_.get());
        }
    }

    OptionalConstructorsBase(OptionalConstructorsBase&&) = default;

   protected:
    ~OptionalConstructorsBase() = default;

    OptionalBase<T> data_ = {};
};

template <typename T>
class OptionalConstructorsBase<T, true, false> {
   public:
    template <typename... Args>
    constexpr OptionalConstructorsBase(in_place_t, Args&&... args) : data_(in_place, std::forward<Args>(args)...) {
    }

    template <typename U, typename... Args>
    constexpr OptionalConstructorsBase(in_place_t, std::initializer_list<U> il, Args&&... args)
        : data_(in_place, il, std::forward<Args>(args)...) {
    }

    OptionalConstructorsBase() = default;
    OptionalConstructorsBase& operator=(const OptionalConstructorsBase& other) {
        if (other.data_.is_initialized()) {
            if (this->data_.is_initialized()) {
                this->data_.get() = other.data_.get();
            } else {
                this->data_.construct(other.data_.get());
            }
        } else {
            this->data_.internal_reset();
        }
        return *this;
    }

    OptionalConstructorsBase& operator=(OptionalConstructorsBase&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value&& std::is_nothrow_move_assignable<T>::value) {
        if (other.data_.is_initialized()) {
            if (this->data_.is_initialized()) {
                this->data_.get() = std::move(other.data_.get());
            } else {
                this->data_.construct(std::move(other.data_.get()));
            }
        } else {
            this->data_.internal_reset();
        }
        return *this;
    };

    OptionalConstructorsBase(OptionalConstructorsBase&& other) noexcept(std::is_nothrow_move_constructible<T>::value) {
        if (other.data_.is_initialized()) {
            this->data_.construct(std::move(other.data_.get()));
        }
    }

    OptionalConstructorsBase(const OptionalConstructorsBase&) = default;

   protected:
    ~OptionalConstructorsBase() = default;
    OptionalBase<T> data_ = {};
};

template <typename T>
class OptionalConstructorsBase<T, true, true> {
   public:
    template <typename... Args>
    constexpr OptionalConstructorsBase(in_place_t, Args&&... args) : data_(in_place, std::forward<Args>(args)...) {
    }

    template <typename U, typename... Args>
    constexpr OptionalConstructorsBase(in_place_t, std::initializer_list<U> il, Args&&... args)
        : data_(in_place, il, std::forward<Args>(args)...) {
    }

    OptionalConstructorsBase() = default;

    OptionalConstructorsBase& operator=(const OptionalConstructorsBase& other) {
        if (other.data_.is_initialized()) {
            if (this->data_.is_initialized()) {
                this->data_.get() = other.data_.get();
            } else {
                this->data_.construct(other.data_.get());
            }
        } else {
            this->data_.internal_reset();
        }
        return *this;
    }

    OptionalConstructorsBase& operator=(OptionalConstructorsBase&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value&& std::is_nothrow_move_assignable<T>::value) {
        if (other.data_.is_initialized()) {
            if (this->data_.is_initialized()) {
                this->data_.get() = std::move(other.data_.get());
            } else {
                this->data_.construct(std::move(other.data_.get()));
            }
        } else {
            this->data_.internal_reset();
        }
        return *this;
    };

    OptionalConstructorsBase(OptionalConstructorsBase&&) = default;

    OptionalConstructorsBase(const OptionalConstructorsBase&) = default;

   protected:
    OptionalBase<T> data_ = {};
    ~OptionalConstructorsBase() = default;
};

}  // namespace internal
}  // namespace core
}  // namespace ara

#endif
