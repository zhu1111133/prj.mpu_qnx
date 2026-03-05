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

/// @file variant.h
/// @brief A type-safe union.
//==============================================================================================

#ifndef ARA_CORE_VARIANT_H_
#define ARA_CORE_VARIANT_H_

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <utility>

#include "ara/core/array.h"
#include "ara/core/internal/variant_internal.hpp"
#include "ara/core/utility.h"

namespace ara {
namespace core {

/// @brief Index of a Variant that is in the invalid state
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is subsequently used, see PWI 49860.
static constexpr std::size_t INVALID_VARIANT_INDEX{internal::invalid_index};

template <typename... Types>
class Variant;

/// @brief Provides access to the number of types in the variant at compile time
/// @tparam T (possibly const qualified) variant type
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222477}
template <class T>
struct VariantSize;

template <class... Types>
struct VariantSize<Variant<Types...>> : std::integral_constant<std::size_t, sizeof...(Types)> {};

template <class T>
struct VariantSize<const T> : VariantSize<T> {};

/// @brief Helper variable template to get the number of types in a variant at compile time
/// @tparam T (possibly const qualified) variant type
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222477}
template <class T>
// RULECHECKER_comment(1, 1, check_single_use_pod_variable, "Implemented as specifed by the AUTOSAR/ISO CPP standards.", true)
constexpr std::size_t variant_size_v = VariantSize<T>::value;

/// @brief Helper template to get the type at a specific index in a variant at compile time
/// @tparam T (possibly const qualified) variant type
/// @tparam I index of the type to get
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222477}
template <std::size_t I, class T>
struct VariantAlternative;

template <std::size_t I, class... Types>
struct VariantAlternative<I, Variant<Types...>> {
    using type = typename internal::get_type_at_index<I, Types...>::type;
};

template <std::size_t I, class T>
struct VariantAlternative<I, const T> {
    using type = std::add_const_t<typename VariantAlternative<I, T>::type>;
};

/// @brief Helper type alias to get the type at a specific index in a variant at compile time
/// @tparam T (possibly const qualified) variant type
/// @tparam I index of the type to get
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222477}
template <size_t I, class T>
using variant_alternative_t = typename VariantAlternative<I, T>::type;

