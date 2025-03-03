/// @copyright Copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains the definitions for TVariant
/// @swcomponent vfc
/// @author Dourecannou Saravanacoumar (ETAS-VOS/XPC-Yo1) (DOS1YOK)

#ifndef RB_VFC_INCLUDE_VFC_CORE_VFC_VARIANT_HPP
#define RB_VFC_INCLUDE_VFC_CORE_VFC_VARIANT_HPP

#include "vfc/memory/vfc_objectstorage.hpp"
#include "vfc/core/vfc_algorithm.hpp"

namespace vfc
{
    namespace internal
    {
        /// @class UnionObjectStorage
        /// @brief Union storage for `TVariant` alternative types.
        /// @details Template class for allowing manual construction and destruction of objects. As a building block for containers, this
        /// class is simply wrapping any user provided types, but does NOT automatically construct the payload when this class is
        /// constructed, and does not destroy the payload when this class is destroyed. This is needed for containers, as they
        /// usually need to manage memory with wrt. construction and destruction. Opposed to an anonymous chunk of bytes, this
        /// storage is typed, simplifying implementation and debugging. The user has to ensure, that the lifetime of the payload
        /// is contained in the lifetime of this class.
        /// @note As the bookkeeping about the lifetime of the payload object is external to this class, care has to be taken to
        /// avoid undefined behaviour.
        /// @tparam HeadType       The storage type of alternative at index Index.
        /// @tparam TailTypes...   The remaining alternative types for tail UnionObjectStorage at index Index.
        template<int32_t Index, typename HeadType, typename... TailTypes>
        //=========================================================================
        // qacpp-2176-R2: Union has multiple members, but the tag indicating
        // which one is active is stored in the surrounding struct.
        union UnionObjectStorage // PRQA S 2176 # R2
        {
            HeadType m_head;
            UnionObjectStorage<Index + 1, TailTypes...> m_tail;

            // qacpp-2628-R2: Constructor cannot be replaced with '=default' in
            // an union with a non-trivial member.
            UnionObjectStorage() // PRQA S 2628 # R2
            {
            }

            ~UnionObjectStorage() { vfc::nop(this); }

            UnionObjectStorage(const UnionObjectStorage &) = delete;

            UnionObjectStorage &operator=(const UnionObjectStorage &) = delete;

            UnionObjectStorage(UnionObjectStorage &&) = delete;

            UnionObjectStorage &operator=(UnionObjectStorage &&) = delete;
        };

        /// Specialization of UnionObjectStorage<> for last type or single type.
        template<int32_t Index, typename HeadType>
        //=========================================================================
        // qacpp-2176-R2: Union has multiple members, but the tag indicating
        // which one is active is stored in the surrounding struct.
        union UnionObjectStorage<Index, HeadType> // PRQA S 2176 # R2
        {
            // qacpp-2628-R2: Constructor cannot be replaced with '=default' in
            // an union with a non-trivial member.
            UnionObjectStorage() // PRQA S 2628 # R2
            {
            }

            ~UnionObjectStorage() { vfc::nop(this); }

            UnionObjectStorage(const UnionObjectStorage &) = delete;

            UnionObjectStorage &operator=(const UnionObjectStorage &) = delete;

            UnionObjectStorage(UnionObjectStorage &&) = delete;

            UnionObjectStorage &operator=(UnionObjectStorage &&) = delete;

            // qacpp-2176-R1: Member shall have a type but not be constructed automatically. Union has only one member.
            // PRQA S 2176 # R1

            HeadType m_head;

        };

        //=============================================================================
        //  TAreAnyReferenceTypes<>
        /// Template Metaprogram to check if any of the types given a reference type.
        /// @tparam Type Type to check against for reference type.
        /// @tparam AlternativeTypes Remaining types to be checked against for reference type.
        //=============================================================================
        template <typename Type, typename... AlternativeTypes>
        struct TAreAnyReferenceTypes : bool_constant_t< TIsLvalueReference<Type>::value ||
                                                        TIsRvalueReference<Type>::value ||
                                                        TAreAnyReferenceTypes<AlternativeTypes...>::value>::type
        {
        };

        // Specialization for Type being reference type.
        template <typename Type>
        struct TAreAnyReferenceTypes<Type> : bool_constant_t< TIsLvalueReference<Type>::value ||
                                                              TIsRvalueReference<Type>::value>::type
        {
        };

