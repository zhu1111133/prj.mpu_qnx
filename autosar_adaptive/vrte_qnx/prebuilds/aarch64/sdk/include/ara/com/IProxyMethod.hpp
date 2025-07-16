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
/// @file      IProxyMethod.hpp
/// @brief     Interface class for method proxy binding
/// @copyright Robert Bosch GmbH 2020
/// @author    huy7si
//=============================================================================

#ifndef IPROXY_METHOD_HPP_INCLUDED
#define IPROXY_METHOD_HPP_INCLUDED

#include "ara/com/e2e/e2e_error_domain.h"
#include "ara/com/types.h"
#include "ara/core/future.h"

namespace ara
{
namespace com
{
/**
 * \brief Template interface for method binding on proxy side:
 *          The main purpose is the provision of a clean AUTOSAR conformant interface. Furthermore, it
 *          enables the usage of different implementations on the transport path. It is supposed to be
 *          a pure interface to allow variations in the particular implementation.
 */
template<typename MethodOutput_T, typename... TArgs>
class IProxyMethod
{
protected:
    /** @brief Default constructor. */
    IProxyMethod() = default;

public:
    using SMState = ara::com::e2e::SMState;

    /** @brief Copy constructor not allowed. */
    IProxyMethod(const IProxyMethod&) = delete;

    /** @brief Move constructor not allowed. */
    IProxyMethod(IProxyMethod&&) = delete;

    /** @brief Virtual destructor. */
    virtual ~IProxyMethod() = default;

    /** @brief Copy assignment operator not allowed. */
    IProxyMethod& operator=(const IProxyMethod&) = delete;

    /** @brief Move assignment operator not allowed. */
    IProxyMethod& operator=(IProxyMethod&&) = delete;

    /**
     * @brief Initialization function.
     *
     * Internal callback to prepare the object for usage.
     */
    virtual void init() = 0;

    /**
     * @brief Deinitialization function.
     *
     * Internal callback to prepare the object for destruction.
     */
    virtual void deinit() = 0;

    /**
     * \brief   The () operator is the main interface to the application for method calls. As decribed
     *          in the adaptive AUTOSAR specification, the method call should look like a conventional
     *          method call on application side and shall return an ara::core::Future object wrapping
     *          the dedicated output type.
     * \remark
     * @ID{[SWS_CM_EXT_00196_1]}
     */
    virtual ara::core::Future<MethodOutput_T> operator()(const TArgs... args) = 0;

    /**
     * \brief Get the current state of the E2E State Machine
     *
     * \return State of the E2E State Machine
     *
     * \remark
     * @ID{[SWS_CM_EXT_90482_1]}
     * @ID{[SWS_CM_EXT_90483_1]}
     * @ID{[SWS_CM_EXT_90484_1]}
     */
    virtual SMState GetE2EStateMachineState() const = 0;
};

/**
 * \brief Interface specialization for void input
 */
template<typename MethodOutput_T>
class IProxyMethod<MethodOutput_T, void>
{
protected:
    /** @brief Default constructor. */
    IProxyMethod() = default;

public:
    using SMState = ara::com::e2e::SMState;

    /** @brief Copy constructor not allowed. */
    IProxyMethod(const IProxyMethod&) = delete;

    /** @brief Move constructor not allowed. */
    IProxyMethod(IProxyMethod&&) = delete;

    /** @brief Virtual destructor. */
    virtual ~IProxyMethod() = default;

    /** @brief Copy assignment operator not allowed. */
    IProxyMethod& operator=(const IProxyMethod&) = delete;

    /** @brief Move assignment operator not allowed. */
    IProxyMethod& operator=(IProxyMethod&&) = delete;

    /**
     * @brief Initialization function.
     *
     * Internal callback to prepare the object for usage.
     */
    virtual void init() = 0;

    /**
     * @brief Deinitialization function.
     *
     * Internal callback to prepare the object for destruction.
     */
    virtual void deinit() = 0;

    /**
     * \brief   The () operator is the main interface to the application for method calls. As described
     *          in the adaptive AUTOSAR specification, the method call should look like a conventional
     *          method call on application side and shall return an ara::core::Future object wrapping
     *          the dedicated output type.
     * \remark
     * @ID{[SWS_CM_EXT_00196_1]}
     */
    virtual ara::core::Future<MethodOutput_T> operator()() = 0;

    /**
     * \brief Get the current state of the E2E State Machine
     *
     * \return State of the E2E State Machine
     *
     * \remark
     * @ID{[SWS_CM_EXT_90482_1]}
     * @ID{[SWS_CM_EXT_90483_1]}
     * @ID{[SWS_CM_EXT_90484_1]}
     */
    virtual SMState GetE2EStateMachineState() const = 0;
};

} // namespace com
} // namespace ara

#endif // IPROXY_METHOD_HPP_INCLUDED
