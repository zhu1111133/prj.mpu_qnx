/// @copyright Copyright (C) 2020-2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains the definitions for TOptional
/// @swcomponent vfc
/// @author Dourecannou Saravanacoumar (ETAS-VOS/XPC-Yo1) (DOS1YOK)

#ifndef RB_VFC_INCLUDE_VFC_CORE_VFC_OPTIONAL_HPP
#define RB_VFC_INCLUDE_VFC_CORE_VFC_OPTIONAL_HPP

#include "vfc/memory/vfc_objectstorage.hpp"
#include "vfc/core/vfc_algorithm.hpp"

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
namespace vfc
{
    namespace internal
    {
        //=============================================================================
        //  addRValueReference<>
        /// Template Metaprogram to add R-value reference to the given Type.
        /// @tparam Type Type to be added with R-value reference.
        template<typename Type>
        using addRValueReference = Type&&;
        /// Converts any type Type to a reference type, making it possible to
        /// use member functions in the operand of the decltype specifier
        /// without the need to go through constructors.
        /// @tparam Type Type to be reference collapsed for.
        template<typename Type>
        auto declval() noexcept -> addRValueReference<Type>;
    }

    //=============================================================================
    /// @class TOptional
    /// @brief  A container holding zero or one value.
    /// @details The TOptional has a similar functionality as `std::optional`,
    /// The class template vfc::TOptional manages an optional contained value,
    /// i.e. a value that may or may not be present. A common use case for optional
    /// is the return value of a function that may fail. As opposed to other
    /// approaches, such as `vfc::pair<T,bool>`, optional handles expensive-to-construct
    /// objects well and is more readable, as the intent is expressed explicitly.
    ///
    /// Any instance of `TOptional<T>` at any given point in time either contains a
    /// value or does not contain a value.
    ///
    /// If a `TOptional<T>` contains a value, the value is guaranteed to be allocated
    /// as part of the optional object footprint, i.e. no dynamic memory allocation
    /// ever takes place
    ///
    /// TOptional can not store a reference, array or void.
    /// @tparam ValueType   The type of the data the optional holds.
    /// @ingroup vfc_group_containers
    template< typename ValueType >
    class TOptional
    {
    public:
        /// Static assertion of the ASIL qualification rating.
        using assertLevel = typename vfc::attributes::SoftwareQualifiedType<ValueType>::Asil_B::type_t;
        static_assert(!TIsLvalueReference<ValueType>::value, "ValueType cannot be a reference type!");
        static_assert(!TIsRvalueReference<ValueType>::value, "ValueType cannot be a reference type!");
        static_assert(!TIsVoid<ValueType>::value, "ValueType cannot be a void type!");
        static_assert(!TIsArray<ValueType>::value, "ValueType cannot be an array type!");
        //---------------------------------------------------------------------
        /// @brief          Default Constructor
        /// @details        Creates an empty TOptional instance.
        /// @dspec{3076}    The SW component "vfc" shall create an empty TOptional instance.
        /// @dsphinx{TOptional - default constructor, FUNC_SW_VFC_OPTIONAL_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_OPTIONAL}
        //---------------------------------------------------------------------
        constexpr TOptional() = default;

        //---------------------------------------------------------------------
        /// @brief          Copy Constructor
        /// @details        Creates a new TOptional instance by copy.
        /// @dspec{3077}    The SW component "vfc" shall create a TOptional by copying contents from a
        ///                 given TOptional.
        /// @dsphinx{TOptional - copy constructor, FUNC_SW_VFC_OPTIONAL_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_OPTIONAL}
        /// @param source    TOptional that serves as the source of the copy
        //---------------------------------------------------------------------
        TOptional( const TOptional& source ) VFC_NOEXCEPT;

        //---------------------------------------------------------------------
        /// @brief          Move Constructor
        /// @details        Creates a new TOptional instance by move.
        /// @dspec{3078}    The SW component "vfc" shall create a TOptional by moving contents from a
        ///                 given TOptional.
        /// @dsphinx{TOptional - move constructor, FUNC_SW_VFC_OPTIONAL_MOVE_CONSTRUCTOR, closed, REQ_SW_VFC_OPTIONAL}
        /// @param source    TOptional that serves as the source of the move
        //---------------------------------------------------------------------
        TOptional( TOptional&& source )  VFC_NOEXCEPT;

