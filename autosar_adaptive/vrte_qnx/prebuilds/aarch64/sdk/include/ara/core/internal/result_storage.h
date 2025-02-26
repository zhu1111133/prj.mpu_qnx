//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file result_storage.h
/// @brief Internal type-safe union implementation for ara::core::Result
//==============================================================================================

#ifndef ARA_CORE_INTERNAL_RESULT_STORAGE_H_
#define ARA_CORE_INTERNAL_RESULT_STORAGE_H_

#include <memory>
#include <type_traits>
#include <utility>

#include "ara/core/abort.h"
#include "ara/core/utility.h"

namespace ara {
namespace core {
template <typename T, typename E>
class Result;
namespace internal {

template <typename U, typename... Args>
class has_as_first_checker;
template <typename U>
class has_as_first_checker<U> : public std::false_type {};
template <typename U, typename... Args>
class has_as_first_checker<U, U, Args...> : public std::true_type {};
template <typename U, typename A, typename... Args>
class has_as_first_checker<U, A, Args...> : public std::false_type {};
template <typename U, typename... Args>
class has_as_first : public has_as_first_checker<typename std::remove_reference<U>::type,
                                                 typename std::remove_reference<Args>::type...> {};
/// @brief Trait that detects whether a type is a Result<...>
template <typename U>
class is_result : public std::false_type {};
template <typename U, typename G>
class is_result<Result<U, G>> : public std::true_type {};

/// @brief Union implementation to store value or error
///
/// This class holds the actual low-level union for ara::core::Result, and manages its copy, move and
/// destruction operations.
///
/// According to A9-5-1 the usage of a union is prohibited. (see Guidelines for the use of
/// the C++14 language in critical and safety-related systems). The exception to this rule is the use
/// of a tagged union. This approach is followed, and a custom enum is used to tag the two union members.
///
/// @tparam T   type of value
/// @tparam E   type of error
/// @tparam TrivialDestructor   template is used when either T or E or both are NOT trivially destructible
template <typename T, typename E,
          bool TrivialDestructor = std::is_trivially_destructible<T>::value && std::is_trivially_destructible<E>::value>
class ResultStorage final {
    /// @brief T can be const, to make copy/move possible the T
    /// element is stored as a non-const type in the union
    using internal_type = typename std::remove_const<T>::type;

   public:
    /// @brief Default constructs value of type @a T
    /// @note Participates in overload resolution if T is default-constructible
    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    template <typename U = T, typename std::enable_if<std::is_default_constructible<U>::value>::type* = nullptr>
    constexpr ResultStorage() noexcept(std::is_nothrow_default_constructible<T>::value)
        : value_{}, contained_type_(ResultStorageType::kValue) {
    }

    /// @brief Default constructor for backward compatibility - will be deprecated in future!
    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    template <typename U = T, typename std::enable_if<!std::is_default_constructible<U>::value>::type* = nullptr>
    constexpr ResultStorage() noexcept(std::is_nothrow_default_constructible<T>::value)
        : contained_type_(ResultStorageType::kValue) {
    }

    /// @brief Constructs value
    /// @param t
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    constexpr explicit ResultStorage(T const& t) : value_(t), contained_type_(ResultStorageType::kValue) {
    }

    /// @brief Move constructs value
    /// @param t
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    constexpr explicit ResultStorage(T&& t) : value_(std::move(t)), contained_type_(ResultStorageType::kValue) {
    }

    /// @brief Constructs error
    /// @param e
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    constexpr explicit ResultStorage(E const& e) : error_(e), contained_type_(ResultStorageType::kError) {
    }

    /// @brief Move constructs error
    /// @param e
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    constexpr explicit ResultStorage(E&& e) : error_(std::move(e)), contained_type_(ResultStorageType::kError) {
    }

    /// @brief Copy constructor
    /// @param other
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    ResultStorage(ResultStorage const& other) : contained_type_(other.contained_type_) {
        if (contained_type_ == ResultStorageType::kValue) {
            ::new (std::addressof(value_)) T(other.value_);
        } else {
            ::new (std::addressof(error_)) E(other.error_);
        }
    }

    /// @brief Move constructor
    /// @param other
    // RULECHECKER_comment(1, 3, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    ResultStorage(ResultStorage&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value&& std::is_nothrow_move_constructible<E>::value)
        : contained_type_(other.contained_type_) {
        if (contained_type_ == ResultStorageType::kValue) {
            ::new (std::addressof(value_)) T(std::move(other.value_));
        } else {
            ::new (std::addressof(error_)) E(std::move(other.error_));
        }
    }