/// @brief Variant represents a type-safe union. An instance of Variant contains either
///        a value of one of its alternative types or, in the event of an error, no value.
///        Variant behaves like std::variant with the difference that whenever a
///        std::bad_variant_access would be thrown, ara::core::Abort is called instead.
/// @tparam ...Types
/// @traceid{SWS_CORE_01601}
template <typename... Types>
class Variant final : private internal::VariantCopyCtorCtrlBase<Types...>,
                      private internal::VariantCopyAssignmentCtrlBase<Types...>,
                      private internal::VariantMoveCtorCtrlBase<Types...>,
                      private internal::VariantMoveAssignmentCtrlBase<Types...> {
   public:
    /// @brief Default constructs a Variant holding the value-initialized value of the first
    ///        alternative (index() is zero).
    /// @note This overload participates in overload resolution only if
    ///       std::is_default_constructible_v<T0> is true.
    /// @throw May throw any exception thrown by the value initialization of the first alternative
    /// @traceid{SWS_CM_01051}
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222474}
    template <typename T0 = internal::VariantT0<Types...>,
              typename = typename std::enable_if<std::is_default_constructible<T0>::value>::type>
    Variant() noexcept(std::is_nothrow_default_constructible<T0>::value) {
        new (data_.data_.storage_) T0();
        data_.data_.type_index_ = 0UL;
    }

    /// @brief Copy constructs a Variant. If other is not valueless_by_exception, constructs a
    ///        Variant holding the same alternative as other and direct-initializes the contained
    ///        value. Otherwise, initializes a valueless_by_exception Variant.
    /// @param other  source of the copy
    /// @note  Defined as deleted unless std::is_copy_constructible_v<T_i> is true for all T_i in Types...
    /// @throw May throw any exception thrown by direct-initializing any of the alternatives in Variant
    /// @traceid{SWS_CM_01053}
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222474}
    Variant(const Variant& /*other*/) = default;

    /// @brief Move constructs a Variant. If other is not valueless_by_exception, constructs a
    ///        Variant holding the same alternative as other and direct-initializes the contained
    ///        value. Otherwise, initializes a valueless_by_exception Variant.
    /// @param other  source of the move
    /// @note  Defined as deleted unless std::is_move_constructible_v<T_i> is true for all T_i in Types...
    /// @throw May throw any exception thrown by move-constructing any of the alternatives in Variant. Is noexcept if
    ///        std::is_nothrow_move_constructible_v<T_i> is true for all T_i in Types...
    /// @traceid{SWS_CM_01052}
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222474}
    Variant(Variant&& /*other*/) = default;

    /// @brief Copy-assigns a new value to an existing Variant object
    /// @param rhs  source of the copy assignment
    /// @return reference to the variant itself
    /// @throws May throw any exception thrown by any of the alternatives
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222474}
    Variant& operator=(const Variant& /*rhs*/) = default;

    /// @brief Move-assigns a new value to an existing Variant object
    /// @param rhs source of the move assignment
    /// @return reference to the variant itself
    /// @throws May throw any exception thrown by any of the alternatives. Is noexcept if
    ///         std::is_nothrow_move_constructible_v<T_i> && std::is_nothrow_move_assignable_v<T_i>
    ///         is true for all T_i in Types...
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222474}
    Variant& operator=(Variant&& /*rhs*/) = default;

    /// @brief Converting constructor. Constructs a Variant holding the alternative best_match. best_match is
    ///        the best fitting conversion of rhs's type to one of the alternatives in Variant.
    ///        Narrowing conversions aren't considered.
    /// @param rhs  source object of type T
    /// @throw May throw any exception thrown by the initialization of best_match
    /// @traceid{SWS_CM_01054}
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222474}
    // RULECHECKER_comment(1, 8, check_non_explicit_non_fundamental_constructor, "This constructor is not explicit as per AUTOSAR Adaptive Standard.", true)
    template <typename T, typename = std::enable_if_t<sizeof...(Types) != 0UL>,
              typename = std::enable_if_t<
                  !std::is_same<std::remove_cv_t<std::remove_reference_t<T>>, Variant<Types...>>::value>,
              typename = std::enable_if_t<!internal::is_in_place_tag<T>::value>,
              typename best_match = typename internal::T_detail<T, Types...>,
              typename = std::enable_if_t<internal::type_occurs_once<typename best_match::T_varType, Types...>::value &&
                                          std::is_constructible<typename best_match::T_varType, T>::value>>
    Variant(T&& rhs) noexcept(std::is_nothrow_constructible<typename best_match::T_varType, T>::value)
        : data_{INVALID_VARIANT_INDEX} {
        new (data_.data_.storage_) typename best_match::T_varType(std::forward<T>(rhs));
        data_.data_.type_index_ = best_match::T_varIndex;
    }

    /// @brief Constructs a Variant and performs an in place construction of the alternative T
    ///        with std::forward<CTorArguments>(args)....
    ///        If T is not part of the Variant a compilation error occurs.
    /// @tparam T   alternative which should be created inside the Variant
    /// @param args variadic list of arguments which will be forwarded to the constructor of T
    /// @throws May throw any exception thrown by calling the selected constructor of the selected alternative
    /// @traceid{SWS_CM_01055}
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222474}
    template <typename T, typename... CTorArguments,
              typename = std::enable_if_t<internal::type_occurs_once<T, Types...>::value &&
                                          std::is_constructible<T, CTorArguments...>::value>>
    explicit Variant(in_place_type_t<T>, CTorArguments&&... args) : data_{INVALID_VARIANT_INDEX} {
        static_cast<void>(internal::VariantDataImpl<Types...>::template emplace<T>(
            data_.data_, std::forward<CTorArguments>(args)...));
    }

    /// @brief Constructs a Variant and performs an in place construction of the alternative
    ///        T with il, std::forward<CTorArguments>(args)....
    ///        If T is not part of the Variant a compilation error occurs.
    /// @tparam T   alternative which should be created inside the Variant
    /// @param[in] il   initialization list to construct the alternative T
    /// @param[in] args variadic list of arguments which will be forwarded to the constructor of T
    /// @throws May throw any exception thrown by calling the selected constructor of the selected alternative
    /// @traceid{SWS_CM_01056}
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222474}
    template <class T, class U, class... CTorArguments,
              typename = std::enable_if_t<internal::type_occurs_once<T, Types...>::value &&
                                          std::is_constructible<T, std::initializer_list<U>&, CTorArguments...>::value>>
    explicit Variant(in_place_type_t<T>, std::initializer_list<U> il, CTorArguments&&... args)
        : data_{INVALID_VARIANT_INDEX} {
        static_cast<void>(internal::VariantDataImpl<Types...>::template emplace<T>(
            data_.data_, il, std::forward<CTorArguments>(args)...));
    }

    /// @brief Constructs a Variant and performs an in place construction of the alternative
    ///        at index ClassIndex with std::forward<CTorArguments>(args)....
    ///        If the index ClassIndex is out of bounds, a compilation error occurs.
    /// @tparam ClassIndex  index of the alternative which should be constructed
    /// @param  args    variadic list of arguments which will be forwarded to the constructor to the type at ClassIndex
    /// @throws May throw any exception thrown by calling the selected constructor of the selected alternative
    /// @traceid{SWS_CM_01057}
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222474}
    template <std::size_t ClassIndex, typename... CTorArguments,
              typename T = typename internal::get_type_at_index<ClassIndex, Types...>::type,
              typename = std::enable_if_t<std::is_constructible<T, CTorArguments...>::value>>
    explicit Variant(in_place_index_t<ClassIndex>, CTorArguments&&... args) : data_{INVALID_VARIANT_INDEX} {
        static_cast<void>(internal::VariantDataImpl<Types...>::template emplace<ClassIndex>(
            data_.data_, std::forward<CTorArguments>(args)...));
    }

    /// @brief Constructs a Variant and performs an in place construction of the alternative
    ///        stored at index ClassIndex with il, std::forward<CTorArguments>(args)....
    ///        If the index ClassIndex is out of bounds a compilation error occurs.
    /// @tparam ClassIndex  index of the alternative which should be constructed
    /// @param  il  initialization list to construct the alternative at index
    /// @param  args  variadic list of arguments which will be forwarded to the constructor to the alternative
    /// @throws May throw any exception thrown by calling the selected constructor of the selected alternative
    /// @traceid{SWS_CM_01058}
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222474}
    template <std::size_t ClassIndex, class U, class... CTorArguments,
              typename T = typename internal::get_type_at_index<ClassIndex, Types...>::type,
              typename = std::enable_if_t<std::is_constructible<T, std::initializer_list<U>&, CTorArguments...>::value>>
    explicit Variant(in_place_index_t<ClassIndex>, std::initializer_list<U> il, CTorArguments&&... args)
        : data_{INVALID_VARIANT_INDEX} {
        static_cast<void>(internal::VariantDataImpl<Types...>::template emplace<ClassIndex>(
            data_.data_, il, std::forward<CTorArguments>(args)...));
    }

    /// @brief Converting assignment. Assigns a new value to an existing Variant object.
    ///        The chosen alternative is best_match. best_match is the best fitting
    ///        conversion of rhs's type to one of the alternatives in Variant.
    /// @param rhs  source object for the underlying converting assignment
    /// @return reference to the variant itself
    /// @throws May throw any exception thrown by any of the alternatives. Is noexcept if
    ///         std::is_nothrow_assignable_v<best_match&, T> && std::is_nothrow_constructible_v<best_match, T>
    ///         is true.
    /// @traceid{SWS_CM_01062}
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222474}
    template <typename T>
    typename std::enable_if_t<
        !std::is_same<typename std::remove_cv_t<std::remove_reference_t<T>>, Variant<Types...>>::value &&
            std::is_constructible<typename internal::T_detail<T, Types...>::T_varType, T>::value &&
            std::is_assignable<typename internal::T_detail<T, Types...>::T_varType&, T>::value &&
            internal::type_occurs_once<typename internal::T_detail<T, Types...>::T_varType, Types...>::value,
        Variant&>
    operator=(T&& rhs) noexcept(
        std::is_nothrow_assignable<typename internal::T_detail<T, Types...>::T_varType&, T>::value &&
        std::is_nothrow_constructible<typename internal::T_detail<T, Types...>::T_varType, T>::value) {
        constexpr auto best_match_type_index = internal::T_detail<T, Types...>::T_varIndex;
        using best_type = typename internal::T_detail<T, Types...>::T_varType;
        if (data_.data_.type_index_ != best_match_type_index) {
            internal::VariantDataImpl<Types...>::Destructor(data_.data_);
            constexpr bool direct_forward{std::is_nothrow_constructible<best_type, T>::value ||
                                          !std::is_nothrow_move_constructible<best_type>::value};
            if (direct_forward) {
                internal::VariantDataImpl<Types...>::template emplace<best_type>(data_.data_, std::forward<T>(rhs));
            } else {
                internal::VariantDataImpl<Types...>::template emplace<best_type>(data_.data_,
                                                                                 best_type(std::forward<T>(rhs)));
            }
        } else {
            *static_cast<best_type*>(static_cast<void*>(data_.data_.storage_)) = std::forward<T>(rhs);
        }
        return *this;
    }

    /// @brief If the Variant contains a value, that element's destructor is called.
    ///        Otherwise, this destructor has no effect.
    /// @traceid{SWS_CM_01059}
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222474}
    ~Variant() = default;

    /// @brief Checks whether a Variant holds value or not
    /// @return false if and only if the Variant holds a value
    /// @traceid{SWS_CM_01064}
    constexpr bool valueless_by_exception() const noexcept {
        return (data_.data_.type_index_ == INVALID_VARIANT_INDEX);
    }

    /// @brief Returns the index of the stored type in the Variant. If the Variant does
    ///        not hold an alternative, INVALID_VARIANT_INDEX is returned.
    /// @return Index of the active alternative
    /// @traceid{SWS_CM_01063}
    constexpr size_t index() const noexcept {
        return data_.data_.type_index_;
    }

    /// @brief Creates a new value in an existing Variant object at alternative T.
    /// @tparam T   alternative which will be created
    /// @param args constructor arguments used when constructing the new value
    /// @return A reference to the new contained value
    /// @throws Any exception thrown during the initialization of the selected alternative
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222475}
    template <typename T, typename... CTorArguments>
    typename std::enable_if_t<
        std::is_constructible<T, CTorArguments...>::value && internal::type_occurs_once<T, Types...>::value, T&>
    emplace(CTorArguments&&... args) {
        return internal::VariantDataImpl<Types...>::template emplace<T>(data_.data_,
                                                                        std::forward<CTorArguments>(args)...);
    }

    /// @brief Creates a new value in an existing Variant object at alternative T.
    /// @tparam T   alternative which will be created
    /// @param args constructor arguments used when constructing the new value
    /// @param il   initializer_list argument used when constructing the new value
    /// @return A reference to the new contained value
    /// @throws Any exception thrown during the initialization of the selected alternative
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222475}
    template <class T, class U, class... CTorArguments>
    typename std::enable_if_t<std::is_constructible<T, std::initializer_list<U>&, CTorArguments...>::value &&
                                  internal::type_occurs_once<T, Types...>::value,
                              T&>
    emplace(std::initializer_list<U> il, CTorArguments&&... args) {
        return internal::VariantDataImpl<Types...>::template emplace<T>(
            data_.data_, std::forward<std::initializer_list<U>>(il), std::forward<CTorArguments>(args)...);
    }

    /// @brief Creates a new value in an existing Variant object at alternative position TypeIndex
    /// @tparam TypeIndex   index of the type which will be created
    /// @param args constructor arguments used when constructing the new value
    /// @return A reference to the new contained value
    /// @throws Any exception thrown during the initialization of the selected alternative
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222475}
    template <std::size_t TypeIndex, typename... CTorArguments>
    typename std::enable_if_t<std::is_constructible<variant_alternative_t<TypeIndex, Variant>, CTorArguments...>::value,
                              variant_alternative_t<TypeIndex, Variant>&>
    emplace(CTorArguments&&... args) {
        return internal::VariantDataImpl<Types...>::template emplace<TypeIndex>(data_.data_,
                                                                                std::forward<CTorArguments>(args)...);
    }

    /// @brief Creates a new value in an existing Variant object at alternative position TypeIndex
    /// @tparam TypeIndex   index of the type which will be created
    /// @param args constructor arguments used when constructing the new value
    /// @param il   initializer_list argument used when constructing the new value
    /// @return A reference to the new contained value
    /// @throws Any exception thrown during the initialization of the selected alternative
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222475}
    template <std::size_t TypeIndex, class U, class... CTorArguments>
    typename std::enable_if_t<std::is_constructible<variant_alternative_t<TypeIndex, Variant>,
                                                    std::initializer_list<U>&, CTorArguments...>::value,
                              variant_alternative_t<TypeIndex, Variant>&>
    emplace(std::initializer_list<U> il, CTorArguments&&... args) {
        return internal::VariantDataImpl<Types...>::template emplace<TypeIndex>(
            data_.data_, std::forward<std::initializer_list<U>>(il), std::forward<CTorArguments>(args)...);
    }

    /// @brief Swaps *this with rhs
    /// @param rhs  Variant to swap with
    /// @throw If this.index() == rhs.index(), may throw any exception thrown when swapping the contained values.
    ///        Otherwise, may throw any exception thrown by the move contructors of the held alternatives.
    ///        Is noexcept if std::is_nothrow_move_constructible_v<T_i> && std::is_nothrow_swappable_v<T_i>)
    ///        is true for all T_i in Types...
    /// @traceid{SWS_CM_01065}
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222475}
    void swap(Variant& rhs) noexcept(internal::VariantTypesTraits<Types...>::is_nothrow_move_constructible &&
                                     internal::VariantTypesTraits<Types...>::is_nothrow_swappable) {
        static_assert(internal::VariantTypesTraits<Types...>::is_move_constructible,
                      "Not all contained types are move-constructible");
        if (valueless_by_exception() && rhs.valueless_by_exception()) return;
        if (index() == rhs.index()) {
            internal::call_at_index<0, Types...>::swap(index(), data_.data_.storage_, rhs.data_.data_.storage_);
        } else {
            std::swap(*this, rhs);
        }
    }

   private:
    internal::VariantData<Types...> data_{INVALID_VARIANT_INDEX};

    /// @brief returns a pointer to the type stored at index TypeIndex.
    /// @return if the variant does contain the type at index TypeIndex it returns a valid
    ///             pointer, if it does contain no type at all or a different type it returns
    ///             nullptr.
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222475}
    template <std::size_t TypeIndex>
    typename internal::get_type_at_index<TypeIndex, Types...>::type* get_at_index() noexcept {
        if (TypeIndex != data_.data_.type_index_) {
            return nullptr;
        }

        using T = typename internal::get_type_at_index<TypeIndex, Types...>::type;

        return static_cast<T*>(static_cast<void*>(data_.data_.storage_));
    }

    /// @brief returns a pointer to the type stored at index TypeIndex.
    /// @return if the variant does contain the type at index TypeIndex it returns a valid
    ///         pointer. If it contains no type at all or a different type, it returns nullptr.
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222475}
    template <std::size_t TypeIndex>
    const typename internal::get_type_at_index<TypeIndex, Types...>::type* get_at_index() const noexcept {
        if (TypeIndex != data_.data_.type_index_) {
            return nullptr;
        }

        using T = typename internal::get_type_at_index<TypeIndex, Types...>::type;

        return static_cast<const T*>(static_cast<const void*>(data_.data_.storage_));
    }

    /// @brief returns a const pointer to the type T stored in the variant.
    /// @return if the variant does contain the type T, it returns a valid const pointer. If the
    ///         variant does contain no type at all or a different type, it returns nullptr.
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222475}
    template <typename T>
    inline const T* get() const noexcept {
        if (has_bad_variant_element_access<T>()) {
            return nullptr;
        } else {
            return static_cast<const T*>(static_cast<const void*>(data_.data_.storage_));
        }
    }

    /// @brief returns a pointer to the type T stored in the variant.
    /// @return if the variant does contain the type T, it returns a valid pointer. If the
    ///         variant does contain no type at all or a different type, it returns nullptr.
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222475}
    template <typename T>
    T* get() noexcept {
        return const_cast<T*>(const_cast<const Variant*>(this)->template get<T>());
    }

    /// @brief returns a pointer to the type T if its stored in the variant otherwise
    ///        it returns the provided defaultValue
    /// @return pointer to the stored value if it is of type T, otherwise defaultValue
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222475}
    template <typename T>
    T* get_if(T* f_default_value) noexcept {
        return const_cast<T*>(const_cast<const Variant*>(this)->get_if<T>(const_cast<const T*>(f_default_value)));
    }

    /// @brief returns a const pointer to the type T if its stored in the variant otherwise
    ///        it returns the provided defaultValue
    /// @return const pointer to the stored value if it is of type T, otherwise defaultValue
    /// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222475}
    template <typename T>
    const T* get_if(const T* f_default_value) const noexcept {
        if (has_bad_variant_element_access<T>()) {
            return f_default_value;
        }
        return this->get<T>();
    }

    template <typename T>
    bool has_bad_variant_element_access() const noexcept {
        static_assert(internal::does_contain_type<T, Types...>::value, "variant does not contain given type");
        return (data_.data_.type_index_ != internal::get_index_of_type<T, Types...>::index);
    }

    // RULECHECKER_comment(2, 1, check_friend_declaration, "Comparison operators need access to the raw storage for runtime comparison", true)
    template <class... OpTypes>
    friend constexpr bool operator==(const Variant<OpTypes...>& lhs, const Variant<OpTypes...>& rhs);

    // RULECHECKER_comment(2, 1, check_friend_declaration, "Comparison operators need access to the raw storage for runtime comparison", true)
    template <class... OpTypes>
    friend constexpr bool operator<(const Variant<OpTypes...>& lhs, const Variant<OpTypes...>& rhs);

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <typename T, typename... VarTypes>
    friend constexpr bool holds_alternative(const Variant<VarTypes...>& f_variant) noexcept;

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <std::size_t I, class... VarTypes>
    friend constexpr std::add_pointer_t<variant_alternative_t<I, Variant<VarTypes...>>> get_if(
        Variant<VarTypes...>* f_variant_ptr) noexcept;

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <std::size_t I, class... VarTypes>
    friend constexpr std::add_pointer_t<const variant_alternative_t<I, Variant<VarTypes...>>> get_if(
        const Variant<VarTypes...>* f_variant_ptr) noexcept;

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <class T, class... VarTypes>
    friend constexpr std::add_pointer_t<T> get_if(Variant<VarTypes...>* f_variant_ptr) noexcept;

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <class T, class... VarTypes>
    friend constexpr std::add_pointer_t<const T> get_if(const Variant<VarTypes...>* f_variant_ptr) noexcept;

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <std::size_t I, class... VarTypes>
    friend constexpr variant_alternative_t<I, Variant<VarTypes...>>& get(Variant<VarTypes...>& v) noexcept;

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <std::size_t I, class... VarTypes>
    friend constexpr const variant_alternative_t<I, Variant<VarTypes...>>& get(const Variant<VarTypes...>& v) noexcept;

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <std::size_t I, class... VarTypes>
    friend constexpr const variant_alternative_t<I, Variant<VarTypes...>>&& get(
        const Variant<VarTypes...>&& v) noexcept;

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <class T, class... VarTypes>
    friend constexpr T& get(Variant<VarTypes...>& v) noexcept;

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <class T, class... VarTypes>
    friend constexpr const T& get(const Variant<VarTypes...>& v) noexcept;

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <class T, class... VarTypes>
    friend constexpr const T&& get(const Variant<VarTypes...>&& v) noexcept;

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <std::size_t I, class... VarTypes>
    friend constexpr variant_alternative_t<I, Variant<VarTypes...>>&& get(Variant<VarTypes...>&& v) noexcept;

    // RULECHECKER_comment(1, 2, check_friend_declaration, "Specified as non member function. The private data field must be known.", true)
    template <class T, class... VarTypes>
    friend constexpr T&& get(Variant<VarTypes...>&& v) noexcept;
};