        //=============================================================================
        //  TAreAnyArrayTypes<>
        /// Template Metaprogram to check if any of the types given an array type.
        /// @tparam Type Type to check against for array type.
        /// @tparam AlternativeTypes Remaining types to be checked against for array type.
        //=============================================================================
        template <typename Type, typename... AlternativeTypes>
        struct TAreAnyArrayTypes : bool_constant_t<TIsArray<Type>::value || TAreAnyArrayTypes<AlternativeTypes...>::value>::type
        {
        };

        // Specialization for Type being an array type.
        template <typename Type>
        struct TAreAnyArrayTypes<Type> : bool_constant_t<TIsArray<Type>::value>::type
        {
        };

        //=============================================================================
        //  TAreAnyArrayTypes<>
        /// Template Metaprogram to check if any of the types given a void type.
        /// @tparam Type Type to check against for void type.
        /// @tparam AlternativeTypes Remaining types to be checked against for void type.
        //=============================================================================
        template <typename Type, typename... AlternativeTypes>
        struct TAreAnyVoids : bool_constant_t< TIsVoid<remove_cvref_t<Type>>::value || TAreAnyVoids<AlternativeTypes...>::value >::type {};

        // Specialization for Type being a void type.
        template <typename Type>
        struct TAreAnyVoids<Type> : bool_constant_t< TIsVoid<remove_cvref_t<Type>>::value >::type{};
    }

    // Forward declaration
    template <typename ValueType, typename ErrorType>
    class TExpected;

    //=========================================================================
    /// @class TVariant
    /// @brief The class that allows us to store and retrieve different type instances at run-time.
    /// @details The class template vfc::TVariant represents a type-safe union. A vfc::TVariant instance created
    /// is always with value of one of the alternative types but can become empty later, e.g moving.
    ///
    /// As with unions, if a variant holds a value of some object type T, the object representation
    /// of T is allocated directly within the object representation of the variant itself.
    /// Variant is not allowed to allocate additional (dynamic) memory.
    ///
    /// A variant is not permitted to hold references, arrays, or the type void.
    /// Empty variants are also ill-formed (Dummy default constructible Type can be used instead).
    ///
    /// A variant is not permitted to hold the same type more than once, however can hold differently
    /// cv-qualified versions of the same type.
    ///
    /// The Alternative types must be copy-able, move-able and comparable.
    ///
    /// Consistent with the behavior of unions during aggregate initialization,
    /// a default-constructed variant holds a value of its first alternative,
    /// unless that alternative is not default-constructible (in which case the variant is not default-constructible either).
    /// A helper class can be used to make such variants default-constructible, e.g std::monostate.
    /// @tparam TypeList...    variadic alternative type list.
    //=========================================================================
    template<typename... TypeList>
    class TVariant
    {
        static_assert(sizeof...(TypeList) > 0, "At least, 1 type is necessary for variant instantiation!");
        static_assert(THasDuplicates<TypeList...>::value == false, "The variadic list contains one or mode duplicates in types!");
        static_assert(internal::TAreAnyReferenceTypes<TypeList...>::value == false, "One or more of the alternatives provided is/are a reference type!");
        static_assert(internal::TAreAnyArrayTypes<TypeList...>::value == false, "One or more of the alternatives provided is/are an array type!");
        static_assert(internal::TAreAnyVoids<TypeList...>::value == false, "One or more of the alternatives provided is/are a void type!");
        using EmptyVariantIndex = TIntegralConstant<vfc::int32_t, -1>;
    public:
        /// Static assertion of the ASIL qualification rating.
        using assertLevel = typename vfc::attributes::SoftwareQualifiedType<TypeAtIndex_t<0, TypeList...>>::Asil_B::type_t;
        //---------------------------------------------------------------------
        /// @brief          Default Constructor
        /// @details        Creates a TVariant instance with first alternative FirstType, the first alternative type
        ///                 must be default constructible.
        /// @dspec{3144}    The SW component "vfc" shall create a variant holding the value-initialized
        ///                 value of the first alternative (getIndex() is zero).
        /// @dsphinx{TVariant - default constructor, FUNC_SW_VFC_VARIANT_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_VARIANT}
        //---------------------------------------------------------------------
        TVariant() VFC_NOEXCEPT;

