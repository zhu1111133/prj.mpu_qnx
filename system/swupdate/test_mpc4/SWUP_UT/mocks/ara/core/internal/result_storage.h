//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// (c) [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/// @file result_storage.h
/// @brief Internal type-safe union implementation for ara::core::Result
//==============================================================================

#ifndef ARA_CORE_INTERNAL_RESULT_STORAGE_H_
#define ARA_CORE_INTERNAL_RESULT_STORAGE_H_

#include <memory>
#include <type_traits>
#include <utility>

#include "ara/core/abort.h"
#include "ara/core/utility.h"

// clang-format off

// RULECHECKER_comment(1, 500, check_incomplete_data_member_construction, "union is used and only one of its members will be active at a time, so the unused member's constructor can be safely ignored", false)

// RULECHECKER_comment(1, 500, check_union, "union members are accessed using a boolean flag, and only one member is accessed at a time, avoiding undefined behavior", false)

// RULECHECKER_comment(1, 500, check_cheap_to_copy_in_parameter, "required parameters are passed by const reference, so it's cheap to copy and doesn't impact performance", false)

// RULECHECKER_comment(1, 500, check_non_private_non_pod_field, "union is used and its members are implicitly public and may contain non-POD types as required by the union", false)

// clang-format on

namespace ara {
namespace core {
namespace internal {

/// @brief Union implementation to store value or error
///
/// This class holds the actual low-level union for ara::core::Result, and manage copying,
/// moving, and destruction of it.
///
/// According to A9-5-1 the usage of a union is prohibited. (see Guidelines for the use of
/// the C++14 language in critical and safety-related systems). The exception to this rule is the use of a tagged union.
/// This approach is followed. A boolean is used to tag the two union members.
///
/// @tparam T   type of value
/// @tparam E   type of error
/// @tparam TrivialDestructor   template is used when either T or E or both are not trivially destructible
template <typename T, typename E,
          bool TrivialDestructor = std::is_trivially_destructible<T>::value&& std::is_trivially_destructible<E>::value>
class ResultStorage final {
    /// @brief T can be const, to make copy/move construction/assignment
    /// possible the T element stored as a not const type in uni
    using internal_type = typename std::remove_const<T>::type;

   public:
    /// @brief Constructs value
    /// @param t
    explicit ResultStorage(T const& t) : value_(t), has_value_(true) {
    }

    /// @brief Move constructs value
    /// @param t
    explicit ResultStorage(T&& t) : value_(std::move(t)), has_value_(true) {
    }

    /// @brief Constructs error
    /// @param e
    explicit ResultStorage(E const& e) : error_(e), has_value_(false) {
    }

    /// @brief Move constructs error
    /// @param e
    explicit ResultStorage(E&& e) : error_(std::move(e)), has_value_(false) {
    }

    /// @brief Copy constructor
    /// @param other
    ResultStorage(ResultStorage const& other) : has_value_(other.has_value_) {
        if (has_value_) {
            new (&value_) T(other.value_);
        } else {
            new (&error_) E(other.error_);
        }
    }

    /// @brief Move constructor
    /// @param other
    ResultStorage(ResultStorage&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value&& std::is_nothrow_move_constructible<E>::value)
        : has_value_(other.has_value_) {
        if (has_value_) {
            new (&value_) T(std::move(other.value_));
            other.value_.~T();
        } else {
            new (&error_) E(std::move(other.error_));
            other.error_.~E();
        }
        other.has_value_ = false;
    }

    /// @brief Replaces the contents of the ResultStorage
    /// @param other
    /// @return *this
    ResultStorage& operator=(ResultStorage const& other) {
        static_assert(!std::is_const<T>::value, "Cannot copy assign a ResultStorage<const T>");

        if (&other == this) {
            return *this;
        }

        if (has_value_) {
            if (other.has_value_) {
                value_ = other.value_;
            } else {
                value_.~T();
                new (&error_) E(other.error_);
                has_value_ = false;
            }
        } else {
            if (!other.has_value_) {
                error_ = other.error_;
            } else {
                error_.~E();
                new (&value_) T(other.value_);
                has_value_ = true;
            }
        }
        return *this;
    }

    /// @brief Replaces the contents of the ResultStorage
    /// @param other
    /// @return *this
    ResultStorage& operator=(ResultStorage&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value&& std::is_nothrow_move_assignable<T>::value&&
            std::is_nothrow_move_constructible<E>::value&& std::is_nothrow_move_assignable<E>::value) {
        static_assert(!std::is_const<T>::value, "Cannot move assign a ResultStorage<const T>");

        if (&other == this) {
            return *this;
        }

        if (has_value_) {
            if (other.has_value_) {
                value_ = std::move(other.value_);
                other.value_.~T();
            } else {
                value_.~T();
                new (&error_) E(std::move(other.error_));
                has_value_ = false;
                other.error_.~E();
            }
        } else {
            if (!other.has_value_) {
                error_ = std::move(other.error_);
                other.error_.~E();
            } else {
                error_.~E();
                new (&value_) T(std::move(other.value_));
                has_value_ = true;
                other.value_.~T();
            }
        }
        other.has_value_ = false;
        return *this;
    }

