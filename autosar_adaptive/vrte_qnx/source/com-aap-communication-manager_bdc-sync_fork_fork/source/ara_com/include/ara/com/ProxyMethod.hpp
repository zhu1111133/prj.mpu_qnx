//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020-2024 by Robert Bosch GmbH. All rights reserved.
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

#include "ara/com/IProxyMethod.hpp"
#include "ara/com/IProxyMethodFireForget.hpp"

#include <memory>

namespace com
{
namespace service_deployment
{
/** \brief Forward declaration of the ProxyFactory class */
template<ara::com::NetworkBindingEnum Binding>
class ProxyFactory;

/** \brief Forward declaration of the Proxy class. */
class Proxy;

} // namespace service_deployment
} // namespace com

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

    // clang-format off
    //
    // extended rational for the check_friend_declaration rulechecker comments:
    // - there is the Bridge pattern implemented in order to decouple the functionalities from the base ones
    // - proxy factory implements the factory pattern which allows the creation of multiple proxies (of their
    //   different types), and the current class is a specialization of the general Proxy concept, thus it
    //   needs to be able to create different Proxy instances of different types to work with.
    // - proxy, as an object's type, is used as different instances in the proxy factory class, and in order
    //   for the current class to properly operate with the proxies, also the protected methods of the proxy
    //   need to be available in this case.
    // clang-format on
     
    template<NetworkBindingEnum Binding>
    // clang-format off
    // RULECHECKER_comment(2, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of ProxyFactory.", true)
    // clang-format on
    friend class ::com::service_deployment::ProxyFactory;
    // clang-format off
    // RULECHECKER_comment(2, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of Proxy.", true)
    // clang-format on
    friend class ::com::service_deployment::Proxy;

public:
    /** \brief Default constructor */
    ProxyMethodFireForget() = default;

    ProxyMethodFireForget(UniquePtr<IProxyMethodFireForget<TArgs...>> iPtr) : pImpl(std::move(iPtr))
    {
    }

    /* Method call operator */
    void operator()(const TArgs... args)
    {
        pImpl->operator()(args...);
    }

private:
    UniquePtr<IProxyMethodFireForget<TArgs...>> pImpl{};
};

/**
 * \brief Class for method binding on proxy side, which is also responsible for the lifetime of the underlying objects.
 **/
template<typename MethodOutput_T, typename... TArgs>
class ProxyMethod
{
    // Make the ProxyFactory & Proxy a friend class
    template<NetworkBindingEnum Binding>

    // clang-format off
    //
    // extended rational for the check_friend_declaration rulechecker comments:
    // - there is the Bridge pattern implemented in order to decouple the functionalities from the base ones
    // - proxy factory implements the factory pattern which allows the creation of multiple proxies (of their
    //   different types), and the current class is a specialization of the general Proxy concept, thus it
    //   needs to be able to create different Proxy instances of different types to work with.
    // - proxy, as an object's type, is used as different instances in the proxy factory class, and in order
    //   for the current class to properly operate with the proxies, also the protected methods of the proxy
    //   need to be available in this case.
    // clang-format on

    // clang-format off
    // RULECHECKER_comment(2, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of ProxyFactory.", true)
    // clang-format on
    friend class ::com::service_deployment::ProxyFactory;
    // clang-format off
    // RULECHECKER_comment(2, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of Proxy.", true)
    // clang-format on
    friend class ::com::service_deployment::Proxy;

public:
    /**
     * @brief Make the method's output as type 'Output' available publicly.
     *
     * @remark
     * @ID{[SWS_CM_EXT_00196_1]}
     */
    using Output = MethodOutput_T;

    /** \brief Default constructor */
    ProxyMethod() = default;

    ProxyMethod(UniquePtr<IProxyMethod<MethodOutput_T, TArgs...>> iPtr) : pImpl(std::move(iPtr))
    {
    }

    /**
     * @brief Method call operator.
     *
     * @remark
     * @ID{[SWS_CM_EXT_00196_1]}
     */
    ara::core::Future<MethodOutput_T> operator()(const TArgs... args)
    {
        return pImpl->operator()(args...);
    }

    /**
     * \brief Redirection to the method implementation's GetE2EStateMachineState() method, which gets the current state
     * of the E2E State Machine
     *
     * \return State of the E2E State Machine
     */
    ara::com::e2e::SMState GetE2EStateMachineState() const noexcept
    {
        return pImpl->GetE2EStateMachineState();
    }

private:
    UniquePtr<IProxyMethod<MethodOutput_T, TArgs...>> pImpl{};
};
} // namespace com
} // namespace ara

#endif // PROXY_METHOD_HPP_INCLUDED