/// @brief Checks whether the Variant v holds the alternative T.
/// @tparam T   type of the alternative the Variant v is checked for
/// @param  v   Variant to check
/// @return true if the Variant holds the alternative T, otherwise false
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <typename T, typename... Types>
constexpr bool holds_alternative(const Variant<Types...>& v) noexcept {
    return v.template get<T>() != nullptr;
}

/// @brief obtains a pointer to the value of a pointed-to variant
/// given the index or the type (if unique), returns nullptr
/// in case of a bad variant element access (type not present).
/// @tparam I index of the type to get
/// @tparam ...Types types of the variant
/// @param f_variant_ptr pointer to the variant
/// @return pointer to the value of a contained type, else nullptr
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <std::size_t I, class... Types>
constexpr std::add_pointer_t<variant_alternative_t<I, Variant<Types...>>> get_if(
    Variant<Types...>* f_variant_ptr) noexcept {
    return f_variant_ptr->template get_at_index<I>();
}

/// @brief obtains a pointer to the value of a pointed-to variant
/// given the index or the type (if unique), returns nullptr
/// in case of a bad variant element access (type not present).
/// @tparam I index of the type to get
/// @tparam ...Types types of the variant
/// @param f_variant_ptr pointer to the variant
/// @return pointer to the value of a contained type, else nullptr
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <std::size_t I, class... Types>
constexpr std::add_pointer_t<const variant_alternative_t<I, Variant<Types...>>> get_if(
    const Variant<Types...>* f_variant_ptr) noexcept {
    return f_variant_ptr->template get_at_index<I>();
}

