/// @copyright Copyright (C) 2020-2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains the implementation of TOptional
/// @swcomponent vfc
/// @author Dourecannou Saravanacoumar (ETAS-VOS/XPC-Yo1) (dos1yok)

#ifndef RB_VFC_OPTIONAL_INL_INCLUDED
#define RB_VFC_OPTIONAL_INL_INCLUDED

template<typename ValueType>
inline vfc::TOptional<ValueType>::TOptional( const TOptional& source ) VFC_NOEXCEPT
        :m_storage{}
        ,m_valid{ source.m_valid }
{
    static_assert(TIsCopyConstructible<ValueType>::value, "ValueType is not copy constructible!");
    // Copy the source option's storage only if its content is valid
    if( m_valid )
    {
        construct( source.unwrapInternal() );
    }
}

template<typename ValueType>
inline vfc::TOptional<ValueType>::TOptional( TOptional&& source )  VFC_NOEXCEPT
        :m_storage{}
        ,m_valid{ source.m_valid }
{
    static_assert(  TIsCopyConstructible<ValueType>::value ||
                    TIsMoveConstructible<ValueType>::value,
                    "ValueType is not move/copy constructible!");
    // Copy the source option's storage only if it's contents are valid
    if( m_valid )
    {
        constructByMove(vfc::move(source.unwrapInternal()));
        source.reset();
    }
}

template<typename ValueType>
inline vfc::TOptional<ValueType>::TOptional( const ValueType& value ) VFC_NOEXCEPT
        :m_storage{}
        ,m_valid{false}
{
    static_assert(TIsCopyConstructible<ValueType>::value, "ValueType is not copyable!");
    construct( value );
}

template<typename ValueType>
inline vfc::TOptional<ValueType>::TOptional::~TOptional() VFC_NOEXCEPT
{
    reset();
}

template<typename ValueType>
inline vfc::TOptional<ValueType>& vfc::TOptional<ValueType>::operator=(TOptional&& source) VFC_NOEXCEPT
{
    static_assert(  TIsMoveAssignable<ValueType>::value ||
                    TIsCopyAssignable<ValueType>::value,
                    "ValueType is not copy or move assignable!");

    if (this == &source)
    {
        return *this;
    }
    if( !source.hasValue() )
    {
        reset();
    }
    else
    {
        if( hasValue() )
        {
            assignByMove(vfc::move(source.unwrapInternal()));
        }
        else
        {
            constructByMove(vfc::move(source.unwrapInternal()));
        }
        /// Although, it is expected that `source` is an r-value instance,
        /// The possible r-value cast on the l-value instances through vfc::move()
        /// would result in possible misuse of the moved l-value instance. As the instance
        /// continues to live and holds the contained instance until its lifetime,
        /// it can be copied and moved multiple times without ever realizing this
        /// pitfall.
        /// Inorder to mitigate the problem, the reset() is called such that the
        /// instance can no longer hold the contained instance to be moved from
        /// more than once.
        /// Although, it results in reset() getting called one more time in destructor,
        /// this run-time penalty was concluded as justified.
        source.reset();
    }
    return *this;
}

template<typename ValueType>
inline vfc::TOptional<ValueType>& vfc::TOptional<ValueType>::operator=( const TOptional& source )& VFC_NOEXCEPT
{
    static_assert(TIsCopyAssignable<ValueType>::value, "ValueType is not copy assignable!");
    if (this == &source)
    {
        return *this;
    }
    if( !source.hasValue() )
    {
        reset();
    }
    else
    {
        if( hasValue() )
        {
            assign( source.unwrapInternal() );
        }
        else
        {
            construct( source.unwrapInternal() );
        }
    }
    return *this;
}

template<typename ValueType>
inline constexpr bool vfc::TOptional<ValueType>::hasValue() const VFC_NOEXCEPT
{
    return m_valid;
}

template<typename ValueType>
inline ValueType& vfc::TOptional<ValueType>::unwrap() &
{
    // Because of the nature of this function, it was decided to mark in QM rather than Asil-B
    vfc::attributes::SoftwareQualification::Qm();
    VFC_REQUIRE2( hasValue(), "Using a TOptional without object." );
    return unwrapInternal();
}