    /// @brief Copy assignment operator
    /// @param other
    /// @return *this
    ResultStorage& operator=(ResultStorage const& other) {
        static_assert(!std::is_const<T>::value, "Cannot copy assign a ResultStorage<const T>");

        if (&other == this) {
            return *this;
        }

        if (contained_type_ == ResultStorageType::kValue) {
            if (other.contained_type_ == ResultStorageType::kValue) {
                value_ = other.value_;
            } else {
                value_.~T();
                ::new (std::addressof(error_)) E(other.error_);
                contained_type_ = ResultStorageType::kError;
            }
        } else {
            if (other.contained_type_ == ResultStorageType::kError) {
                error_ = other.error_;
            } else {
                error_.~E();
                ::new (std::addressof(value_)) T(other.value_);
                contained_type_ = ResultStorageType::kValue;
            }
        }
        return *this;
    }

    /// @brief Move assignment operator
    /// @param other
    /// @return *this
    ResultStorage& operator=(ResultStorage&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value && std::is_nothrow_move_assignable<T>::value &&
            std::is_nothrow_move_constructible<E>::value && std::is_nothrow_move_assignable<E>::value) {
        static_assert(!std::is_const<T>::value, "Cannot move assign a ResultStorage<const T>");

        if (&other == this) {
            return *this;
        }

        if (contained_type_ == ResultStorageType::kValue) {
            if (other.contained_type_ == ResultStorageType::kValue) {
                value_ = std::move(other.value_);
            } else {
                value_.~T();
                ::new (std::addressof(error_)) E(std::move(other.error_));
                contained_type_ = ResultStorageType::kError;
            }
        } else {
            if (other.contained_type_ == ResultStorageType::kError) {
                error_ = std::move(other.error_);
            } else {
                error_.~E();
                ::new (std::addressof(value_)) T(std::move(other.value_));

                contained_type_ = ResultStorageType::kValue;
            }
        }
        return *this;
    }

    /// @brief Destructs ResultStorage
    ~ResultStorage() {
        if (contained_type_ == ResultStorageType::kValue) {
            value_.~T();
        } else {
            error_.~E();
        }
    }

    /// @brief Exchanges the contents of the ResultStorage with those of @a other
    /// @param other
    void Swap(ResultStorage& other) noexcept(
        std::is_nothrow_move_constructible<T>::value && std::is_nothrow_move_assignable<T>::value &&
            std::is_nothrow_move_constructible<E>::value && std::is_nothrow_move_assignable<E>::value) {
        if (this == &other) {
            return;
        }

        if (contained_type_ == ResultStorageType::kValue) {
            T value_of_this(std::move(value_));
            if (other.contained_type_ == ResultStorageType::kValue) {
                value_.~T();
                ::new (std::addressof(value_)) T(std::move(other.value_));
                other.value_.~T();
                ::new (std::addressof(other.value_)) T(std::move(value_of_this));
            } else {
                value_.~T();
                ::new (std::addressof(error_)) E(std::move(other.error_));
                contained_type_ = ResultStorageType::kError;
                other.error_.~E();
                ::new (std::addressof(other.value_)) T(std::move(value_of_this));
                other.contained_type_ = ResultStorageType::kValue;
            }
        } else {
            E error_of_this(std::move(error_));
            if (other.contained_type_ == ResultStorageType::kError) {
                error_.~E();
                ::new (std::addressof(error_)) E(std::move(other.error_));
                other.error_.~E();
                new (&other.error_) E(std::move(error_of_this));
            } else {
                error_.~E();
                ::new (std::addressof(value_)) T(std::move(other.value_));
                contained_type_ = ResultStorageType::kValue;
                other.value_.~T();
                new (&other.error_) E(std::move(error_of_this));
                other.contained_type_ = ResultStorageType::kError;
            }
        }
    }

    /// @brief Indicates the active member of the union
    /// @return true if value is active, false if error is active
    bool HasValue() const {
        return (contained_type_ == ResultStorageType::kValue);
    }

    /// @brief Constructs error based on args
    /// @tparam ...Args
    /// @param ...args
    template <class... Args>
    constexpr void ConstructError(Args&&... args) {
        if (contained_type_ == ResultStorageType::kValue) {
            value_.~T();
        } else {
            error_.~E();
        }
        ::new (std::addressof(error_)) E(std::forward<Args>(args)...);
        contained_type_ = ResultStorageType::kError;
    }