/// @brief obtains a pointer to the value of a pointed-to variant
/// given the index or the type (if unique), returns nullptr
/// in case of a bad variant element access (type not present).
/// @tparam T type of the value to get
/// @tparam ...Types types of the variant
/// @param f_variant_ptr pointer to the variant
/// @return pointer to the value of a contained type, else nullptr
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <class T, class... Types>
constexpr std::add_pointer_t<T> get_if(Variant<Types...>* f_variant_ptr) noexcept {
    return f_variant_ptr->template get<T>();
}

/// @brief obtains a pointer to the value of a pointed-to variant
/// given the index or the type (if unique), returns nullptr
/// in case of a bad variant element access (type not present).
/// @tparam T type of the value to get
/// @tparam ...Types types of the variant
/// @param f_variant_ptr pointer to the variant
/// @return const pointer to the value of a contained type, else nullptr
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <class T, class... Types>
constexpr std::add_pointer_t<const T> get_if(const Variant<Types...>* f_variant_ptr) noexcept {
    return f_variant_ptr->template get<T>();
}

/// @brief swap function overload for Variant
/// @throws May throw, depending on the properties of Ts
/// @traceid{SWS_CORE_01696}
template <typename... Ts>
typename std::enable_if_t<internal::VariantTypesTraits<Ts...>::is_swappable &&
                              internal::VariantTypesTraits<Ts...>::is_move_constructible,
                          void>