        //---------------------------------------------------------------------
        /// @brief          Value Constructor
        /// @details        Creates a new TOptional instance from the value.
        /// @dspec{3079}    The SW component "vfc" shall create a TOptional instance by copying given value
        ///                 in-place.
        /// @dsphinx{TOptional - value constructor, FUNC_SW_VFC_OPTIONAL_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_OPTIONAL}
        /// @param value    ValueType that serves as the source of value
        //---------------------------------------------------------------------
        explicit TOptional( const ValueType& value ) VFC_NOEXCEPT;

        //---------------------------------------------------------------------
        /// @brief          Destructs the instance.
        /// @dspec{3080}    The SW component "vfc" shall reset to an empty state
        /// @dsphinx{TOptional - Destructor, FUNC_SW_VFC_OPTIONAL_DESTRUCTOR, closed, REQ_SW_VFC_OPTIONAL}
        //---------------------------------------------------------------------
        ~TOptional() VFC_NOEXCEPT;

        //---------------------------------------------------------------------
        /// @brief          Move assignment operator.
        /// @details        Assigns a new value with the given TOptional by move.
        /// @dspec{3081}    The SW component "vfc" shall move the value from the
        ///                 given TOptional instance of same ValueType.
        /// @dsphinx{TOptional - move assignment operator, FUNC_SW_VFC_OPTIONAL_MOVE_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_OPTIONAL}
        /// @param source    Data to be moved from
        //---------------------------------------------------------------------
        TOptional& operator=(TOptional&& source) VFC_NOEXCEPT;

        //---------------------------------------------------------------------
        /// @brief          Copy assignment operator.
        /// @details        Assigns a new value with the given TOptional by copy.
        /// @dspec{3082}    The SW component "vfc" shall copy the value from the
        ///                 given TOptional instance of same ValueType.
        /// @dsphinx{TOptional - copy assignment operator, FUNC_SW_VFC_OPTIONAL_COPY_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_OPTIONAL}
        /// @param source    Data to be copied from
        //---------------------------------------------------------------------
        auto operator=( const TOptional& source ) & VFC_NOEXCEPT -> TOptional&;

        /// @brief          Checks if TOptional contains a value
        /// @details        Checks if TOptional contains a value
        /// @return         True if TOptional contains a value, false otherwise.
        /// @dspec{3083}    The SW component "VFC" shall be able to return boolean value "true"
        ///                 if the TOptional contains a value, otherwise the boolean value "false".
        /// @dsphinx{TOptional - hasValue(), FUNC_SW_VFC_OPTIONAL_HAS_VALUE, closed, REQ_SW_VFC_OPTIONAL}
        constexpr bool hasValue() const VFC_NOEXCEPT;

        /// @brief          Fetches the value present.
        /// @details        Fetches the value in the container for non-const l-value ref.
        /// @return         contained value, this value is uninitialized if the precondition is false.
        /// @dspec{3084}    The SW component "VFC" shall be able to return the value present in the container.
        /// @dsphinx{TOptional - unwrap(), FUNC_SW_VFC_OPTIONAL_UNWRAP, closed, REQ_SW_VFC_OPTIONAL, REQ_SW_VFC_SECURITY_TESTS}
        /// @pre            hasValue() must be true.
        auto unwrap() & -> ValueType&;

        /// @brief          Fetches the value present.
        /// @details        Fetches the value in the container for const l-value ref.
        /// @return         contained value, this value is uninitialized if the precondition is false.
        /// @dspecref{3084}
        /// @pre            hasValue() must be true.
        auto unwrap() const& -> const ValueType&;
    private:
        /// @brief          Fetches the value present.
        /// @details        Fetches the value in the container for r-value ref, this function is marked
        ///                 private to avoid possible usage of deleted temporary instance by r-value reference
        ///                 to the contained value.
        /// @return         contained value, this value is uninitialized if the precondition is false.
        /// @dspecref{3084}
        /// @pre            hasValue() must be true.
        auto unwrap()&& -> ValueType&&;
        /// @brief          Fetches the value present.
        /// @details        Fetches the value in the container for const r-value ref, this function is marked
        ///                 private to avoid possible usage of deleted temporary instance by r-value reference
        ///                 to the contained value.
        /// @return         contained value, this value is uninitialized if the precondition is false.
        /// @dspecref{3084}
        /// @pre            hasValue() must be true.
        auto unwrap() const&& -> const ValueType&&;