        /// @brief              Value Constructor
        /// @details            Constructs a variant holding the value-initialized value of ValueType.
        /// @dspec{3145}        The SW component "vfc" shall create a TVariant instance by copying value
        ///                     in-place, where ValueType must be one of the alternative types.
        /// @dsphinx{TVariant - value constructor, FUNC_SW_VFC_VARIANT_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_VARIANT}
        /// @param value        ValueType that serves as the source of value.
        /// @tparam ValueType   One of the alternatives types as the source of value.
        //---------------------------------------------------------------------
        template <typename ValueType>
        explicit TVariant(const ValueType& value) VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// Copy Constructor
        /// @dspec{3146}    The SW component "vfc" shall create a pair by copying contents of a
        ///                 given variant.
        /// @dsphinx{TVariant - copy constructor, FUNC_SW_VFC_VARIANT_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_VARIANT}
        /// @param other  TVariant that serves as the source of the copy
        //-------------------------------------------------------------------------
        TVariant(const TVariant& other);

        //-------------------------------------------------------------------------
        /// Copy Assignment Operator
        /// @dspec{3147}     The SW component "vfc" shall copy assign the contents of a given variant.
        /// @dsphinx{TVariant - copy assignment operator, FUNC_SW_VFC_VARIANT_COPY_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_VARIANT}
        /// @param other  TVariant that serves as the source of the assignment
        //-------------------------------------------------------------------------
        TVariant& operator=(const TVariant& other);

        //-------------------------------------------------------------------------
        /// Move Constructor
        /// @dspec{3148}    The SW component "vfc" shall create a variant by moving contents of a
        ///                 given variant.
        /// @dsphinx{TVariant - move constructor, FUNC_SW_VFC_VARIANT_MOVE_CONSTRUCTOR, closed, REQ_SW_VFC_VARIANT}
        /// @param other  TVariant that serves as the source of the move
        //-------------------------------------------------------------------------
        TVariant(TVariant&& other);

        //-------------------------------------------------------------------------
        /// Move Assignment Operator
        /// @dspec{3149}     The SW component "vfc" shall move contents of a given variant.
        /// @dsphinx{TVariant - move assignment operator, FUNC_SW_VFC_VARIANT_MOVE_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_VARIANT}
        /// @param other  TVariant that serves as the source of the move assignment
        //-------------------------------------------------------------------------
        TVariant& operator=(TVariant&& other);

        //-------------------------------------------------------------------------
        /// Value Assignment Operator
        /// @dspec{3150}            The SW component "vfc" shall copy contents of a given value, where AssigneeType must be
        ///                         one of the alternative types.
        /// @dsphinx{TVariant - value assignment operator, FUNC_SW_VFC_VARIANT_TEMPLATE_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_VARIANT}
        /// @param other            AssigneeType(one of the alternative type) that serves as the source of the assignment
        /// @tparam AssigneeType    One of the alternative type that serves as the source of the assignment
        //-------------------------------------------------------------------------
        template<typename AssigneeType>
        TVariant& operator=(const AssigneeType& assignee) VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// @brief              Constructs the contained ReturnType in-place
        /// @details            Constructs the ValueType in-place with the given arguments.
        /// @dspec{3151}        The SW component "VFC" shall be able to construct ReturnType in-place
        ///                     for the current instance of TVariant with given parameters, where the ValueType must
        ///                     be one of the alternative types.
        /// @dsphinx{TVariant - emplace() by alternative type, FUNC_SW_VFC_VARIANT_EMPLACE_BY_TYPE, closed, REQ_SW_VFC_VARIANT}
        /// @param args         ValueType constructor arguments or the ValueType instance.
        /// @tparam ValueType   One of the alternative types to be emplaced in-place. This template parameter is necessary
        ///                     for the alternative type can not be deduced uniquely.
        /// @tparam Args        ValueType constructor arguments' types or the ValueType.
        //-------------------------------------------------------------------------
        template <typename ValueType, typename... Args>
        // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
        void emplace(Args&&... args) VFC_NOEXCEPT; // PRQA S 2023 # R4

        //-------------------------------------------------------------------------
        /// @brief          Constructs the contained ReturnType in-place
        /// @details        Constructs Index based type in-place with the given arguments.
        /// @return         Instance of the ReturnType by reference.
        /// @dspec{3152}    The SW component "VFC" shall be able to construct index based type in-place
        ///                 for the current instance of TVariant with given parameters, where Index must be
        ///                 zero-based index of one of the alternative types.
        /// @dsphinx{TVariant - emplace() by alternative type index, FUNC_SW_VFC_VARIANT_EMPLACE_BY_INDEX, closed, REQ_SW_VFC_VARIANT}
        /// @param args     ValueType constructor arguments or the ValueType instance.
        /// @tparam Index   Index of one of the alternative types to be emplaced in-place. This template parameter is necessary
        ///                 for the alternative type can not be deduced uniquely.
        /// @tparam Args    ValueType constructor arguments' types or the ValueType.
        //-------------------------------------------------------------------------
        template <int32_t Index, typename... Args>
        // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
        void emplace( Args&&... args ) VFC_NOEXCEPT; // PRQA S 2023 # R4