swap(Variant<Ts...>& lhs, Variant<Ts...>& rhs) noexcept(noexcept(lhs.swap(rhs))) {
    lhs.swap(rhs);
}

/// @brief Compares two Variant instances for equality
/// @tparam ...Types Types of the Variant
/// @param lhs A Variant instance
/// @param rhs A Variant instance
/// @return true if the Variants are equal, false otherwise
template <class... Types>
constexpr bool operator==(const Variant<Types...>& lhs, const Variant<Types...>& rhs) {
    if (lhs.index() != rhs.index()) {
        return false;
    }
    if (lhs.valueless_by_exception()) {
        return true;
    }
    return internal::call_at_index<0, Types...>::equal(lhs.index(), lhs.data_.data_.storage_, rhs.data_.data_.storage_);
}

/// @brief Compares two Variant instances for inequality
/// @tparam ...Types Types of the Variant
/// @param lhs A Variant instance
/// @param rhs A Variant instance
/// @return true if the Variants are not equal, false otherwise
template <class... Types>
constexpr bool operator!=(const Variant<Types...>& lhs, const Variant<Types...>& rhs) {
    return !(lhs == rhs);
}

/// @brief Checks if the left-hand side Variant is less than the right-hand side Variant
/// @tparam ...Types Types of the Variant
/// @param lhs A Variant instance
/// @param rhs A Variant instance
/// @return true if lhs is less than rhs, false otherwise
template <class... Types>
constexpr bool operator<(const Variant<Types...>& lhs, const Variant<Types...>& rhs) {
    if (rhs.valueless_by_exception()) {
        return false;
    }
    if (lhs.valueless_by_exception()) {
        return true;
    }
    if (lhs.index() != rhs.index()) {
        return lhs.index() < rhs.index();
    }
    return internal::call_at_index<0, Types...>::lesser(lhs.index(), lhs.data_.data_.storage_,
                                                        rhs.data_.data_.storage_);
}

