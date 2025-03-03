/// @copyright Copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains the implementation of TExpected
/// @swcomponent vfc
/// @author Dourecannou Saravanacoumar (ETAS-VOS/XPC-Yo1) (dos1yok)

#ifndef RB_VFC_EXPECTED_INL_INCLUDED
#define RB_VFC_EXPECTED_INL_INCLUDED

namespace vfc
{

    template <typename ErrorType>
    inline TUnExpected<ErrorType>::TUnExpected(const ErrorType& error) VFC_NOEXCEPT
    : m_error{error}
    {
    }

    template <typename ErrorType>
    inline ErrorType& TUnExpected<ErrorType>::getError() & VFC_NOEXCEPT
    {
        // qacpp-4024-R1: Providing full access to internal private member is by design and intentional.
        return m_error; // PRQA S 4024 # R1
    }

    template <typename ErrorType>
    inline const ErrorType& TUnExpected<ErrorType>::getError() const& VFC_NOEXCEPT
    {
        return m_error;
    }

    template <typename OtherErrorType>
    inline bool operator==(const TUnExpected<OtherErrorType>& lhs, const TUnExpected<OtherErrorType>& rhs) VFC_NOEXCEPT
    {
        return isEqual(lhs.m_error, rhs.m_error);
    }

    template< typename ErrorType >
    constexpr TUnExpected<remove_cvref_t<ErrorType>> makeUnExpected( ErrorType&& error )
    {
        return TUnExpected<remove_cvref_t<ErrorType>>{vfc::forward<ErrorType>(error)};
    }

    template<typename ValueType, typename ErrorType>
    // qacpp-2628-R4: A templated constructor cannot be defaulted with '=default'.
    template<typename DummyValueType, typename, typename >
    inline TExpected<ValueType, ErrorType>::TExpected() VFC_NOEXCEPT // PRQA S 2628 # R4
    {
    }

    template<typename ValueType, typename ErrorType>
    inline TExpected<ValueType, ErrorType>::TExpected(const ValueType& value) VFC_NOEXCEPT
    : m_storage{value}
    {

    }

    template<typename ValueType, typename ErrorType>
    inline TExpected<ValueType, ErrorType>::TExpected(const TUnExpected<ErrorType>& error) VFC_NOEXCEPT
    : m_storage{error}
    {
    }

    template<typename ValueType, typename ErrorType>
    inline TExpected<ValueType, ErrorType>::TExpected(const TExpected& source) VFC_NOEXCEPT
    : m_storage{source.m_storage}
    {
    }

    template<typename ValueType, typename ErrorType>
    inline TExpected<ValueType, ErrorType>::TExpected(TExpected&& source) VFC_NOEXCEPT
    : m_storage{vfc::move(source.m_storage)}
    {
    }

    template<typename ValueType, typename ErrorType>
    inline TExpected<ValueType, ErrorType>& TExpected<ValueType, ErrorType>::operator=(const ValueType& value) VFC_NOEXCEPT
    {
        m_storage = value;
        return *this;
    }

    template<typename ValueType, typename ErrorType>
    inline TExpected<ValueType, ErrorType>& TExpected<ValueType, ErrorType>::operator=(const TUnExpected<ErrorType>& error) VFC_NOEXCEPT
    {
        m_storage = error;
        return *this;
    }

    template<typename ValueType, typename ErrorType>
    inline TExpected<ValueType, ErrorType>& TExpected<ValueType, ErrorType>::operator=(const TExpected& source) VFC_NOEXCEPT
    {
        if(this == &source)
        {
            return *this;
        }
        m_storage = source.m_storage;
        return *this;
    }

    template<typename ValueType, typename ErrorType>
    inline TExpected<ValueType, ErrorType>& TExpected<ValueType, ErrorType>::operator=(TExpected&& source) VFC_NOEXCEPT
    {
        if(this == &source)
        {
            return *this;
        }
        m_storage = vfc::move(source.m_storage);
        return *this;
    }

    template<typename ValueType, typename ErrorType>
    inline bool TExpected<ValueType, ErrorType>::hasValue() const VFC_NOEXCEPT
    {
        return holdsType<ValueType>(m_storage);
    }

    template<typename ValueType, typename ErrorType>
    inline ValueType& TExpected<ValueType, ErrorType>::getValue() &
    {
        // Because of the nature of this function, it was decided to mark it QM rather than Asil-B
        vfc::attributes::SoftwareQualification::Qm();
        return getValueInternal();
    }

    template<typename ValueType, typename ErrorType>
    inline ValueType& TExpected<ValueType, ErrorType>::getValueInternal() &
    {
        VFC_REQUIRE2(hasValue(), "Value is empty");
        return m_storage.template getInternal<ValueType>();
    }

