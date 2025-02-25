/// @copyright Copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains the definitions for TExpected
/// @swcomponent vfc
/// @author Dourecannou Saravanacoumar (ETAS-VOS/XPC-Yo1) (DOS1YOK)

#ifndef RB_VFC_INCLUDE_VFC_CORE_VFC_EXPECTED_HPP
#define RB_VFC_INCLUDE_VFC_CORE_VFC_EXPECTED_HPP
#include "vfc/core/vfc_variant.hpp"

namespace vfc
{
    //=========================================================================
    /// @class TUnExpected
    /// @brief storage for ErrorType
    /// @details The class template `vfc::TUnExpected` is a storage for the ErrorType
    ///
    /// This class is introduced to disambiguate ValueType and ErrorType being same in
    /// the `vfc::TExpected` class. By wrapping the ErrorType into the `vfc::UnExpected`
    /// `vfc::TExpected` can accept the ValueType for the parameterized constructor and
    /// the ErrorType through this `vfc::TUnExpected<ErrorType>` without mistaking one
    /// for another.
    ///
    /// The stored value is allocated directly within the storage occupied by the TUnExpected object.
    /// No dynamic memory allocation takes place. TUnExpected expects that the ErrorType must
    /// be copy constructible at present.
    ///
    /// @tparam ErrorType    Error type to be stored in TUnExpected.
    //=========================================================================
    template <typename ErrorType>
    class TUnExpected
    {
    public:
        //---------------------------------------------------------------------
        /// @brief          Parameterized Constructor
        /// @details        Constructs a `TUnExpected` holding the copy-initialized value of ErrorType.
        /// @dspec{3180}    The SW component "vfc" shall create a TUnExpected instance by copying given error
        ///                 value in-place.
        /// @dsphinx{TUnExpected - parameterized constructor, FUNC_SW_VFC_UNEXPECTED_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_EXPECTED}
        /// @param error    ErrorType that serves as the source of error value.
        //---------------------------------------------------------------------
        explicit TUnExpected(const ErrorType& error) VFC_NOEXCEPT;
        //---------------------------------------------------------------------
        /// @brief          Destructs the instance.
        /// @dspec{3181}    The SW component "vfc" shall destruct the ErrorType class member.
        /// @dsphinx{TUnExpected - Destructor, FUNC_SW_VFC_UNEXPECTED_DESTRUCTOR, closed, REQ_SW_VFC_EXPECTED}
        //---------------------------------------------------------------------
        ~TUnExpected() VFC_NOEXCEPT = default;
        //-------------------------------------------------------------------------
        /// @brief          Fetches the error value.
        /// @details        Fetches the ErrorType error value in the container.
        /// @return         Error value.
        /// @dspec{3182}    The SW component "VFC" shall be able to return the ErrorType error value by reference
        ///                 present in the container at run-time.
        /// @dsphinx{TUnExpected - getError(), FUNC_SW_VFC_UNEXPECTED_GET_ERROR, closed, REQ_SW_VFC_EXPECTED}
        //-------------------------------------------------------------------------
        ErrorType& getError() & VFC_NOEXCEPT;
        //-------------------------------------------------------------------------
        /// @brief          Fetches the error value.
        /// @details        Fetches the ErrorType error value in the container as const.
        /// @return         Error value const&.
        /// @dspecref{3182}
        //-------------------------------------------------------------------------
        const ErrorType& getError() const& VFC_NOEXCEPT;
        //-------------------------------------------------------------------------
        /// returns true if two TUnExpected objects are identical.
        /// @dspec{3183}     The SW component "vfc" shall return the boolean value "true" if two
        ///                  given pairs are equivalent otherwise it shall return "false".
        /// @dsphinx{TUnExpected - equality operator: equal to, FUNC_SW_VFC_UNEXPECTED_EQUAL_OPERATOR, closed, REQ_SW_VFC_EXPECTED}
        /// @sa TExpected
        /// @tparam OtherErrorType   Error value type of TUnExpected.
        /// @param lhs        TUnExpected instance on left hand side of comparison
        /// @param rhs        TUnExpected instance on right hand side of comparison
        /// @return true if the given instances are identical, else return false
        //-------------------------------------------------------------------------
        template<typename OtherErrorType>
        friend bool operator==(const TUnExpected<OtherErrorType>& lhs, const TUnExpected<OtherErrorType>& rhs) VFC_NOEXCEPT;
    private:
        ErrorType m_error;
    };