/// @brief Checks if the left-hand side Variant is greater than or equal to the right-hand side Variant
/// @tparam ...Types Types of the Variant
/// @param lhs A Variant instance
/// @param rhs A Variant instance
/// @return true if lhs is greater than or equal to rhs, false otherwise
template <class... Types>
constexpr bool operator>=(const Variant<Types...>& lhs, const Variant<Types...>& rhs) {
    return !(lhs < rhs);
}

/// @brief Checks if the left-hand side Variant is greater than the right-hand side Variant
/// @tparam ...Types Types of the Variant
/// @param lhs A Variant instance
/// @param rhs A Variant instance
/// @return true if lhs is greater than rhs, false otherwise
template <class... Types>
constexpr bool operator>(const Variant<Types...>& lhs, const Variant<Types...>& rhs) {
    return rhs < lhs;
}

/// @brief Checks if the left-hand side Variant is less than or equal to the right-hand side Variant
/// @tparam ...Types Types of the Variant
/// @param lhs A Variant instance
/// @param rhs A Variant instance
/// @return true if lhs is less than or equal to rhs, false otherwise
template <class... Types>
constexpr bool operator<=(const Variant<Types...>& lhs, const Variant<Types...>& rhs) {
    return !(rhs < lhs);
}

/// @brief Helper struct to use as an empty alternative in a variant
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222477}
struct MonoState {};

/// @brief Checks if lhs and rhs are equal
/// @return true
constexpr bool operator==(MonoState, MonoState) noexcept {
    return true;
}
/// @brief Checks if lhs and rhs are not equal
/// @return false
constexpr bool operator!=(MonoState, MonoState) noexcept {
    return false;
}
/// @brief  Checks if lhs is lesser than rhs
/// @return false
constexpr bool operator<(MonoState, MonoState) noexcept {
    return false;
}

/// @brief Checks if lhs is greater than rhs
/// @return false
constexpr bool operator>(MonoState, MonoState) noexcept {
    return false;
}

/// @brief 	Checks if lhs is lesser than or equal to rhs
/// @return true
constexpr bool operator<=(MonoState, MonoState) noexcept {
    return true;
}

/// @brief Checks if lhs is greater than or equal to rhs
/// @return true
constexpr bool operator>=(MonoState, MonoState) noexcept {
    return true;
}

