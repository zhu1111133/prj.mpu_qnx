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

// #include "ara/com/IProxyMethod.hpp"
// #include "ara/com/IProxyMethodFireForget.hpp"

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
/**
 * \brief Class for fireforget method binding on proxy side, which is also responsible for the lifetime of the
 *underlying objects.
 **/
template<typename... TArgs>
class ProxyMethodFireForget
{
    // Make the ProxyFactory & Proxy a friend class
    // template<NetworkBindingEnum Binding>
    // friend class ::com::service_deployment::ProxyFactory;
    // friend class ::com::service_deployment::Proxy;

public:
    // /** \brief Default constructor */
    // ProxyMethodFireForget() = default;

    // ProxyMethodFireForget(UniquePtr<IProxyMethodFireForget<TArgs...>> iPtr) : pImpl(std::move(iPtr))
    // {
    // }

    /* Method call operator */
    void operator()(const TArgs... args)
    {
        // pImpl->operator()(args...);
    }

private:
    // UniquePtr<IProxyMethodFireForget<TArgs...>> pImpl;
};

/**
 * \brief Class for method binding on proxy side, which is also responsible for the lifetime of the underlying objects.
 **/
// template<typename MethodOutput_T, typename... TArgs>
// class ProxyMethod
// {
//     // Make the ProxyFactory & Proxy a friend class
//     template<NetworkBindingEnum Binding>
//     friend class ::com::service_deployment::ProxyFactory;
//     friend class ::com::service_deployment::Proxy;

// public:
//     /**
//      * @brief Make the method's output as type 'Output' available publicly.
//      *
//      * @remark
//      * @ID{[SWS_CM_00196]}
//      */
//     using Output = MethodOutput_T;

//     /** \brief Default constructor */
//     ProxyMethod() = default;

//     ProxyMethod(UniquePtr<IProxyMethod<MethodOutput_T, TArgs...>> iPtr) : pImpl(std::move(iPtr))
//     {
//     }

//     /**
//      * @brief Method call operator.
//      *
//      * @remark
//      * @ID{[SWS_CM_00196]}
//      */
//     ara::core::Future<MethodOutput_T> operator()(const TArgs... args)
//     {
//         return pImpl->operator()(args...);
//     }

//     ara::com::e2e::SMState GetE2EStateMachineState() const noexcept
//     {
//         return pImpl->GetE2EStateMachineState();
//     }

// private:
//     UniquePtr<IProxyMethod<MethodOutput_T, TArgs...>> pImpl;
// };
} // namespace com
} // namespace ara

#endif // PROXY_METHOD_HPP_INCLUDED