    //=============================================================================
    //  TIsUnExpectedType<>
    /// Template Metaprogram to check whether the Type is of TUnExpected<> type.
    /// @tparam  Type class to check against for TUnExpected<> type.
    template<typename Type>
    struct TIsUnExpectedType : vfc::false_t {};

    /// Specialization for Type `TUnExpected<>`.
    template<typename Type>
    struct TIsUnExpectedType<TUnExpected<Type>> : vfc::true_t {};

    //=========================================================================
    /// @class TExpected
    /// @brief
    /// @details The class template `vfc::TExpected` provides a way to store either of two values.
    /// An object of `vfc::TExpected` at any given time either holds an expected value of type ValueType,
    /// or an unexpected value of type ErrorType. `vfc::TExpected` is never valueless.
    ///
    /// The stored value is allocated directly within the storage occupied by the expected object.
    /// No dynamic memory allocation takes place.
    ///
    /// A program is ill-formed if it instantiates an expected with ValueType or ErrorType a reference type,
    /// additionally, the ValueType can not be a specialization of `vfc::TUnExpected`.
    /// @tparam ValueType    Value type to be stored in TExpected.
    /// @tparam ErrorType    Error type to be stored in TExpected.
    //=========================================================================
    template<typename ValueType, typename ErrorType>
    class TExpected
    {
        static_assert(TIsUnExpectedType<ValueType>::value == false, "ValueType cannot be TUnExpected<> type!");
        static_assert(vfc::internal::TAreAnyReferenceTypes<ValueType, ErrorType>::value == false,
                                                        "ValueType or ErrorType cannot be a reference type!");
    public:
        /// Static assertion of the ASIL qualification rating.
        using assertLevel = typename vfc::attributes::SoftwareQualifiedType<ValueType>::Asil_B::type_t;
        //---------------------------------------------------------------------
        /// @brief          Default Constructor
        /// @details        Creates a TExpected instance with ValueType.
        /// @dspec{3164}    The SW component "vfc" shall create a TExpected holding the default-initialized
        ///                 value of the ValueType. This overload participates in overload resolution only
        ///                 if EnableIfDefaultConstructible<FirstType> is true.
        /// @dsphinx{TExpected - default constructor, FUNC_SW_VFC_EXPECTED_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_EXPECTED}
        //---------------------------------------------------------------------
        // qacpp-2628-R4: A templated constructor cannot be defaulted with '=default'.
        template<typename DummyValueType = ValueType, /// C++11 doesnt support class template SFINAE
                typename = enable_if_t < TIsSameType<DummyValueType, ValueType> ::value, bool >,
                typename = EnableIfDefaultConstructible<DummyValueType, bool> >
        TExpected() VFC_NOEXCEPT; // PRQA S 2628 # R4

        //---------------------------------------------------------------------
        /// @brief          Destructs the instance.
        /// @dspec{3165}    The SW component "vfc" shall reset TExpected to an empty state
        /// @dsphinx{TExpected - Destructor, FUNC_SW_VFC_EXPECTED_DESTRUCTOR, closed, REQ_SW_VFC_EXPECTED}
        //---------------------------------------------------------------------
        ~TExpected() VFC_NOEXCEPT = default;

        //---------------------------------------------------------------------
        /// @brief          Value Constructor
        /// @details        Constructs a TExpected holding the given ValueType value.
        /// @dspec{3166}    The SW component "vfc" shall create a TExpected instance by copying given value
        ///                 in-place.
        /// @dsphinx{TExpected - value constructor, FUNC_SW_VFC_EXPECTED_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_EXPECTED}
        /// @param value    ValueType that serves as the source of value
        //---------------------------------------------------------------------
        explicit TExpected(const ValueType& value) VFC_NOEXCEPT;

        //---------------------------------------------------------------------
        /// @brief          Error Constructor
        /// @details        Constructs an expected holding the copy-initialized value of given TUnExpected<ErrorType>.
        ///                 In order to disambiguate between ValueType and ErrorType when being same, ErrorType is made to
        ///                 wrap around TUnExpected.
        /// @dspec{3167}    The SW component "vfc" shall create a TExpected instance by copying given error TUnExpected<ErrorType>
        ///                 in-place.
        /// @dsphinx{TExpected - value constructor, FUNC_SW_VFC_EXPECTED_PARAMETRIZED_ERROR_CONSTRUCTOR, closed, REQ_SW_VFC_EXPECTED}
        /// @param error    TUnExpected<ErrorType> that serves as the source of the error.
        //---------------------------------------------------------------------
        explicit TExpected(const TUnExpected<ErrorType>& error) VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// Copy Constructor
        /// @dspec{3168}    The SW component "vfc" shall create a TExpected instance by copying contents of a
        ///                 given TExpected.
        /// @dsphinx{TExpected - copy constructor, FUNC_SW_VFC_EXPECTED_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_EXPECTED}
        /// @param source    TExpected that serves as the source of the copy
        //-------------------------------------------------------------------------
        TExpected(const TExpected& source) VFC_NOEXCEPT ;

