//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      ProxyMethod.hpp
/// @brief     Interface class for proxy method
/// @copyright Robert Bosch GmbH 2020
/// @author    huy7si
//=============================================================================

#ifndef PROXY_METHOD_HPP_INCLUDED
#define PROXY_METHOD_HPP_INCLUDED

//#include "ara/com/IProxyMethod.hpp"
//#include "ara/com/IProxyMethodFireForget.hpp"
#include "rb/diag/future.hpp"

#include <memory>

// namespace com
// {
// namespace service_deployment
// {
// /** \brief Forward declaration of the ProxyFactory class */
// template<ara::com::NetworkBindingEnum Binding>
// class ProxyFactory;

// /** \brief Forward declaration of the Proxy class. */
// class Proxy;

// } // namespace service_deployment
// } // namespace com



namespace ara
{
namespace com
{
enum class ProfileCheckStatus : std::uint8_t
{
    kOk            = 0, ///< The checks of the sample were successful (including counter check).
    kRepeated      = 1, ///< Sample has a repeated counter.
    kWrongSequence = 2, ///< Sample counter jump was bigger than the allowed delta.
    kError         = 3, ///< Error not related to counters occurred (e.g. wrong crc, wrong length, wrong Data ID).
    kCheckDisabled      ///< No E2E check status available (no E2E protection is configured).
};

/**
 * \brief The SMState represents the state the E2E supervision after the most recent check of the sample(s).
 *
 * \remark
 * @ID{[SWS_CM_90422]}
 */
enum class SMState : uint8_t
{
    kValid,         ///< Communication is functioning properly according to E2E checks, sample(s) can be used.
    kNoData,        ///< No data have been received from the publisher at all.
    kInit,          ///< SMState is initializing. Not enough data to switch state. Sample(s) cannot be used.
    kInvalid,       ///< Too few E2E checks yielded OK or to many yielded ERROR. Sample(s) cannot be used
    kStateMDisabled ///<  No E2E state machine available (no statemachine is configured).
};

using OutputsetEventStatus = struct OutputsetEventStatus {
    uint8_t err_code;
};

template<typename MethodOutput_T, typename... TArgs>
class IProxyMethod
{
public:
    //using SMState = ara::com::e2e::SMState;

    virtual ~IProxyMethod() = default;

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
     * @ID{[SWS_CM_00196]}
     */
    virtual ara::core::Future<MethodOutput_T> operator()(const TArgs... args) = 0;

    /**
     * \brief Get the current state of the E2E State Machine
     *
     * \return State of the E2E State Machine
     *
     * \remark
     * @ID{[SWS_CM_90482]}
     * @ID{[SWS_CM_90483]}
     * @ID{[SWS_CM_90484]}
     */
    virtual SMState GetE2EStateMachineState() const = 0;
};
/**
 * \brief Class for method binding on proxy side, which is also responsible for the lifetime of the underlying objects.
 **/
template<typename MethodOutput_T, typename... TArgs>
class ProxyMethod
{
    /*     // Make the ProxyFactory & Proxy a friend class
        template<NetworkBindingEnum Binding>
        friend class ::com::service_deployment::ProxyFactory;
        friend class ::com::service_deployment::Proxy; */

public:
    /**
     * @brief Make the method's output as type 'Output' available publicly.
     *
     * @remark
     * @ID{[SWS_CM_00196]}
     */
    //using Output = MethodOutput_T;

    /** \brief Default constructor */
    ProxyMethod() = default;

    ProxyMethod(std::unique_ptr<IProxyMethod<MethodOutput_T, TArgs...>> iPtr) : pImpl(std::move(iPtr))
    {
    }

    /**
     * @brief Method call operator.
     *
     * @remark
     * @ID{[SWS_CM_00196]}
     */
    ara::core::Future<MethodOutput_T> operator()(const TArgs... args)
    {
        // return pImpl->operator()(args...);
        return ara::core::Future<MethodOutput_T>();
    }

    SMState GetE2EStateMachineState() const noexcept
    {
        // return pImpl->GetE2EStateMachineState();
        return SMState::kValid;
    }

private:
    std::unique_ptr<IProxyMethod<MethodOutput_T, TArgs...>> pImpl;
};
} // namespace com
} // namespace ara

#endif // PROXY_METHOD_HPP_INCLUDED