        /// Helper functions that allow us separate QM certification from Asil-B certification at and_then level.
        auto unwrapInternal() & -> ValueType&;
        /// Helper functions that allow us separate QM certification from Asil-B certification at and_then level.
        auto unwrapInternal() const& -> const ValueType&;
    public:

        /// @brief          Exchanges the contents
        /// @details        Exchanges the contents of given value with its own.
        /// @dspec{3085}    The SW component "VFC" shall be able to swap its content with the given
        ///                 TOptional instance of same ValueType. The `ValueType` be move constructible
        ///                 and move assignable.
        /// @dsphinx{TOptional - swap(), FUNC_SW_VFC_OPTIONAL_SWAP, closed, REQ_SW_VFC_OPTIONAL}
        /// @param          Data to be swapped with.
        void swap( TOptional& source ) VFC_NOEXCEPT;

        /// @brief          Resets the container.
        /// @details        Destroys the value in the container and moves to an empty state.
        /// @dspec{3086}    The SW component "VFC" shall be able to destroy its content and move to an
        ///                 empty state.
        /// @dsphinx{TOptional - reset(), FUNC_SW_VFC_OPTIONAL_RESET, closed, REQ_SW_VFC_OPTIONAL}
        void reset() VFC_NOEXCEPT;

        /// @brief          Constructs the contained ValueType in-place
        /// @details        Constructs the ValueType in-place with the given arguments.
        /// @dspec{3087}    The SW component "VFC" shall be able to construct ValueType in-place
        ///                 for the given instance of TOptional with given parameters.
        /// @dsphinx{TOptional - emplace(), FUNC_SW_VFC_OPTIONAL_EMPLACE, closed, REQ_SW_VFC_OPTIONAL}
        /// @tparam Args    Either ValueType or variadic parameter pack for ValueType constructor.
        /// @param args     A variadic argument pack for ValueType constructor arguments or the ValueType instance.
        template< class... Args >
        void emplace( Args&&... args ) VFC_NOEXCEPT;

        /// @brief          Invokes f with the contained value and returns the result of that invocation;
        ///                 otherwise, returns an empty TOptional.
        /// @details        When non const l-value instance hasValue(), f is invoked with contained value as parameter and
        ///                 returns its result; otherwise, returns an empty TOptional. As the returned instance is a
        ///                 `TOptional<>`, the returnee becomes chainable for subsequent `and_then()`.
        /// @dspec{3088}    The SW component "VFC" shall be able to return optional object built by the Functor f
        ///                 if hasValue() equals to boolean "TRUE", otherwise returns an empty TOptional.
        /// @dsphinx{TOptional - and_then(), FUNC_SW_VFC_OPTIONAL_AND_THEN, closed, REQ_SW_VFC_OPTIONAL}
        /// @tparam Functor A callable type that accepts ValueType as parameter and returns a `TOptional<>`.
        /// @param f        A callable object that accepts the ValueType as parameter and returns a `TOptional<>`.
        /// @return         `TOptional<>` returned from the Functor or an empty `TOptional<>`.
        template< class Functor >
        auto and_then(Functor&& f) & VFC_NOEXCEPT -> remove_cvref_t<decltype(vfc::forward<Functor>(f)(unwrapInternal()))>;

        /// @brief          Invokes f with the contained value and returns the result of that invocation;
        ///                 otherwise, returns an empty TOptional.
        /// @details        When const l-value instance hasValue(), f is invoked with contained value as parameter and
        ///                 returns its result; otherwise, returns an empty TOptional. As the returned instance is a
        ///                 `TOptional<>`, the returnee becomes chainable for subsequent `and_then()`.
        /// @tparam Functor A callable type that accepts ValueType as parameter and returns a `TOptional<>`.
        /// @param f        A callable object that accepts the ValueType as parameter and returns a `TOptional<>`.
        /// @return         `TOptional<>` returned from the Functor or an empty `TOptional<>`.
        /// @dspecref{3088}
        template< class Functor >
        auto and_then(Functor&& f) const& VFC_NOEXCEPT -> remove_cvref_t<decltype(vfc::forward<Functor>(f)(unwrapInternal()))>;