        //-------------------------------------------------------------------------
        /// Move Constructor
        /// @dspec{3169}    The SW component "vfc" shall create a TExpected instance by moving contents of a
        ///                 given TExpected.
        /// @dsphinx{TExpected - move constructor, FUNC_SW_VFC_EXPECTED_MOVE_CONSTRUCTOR, closed, REQ_SW_VFC_EXPECTED}
        /// @param source    TExpected that serves as the source of the move
        //-------------------------------------------------------------------------
        TExpected(TExpected&& source) VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// Value Assignment Operator
        /// @dspec{3170}    The SW component "vfc" shall copy contents of a given ValueType.
        /// @dsphinx{TExpected - value assignment operator, FUNC_SW_VFC_EXPECTED_VALUE_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_EXPECTED}
        /// @param value    ValueType that serves as the source of the assignment
        //-------------------------------------------------------------------------
        TExpected& operator=(const ValueType& value) VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// Error Assignment Operator
        /// @dspec{3171}    The SW component "vfc" shall copy contents of a given TUnExpected.
        /// @dsphinx{TExpected - value assignment operator, FUNC_SW_VFC_EXPECTED_UNEXPECTED_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_EXPECTED}
        /// @param error    TUnExpected<ErrorType> that serves as the source of the assignment
        //-------------------------------------------------------------------------
        TExpected& operator=(const TUnExpected<ErrorType>& error) VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// Copy Assignment Operator
        /// @dspec{3172}     The SW component "vfc" shall copy assign the contents of a given TExpected.
        /// @dsphinx{TExpected - copy assignment operator, FUNC_SW_VFC_EXPECTED_COPY_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_EXPECTED}
        /// @param source    TExpected that serves as the source of the assignment
        //-------------------------------------------------------------------------
        TExpected& operator=(const TExpected& source) VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// Move Assignment Operator
        /// @dspec{3173}     The SW component "vfc" shall move contents of a given TExpected.
        /// @dsphinx{TExpected - move assignment operator, FUNC_SW_VFC_EXPECTED_MOVE_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_EXPECTED}
        /// @param source  TExpected that serves as the source of the move assignment
        //-------------------------------------------------------------------------
        TExpected& operator=(TExpected&& source) VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// @brief          Checks for value presence.
        /// @details        Checks if the value present by copy/move/assign.
        /// @return         True if the container has value, false otherwise.
        /// @dspec{3174}    The SW component "VFC" shall be able to check if
        ///                 the TExpected instance has a value and return the
        ///                 boolean value "true", otherwise shall return the
        ///                 boolean value "false" to indicate the instance has
        ///                 a error value.
        /// @dsphinx{TExpected - hasValue(), FUNC_SW_VFC_EXPECTED_HAS_VALUE, closed, REQ_SW_VFC_EXPECTED}
        //-------------------------------------------------------------------------
        bool hasValue() const VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// @brief          Fetches the value present.
        /// @details        Fetches the value present in the container for ValueType.
        /// @return         ValueType value.
        /// @dspec{3175}    The SW component "VFC" shall be able to return the value present in the container at run-time.
        /// @dsphinx{TExpected - getValue(), FUNC_SW_VFC_EXPECTED_GET_VALUE, closed, REQ_SW_VFC_EXPECTED, REQ_SW_VFC_SECURITY_TESTS}
        /// @pre            hasValue() must be equal to boolean "true".
        //-------------------------------------------------------------------------
        ValueType& getValue() &;

        //-------------------------------------------------------------------------
        /// @brief          Fetches the error value present.
        /// @details        Fetches the error value in the container for ErrorType.
        /// @return         ErrorType error value.
        /// @dspec{3176}    The SW component "VFC" shall be able to return the value present in the container at run-time.
        /// @dsphinx{TExpected - getError(), FUNC_SW_VFC_EXPECTED_GET_ERROR, closed, REQ_SW_VFC_EXPECTED, REQ_SW_VFC_SECURITY_TESTS}
        /// @pre            hasValue() must be equal to boolean "false".
        //-------------------------------------------------------------------------
        ErrorType& getError() &;