template<typename ValueType>
inline const ValueType& vfc::TOptional<ValueType>::unwrap() const&
{
    // Because of the nature of this function, it was decided to mark in QM rather than Asil-B
    vfc::attributes::SoftwareQualification::Qm();
    VFC_REQUIRE2( hasValue(), "Using a TOptional without object." );
    return unwrapInternal();
}

template<typename ValueType>
inline ValueType&& vfc::TOptional<ValueType>::unwrap() &&
{
    VFC_REQUIRE2( hasValue(), "Using a TOptional without object." );
    return vfc::move(unwrapInternal());
}

template<typename ValueType>
inline const ValueType&& vfc::TOptional<ValueType>::unwrap() const&&
{
    VFC_REQUIRE2( hasValue(), "Using a TOptional without object." );
    return vfc::move(unwrapInternal());
}

template<typename ValueType>
inline void vfc::TOptional<ValueType>::swap( TOptional& source ) VFC_NOEXCEPT
{
    static_assert(TIsMoveConstructible<ValueType>::value &&
                  TIsMoveAssignable<ValueType>::value, "ValueType must be move constructible and move assignable!");
    if (this == &source)
    {
        return;
    }
    if( hasValue() && source.hasValue() )
    {
        vfc::swap( unwrapInternal(), source.unwrapInternal() );
    }
    else if( hasValue() )
    {
        // source.hasValue() == false
        source.construct(vfc::move(unwrapInternal()));
        reset();
    }
    else if( source.hasValue() )
    {
        // hasValue() == false
        construct(vfc::move(source.unwrapInternal()));
        source.reset();
    }
    else // (!hasValue() && !source.hasValue())
    {
        // do nothing
    }
}

template<typename ValueType>
inline void vfc::TOptional<ValueType>::reset() VFC_NOEXCEPT
{
    if( m_valid )
    {
        m_storage.getObj().~ValueType();
    }
    m_valid = false;
}

template<typename ValueType>
template< class... Args >
inline void vfc::TOptional<ValueType>::emplace( Args&&... args ) VFC_NOEXCEPT
{
    reset();
    construct( vfc::forward<Args>(args)... );
}

template<typename ValueType>
template <class Functor>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
auto vfc::TOptional<ValueType>::and_then(Functor&& f) & VFC_NOEXCEPT -> remove_cvref_t<decltype(vfc::forward<Functor>(f)(unwrapInternal()))> // PRQA S 2023 # R4
{
    using ReturnType = remove_cvref_t<decltype(vfc::forward<Functor>(f)(unwrapInternal()))>;
    static_assert(TIsOptionalType<ReturnType>::value == true, "The given functor must return an TOptional instance!");
    using ReturnOptionaValueType = typename TIsOptionalType<ReturnType>::type;
    static_assert(  TIsCopyConstructible<ReturnOptionaValueType>::value ||
                    TIsMoveConstructible<ReturnOptionaValueType>::value,
                    "ReturnOptionaValueType is not copy/move constructible!");
    if (hasValue())
    {
        return vfc::forward<Functor>(f)(unwrapInternal());
    }
    return ReturnType{};
}

template<typename ValueType>
template <class Functor>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
auto vfc::TOptional<ValueType>::and_then(Functor&& f) const& VFC_NOEXCEPT -> remove_cvref_t<decltype(vfc::forward<Functor>(f)(unwrapInternal()))> // PRQA S 2023 # R4
{
    using ReturnType = remove_cvref_t<decltype(vfc::forward<Functor>(f)(unwrapInternal()))>;
    static_assert(TIsOptionalType<ReturnType>::value == true, "The given functor must return an TOptional instance!");
    using ReturnOptionaValueType = typename TIsOptionalType<ReturnType>::type;
    static_assert(  TIsCopyConstructible<ReturnOptionaValueType>::value ||
                    TIsMoveConstructible<ReturnOptionaValueType>::value,
                    "ReturnOptionaValueType is not copy/move constructible!");
    if (hasValue())
    {
        return vfc::forward<Functor>(f)(unwrapInternal());
    }
    return ReturnType{};
}

