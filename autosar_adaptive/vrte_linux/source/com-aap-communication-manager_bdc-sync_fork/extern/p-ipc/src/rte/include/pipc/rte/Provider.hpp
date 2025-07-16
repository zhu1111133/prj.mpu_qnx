/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_RTE_PROVIDER_HPP
#define PIPC_RTE_PROVIDER_HPP

#include "IApp.hpp"
#include "ProviderEndpoint.hpp"
#include "StandaloneRuntime.hpp"
#include "pipc/utils/Mutex.hpp"
#include "pipc/utils/Tags.hpp"

namespace pipc
{
namespace rte
{
/**
 * @brief A Service Provider.
 *
 * This Provider class contains the Provider Endpoint and Runtime and connects them together.
 *
 * @todo
 * Add a mutex here and remove the (or most?) mutexes from the layers.
 */
template<size_t NUsers, typename TAppLayer = protocol::DefaultLayer, typename TAppPtmpLayer = protocol::DefaultLayer>
class Provider : public IApp
{
public:
    /** @brief Using directive for the endpoint used within the Provider. */
    using Endpoint = rte::ProviderEndpoint<NUsers, TAppLayer, TAppPtmpLayer>;
    /** @brief Using directive for the mutex. */
    using Mutex = utils::Mutex;

    /**
     * @brief Do a registration at the runtime with the default callbacks.
     */
    void doRegistration()
    {
        doRegistration(&Receive, &ReceiveData);
    }

    /**
     * @brief Do an unregistration at the runtime.
     */
    void doUnregistration()
    {
        auto port = getTransportLayer().getSrcPort();
        if (port != transport::INVALID_PORT)
        {
            auto& dispatcher = runtime_.getDispatcher();
            dispatcher.unregisterCbk(port);
            runtime_.unregisterProvider(*this);
            getTransportLayer().setSrcPort(transport::INVALID_PORT);
        }
    }

    /** @brief Get the mutex. */
    Mutex& getMutex()
    {
        return mutex_;
    }

    /** @brief Shortcut to get the transport layer. */
    constexpr auto& getTransportLayer()
    {
        return endpoint_.template getLayer<protocol::kTransport>();
    }

    /** @brief Shortcut to get the session layer. */
    constexpr auto& getSessionLayer()
    {
        return endpoint_.template getLayer<protocol::kSession>();
    }

    /** @brief Shortcut to get the app layer. */
    constexpr TAppPtmpLayer& getAppLayer()
    {
        return endpoint_.template getLayer<protocol::kApp>();
    }

    /**
     * @brief Function to get the provider's port.
     */
    transport::Port getPort() const override
    {
        return endpoint_.template getLayer<protocol::kTransport>().getSrcPort();
    }

    /** @brief Get the ProviderId the Provider is offering. */
    const ProviderId& getProviderId() override
    {
        return endpoint_.template getLayer<protocol::kSession>().getProviderId();
    }

    /** @brief Check whether this App is a Provider or a User. */
    bool isProvider() override
    {
        return true;
    }

    /** @brief Inform the app that a Provider has become available. */
    void onProviderOnline(Socket&, Port) override
    {
    }

    /** @brief Inform the app that a Provider has become unavailable. */
    void onProviderOffline() override
    {
    }

    /** @brief Inform the app that a socket has become unavailable. */
    void onSocketOffline(Socket& socket) override
    {
        std::lock_guard<Mutex> lock{mutex_};
        endpoint_.disconnect(socket);
    }

    /**
     * @brief Function to initialize the provider.
     */
    void init(bool) override
    {
        // Start from the session layer, as network & transport are irrelevant
        protocol::ForwardNotification<protocol::kTransport>(endpoint_, protocol::LayerStateChange::kValid);
    }

    /**
     * @brief Start offering the service.
     */
    ReturnCode startOffer()
    {
        std::lock_guard<Mutex> lock{mutex_};
        return startOffer(utils::NoLock{});
    }

    /**
     * @brief Start offering the service.
     *
     * Variant without locking the mutex.
     */
    ReturnCode startOffer(utils::NoLock)
    {
        auto ret = getSessionLayer().startOffer();
        if (ret == ReturnCode::kOk)
        {
            runtime_.startOffer(*this);
        }
        return ret;
    }

    /**
     * @brief Stop offering the service.
     *
     * Variant without locking the mutex.
     */
    void stopOffer()
    {
        std::lock_guard<Mutex> lock{mutex_};
        stopOffer(utils::NoLock{});
    }

    /**
     * @brief Stop offering the service.
     *
     * Variant without locking the mutex.
     */
    void stopOffer(utils::NoLock)
    {
        getSessionLayer().stopOffer();
        endpoint_.disconnect();
        runtime_.stopOffer(*this);
    }

    /** @brief return whether the provider is offering or not . */
    inline bool isOffering()
    {
        return (this->getSessionLayer().getState() == LayerState::kValid);
    }

protected:
    /** @brief Protected constructor, only called by inherited classes. */
    Provider(session::ProviderId providerId, rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : endpoint_(), runtime_(runtime)
    {
        endpoint_.template getLayer<protocol::kSession>().init(providerId);
    }

    /**
     * @brief Do a registration at the runtime with a custom data callback.
     *
     * @tparam TCallback The data callback to be registered at the Dispatcher.
     */
    template<typename TCallback>
    void doRegistration(TCallback&& callback)
    {
        doRegistration(&Receive, callback);
    }

private:
    /**
     * @brief Do a registration at the runtime with specific callbacks.
     *
     * @tparam TCallbacks The callback types to be registered at the Dispatcher.
     * @param callbacks The callbacks to be registered at the Dispatcher.
     */
    template<typename... TCallbacks>
    void doRegistration(TCallbacks&&... callbacks)
    {
        auto& dispatcher = runtime_.getDispatcher();
        auto port        = dispatcher.registerCbk(std::forward<TCallbacks>(callbacks)..., *this);
        getTransportLayer().setSrcPort(port);
        if (port != transport::INVALID_PORT)
        {
            // TODO: Can we get an invalid ReturnCode?
            runtime_.registerProvider(*this);
        }
        else
        {
            PIPC_LOG_ERROR() << "Couldn't register Provider with ProviderId "
                             << getSessionLayer().getProviderId().toString() << std::endl;
        }
    }

    /** @brief Wrapper to receive a control msg. */
    static void Receive(Provider& obj, network::Socket& socket, protocol::Placeholder* msg)
    {
        obj.receive(socket, msg);
    }

    /** @brief Receive a control msg. */
    void receive(network::Socket& socket, protocol::Placeholder* msg)
    {
        std::lock_guard<Mutex> lock{mutex_};
        endpoint_.receive(*msg, socket);
    }

    /** @brief Wrapper to receive a data msg. */
    static void ReceiveData(Provider& obj, network::Socket&, protocol::Placeholder*)
    {
        obj.receiveData();
    }

    /**
     * @brief Receive a data message.
     *
     * @remark
     * This is a stubbed callback with a warning log:
     * If a data message is pending for a newly registered Provider at the same port
     * and the new Provider doesn't have a data link, this callback makes sure that
     * the message reception doesn't lead to a segfault.
     */
    void receiveData()
    {
        PIPC_LOG_WARN() << "Provider " << getSessionLayer().getProviderId().toString()
                        << ": Unexpected data msg received." << std::endl;
    }

protected:
    /** @brief Mutex for critical sections. */
    Mutex mutex_;
    /** @brief Endpoint info. */
    Endpoint endpoint_;
    /** @brief Associated runtime. */
    rte::IRuntime& runtime_;
};

} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_PROVIDER_HPP