    private:

        /// Helper function for getValue() to allow us separate QM certification from Asil-B certification at and_then level.
        ValueType& getValueInternal() &;

        /// Helper function for getError() to allow us separate QM certification from Asil-B certification at and_then level.
        ErrorType& getErrorInternal() &;

    public:
        //-------------------------------------------------------------------------
        /// @brief          Constructs the ValueType in-place
        /// @details        Constructs the ValueType in-place with the given arguments,
        ///                 the ErrorType cannot be emplace()-ed in `vfc::TExpected`.
        /// @dspec{3177}    The SW component "VFC" shall be able to construct ValueType in-place
        ///                 for the given TExpected with the given parameters.
        /// @dsphinx{TExpected - emplace(), FUNC_SW_VFC_EXPECTED_EMPLACE, closed, REQ_SW_VFC_EXPECTED}
        /// @tparam Args    variadic template parameters for ValueType constructor
        /// @param args     variadic parameter pack for ValueType constructor..
        //-------------------------------------------------------------------------
        template< typename... Args>
        void emplace(Args&&... args) VFC_NOEXCEPT;

        /// @brief          Invokes f with the contained value and returns the result of that invocation;
        ///                 otherwise, returns a `TExpected` with the error value contained.
        /// @details        When non const l-value instance hasValue(), f is invoked with contained value as parameter and
        ///                 returns its result; otherwise, returns `TExpected` with error value. As the returned instance is a
        ///                 `TExpected<>`, the returnee becomes chainable for subsequent `and_then()`.
        /// @dspec{3191}    The SW component "VFC" shall be able to return expected object built by the Functor f invoked with
        ///                 the contained value if hasValue() equals to boolean "true", otherwise returns `TExpected` with
        ///                 contained error value.
        /// @dsphinx{TExpected - and_then(), FUNC_SW_VFC_EXPECTED_AND_THEN, closed, REQ_SW_VFC_EXPECTED}
        /// @tparam Functor A callable type that accepts ValueType as parameter and returns a `TExpected<>`.
        /// @param f        A callable object that accepts the ValueType as parameter and returns a `TExpected<>`.
        /// @return         `TExpected<>` returned from the Functor or a `TExpected` with the error value contained.
        template <typename Functor>
        auto and_then(Functor&& f) & VFC_NOEXCEPT -> remove_cvref_t<decltype(vfc::forward<Functor>(f)(getValueInternal()))>;

        /// @brief          Invokes f with the contained value and returns the result of that invocation;
        ///                 otherwise, returns a `TExpected` with the error value contained.
        /// @details        When r-value instance hasValue(), f is invoked with contained value as parameter and
        ///                 returns its result; otherwise, returns `TExpected` with error value. As the returned instance is a
        ///                 `TExpected<>`, the returnee becomes chainable for subsequent `and_then()`.
        /// @dspecref{3191}
        /// @tparam Functor A callable type that accepts ValueType as parameter and returns a `TExpected<>`.
        /// @param f        A callable object that accepts the ValueType as parameter and returns a `TExpected<>`.
        /// @return         `TExpected<>` returned from the Functor or a `TExpected` with the error value contained.
        template <typename Functor>
        auto and_then(Functor&& f) && VFC_NOEXCEPT -> remove_cvref_t<decltype(vfc::forward<Functor>(f)(vfc::move(getValueInternal())))>;

        /// @brief          Returns *this if it contains a value. Otherwise, returns the invoked result of f(getError()).
        /// @details        When non-const l-value instance hasValue(), return a TExpected made from given
        ///                 given TExpeced ; otherwise, returns the invoked result of f with error value contained.
        /// @tparam Functor A callable type that takes error value parameter and returns a `TExpected`.
        /// @param f        A callable object that takes error value parameter and returns a `TExpected`.
        /// @return         TExpected made from given TExpeced or result of f(getError()).
        /// @dspec{3192}    The SW component "VFC" shall be able to return a TExpected made from the given TExpected
        ///                 if hasValue() equals to boolean "true" ; otherwise, returns the TExpected object returned
        ///                 by invoking Functor f with error value contained.
        /// @dsphinx{TExpected - or_else(), FUNC_SW_VFC_EXPECTED_OR_ELSE, closed, REQ_SW_VFC_EXPECTED}
        template <typename Functor>
        auto or_else(Functor&& f) & VFC_NOEXCEPT -> remove_cvref_t<decltype(vfc::forward<Functor>(f)(getErrorInternal()))>;