template<typename ValueType>
template <class Functor>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
auto vfc::TOptional<ValueType>::and_then(Functor&& f)&& VFC_NOEXCEPT -> remove_cvref_t<decltype(vfc::forward<Functor>(f)(internal::declval<ValueType&&>()))> // PRQA S 2023 # R4
{
    using ReturnType = remove_cvref_t<decltype(vfc::forward<Functor>(f)(internal::declval<ValueType&&>()))>;
    static_assert(TIsOptionalType<ReturnType>::value == true, "The given functor must return an TOptional instance!");
    using ReturnOptionaValueType = typename TIsOptionalType<ReturnType>::type;
    static_assert(  TIsCopyConstructible<ReturnOptionaValueType>::value ||
                    TIsMoveConstructible<ReturnOptionaValueType>::value,
                    "ReturnOptionaValueType is not copy/move constructible!");
    if (hasValue()) // OK to call l value hasValue(), guaranteed that R value function will not be implemented.
    {
        return vfc::forward<Functor>(f)(vfc::move(*this).unwrap());
    }
    return ReturnType{};
}

template<typename ValueType>
template <class Functor>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
auto vfc::TOptional<ValueType>::and_then(Functor&& f) const&& VFC_NOEXCEPT -> remove_cvref_t<decltype(vfc::forward<Functor>(f)(internal::declval<const ValueType&&>()))> // PRQA S 2023 # R4
{
    using ReturnType = remove_cvref_t<decltype(vfc::forward<Functor>(f)(internal::declval<const ValueType&&>()))>;
    static_assert(TIsOptionalType<ReturnType>::value == true, "The given functor must return an TOptional instance!");
    using ReturnOptionaValueType = typename TIsOptionalType<ReturnType>::type;
    static_assert(  TIsCopyConstructible<ReturnOptionaValueType>::value ||
                    TIsMoveConstructible<ReturnOptionaValueType>::value,
                    "ReturnOptionaValueType is not copy/move constructible!");
    if (hasValue()) // OK to call l value hasValue(), guaranteed that R value function will not be implemented.
    {
        return vfc::forward<Functor>(f)(vfc::move(*this).unwrap());
    }
    return ReturnType{};
}

template<typename ValueType>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
template <typename Functor>
vfc::TOptional<ValueType> vfc::TOptional<ValueType>::or_else(Functor&& f) const& VFC_NOEXCEPT // PRQA S 2023 # R4
{
    using ReturnType = remove_cvref_t<decltype(vfc::forward<Functor>(f)())>;
    static_assert(vfc::TIsSameType<ReturnType, vfc::TOptional<ValueType>>::value, "The given functor must return a TOptional<ValueType>!");
    static_assert(TIsMoveConstructible<ValueType>::value, "ValueType must be move constructible!");
    static_assert(TIsCopyConstructible<ValueType>::value, "ValueType must be copy constructible!");
    return hasValue() ? *this : vfc::forward<Functor>(f)();
}

template<typename ValueType>
template <typename Functor>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
vfc::TOptional<ValueType> vfc::TOptional<ValueType>::or_else(Functor&& f) && VFC_NOEXCEPT // PRQA S 2023 # R4
{
    using ReturnType = remove_cvref_t<decltype(vfc::forward<Functor>(f)())>;
    static_assert(vfc::TIsSameType<ReturnType, vfc::TOptional<ValueType>>::value, "The given functor must return a TOptional<ValueType>!");
    static_assert(TIsMoveConstructible<ValueType>::value, "ValueType must be move constructible!");
    static_assert(TIsCopyConstructible<ValueType>::value, "ValueType must be copy constructible!");
    return hasValue() ? vfc::move(*this) : vfc::forward<Functor>(f)();
}