        /// @brief          Invokes f with the contained value and returns the result of that invocation;
        ///                 otherwise, returns an empty TOptional.
        /// @details        When non const r-value instance hasValue(), f is invoked with contained value as a move parameter and
        ///                 returns its result; otherwise, returns an empty TOptional. As the returned instance is a
        ///                 `TOptional<>`, the returnee becomes chainable for subsequent `and_then()`.
        /// @tparam Functor A callable type that accepts ValueType as parameter and returns a `TOptional<>`.
        /// @param f        A callable object that accepts the ValueType as parameter and returns a `TOptional<>`.
        /// @return         `TOptional<>` returned from the Functor or an empty `TOptional<>`.
        /// @dspecref{3088}
        template< class Functor >
        auto and_then(Functor&& f)&& VFC_NOEXCEPT -> remove_cvref_t<decltype(vfc::forward<Functor>(f)(internal::declval<ValueType&&>()))>;

        /// @brief          Invokes f with the contained value and returns the result of that invocation;
        ///                 otherwise, returns an empty TOptional.
        /// @details        When const r-value instance hasValue(), f is invoked with contained value as a move parameter and
        ///                 returns its result; otherwise, returns an empty TOptional. As the returned instance is a
        ///                 `TOptional<>`, the returnee becomes chainable for subsequent `and_then()`.
        /// @tparam Functor A callable type that accepts ValueType as parameter and returns a `TOptional<>`.
        /// @param f        A callable object that accepts the ValueType as parameter and returns a `TOptional<>`.
        /// @return         `TOptional<>` returned from the Functor or an empty `TOptional<>`.
        /// @dspecref{3088}
        template< class Functor >
        auto and_then(Functor&& f) const&& VFC_NOEXCEPT -> remove_cvref_t<decltype(vfc::forward<Functor>(f)(internal::declval<const ValueType&&>()))>;

        /// @brief          Returns *this if it contains a value. Otherwise, returns the result of f.
        /// @details        When const l-value instance hasValue(), return *this; otherwise, returns result of f().
        /// @tparam Functor A callable type that does not take any parameters and returns a `TOptional<ValueType>`.
        /// @param f        A callable object that does not accept any parameters and returns a `TOptional<ValueType>`.
        /// @return         *this or result of f().
        /// @dspec{3089}    The SW component "VFC" shall be able to return *this if hasValue() equals to boolean "TRUE"
        ///                 otherwise, returns the optional object returned by invoking Functor f.
        /// @dsphinx{TOptional - or_else() const, FUNC_SW_VFC_OPTIONAL_OR_ELSE, closed, REQ_SW_VFC_OPTIONAL}
        template <typename Functor>
        TOptional or_else(Functor&& f) const& VFC_NOEXCEPT;

        /// @brief          Returns *this if it contains a value. Otherwise, returns the result of f.
        /// @details        When non const r-value instance hasValue(), return *this; otherwise, returns result of f().
        /// @return         *this or result of f().
        /// @tparam Functor A callable type that does not take any parameters and returns a `TOptional<ValueType>`.
        /// @param f        A callable object that does not accept any parameters and returns a `TOptional<ValueType>`.
        /// @dspecref{3089}
        template <typename Functor>
        TOptional or_else(Functor&& f) && VFC_NOEXCEPT;

        /// @brief          Invokes `invocable` with the contained value;
        /// @details        When an l-value instance hasValue(), `invocable` is invoked with contained value as parameter.
        /// @dspec{4031}    The SW component "VFC" shall invoke the given `invocable` with the contained value
        ///                 if the given `TOptional<>` has value, otherwise `invocable` is ignored.
        /// @dsphinx{TOptional - invokeIfHasValue(), FUNC_SW_VFC_OPTIONAL_INVOKE_IF_HAS_VALUE_L, closed, REQ_SW_VFC_OPTIONAL}
        /// @tparam InvocableType   A callable type that accepts ValueType as parameter.
        /// @param invocable        A callable object that accepts the ValueType as parameter.
        template< typename InvocableType >
        void invokeIfHasValue(InvocableType&& invocable) & VFC_NOEXCEPT;

        /// @brief          Invokes `invocable` with the contained value;
        /// @details        When a const-l-value instance hasValue(), `invocable` is invoked with contained value as parameter.
        /// @dspecref{4031}
        /// @dsphinx{TOptional - invokeIfHasValue() const, FUNC_SW_VFC_OPTIONAL_INVOKE_IF_HAS_VALUE_CONST_L, closed, REQ_SW_VFC_OPTIONAL}
        /// @tparam InvocableType   A callable type that accepts ValueType as parameter.
        /// @param invocable        A callable object that accepts the ValueType as parameter.
        template< typename InvocableType >
        void invokeIfHasValue(InvocableType&& invocable) const& VFC_NOEXCEPT;