        /// @brief          Returns *this if it contains a value. Otherwise, returns the invoked result of f(getError()).
        /// @details        When non-const l-value instance hasValue(), return a TExpected made from given
        ///                 given TExpeced ; otherwise, returns the invoked result of f with error value contained.
        /// @tparam Functor A callable type that takes error value parameter and returns a `TExpected`.
        /// @param f        A callable object that takes error value parameter and returns a `TExpected`.
        /// @return         TExpected made from given TExpeced or result of f(getError()).
        /// @dspecref{3192}
        template <typename Functor>
        auto or_else(Functor&& f) && VFC_NOEXCEPT -> remove_cvref_t<decltype(vfc::forward<Functor>(f)(vfc::move(getErrorInternal())))>;
        //-------------------------------------------------------------------------
        /// returns true if two TExpected objects are identical.
        /// @dspec{3178}    The SW component "vfc" shall return the boolean value "true" if two given
        ///                 TExpected instances are identical, otherwise it shall return
        ///                 boolean value "false".
        /// @dsphinx{TExpected - equality operator: equal to, FUNC_SW_VFC_EXPECTED_EQUAL_OPERATOR, closed, REQ_SW_VFC_EXPECTED}
        /// @sa TExpected
        /// @tparam OtherValueType   Value type of TExpected.
        /// @tparam OtherErrorType   Error type of TExpected.
        /// @param lhs      TExpected instance on left hand side of comparison
        /// @param rhs      TExpected instance on right hand side of comparison
        /// @return         true if the given instances are identical, else return false
        //-------------------------------------------------------------------------
        template<typename OtherValueType, typename OtherErrorType>
        friend bool operator==(const TExpected<OtherValueType, OtherErrorType>& lhs, const TExpected<OtherValueType, OtherErrorType>& rhs) VFC_NOEXCEPT;

        //-------------------------------------------------------------------------
        /// returns true if two TExpected objects are not identical.
        /// @dspec{3179}    The SW component "vfc" shall return the boolean value "true" if two given
        ///                 TExpected instances are not identical, otherwise it shall return "false".
        /// @dsphinx{TExpected - equality operator: not equal to, FUNC_SW_VFC_EXPECTED_NOT_EQUAL_OPERATOR, closed, REQ_SW_VFC_EXPECTED}
        /// @sa TExpected
        /// @tparam OtherValueType   Value type of TExpected.
        /// @tparam OtherErrorType   Error type of TExpected.
        /// @param lhs      TExpected instance on left hand side of comparison
        /// @param rhs      TExpected instance on right hand side of comparison
        /// @return         true if the given instances are not identical, else return false
        //-------------------------------------------------------------------------
        template<typename OtherValueType, typename OtherErrorType>
        friend bool operator!=(const TExpected<OtherValueType, OtherErrorType>& lhs, const TExpected<OtherValueType, OtherErrorType>& rhs) VFC_NOEXCEPT;
    private:
        TVariant<ValueType, TUnExpected<ErrorType>> m_storage{};
    };

    //-------------------------------------------------------------------------
    /// @brief          Creates a `TUnExpected<>` from the given ErrorType `error`.
    /// @details        Constructs a `TUnExpected` holding the copy-initialized value of ErrorType.
    /// @dspec{4042}    The SW component "vfc" shall create a TUnExpected instance with the given error
    ///                 value.
    /// @dsphinx{TUnExpected - makeUnExpected(), FUNC_SW_VFC_EXPECTED_MAKE_UNEXPECTED, closed, REQ_SW_VFC_EXPECTED}
    /// @param error    ErrorType that serves as the source for the TUnExpected parameterized constructor.
    /// @tparam ErrorType   Perfect forwarded error type.
    //-------------------------------------------------------------------------
    template< typename ErrorType >
    constexpr TUnExpected<remove_cvref_t<ErrorType>> makeUnExpected( ErrorType&& error );

    //=============================================================================
    //  TIsExpectedType<>
    /// Template Metaprogram to check if the class is of type TExpected<>
    /// @tparam Type Type to check against for TExpected.
    template<typename Type>
    struct TIsExpectedType : vfc::false_t
    {
    };

    // Specialization for TExpected<> case.
    template<typename ValueType, typename ErrorType>
    struct TIsExpectedType<vfc::TExpected<ValueType, ErrorType>> : vfc::true_t
    {
    };
}
#include "vfc/core/vfc_expected.inl"
#endif //RB_VFC_INCLUDE_VFC_CORE_VFC_EXPECTED_HPP