template<typename ValueType>
template<typename ConstructionValueType>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
auto vfc::TOptional<ValueType>::constructByMove(ConstructionValueType&& instance) ->  // PRQA S 2023 # R4
                        EnableIfMoveConstructible<vfc::remove_cvref_t<ConstructionValueType>>
{
    construct(vfc::forward<ConstructionValueType>(instance));
}

template<typename ValueType>
template <typename ConstructionValueType>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
auto vfc::TOptional<ValueType>::constructByMove(ConstructionValueType&& instance) ->   // PRQA S 2023 # R4
        vfc::enable_if_t<!vfc::TIsMoveConstructible<vfc::remove_cvref_t<ConstructionValueType>>::value &&
                          vfc::TIsCopyConstructible<vfc::remove_cvref_t<ConstructionValueType>>::value >
{
    construct(instance);
}

template<typename ValueType>
template <class InvocableType>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
void vfc::TOptional<ValueType>::invokeIfHasValue(InvocableType&& invocable) & VFC_NOEXCEPT  // PRQA S 2023 # R4
{
    if (hasValue())
    {
        vfc::forward<InvocableType>(invocable)(unwrapInternal());
    }
}

template<typename ValueType>
template <class InvocableType>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
void vfc::TOptional<ValueType>::invokeIfHasValue(InvocableType&& invocable) const& VFC_NOEXCEPT  // PRQA S 2023 # R4
{
    if (hasValue())
    {
        vfc::forward<InvocableType>(invocable)(unwrapInternal());
    }
}

template<typename ValueType>
template <class InvocableType>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
void vfc::TOptional<ValueType>::invokeIfHasValue(InvocableType&& invocable) && VFC_NOEXCEPT  // PRQA S 2023 # R4
{
    if (hasValue())
    {
        vfc::forward<InvocableType>(invocable)(vfc::move(*this).unwrap());
    }
}

template<typename ValueType>
template <class InvocableType>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
void vfc::TOptional<ValueType>::invokeIfHasValue(InvocableType&& invocable) const&& VFC_NOEXCEPT  // PRQA S 2023 # R4
{
    if (hasValue())
    {
        vfc::forward<InvocableType>(invocable)(vfc::move(*this).unwrap());
    }
}

template<typename ValueType>
template< class... Args >
void vfc::TOptional<ValueType>::construct( Args&&... args ) VFC_NOEXCEPT
{
    vfc::ignoreReturn(new ( &(m_storage.getObj()) ) ValueType { vfc::forward<Args>(args)... }); // PRQA S 3840 # Tool issue, see CDF-890.
    m_valid = true;
}

template<typename ValueType>
template<typename AssignmentValueType>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
auto vfc::TOptional<ValueType>::assignByMove(AssignmentValueType&& instance)  ->   // PRQA S 2023 # R4
            vfc::enable_if_t<vfc::TIsMoveAssignable<vfc::remove_cvref_t<AssignmentValueType>>::value>
{
    assign(vfc::forward<AssignmentValueType>(instance));
}

template<typename ValueType>
template <typename AssignmentValueType>
// qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
auto vfc::TOptional<ValueType>::assignByMove(AssignmentValueType&& instance) ->   // PRQA S 2023 # R4
             vfc::enable_if_t<!vfc::TIsMoveConstructible<vfc::remove_cvref_t<AssignmentValueType>>::value &&
                               vfc::TIsCopyConstructible<vfc::remove_cvref_t<AssignmentValueType>>::value >
{
    assign(instance);
}

template<typename ValueType>
template< typename AssigneeType >
void vfc::TOptional<ValueType>::assign( AssigneeType&& value ) VFC_NOEXCEPT
{
    static_assert(TIsSameType<remove_cvref_t<AssigneeType>, ValueType>::value, "AssigneeType is not same as ValueType");
    m_storage.getObj() = vfc::forward<AssigneeType>(value);
}

template<typename ValueType>
inline ValueType& vfc::TOptional<ValueType>::unwrapInternal() &
{
    return m_storage.getObj();
}

template<typename ValueType>
inline const ValueType& vfc::TOptional<ValueType>::unwrapInternal() const&
{
    return m_storage.getObj();
}

#endif