    /// @brief Destructs ResultStorage
    ~ResultStorage() {
        if (has_value_) {
            value_.~T();
        } else {
            error_.~E();
        }
    }

    /// @brief Exchanges the contents of the ResultStorage with those of other
    /// @param other
    void Swap(ResultStorage& other) noexcept(
        std::is_nothrow_move_constructible<T>::value&& std::is_nothrow_move_assignable<T>::value&&
            std::is_nothrow_move_constructible<E>::value&& std::is_nothrow_move_assignable<E>::value) {
        if (this == &other) {
            return;
        }

        if (has_value_) {
            if (other.has_value_) {
                // simple swap
                std::swap(this->value_, other.value_);
            } else {
                // save value
                T val(std::move(value_));
                // setup this
                new (&error_) E(std::move(other.error_));
                has_value_ = false;
                // setup other
                new (&other.value_) T(std::move(val));
                other.has_value_ = true;
            }
        } else {
            if (!other.has_value_) {
                // simple swap
                std::swap(error_, other.error_);
            } else {
                // save error
                E err(std::move(error_));
                // setup this
                new (&value_) T(std::move(other.value_));
                has_value_ = true;
                // setup other
                new (&other.error_) E(std::move(err));
                other.has_value_ = false;
            }
        }
    }

    /// @brief Indicates the active member of the union
    /// @return true if value is active, false if error is active
    bool HasValue() const {
        return has_value_;
    }

    /// @brief Constructs error based on args
    /// @tparam ...Args
    /// @param ...args
    template <class... Args>
    constexpr void ConstructError(Args&&... args) {
        if (has_value_) {
            value_.~T();
        }
        new (&error_) E(std::forward<Args>(args)...);
        has_value_ = false;
    }

    /// @brief Constructs value based on args
    /// @tparam ...Args
    /// @param ...args
    template <class... Args>
    constexpr void ConstructValue(Args&&... args) {
        if (!has_value_) {
            error_.~E();
        }
        new (&value_) T(std::forward<Args>(args)...);
        has_value_ = true;
    }

    /// @brief Getter for value
    /// @attention to be called if HasValue() returned true
    /// @return value
    T const& Value() const& {
        if (has_value_) {
            return value_;
        }
        ara::core::Abort("__ value() called but NOT a value!");
    }

    /// @brief Getter for value
    /// @attention to be called if HasValue() returned true
    /// @return value
    T&& Value() && {
        if (has_value_) {
            return std::move(value_);
        }
        ara::core::Abort("__ value() called but NOT a value!");
    }

    /// @brief Getter for error
    /// @attention to be called if HasValue() returned false
    /// @return error
    E const& Error() const& {
        if (!has_value_) {
            return error_;
        }
        ara::core::Abort("__ error() called but NOT an error!");
    }

    /// @brief Getter for error
    /// @attention to be called if HasValue() returned false
    /// @return error
    E&& Error() && {
        if (!has_value_) {
            return std::move(error_);
        }
        ara::core::Abort("__ error() called but NOT an error!");
    }

   private:
    /// @brief storage for T and E
    union {
        internal_type value_;
        E error_;
    };

    /// @brief tag for active union member
    bool has_value_;
};

/// @brief Union implementation to store value or error
///
/// This class holds the actual low-level union for ara::core::Result, and manage copying,
/// moving, and destruction of it.
///
/// According to A9-5-1 the usage of a union is prohibited. (see Guidelines for the use of
/// the C++14 language in critical and safety-related systems). The exception to this rule is the use of a tagged union.
/// This approach is followed. A boolean is used to tag the two union members.
///
/// @tparam T   type of value
/// @tparam E   type of error
/// @tparam TrivialDestructor   template used if T and E are trivially destructible
template <typename T, typename E>
class ResultStorage<T, E, true> final {
    /// @brief T can be const, to make copy/move construction/assignment
    /// possible the T element stored as a not const type in uni
    using internal_type = typename std::remove_const<T>::type;

   public:
    /// @brief Constructs value
    /// @param t
    constexpr explicit ResultStorage(T const& t) : value_(t), has_value_(true) {
    }

    /// @brief Move constructs value
    /// @param t
    constexpr explicit ResultStorage(T&& t) : value_(std::move(t)), has_value_(true) {
    }

    /// @brief Constructs error
    /// @param e
    constexpr explicit ResultStorage(E const& e) : error_(e), has_value_(false) {
    }

    /// @brief Move constructs error
    /// @param e
    constexpr explicit ResultStorage(E&& e) : error_(std::move(e)), has_value_(false) {
    }

    /// @brief Copy constructor
    /// @param other
    ResultStorage(ResultStorage const& other) : has_value_(other.has_value_) {
        if (has_value_) {
            new (&value_) T(other.value_);
        } else {
            new (&error_) E(other.error_);
        }
    }