    template<typename ValueType, typename ErrorType>
    inline ErrorType& TExpected<ValueType, ErrorType>::getError() &
    {
        // Because of the nature of this function, it was decided to mark it QM rather than Asil-B
        vfc::attributes::SoftwareQualification::Qm();
        return getErrorInternal();
    }

    template<typename ValueType, typename ErrorType>
    inline ErrorType& TExpected<ValueType, ErrorType>::getErrorInternal() &
    {
        VFC_REQUIRE2(!hasValue(), "Error is empty");
        return m_storage.template getInternal<vfc::TUnExpected<ErrorType>>().getError();
    }

    template<typename ValueType, typename ErrorType>
    template< typename... Args>
    inline void TExpected<ValueType, ErrorType>::emplace(Args&&... args) VFC_NOEXCEPT
    {
        m_storage.template emplace<ValueType>(vfc::forward<Args>(args)...);
    }

    template<typename ValueType, typename ErrorType>
    template <typename Functor>
    // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
    inline auto TExpected<ValueType, ErrorType>::and_then(Functor&& f) & VFC_NOEXCEPT -> // PRQA S 2023 # R4
                                                remove_cvref_t<decltype(vfc::forward<Functor>(f)(getValueInternal()))>
    {
        using ReturnType = remove_cvref_t<decltype(vfc::forward<Functor>(f)(getValueInternal()))>;
        static_assert(TIsExpectedType<ReturnType>::value, "Return type is not an TExpectedType!");

        if (hasValue())
        {
            return vfc::forward<Functor>(f)(getValueInternal());
        }
        return ReturnType{TUnExpected<ErrorType>{getErrorInternal()}};
    }

    template<typename ValueType, typename ErrorType>
    template <typename Functor>
    // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
    inline auto TExpected<ValueType, ErrorType>::and_then(Functor&& f) && VFC_NOEXCEPT -> // PRQA S 2023 # R4
                                                remove_cvref_t<decltype(vfc::forward<Functor>(f)(vfc::move(getValueInternal())))>
    {
        using ReturnType = remove_cvref_t<decltype(vfc::forward<Functor>(f)(vfc::move(getValueInternal())))>;
        static_assert(TIsExpectedType<ReturnType>::value, "Return type is not an TExpectedType!");

        if (hasValue())
        {
            return vfc::forward<Functor>(f)(vfc::move(getValueInternal()));
        }
        return ReturnType{TUnExpected<ErrorType>{vfc::move(getErrorInternal())}};
    }

    template<typename ValueType, typename ErrorType>
    template <typename Functor>
    // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
    inline auto TExpected<ValueType, ErrorType>::or_else(Functor&& f) & VFC_NOEXCEPT -> // PRQA S 2023 # R4
                                                remove_cvref_t<decltype(vfc::forward<Functor>(f)(getErrorInternal()))>
    {
        using ReturnType = remove_cvref_t<decltype(vfc::forward<Functor>(f)(getErrorInternal()))>;
        static_assert(TIsSameType<ReturnType, TExpected<ValueType, ErrorType>>::value, "ReturnType is not *this type!");

        if (hasValue())
        {
            return *this;
        }
        return vfc::forward<Functor>(f)(getErrorInternal());
    }

    template<typename ValueType, typename ErrorType>
    template <typename Functor>
    // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
    inline auto TExpected<ValueType, ErrorType>::or_else(Functor&& f) && VFC_NOEXCEPT -> // PRQA S 2023 # R4
                                                remove_cvref_t<decltype(vfc::forward<Functor>(f)(vfc::move(getErrorInternal())))>
    {
        using ReturnType = remove_cvref_t<decltype(vfc::forward<Functor>(f)(vfc::move(getErrorInternal())))>;
        static_assert(TIsSameType<ReturnType, TExpected<ValueType, ErrorType>>::value, "ReturnType is not *this type!");

        if (hasValue())
        {
            return vfc::move(*this);
        }
        return vfc::forward<Functor>(f)(vfc::move(getErrorInternal()));
    }

    template<typename OtherValueType, typename OtherErrorType>
    inline bool operator==(const TExpected<OtherValueType, OtherErrorType>& lhs, const TExpected<OtherValueType, OtherErrorType>& rhs) VFC_NOEXCEPT
    {
        return lhs.m_storage == rhs.m_storage;
    }

    template<typename OtherValueType, typename OtherErrorType>
    inline bool operator!=(const TExpected<OtherValueType, OtherErrorType>& lhs, const TExpected<OtherValueType, OtherErrorType>& rhs) VFC_NOEXCEPT
    {
        return !operator==(lhs, rhs);
    }
}
#endif