    /// @brief Constructs value based on args
    /// @tparam ...Args
    /// @param ...args
    template <class... Args>
    constexpr void ConstructValue(Args&&... args) {
        if (contained_type_ == ResultStorageType::kError) {
            error_.~E();
        } else {
            value_.~T();
        }
        ::new (std::addressof(value_)) T(std::forward<Args>(args)...);
        contained_type_ = ResultStorageType::kValue;
    }

    /// @brief Getter for value
    /// @attention This API must ONLY be called if HasValue() returns true
    /// @return a const reference to value
    const T& Value() const& {
        if (contained_type_ == ResultStorageType::kValue) {
            return value_;
        }
        Abort("[core-types][internal::ResultStorage<T, E, false>][FATAL] lval Value() called on an instance containing an error");
    }

    /// @brief Getter for value
    /// @attention to be called if HasValue() returned true
    /// @return value
    T&& Value() && {
        if (contained_type_ == ResultStorageType::kValue) {
            return std::move(value_);
        }
        Abort("[core-types][internal::ResultStorage<T, E, false>][FATAL] rval Value() called on an instance containing an error");
    }

    /// @brief Getter for error
    /// @attention to be called if HasValue() returned false
    /// @return error
    const E& Error() const& {
        if (contained_type_ == ResultStorageType::kError) {
            return error_;
        }
        Abort("[core-types][internal::ResultStorage<T, E, false>][FATAL] lval Error() called on an instance containing a value");
    }

    /// @brief Getter for error
    /// @attention to be called if HasValue() returned false
    /// @return error
    E&& Error() && {
        if (contained_type_ == ResultStorageType::kError) {
            return std::move(error_);
        }
        Abort("[core-types][internal::ResultStorage<T, E, false>][FATAL] rval Error() called on an instance containing a value");
    }

   private:
   /// @brief Custom enum defined to "tag" the union, providing access to its active member in a safe manner
   enum class ResultStorageType : std::uint8_t {
        kError = 0,   ///< Result instance holds an error, active union member is error_
        kValue        ///< Result instance holds a value, active union member is value_
    };

   /// @brief Underlying type of the Result/ResultStorage classes.
   ///        When a Result instance holds a value, value_ is the active union member and contained_type_ holds
   ///        kValue. When containing an error, error_ is the active member and contained_type_ is set to kError.
   // RULECHECKER_comment(2, 4, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
   // RULECHECKER_comment(1, 4, check_union, "tagged union is used", false)
   union {
       internal_type value_;
       E error_;
   };

   /// @brief Data member used to as a "tag" to indicate the active union member.
   ///        Depending on whether the Result instance is holding a value or an error, the respective enum
   ///        value (kError or kValue) is held inside this member.
   ResultStorageType contained_type_;
};

/// @brief Union implementation to store value or error
///
/// This class holds the actual low-level union for ara::core::Result, and manages its copy, move and
/// destruction operations.
///
/// According to A9-5-1 the usage of a union is prohibited. (see Guidelines for the use of
/// the C++14 language in critical and safety-related systems). The exception to this rule is the use
/// of a tagged union. This approach is followed, and a custom enum is used to tag the two union members.
///
/// @tparam T   type of value
/// @tparam E   type of error
/// @tparam TrivialDestructor   template used if T and E are trivially destructible
template <typename T, typename E>
class ResultStorage<T, E, true> final {
    /// @brief T can be const, to make copy/move possible the T
    /// element is stored as a non-const type in the union
    using internal_type = typename std::remove_const<T>::type;

   public:
    /// @brief Default constructs value of type @a T
    /// @note Participates in overload resolution if T is default-constructible
    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    template <typename U = T, typename std::enable_if<std::is_default_constructible<U>::value>::type* = nullptr>
    constexpr ResultStorage() noexcept(std::is_nothrow_default_constructible<T>::value)
        : value_{}, contained_type_(ResultStorageType::kValue) {
    }

    /// @brief Default constructor for backward compatibility - will be deprecated in future!
    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    template <typename U = T, typename std::enable_if<!std::is_default_constructible<U>::value>::type* = nullptr>
    constexpr ResultStorage() noexcept(std::is_nothrow_default_constructible<T>::value)
        : contained_type_(ResultStorageType::kValue) {
    }