        //---------------------------------------------------------------------
        /// @brief          Destructs the instance.
        /// @dsphinx{TVariant - Destructor, FUNC_SW_VFC_VARIANT_DESTRUCTOR, closed, REQ_SW_VFC_VARIANT}
        //---------------------------------------------------------------------
        ~TVariant() VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// @brief          Checks for value presence.
        /// @details        Checks if the value present by copy/move/assign.
        /// @return         True if the container has value, false otherwise.
        /// @dspec{3154}    The SW component "VFC" shall be able to check if
        ///                 the TVariant instance has value and return the
        ///                 boolean value "true" in that case, otherwise
        ///                 shall return the boolean value "false"
        /// @dsphinx{TVariant - hasValue(), FUNC_SW_VFC_VARIANT_HAS_VALUE, closed, REQ_SW_VFC_VARIANT}
        //-------------------------------------------------------------------------
        bool hasValue() const VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// @brief          Fetches the value present.
        /// @details        Fetches the value in the container for alternative type Type.
        /// @return         Value.
        /// @dspec{3155}    The SW component "VFC" shall be able to return the value present in the container at run-time,
        ///                 where the ReturnType must be one of the alternative types.
        /// @dsphinx{TVariant - get(), FUNC_SW_VFC_VARIANT_GET, closed, REQ_SW_VFC_VARIANT, REQ_SW_VFC_SECURITY_TESTS}
        /// @pre            getIndex() must be equal to IndexOfType<Type>.
        /// @tparam Type    One of the alternative types to get value for.
        //-------------------------------------------------------------------------
        template <typename Type>
        auto get() & -> Type&;

        /// @brief          Calls callable with the contained `ExpectedType` value
        /// @details        When non const l-value instance contains value of `ExpectedType`, `callable` is called with
        ///                 `ExpectedType` value; otherwise does nothing.
        /// @dspec{4029}    The SW component "VFC" shall be able to call the functor with the `ExpectedValue` if current
        ///                 contained type is `ExpectedType`;otherwise does nothing.
        /// @dsphinx{TVariant - callIfHoldsType(), FUNC_SW_VFC_VARIANT_CALL_IF_HOLDS_TYPE, closed, REQ_SW_VFC_VARIANT}
        /// @tparam Callable   A callable type that accepts ExpectedType as parameter.
        /// @tparam ExpectedType    An active alternative type that matches the Callable parameter type.
        ///                         In some template contexts it will be required to write `.template`.
        /// @param  callable       A callable object that accepts the ExpectedType as parameter.
        template<typename ExpectedType, typename Callable>
        void callIfHoldsType(Callable&& callable) & VFC_NOEXCEPT;

        /// @brief          Calls callable with the contained `ExpectedType` value
        /// @details        When non const r-value instance contains value of `ExpectedType`, `callable` is called with
        ///                 moved `ExpectedType` value; otherwise does nothing.
        /// @dspecref{4029}
        /// @dsphinx{TVariant - callIfHoldsType(), FUNC_SW_VFC_VARIANT_CALL_IF_HOLDS_TYPE_R_VALUE, closed, REQ_SW_VFC_VARIANT}
        /// @tparam Callable   A callable type that accepts ExpectedType as parameter.
        /// @tparam ExpectedType    An active alternative type that matches the Callable parameter type.
        ///                         In some template contexts it will be required to write `.template`.
        /// @param  callable       A callable object that accepts the ExpectedType as parameter.
        template<typename ExpectedType, typename Callable>
        void callIfHoldsType(Callable&& callable) && VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// @brief          Returns the index of stored Type.
        /// @details        Returns the zero-based index of the alternative type.
        /// @return         Index.
        /// @dspec{3156}    The SW component "VFC" shall be able to return the zero-based index of the alternative type stored
        ///                 at run-time.
        /// @dsphinx{TVariant - getIndex(), FUNC_SW_VFC_VARIANT_GET_INDEX, closed, REQ_SW_VFC_VARIANT}
        //-------------------------------------------------------------------------
        constexpr auto getIndex() const VFC_NOEXCEPT -> int32_t;

