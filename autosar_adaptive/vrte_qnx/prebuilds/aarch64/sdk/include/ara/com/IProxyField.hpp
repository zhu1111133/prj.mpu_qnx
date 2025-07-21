//==================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// Copyright (c) 2021-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
//==================================================================================================
//
/// @file      IProxyField.hpp
/// @brief     Interface class for proxy fields
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================

#ifndef ARA_COM_IPROXY_FIELD_HPP
#define ARA_COM_IPROXY_FIELD_HPP

#include "IProxyEvent.hpp"
#include "ara/core/promise.h"

namespace ara
{
namespace com
{
/** \brief Forward declaration to make ProxyField a friend class of this interface. */
template<typename FieldType_T, bool HasGetter, bool HasSetter, bool HasNotifier>
class ProxyField;

/**
 * \brief Template interface for all proxy-side fields used in ara::com.
 *
 * This class is used as an interface for proxy fields used in ara::com.
 * It provides all public interfaces as defined by AR.
 *
 * \remark The interface IProxyField is an extension of IProxyEvent, as it provides all of the
 * methods from IProxyEvent plus additional methods.
 */
template<typename FieldType_T>
class IProxyField : public IProxyEvent<FieldType_T>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using FieldType   = FieldType_T;
    using IProxyEvent = ara::com::IProxyEvent<FieldType>;
    using typename IProxyEvent::ComErrc;
    using typename IProxyEvent::SamplePointer;
    using typename IProxyEvent::SMState;
    using typename IProxyEvent::SubscriptionState;

    /**
     * \brief Method to get the value of a field.
     *
     * In case there is no getter method, the error
     * ComErrc::kServiceNotAvailable will be returned.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00112_1]}
     */
    virtual ara::core::Future<FieldType> Get() = 0;

    /**
     * \brief Method to set the value of a field.
     *
     * \param value The new value to be set.
     *
     * In case there is no setter method, the error
     * ComErrc::kServiceNotAvailable will be returned.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00113_1]}
     */
    virtual ara::core::Future<FieldType> Set(const FieldType& value) = 0;
};

} // namespace com
} // namespace ara

#endif // ARA_COM_IPROXY_FIELD_HPP