/// @brief Index-based value accessor: If v.index() == I, returns a reference to the value stored in v. Aborts otherwise.
/// @tparam I Index of the value to get
/// @param v A Variant instance
/// @return Reference to the value held by the Variant
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <std::size_t I, class... Types>
constexpr variant_alternative_t<I, Variant<Types...>>& get(Variant<Types...>& v) noexcept {
    auto val = v.template get_at_index<I>();

    if (val == nullptr) {
        Abort(
            "[core-types][variant_alternative_t<I, Variant<Types...>>& get(Variant<Types...>&)][FATAL] - Invalid variant access");
    }

    return *val;
}

/// @brief Index-based value accessor: If v.index() == I, returns a reference to the value stored in v. Aborts otherwise.
/// @tparam I Index of the value to get
/// @param v A Variant instance
/// @return Reference to the value held by the Variant
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <std::size_t I, class... Types>
constexpr variant_alternative_t<I, Variant<Types...>>&& get(Variant<Types...>&& v) noexcept {
    auto val = v.template get_at_index<I>();

    if (val == nullptr) {
        Abort(
            "[core-types][constexpr variant_alternative_t<I, Variant<Types...>>&& get(Variant<Types...>&&)][FATAL] - Invalid variant access");
    }

    return std::move(*val);
}

/// @brief Index-based value accessor: If v.index() == I, returns a reference to the value stored in v. Aborts otherwise.
/// @tparam I Index of the value to get
/// @param v A Variant instance
/// @return Reference to the value held by the Variant
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <std::size_t I, class... Types>
constexpr const variant_alternative_t<I, Variant<Types...>>& get(const Variant<Types...>& v) noexcept {
    auto val = v.template get_at_index<I>();

    if (val == nullptr) {
        Abort(
            "[core-types][constexpr const variant_alternative_t<I, Variant<Types...>>& get(const Variant<Types...>&)][FATAL] - Invalid variant access");
    }

    return *val;
}

/// @brief Index-based value accessor: If v.index() == I, returns a reference to the value stored in v. Aborts otherwise.
/// @tparam I Index of the value to get
/// @param v A Variant instance
/// @return Reference to the value held by the Variant
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <std::size_t I, class... Types>
constexpr const variant_alternative_t<I, Variant<Types...>>&& get(const Variant<Types...>&& v) noexcept {
    auto val = v.template get_at_index<I>();

    if (val == nullptr) {
        Abort(
            "[core-types][constexpr const variant_alternative_t<I, Variant<Types...>>&& get(const Variant<Types...>&&)][FATAL] - Invalid variant access");
    }

    return std::move(*val);
}

/// @brief  Type-based value accessor: If v holds the alternative T, returns a reference to the value stored in v. Aborts otherwise.
/// @tparam T Unique type to look up
/// @param v A Variant instance
/// @return Reference to the value held by the Variant
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <class T, class... Types>
constexpr T& get(Variant<Types...>& v) noexcept {
    auto val = v.template get<T>();
    if (val == nullptr) {
        Abort("[core-types][constexpr T& get(Variant<Types...>&)][FATAL] - Invalid variant access");
    }

    return *val;
}

/// @brief  Type-based value accessor: If v holds the alternative T, returns a reference to the value stored in v. Aborts otherwise.
/// @tparam T Unique type to look up
/// @param v A Variant instance
/// @return Reference to the value held by the Variant
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <class T, class... Types>
constexpr T&& get(Variant<Types...>&& v) noexcept {
    auto val = v.template get<T>();
    if (val == nullptr) {
        Abort("[core-types][constexpr T&& get(Variant<Types...>&&)][FATAL] - Invalid variant access");
    }

    return std::move(*val);
}

/// @brief  Type-based value accessor: If v holds the alternative T, returns a reference to the value stored in v. Aborts otherwise.
/// @tparam T Unique type to look up
/// @param v A Variant instance
/// @return Reference to the value held by the Variant
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <class T, class... Types>
constexpr const T& get(const Variant<Types...>& v) noexcept {
    auto val = v.template get<T>();

    if (val == nullptr) {
        Abort("[core-types][constexpr const T& get(const Variant<Types...>&)][FATAL] - Invalid variant access");
    }

    return *val;
}

/// @brief  Type-based value accessor: If v holds the alternative T, returns a reference to the value stored in v. Aborts otherwise.
/// @tparam T Unique type to look up
/// @param v A Variant instance
/// @return Reference to the value held by the Variant
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222476}
template <class T, class... Types>
constexpr const T&& get(const Variant<Types...>&& v) noexcept {
    auto val = v.template get<T>();
    if (val == nullptr) {
        Abort("[core-types][constexpr const T&& get(const Variant<Types...>&&)][FATAL] - Invalid variant access");
    }

    return std::move(*(v.template get<T>()));
}