    /// @brief Constructs value
    /// @param t
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    constexpr explicit ResultStorage(T const& t) : value_(t), contained_type_(ResultStorageType::kValue) {
    }

    /// @brief Move constructs value
    /// @param t
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    constexpr explicit ResultStorage(T&& t) : value_(std::move(t)), contained_type_(ResultStorageType::kValue) {
    }

    /// @brief Constructs error
    /// @param e
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    constexpr explicit ResultStorage(E const& e) : error_(e), contained_type_(ResultStorageType::kError) {
    }

    /// @brief Move constructs error
    /// @param e
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    constexpr explicit ResultStorage(E&& e) : error_(std::move(e)), contained_type_(ResultStorageType::kError) {
    }

    /// @brief Copy constructor
    /// @param other
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    ResultStorage(ResultStorage const& other) : contained_type_(other.contained_type_) {
        if (contained_type_ == ResultStorageType::kValue) {
            ::new (std::addressof(value_)) T(other.value_);
        } else {
            ::new (std::addressof(error_)) E(other.error_);
        }
    }

    /// @brief Move constructor
    /// @param other
    // RULECHECKER_comment(1, 3, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
    ResultStorage(ResultStorage&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value&& std::is_nothrow_move_constructible<E>::value)
        : contained_type_(other.contained_type_) {
        if (contained_type_ == ResultStorageType::kValue) {
            ::new (std::addressof(value_)) T(std::move(other.value_));
        } else {
            ::new (std::addressof(error_)) E(std::move(other.error_));
        }
    }

    /// @brief Copy assignment operator
    /// @param other
    /// @return *this
    ResultStorage& operator=(ResultStorage const& other) {
        static_assert(!std::is_const<T>::value, "Cannot copy assign a ResultStorage<const T>");

        if (&other == this) {
            return *this;
        }

        if (contained_type_ == ResultStorageType::kValue) {
            if (other.contained_type_ == ResultStorageType::kValue) {
                value_ = other.value_;
            } else {
                value_.~T();
                ::new (std::addressof(error_)) E(other.error_);
                contained_type_ = ResultStorageType::kError;
            }
        } else {
            if (other.contained_type_ == ResultStorageType::kError) {
                error_ = other.error_;
            } else {
                error_.~E();
                ::new (std::addressof(error_)) E(other.error_);
                contained_type_ = ResultStorageType::kValue;
            }
        }
        return *this;
    }

    /// @brief Move assignment operator
    /// @param other
    /// @return *this
    ResultStorage& operator=(ResultStorage&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value && std::is_nothrow_move_assignable<T>::value &&
            std::is_nothrow_move_constructible<E>::value && std::is_nothrow_move_assignable<E>::value) {
        static_assert(!std::is_const<T>::value, "Cannot move assign a ResultStorage<const T>");

        if (&other == this) {
            return *this;
        }

        if (contained_type_ == ResultStorageType::kValue) {
            if (other.contained_type_ == ResultStorageType::kValue) {
                value_ = std::move(other.value_);
            } else {
                value_.~T();
                ::new (std::addressof(error_)) E(std::move(other.error_));
                contained_type_ = ResultStorageType::kError;
            }
        } else {
            if (other.contained_type_ == ResultStorageType::kError) {
                error_ = std::move(other.error_);
            } else {
                error_.~E();
                ::new (std::addressof(value_)) T(std::move(other.value_));
                contained_type_ = ResultStorageType::kValue;
            }
        }
        return *this;
    }

    /// @brief Destructs ResultStorage
    ~ResultStorage() = default;