        //-------------------------------------------------------------------------
        /// @brief          returns true if two TVariant objects are identical.
        /// @details        returns true if two TVariant objects are identical, the variants are compared
        ///                 using `isEqual()` which has special semantics for floating point values.
        /// @dspec{3157}    The SW component "vfc" shall return the boolean value "true" if two
        ///                 given pairs are equivalent otherwise it shall return "false".
        /// @dsphinx{TVariant - equality operator: equal to, FUNC_SW_VFC_VARIANT_EQUAL_OPERATOR, closed, REQ_SW_VFC_VARIANT}
        /// @sa TVariant
        /// @tparam VariantTypeList...   Variant's alternative variadic TYPE list.
        /// @param lhs      TVariant instance on left hand side of comparison
        /// @param rhs      TVariant instance on right hand side of comparison
        /// @return         true if the given instances are identical, else return false
        //-------------------------------------------------------------------------
        template<typename... VariantTypeList>
        friend bool operator==(const TVariant<VariantTypeList...>& lhs, const TVariant<VariantTypeList...>& rhs) VFC_NOEXCEPT;

        /// This class is marked friend for the variant to access the getInternal(),
        /// so, the expected doesn's have to rely on QM qualified get() function in
        /// variant, this allows Variant to be qualify for Asil-B, in turn allows
        /// Expected to qualify for Asil-B.
        template<typename ValueType, typename ErrorType>
        // qacpp-2107-R2: Friend Declaration needed for limited, specific access to members.
        friend class vfc::TExpected; // PRQA S 2107 # R2
    private:
        void reset() VFC_NOEXCEPT;

        template <typename Type>
        auto getInternal() & -> Type&;

        using UnionStorageType = internal::UnionObjectStorage<0, TypeList...>;
        UnionStorageType m_storage{};
        int32_t m_index{EmptyVariantIndex::value};
    };

    //-------------------------------------------------------------------------
    /// @brief              Fetches the value present.
    /// @details            Fetches the value in the container for alternative type Type.
    /// @return             Value present for ReturnType.
    /// @dspec{3186}        The SW component "VFC" shall be able to return the value present in the container at run-time,
    ///                     where the ReturnType must be one of the alternative types.
    /// @dsphinx{TVariant - get(), FUNC_SW_VFC_VARIANT_OPS_GET_BY_TYPE, closed, REQ_SW_VFC_VARIANT}
    /// @pre                getIndex() must be equal to IndexOfType<Type>.
    /// @tparam ReturnType  One of the alternative types to get value for.
    /// @tparam Types       Alternative types of the variant.
    /// @param variant      Variant to get() value present on.
    //-------------------------------------------------------------------------
    template< typename ReturnType, typename... Types >
    constexpr ReturnType& get( TVariant<Types...>& variant );

    //-------------------------------------------------------------------------
    /// @brief          Fetches the value present.
    /// @details        Fetches the value in the container for alternative type at index Index.
    /// @return         Value present for return type at zero based index Index.
    /// @dspec{3187}    The SW component "VFC" shall be able to return the value present in the container at run-time,
    ///                 where the Index must be zero-based index of one of the alternative types.
    /// @dsphinx{TVariant - get(), FUNC_SW_VFC_VARIANT_OPS_GET_BY_INDEX, closed, REQ_SW_VFC_VARIANT}
    /// @pre            getIndex() must be equal to IndexOfType<Type>.
    /// @tparam Index   Index of one of the alternative types to get value for.
    /// @tparam Types   Alternative types of the variant.
    /// @param variant  Variant to get() value present on.
    //-------------------------------------------------------------------------
    template< int32_t Index, typename... Types >
    constexpr TypeAtIndex_t<Index, Types...>& get( TVariant<Types...>& variant) ;

    //-------------------------------------------------------------------------
    /// @brief          Checks if the TVariant contains the value of type Type.
    /// @details        Checks if the TVariant contains the value of type Type.
    /// @return         true if getIndex() is equal to index of Type; otherwise return false.
    /// @dspec{3188}    The SW component "VFC" shall be able to check if the TVariant instance contains the
    ///                 value of type Type and if true, it returns the boolean value "true", otherwise
    ///                 shall return the boolean value "false"
    /// @tparam Type    Type must be one of the alternative types of the given variant.
    /// @param variant  Variant to check for the holding type on.
    /// @dsphinx{TVariant - get(), FUNC_SW_VFC_VARIANT_OPS_HOLDS_TYPE, closed, REQ_SW_VFC_VARIANT}
    //-------------------------------------------------------------------------
    template <typename Type, typename... AlternativeTypes>
    bool holdsType(const TVariant<AlternativeTypes...>& variant) VFC_NOEXCEPT;
}
#include "vfc/core/vfc_variant.inl"

#endif //RB_VFC_INCLUDE_VFC_CORE_VFC_VARIANT_HPP