// Implementation details for Visit
namespace internal {

template <class TVariant, class TVisitor, std::size_t... Is>
constexpr bool CheckAllVisitorAlternativesReturnSameType(std::index_sequence<Is...>&&) {
    using VarType = std::remove_cv_t<std::remove_reference_t<TVariant>>;
    constexpr bool visitor_return_types_match = ara::core::conjunction<
        // regardless of the function signature, a const lvalue reference is always accepted
        std::is_same<decltype(std::declval<TVisitor>()(std::declval<std::add_const_t<std::add_lvalue_reference_t<
                                                           ara::core::variant_alternative_t<0, VarType>>>>())),
                     decltype(std::declval<TVisitor>()(std::declval<std::add_const_t<std::add_lvalue_reference_t<
                                                           ara::core::variant_alternative_t<Is, VarType>>>>()))>...>::
        value;
    return visitor_return_types_match;
}

template <std::size_t TypeIndex, class TVisitor, class TVariant>
decltype(auto) InvokeCallable(TVisitor&& vis, TVariant&& var) {
    return std::forward<TVisitor>(vis)(ara::core::get<TypeIndex>(std::forward<TVariant>(var)));
}

template <class TVisitor, class TVariant, std::size_t... Indices>
constexpr ara::core::Array<decltype(InvokeCallable<0, TVisitor, TVariant>)*, sizeof...(Indices)> MakeJumpTableImpl(
    std::index_sequence<Indices...>) {
    return {{InvokeCallable<Indices, TVisitor, TVariant>...}};
}

template <int N, class TVisitor, class TVariant>
constexpr ara::core::Array<decltype(InvokeCallable<0, TVisitor, TVariant>)*, N> MakeJumpTable() {
    return MakeJumpTableImpl<TVisitor, TVariant>(std::make_index_sequence<N>{});
}

}  // namespace internal

/// @brief like std::visit with the limitation that visitation of multiple
///        variants at once is not possible e.g. std::visit(visitor, var1, var2)
/// @note aborts the program if valueless_by_exception() is true for variant
/// @tparam Visitor type of the visitor that will be called with the alternative that is held by variant
/// @tparam Variant type of variant
/// @param visitor a callable that accepts every possible alternative from variant
/// @param variant the variant passed to the visitor
/// @return same as the return of the callable
template <class Visitor, class Variant>
constexpr decltype(auto) Visit(Visitor&& visitor, Variant&& variant) {
    using StrippedVariantType = std::remove_cv_t<std::remove_reference_t<decltype(variant)>>;
    constexpr std::size_t variant_size = ara::core::VariantSize<StrippedVariantType>::value;
    constexpr bool visitor_return_types_match =
        internal::CheckAllVisitorAlternativesReturnSameType<Variant, Visitor>(std::make_index_sequence<variant_size>{});
    static_assert(visitor_return_types_match,
                  "Visit requires the visitor to have the same return type for all alternatives of a Variant");

    constexpr auto jump_table = internal::MakeJumpTable<variant_size, Visitor, Variant>();
    auto type_index = variant.index();
    if (type_index == INVALID_VARIANT_INDEX) {
        Abort(
            "[core-types][constexpr decltype(auto) Visit(Visitor&& visitor, Variant&& variant)][FATAL] - variant is valueless by exception");
    }
    return jump_table[type_index](std::forward<Visitor>(visitor), std::forward<Variant>(variant));
}

namespace extension {
/// @brief Combines lambdas into a callable object
///
/// @note MakeVisitor is only needed below c++17.
///       c++17 offers the possibility to combine lambdas the following way:
///
///       template <class... Ts>
///       struct overload : Ts...
///       {
///           using Ts::operator()...;
///       };
///
///       // explicit deduction guide (not needed as of C++20)
///       template <class... Ts>
///       overload(Ts...) -> overload<Ts...>;
///
///       auto visitor = overload{
///         [](auto arg)
///         { std::cout << "arg : " << arg << std::endl; return 1; },
///         [](double arg)
///         { std::cout <<"double : "<< std::fixed << arg << std::endl; return 1; },
///         [](const std::string &arg)
///         { std::cout << "string : "<< std::quoted(arg) << std::endl; return 1; }};
///
/// @tparam ...Fs type of callable
/// @param ...fs callable
/// @return callable combining lambdas
template <class... Fs>
auto MakeVisitor(Fs... fs) {
    return ara::core::internal::overload<Fs...>(fs...);
}

}  // namespace extension
}  // namespace core
}  // namespace ara

/// @brief Specialization of std::hash for ara::core::MonoState
template <>
struct std::hash<ara::core::MonoState> {
    std::size_t operator()(ara::core::MonoState) const noexcept {
        constexpr size_t magic_number = 1380649UL;  // Boltzmann constant (Can be any chosen number at random)
        return magic_number;
    }
};

/// @brief Specialization of std::hash for ara::core::Variant
template <class... Types>
// RULECHECKER_comment(1, 1, check_template_specialization_location, "Template struct cannot be defined in the same file with the hash struct. This is defined in the functional C++ header.", true)
struct std::hash<ara::core::Variant<Types...>> {
    std::size_t operator()(const ara::core::Variant<Types...>& v) const noexcept {
        auto hasher{[&v](auto&& alternative) {
            std::size_t ret{0UL};
            using ActiveType =
                typename std::remove_cv<typename std::remove_reference<decltype(alternative)>::type>::type;

            static_assert(
                ara::core::has_hash_support<ActiveType>::value,
                "[core-types][std::hash<ara::core::Variant<Types...>] Active Variant alternative has no std::hash specialization");
            ret = std::hash<std::size_t>{}(v.index()) + std::hash<ActiveType>{}(alternative);
            return ret;
        }};
        return ara::core::Visit(hasher, v);
    }
};

#endif  // ARA_CORE_VARIANT_H_
