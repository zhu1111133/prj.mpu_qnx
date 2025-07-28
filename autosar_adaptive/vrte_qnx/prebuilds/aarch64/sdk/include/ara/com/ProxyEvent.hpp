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
/// @file      ProxyEvent.hpp
/// @brief     Front end class for proxy events
/// @copyright Robert Bosch GmbH 2020
/// @author    crg2fe
//=============================================================================

#ifndef ARA_COM_PROXY_EVENT_HPP
#define ARA_COM_PROXY_EVENT_HPP

#include "ara/com/IProxyEvent.hpp"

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
 * \brief Front end class for IProxyEvent.
 *
 * The bridge pattern is used to enable access to event methods without a pointer
 * derefence, as required per AR API specification.
 */
template<typename SampleType_T>
class ProxyEvent
{
    // Make the ProxyFactory & Proxy a friend class
    template<NetworkBindingEnum Binding>

    //
    // extended rational for the check_friend_declaration rulechecker comments:
    // - there is the Bridge pattern implemented in order to decouple the functionalities from the base ones
    // - proxy factory implements the factory pattern which allows the creation of multiple proxies (of their
    //   different types), and the current class is a specialization of the general Proxy concept, thus it
    //   needs to be able to create different Proxy instances of different types to work with.
    // - proxy, as an object's type, is used as different instances in the proxy factory class, and in order
    //   for the current class to properly operate with the proxies, also the protected methods of the proxy
    //   need to be available in this case.

    // RULECHECKER_comment(1, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of ProxyFactory.", true)
    friend class ::com::service_deployment::ProxyFactory;
    // RULECHECKER_comment(1, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of Proxy.", true)
    friend class ::com::service_deployment::Proxy;

public:
    using SampleType     = SampleType_T;
    using IProxyEventPtr = UniquePtr<IProxyEvent<SampleType>>;
    using SamplePointer  = SamplePtr<const SampleType>;

    /** \brief Default constructor */
    ProxyEvent() = default;

    /** \brief Constructor for taking over concrete implementation of IProxyEvent */
    ProxyEvent(IProxyEventPtr&& f_proxyPtr) : pImpl(std::move(f_proxyPtr))
    {
    }

    /**
     * \brief Redirection to the event implementation's Subscribe() method, which starts the subscription to the event.
     *
     * \param maxSampleCount The maximum no. of samples that can be allocated
     *   at a point in time
     */
    ara::core::Result<void> Subscribe(std::size_t maxSampleCount)
    {
        return pImpl->Subscribe(maxSampleCount);
    }

    /**
     * \brief Redirection to the event implementation's Unsubscribe() method, which unsubscribes from the event.
     */
    void Unsubscribe()
    {
        pImpl->Unsubscribe();
    }

    /**
     * \brief Redirection to the event implementation's GetSubscriptionState() method, which queries the current
     * subscription state.
     *
     * \return Current state of the subscription.
     */
    ara::com::SubscriptionState GetSubscriptionState() const
    {
        return pImpl->GetSubscriptionState();
    }

    /**
     * \brief Redirection to the event implementation's SetReceiveHandler() method, which registers a receive handler
     * for the event.
     */
    ara::core::Result<void> SetReceiveHandler(ara::com::EventReceiveHandler handler)
    {
        return pImpl->SetReceiveHandler(handler);
    }

    /**
     * \brief Redirection to the event implementation's UnsetReceiveHandler() method, which removes the handler set by
     * SetReceiveHandler().
     */
    ara::core::Result<void> UnsetReceiveHandler()
    {
        return pImpl->UnsetReceiveHandler();
    }

    /**
     * \brief Redirection to the event implementation's GetNewSamples() method, which gets new data from the
     * Communication Management buffers and provides it in callbacks to the given callable f.
     *
     * \param f
     * \parblock
     * Callback, which shall be called with new sample.
     *
     * This callable has to fulfill the signature
     * void(ara::com::SamplePtr<SampleType const>)
     * \endparblock
     *
     * \param maxNumberOfSamples
     * \parblock
     * Upper bound of samples to be fetched from middleware buffers.
     * Default value means "no restriction", i.e. all newly arrived samples
     * are fetched as long as there are free sample slots.
     * \endparblock
     *
     * \return Result, which contains the number of samples,
     * which have been fetched and presented to user via calls to f or an
     * ErrorCode in case of error (e.g. max samples exceeded)
     */
    template<typename F>
    ara::core::Result<std::size_t> GetNewSamples(F&& f,
                                                 std::size_t maxNumberOfSamples = std::numeric_limits<std::size_t>::max())
    {
        return pImpl->GetNewSamples(std::forward<F&&>(f), maxNumberOfSamples);
    }

    /**
     * \brief Redirection to the event implementation's SetSubscriptionStateChangeHandler() method, which registers a
     * subscription state handler.
     */
    ara::core::Result<void> SetSubscriptionStateChangeHandler(ara::com::SubscriptionStateChangeHandler handler)
    {
        return pImpl->SetSubscriptionStateChangeHandler(handler);
    }

    /**
     * \brief Redirection to the event implementation's UnsetSubscriptionStateChangeHandler() method, which removes the
     * handler set by SetSubscriptionStateChangeHandler().
     */
    void UnsetSubscriptionStateChangeHandler()
    {
        pImpl->UnsetSubscriptionStateChangeHandler();
    }

    /**
     * \brief Redirection to the event implementation's GetFreeSampleCount() method, which gets the number of currently
     * free/available sample slots.
     *
     * \return number from 0 - N (N = count given in call to Subscribe())
     * or an ErrorCode in case of number of currently held samples
     * already exceeds the max number given in Subscribe().
     */
    std::size_t GetFreeSampleCount() const noexcept
    {
        return pImpl->GetFreeSampleCount();
    }

    /**
     * \brief Redirection to the event implementation's GetE2EStateMachineState() method, which gets the current state
     * of the E2E State Machine
     *
     * \return State of the E2E State Machine
     */
    ara::com::e2e::SMState GetE2EStateMachineState() const noexcept
    {
        return pImpl->GetE2EStateMachineState();
    }

protected:
    IProxyEventPtr pImpl{};
};

} // namespace com
} // namespace ara

#endif // ARA_COM_PROXY_EVENT_HPP