    /// @brief Exchanges the contents of the ResultStorage with those of @a other
    /// @param other
    void Swap(ResultStorage& other) noexcept(
        std::is_nothrow_move_constructible<T>::value && std::is_nothrow_move_assignable<T>::value &&
            std::is_nothrow_move_constructible<E>::value && std::is_nothrow_move_assignable<E>::value) {
        if (this == &other) {
            return;
        }

        if (contained_type_ == ResultStorageType::kValue) {
            T value_of_this(std::move(value_));
            if (other.contained_type_ == ResultStorageType::kValue) {
                value_.~T();
                ::new (std::addressof(value_)) T(std::move(other.value_));
                other.value_.~T();
                ::new (std::addressof(other.value_)) T(std::move(value_of_this));
            } else {
                value_.~T();
                ::new (std::addressof(error_)) E(std::move(other.error_));
                contained_type_ = ResultStorageType::kError;
                other.error_.~E();
                ::new (std::addressof(other.value_)) T(std::move(value_of_this));
                other.contained_type_ = ResultStorageType::kValue;
            }
        } else {
            E error_of_this(std::move(error_));
            if (other.contained_type_ == ResultStorageType::kError) {
                error_.~E();
                ::new (std::addressof(error_)) E(std::move(other.error_));
                other.error_.~E();
                ::new (std::addressof(other.error_)) E(std::move(error_of_this));
            } else {
                error_.~E();
                ::new (std::addressof(value_)) T(std::move(other.value_));
                contained_type_ = ResultStorageType::kValue;
                other.value_.~T();
                ::new (std::addressof(other.error_)) E(std::move(error_of_this));
                other.contained_type_ = ResultStorageType::kError;
            }
        }
    }

    /// @brief Indicates the active member of the union
    /// @return true if value is active, false if error is active
    bool HasValue() const {
        return (contained_type_ == ResultStorageType::kValue);
    }

    /// @brief Constructs error based on args
    /// @tparam ...Args
    /// @param ...args
    template <class... Args>
    constexpr void ConstructError(Args&&... args) {
        if (contained_type_ == ResultStorageType::kValue) {
            value_.~T();
        } else {
            error_.~E();
        }
        ::new (std::addressof(error_)) E(std::forward<Args>(args)...);
        contained_type_ = ResultStorageType::kError;
    }

    /// @brief Constructs value based on args
    /// @tparam ...Args
    /// @param ...args
    template <class... Args>
    constexpr void ConstructValue(Args&&... args) {
        if (contained_type_ == ResultStorageType::kError) {
            error_.~E();
        } else {
            value_.~T();
        }
        ::new (std::addressof(value_)) T(std::forward<Args>(args)...);
        contained_type_ = ResultStorageType::kValue;
    }

    /// @brief Getter for value
    /// @attention to be called if HasValue() returned true
    /// @return value
    const T& Value() const& {
        if (contained_type_ == ResultStorageType::kValue) {
            return value_;
        }
        Abort("[core-types][internal::ResultStorage<T, E, true>][FATAL] lval Value() called on an instance containing an error");
    }

    /// @brief Getter for value
    /// @attention to be called if HasValue() returned true
    /// @return value
    T&& Value() && {
        if (contained_type_ == ResultStorageType::kValue) {
            return std::move(value_);
        }
        Abort("[core-types][internal::ResultStorage<T, E, true>][FATAL] rval Value() called on an instance containing an error");
    }

    /// @brief Getter for error
    /// @attention to be called if HasValue() returned false
    /// @return error
    const E& Error() const& {
        if (contained_type_ == ResultStorageType::kError) {
            return error_;
        }
        Abort("[core-types][internal::ResultStorage<T, E, true>][FATAL] lval Error() called on an instance containing a value");
    }

    /// @brief Getter for error
    /// @attention to be called if HasValue() returned false
    /// @return error
    E&& Error() && {
        if (contained_type_ == ResultStorageType::kError) {
            return std::move(error_);
        }
        Abort("[core-types][internal::ResultStorage<T, E, true>][FATAL] rval Error() called on an instance containing a value");
    }

   private:
   /// @brief Custom enum defined to "tag" the union, providing access to its active member in a safe manner
   enum class ResultStorageType : std::uint8_t {
        kError = 0,   ///< Result instance holds an error, active union member is error_
        kValue        ///< Result instance holds a value, active union member is value_
    };

   /// @brief Underlying type of the Result/ResultStorage classes.
   ///        When a Result instance holds a value, value_ is the active union member and contained_type_ holds
   ///        kValue. When containing an error, error_ is the active member and contained_type_ is set to kError.
   // RULECHECKER_comment(2, 4, check_incomplete_data_member_construction, "tagged union is used, see AZB #45913", false)
   // RULECHECKER_comment(1, 4, check_union, "tagged union is used", false)
   union {
       internal_type value_;
       E error_;
   };

   /// @brief Data member used to as a "tag" to indicate the active union member.
   ///        Depending on whether the Result instance is holding a value or an error, the respective enum
   ///        value (kError or kValue) is held inside this member.
   ResultStorageType contained_type_;
};

}  // namespace internal
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INTERNAL_RESULT_STORAGE_H_