    /// @brief Move constructor
    /// @param other
    ResultStorage(ResultStorage&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value&& std::is_nothrow_move_constructible<E>::value)
        : has_value_(other.has_value_) {
        if (has_value_) {
            new (&value_) T(std::move(other.value_));
            other.value_.~T();
        } else {
            new (&error_) E(std::move(other.error_));
            other.error_.~E();
        }
        other.has_value_ = false;
    }

    /// @brief Replaces the contents of the ResultStorage
    /// @param other
    /// @return *this
    ResultStorage& operator=(ResultStorage const& other) {
        static_assert(!std::is_const<T>::value, "Cannot move assign a ResultStorage<const T>");

        if (&other == this) {
            return *this;
        }

        if (has_value_) {
            if (other.has_value_) {
                value_ = other.value_;
            } else {
                value_.~T();
                new (&error_) E(other.error_);
                has_value_ = false;
            }
        } else {
            if (!other.has_value_) {
                error_ = other.error_;
            } else {
                error_.~E();
                new (&value_) T(other.value_);
                has_value_ = true;
            }
        }
        return *this;
    }

    /// @brief Replaces the contents of the ResultStorage
    /// @param other
    /// @return *this
    ResultStorage& operator=(ResultStorage&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value&& std::is_nothrow_move_assignable<T>::value&&
            std::is_nothrow_move_constructible<E>::value&& std::is_nothrow_move_assignable<E>::value) {
        static_assert(!std::is_const<T>::value, "Cannot move assign a ResultStorage<const T>");

        if (&other == this) {
            return *this;
        }

        if (has_value_) {
            if (other.has_value_) {
                value_ = std::move(other.value_);
                other.value_.~T();
            } else {
                value_.~T();
                new (&error_) E(std::move(other.error_));
                has_value_ = false;
                other.error_.~E();
            }
        } else {
            if (!other.has_value_) {
                error_ = std::move(other.error_);
                other.error_.~E();
            } else {
                error_.~E();
                new (&value_) T(std::move(other.value_));
                has_value_ = true;
                other.value_.~T();
            }
        }
        other.has_value_ = false;
        return *this;
    }

    /// @brief Destructs ResultStorage
    ~ResultStorage() = default;

    /// @brief Exchanges the contents of the ResultStorage with those of other
    /// @param other
    void Swap(ResultStorage& other) noexcept(
        std::is_nothrow_move_constructible<T>::value&& std::is_nothrow_move_assignable<T>::value&&
            std::is_nothrow_move_constructible<E>::value&& std::is_nothrow_move_assignable<E>::value) {
        if (this == &other) {
            return;
        }

        if (has_value_) {
            if (other.has_value_) {
                // simple swap
                std::swap(this->value_, other.value_);
            } else {
                // save value
                T val(std::move(value_));
                // setup this
                new (&error_) E(std::move(other.error_));
                has_value_ = false;
                // setup other
                new (&other.value_) T(std::move(val));
                other.has_value_ = true;
            }
        } else {
            if (!other.has_value_) {
                // simple swap
                std::swap(error_, other.error_);
            } else {
                // save error
                E err(std::move(error_));
                // setup this
                new (&value_) T(std::move(other.value_));
                has_value_ = true;
                // setup other
                new (&other.error_) E(std::move(err));
                other.has_value_ = false;
            }
        }
    }

    /// @brief Indicates the active member of the union
    /// @return true if value is active, false if error is active
    bool HasValue() const {
        return has_value_;
    }

    /// @brief Constructs error based on args
    /// @tparam ...Args
    /// @param ...args
    template <class... Args>
    constexpr void ConstructError(Args&&... args) {
        if (has_value_) {
            value_.~T();
        }
        new (&error_) E(std::forward<Args>(args)...);
        has_value_ = false;
    }

    /// @brief Constructs value based on args
    /// @tparam ...Args
    /// @param ...args
    template <class... Args>
    constexpr void ConstructValue(Args&&... args) {
        if (!has_value_) {
            error_.~E();
        }
        new (&value_) T(std::forward<Args>(args)...);
        has_value_ = true;
    }

    /// @brief Getter for value
    /// @attention to be called if HasValue() returned true
    /// @return value
    T const& Value() const& {
        if (has_value_) {
            return value_;
        }
        ara::core::Abort("__ value() called but NOT a value!");
    }

    /// @brief Getter for value
    /// @attention to be called if HasValue() returned true
    /// @return value
    T&& Value() && {
        if (has_value_) {
            return std::move(value_);
        }
        ara::core::Abort("__ value() called but NOT a value!");
    }

    /// @brief Getter for error
    /// @attention to be called if HasValue() returned false
    /// @return error
    E const& Error() const& {
        if (!has_value_) {
            return error_;
        }
        ara::core::Abort("__ error() called but NOT an error!");
    }

    /// @brief Getter for error
    /// @attention to be called if HasValue() returned false
    /// @return error
    E&& Error() && {
        if (!has_value_) {
            return std::move(error_);
        }
        ara::core::Abort("__ error() called but NOT an error!");
    }

   private:
    /// @brief storage for T and E
    union {
        internal_type value_;
        E error_;
    };

    /// @brief tag for active union member
    bool has_value_;
};

}  // namespace internal
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INTERNAL_RESULT_STORAGE_H_
