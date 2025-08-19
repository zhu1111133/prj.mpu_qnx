//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef TESTING_BT_UTILS_NEW_HPP
#define TESTING_BT_UTILS_NEW_HPP

#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/core/array.h"
#include "pipc/rte/IApp.hpp"
#include "pipc/utils/Semaphore.hpp"

#include "gtest/gtest.h"
#include <memory.h>
#include <thread>

using namespace std::chrono_literals;

/** @brief Get a Proxy using StartFindService. */
template<typename TProxy, typename TInstance>
std::unique_ptr<TProxy> GetProxy(TInstance instance, std::chrono::seconds timeout = 100s)
{
    std::unique_ptr<TProxy> proxy;
    pipc::utils::Semaphore sem{0, false};

    auto handle = TProxy::StartFindService(
        [&](ara::com::ServiceHandleContainer<typename TProxy::HandleType> handles, ara::com::FindServiceHandle) {
            if (handles.size() > 0)
            {
                proxy.reset(new TProxy(*handles.begin()));
                sem.post();
            }
        },
        instance);

    sem.waitFor(timeout);
    TProxy::StopFindService(handle.Value());

    return proxy;
}

/** @brief Wait that the service availability of @param instance is changed to not available. */
template<typename TProxy, typename TInstance>
bool WaitForServiceUnavailable(TInstance instance, std::chrono::seconds timeout = 100s)
{
    pipc::utils::Semaphore sem{0, false};

    auto handle = TProxy::StartFindService(
        [&](ara::com::ServiceHandleContainer<typename TProxy::HandleType> handles, ara::com::FindServiceHandle) {
            if (handles.size() == 0)
            {
                sem.post();
            }
        },
        instance);

    bool ret = sem.waitFor(timeout);
    TProxy::StopFindService(handle.Value());

    return ret;
}

/** @brief Set an event receive handler that notifies with the semaphore when the specified number of received data is stored. */
template<typename Event, typename EventType>
void SetEventHandlerToStoreReceivedData(Event& event,
                                        std::vector<ara::com::SamplePtr<EventType const>>& samples,
                                        pipc::utils::Semaphore& sem,
                                        size_t nrOfExpectedEvents = 1)
{
    event.SetReceiveHandler([&, nrOfExpectedEvents]() {
        event.GetNewSamples([&](ara::com::SamplePtr<EventType const> sample) {
            samples.push_back(std::move(sample));
            if (samples.size() == nrOfExpectedEvents)
            {
                sem.post();
            }
        });
    });
}

/** @brief Wait that the subscription state of @param event Subscription was successful. */
template<typename TEvent>
bool WaitForEventSubscription(TEvent& event, std::chrono::seconds timeout = 100s)
{
    size_t noOfSubscriptionChecks = 0u;
    size_t amountOfChecks         = timeout / 10ms;
    while ((noOfSubscriptionChecks < amountOfChecks)
           && (ara::com::SubscriptionState::kSubscribed != event.GetSubscriptionState()))
    {
        noOfSubscriptionChecks++;
        std::this_thread::sleep_for(10ms);
    }

    return noOfSubscriptionChecks < amountOfChecks;
}

/** @brief Wait that the subscription state of @param event is changed to not subscribed. Be careful, the method returns
 * true whenever the subscription state is NOT SUBSCRIBED.
 */
template<typename TEvent>
bool WaitForEventSubscriptionPending(TEvent& event, std::chrono::seconds timeout = 100s)
{
    size_t noOfSubscriptionChecks = 0u;
    size_t amountOfChecks         = timeout / 10ms;
    while ((noOfSubscriptionChecks < amountOfChecks)
           && (ara::com::SubscriptionState::kSubscriptionPending != event.GetSubscriptionState()))
    {
        noOfSubscriptionChecks++;
        std::this_thread::sleep_for(10ms);
    }

    return noOfSubscriptionChecks < amountOfChecks;
}

/** Subscribe to the last event from the the list of events. */
template<typename TEvent>
bool SubscribeEvents(TEvent& event)
{
    event.Subscribe(10U);
    return WaitForEventSubscription(event);
}

/** @brief Subscribe to all events and wait for subscription. */
template<typename TEvent, typename... TEvents>
bool SubscribeEvents(TEvent& event, TEvents&... events)
{
    event.Subscribe(10U);
    if (!SubscribeEvents(events...))
    {
        return false;
    }
    return WaitForEventSubscription(event);
}

/** @brief Fill a container @param c with size_t from 0 to 255 or in the @param inverted sequence. */
template<typename TContainer>
void FillContainer(TContainer& c, bool inverted = false)
{
    for (size_t i = 0u; i < c.size(); i++)
    {
        c[i] = inverted ? static_cast<uint8_t>(~(i % 255)) : static_cast<uint8_t>(i % 255);
    }
}

/** @brief Check the Payload of Container @param c fulfills the sequence which were originally filled with
 * FillContainer(..) or in the @param inverted sequence. */
template<typename TContainer>
bool CheckPayload(const TContainer& c, bool inverted = false)
{
    for (size_t i = 0u; i < c.size(); i++)
    {
        uint8_t tmp = inverted ? static_cast<uint8_t>(~(i % 255U)) : static_cast<uint8_t>(i % 255U);

        if (tmp != c[i])
        {
            return false;
        }
    }
    return true;
}

/** @brief Check whether both containers has the same payload in the same sequence. */
template<typename TContainer>
bool compareContainers(const TContainer& c1, const TContainer& c2)
{
    if (c1.size() != c2.size())
    {
        return false;
    }

    for (size_t i = 0u; i < c1.size(); i++)
    {
        if (c1[i] != c2[i])
        {
            return false;
        }
    }

    return true;
}

/** @brief Helper class for creating rte::Provider with custom id. */
class FakeProvider : public pipc::rte::IApp
{
    using ProviderId = pipc::session::ProviderId;
    using Socket     = pipc::network::Socket;
    using Port       = pipc::transport::Port;

    ProviderId providerId;

public:
    FakeProvider(ProviderId providerId) : providerId(providerId)
    {
    }

    const ProviderId& getProviderId()
    {
        return providerId;
    }

    Port getPort() const
    {
        return 0U;
    }

    size_t getSegmentSize() const
    {
        return 0UL;
    }

    bool isProvider()
    {
        return true;
    }

    void init(bool = false)
    {
    }

    void onProviderOnline(Socket&, Port)
    {
    }

    void onProviderOffline()
    {
    }

    void onSocketOffline(Socket&)
    {
    }

    bool isGrantDenied() const
    {
        return grantDenied_;
    }

    void setGrantDenied()
    {
        grantDenied_ = true;
    }

private:
    bool grantDenied_{false};
};

#endif