        /// @brief          Invokes `invocable` with the contained value;
        /// @details        When a non-const-r-value instance hasValue(), `invocable` is invoked with contained value as parameter.
        /// @dspecref{4031}
        /// @dsphinx{TOptional - invokeIfHasValue() r-value, FUNC_SW_VFC_OPTIONAL_INVOKE_IF_HAS_VALUE_R, closed, REQ_SW_VFC_OPTIONAL}
        /// @tparam InvocableType   A callable type that accepts ValueType as parameter.
        /// @param invocable        A callable object that accepts the ValueType as parameter.
        template< typename InvocableType >
        void invokeIfHasValue(InvocableType&& invocable) && VFC_NOEXCEPT;

        /// @brief          Invokes `invocable` with the contained value;
        /// @details        When a const-r-value instance hasValue(), `invocable` is invoked with contained value as parameter.
        /// @dspecref{4031}
        /// @dsphinx{TOptional - invokeIfHasValue() const&&, FUNC_SW_VFC_OPTIONAL_INVOKE_IF_HAS_VALUE_CONST_R, closed, REQ_SW_VFC_OPTIONAL}
        /// @tparam InvocableType   A callable type that accepts ValueType as parameter.
        /// @param invocable        A callable object that accepts the ValueType as parameter.
        template< typename InvocableType >
        void invokeIfHasValue(InvocableType&& invocable) const&& VFC_NOEXCEPT;
    private:

        /// Helper function to support copy only ValueType.
        /// The below function is only instantiated when ValueType is move constructible.
        template<typename ConstructionValueType>
        auto constructByMove(ConstructionValueType&& instance) -> EnableIfMoveConstructible<vfc::remove_cvref_t<ConstructionValueType>>;
        /// Helper function to support copy only ValueType.
        /// The below function is only instantiated when ValueType is not move constructible but copy constructible.
        template <typename ConstructionValueType>
        auto constructByMove(ConstructionValueType&& instance) -> vfc::enable_if_t<!vfc::TIsMoveConstructible<vfc::remove_cvref_t<ConstructionValueType>>::value &&
                                                                                   vfc::TIsCopyConstructible<vfc::remove_cvref_t<ConstructionValueType>>::value >;
        /// Helper to construct the payload given the constructor arguments.
        template< class... Args >
        void construct( Args&&... args ) VFC_NOEXCEPT;

        /// Helper function to support copy only ValueType.
        /// The below function is only instantiated when ValueType is move assignable.
        template<typename AssignmentValueType>
        auto assignByMove(AssignmentValueType&& instance) ->  vfc::enable_if_t<vfc::TIsMoveAssignable<vfc::remove_cvref_t<AssignmentValueType>>::value>;

        /// Helper function to support copy only ValueType.
        /// The below function is only instantiated when ValueType is not move assignable but copy assignable.
        template <typename AssignmentValueType>
        auto assignByMove(AssignmentValueType&& instance) -> vfc::enable_if_t<!vfc::TIsMoveConstructible<vfc::remove_cvref_t<AssignmentValueType>>::value &&
                                                                               vfc::TIsCopyConstructible<vfc::remove_cvref_t<AssignmentValueType>>::value >;
        /// Helper function to set the value, without touching the valid flag.
        template< typename AssigneeType >
        void assign( AssigneeType&& value ) VFC_NOEXCEPT;

        /// The actual payload. Similar to the TFixedVector we put the storage as first member to get better alignment.
        TObjectStorage<ValueType>   m_storage;

        /// Bool to indicate whether the value is valid. Defaulting to false.
        bool m_valid {false};
    }; // TOptional

    //=============================================================================
    //  TIsOptionalType<>
    /// Template Metaprogram to check if the class is of type TOptional<>
    /// @tparam Type Type to check against for TOptional.
    template<typename Type>
    struct TIsOptionalType : vfc::false_t
    {
    };

    // Specialization for TOptional<> case.
    /// @tparam Type Type is the ValueType of `vfc::TOptional<>`.
    template<typename Type>
    struct TIsOptionalType<vfc::TOptional<Type>> : vfc::true_t
    {
        using type = Type;
    };
} // namespace vfc

#include "vfc/core/vfc_optional.inl"
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif // RB_VFC_INCLUDE_VFC_CORE_VFC_OPTIONAL_HPP
