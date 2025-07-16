/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_RTE_USER_HPP
#define PIPC_RTE_USER_HPP

#include "IApp.hpp"
#include "StandaloneRuntime.hpp"
#include "UserEndpoint.hpp"
#include "pipc/utils/Mutex.hpp"
#include "pipc/utils/Tags.hpp"

namespace pipc
{
namespace rte
{
/**
 * @brief A Service User.
 *
 * This User class combines the User Endpoint and Runtime and connects them together.
 *
 * @todo
 * Add a mutex here and remove the (or most?) mutexes from the layers.
 */
template<typename TAppLayer>
class User : public IApp
{
public:
    /** @brief Using directive for the endpoint used within the User. */
    using Endpoint = rte::UserEndpoint<TAppLayer>;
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
            // Inform the endpoint about unregistration, we might require a disconnect message.
            endpoint_.deinit();
            auto& dispatcher = runtime_.getDispatcher();
            dispatcher.unregisterCbk(port);
            runtime_.unregisterUser(*this);
            getTransportLayer().setSrcPort(transport::INVALID_PORT);
        }
    }

    /** @brief Get the mutex. */
    Mutex& getMutex()
    {
        return mutex_;
    }

    /** @brief Shortcut to get the network layer. */
    constexpr typename Endpoint::NetworkLayer& getNetworkLayer()
    {
        return endpoint_.template getLayer<protocol::kNetwork>();
    }

    /** @brief Shortcut to get the transport layer. */
    constexpr typename Endpoint::TransportLayer& getTransportLayer()
    {
        return endpoint_.template getLayer<protocol::kTransport>();
    }

    /** @brief Shortcut to get the session layer. */
    constexpr typename Endpoint::SessionLayer& getSessionLayer()
    {
        return endpoint_.template getLayer<protocol::kSession>();
    }

    /** @brief Shortcut to get the app layer. */
    constexpr TAppLayer& getAppLayer()
    {
        return endpoint_.template getLayer<protocol::kApp>();
    }

    /** @brief Shortcut to get a const app layer. */
    constexpr const TAppLayer& getAppLayer() const
    {
        return endpoint_.template getLayer<protocol::kApp>();
    }

    /**
     * @brief Function to get the user's port.
     */
    transport::Port getPort() const override
    {
        return endpoint_.template getLayer<protocol::kTransport>().getSrcPort();
    }

    /** @brief Get the ProviderId the User relates to. */
    const ProviderId& getProviderId() override
    {
        return endpoint_.template getLayer<protocol::kSession>().getProviderId();
    }

    /** @brief Check whether this App is a Provider or a User. */
    bool isProvider() override
    {
        return false;
    }

    /**
     * @brief Inform the app that a Provider has become available.
     */
    void onProviderOnline(Socket& socket, Port port) override
    {
        std::lock_guard<Mutex> lock{mutex_};
        onProviderOnline(socket, port, utils::NoLock{});
    }

    /** @brief Inform the app that a Provider has become unavailable. */
    void onProviderOffline() override
    {
        std::lock_guard<Mutex> lock{mutex_};
        if (getSessionLayer().getState() != protocol::LayerState::kInvalid)
        {
            protocol::ForwardNotification<protocol::kTransport>(endpoint_, protocol::LayerStateChange::kInvalid);
        }
    }

    /** @brief Inform the app that a socket has become unavailable. */
    void onSocketOffline(Socket& socket) override
    {
        std::lock_guard<Mutex> lock{mutex_};
        if ((getNetworkLayer().getSocket() == &socket)
            && (getSessionLayer().getState() != protocol::LayerState::kInvalid))
        {
            protocol::ForwardNotification<protocol::kTransport>(endpoint_, protocol::LayerStateChange::kInvalid);
        }
    }

    /**
     * @brief Function to initialize the user.
     */
    void init(bool) override
    {
        // Nothing to do for a default user..
    }

    /** @brief return whether the user is connected or not . */
    inline bool isConnected()
    {
        return (this->getSessionLayer().getState() == LayerState::kValid);
    }

protected:
    /**
     * @brief Internal constructor for initialization of providerId & runtime.
     */
    User(session::ProviderId providerId, rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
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

    /**
     * @brief Inform the app that a Provider has become available.
     *
     * Variant without locking the mutex.
     */
    void onProviderOnline(Socket& socket, Port port, utils::NoLock)
    {
        endpoint_.init(socket, port);
        protocol::ForwardNotification<protocol::kTransport>(endpoint_, protocol::LayerStateChange::kValid);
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
        auto& providerId = getSessionLayer().getProviderId();
        auto& dispatcher = runtime_.getDispatcher();
        auto port        = dispatcher.registerCbk(std::forward<TCallbacks>(callbacks)..., *this);
        getTransportLayer().setSrcPort(port);
        if (port != transport::INVALID_PORT)
        {
            // TODO: Can we get an invalid ReturnCode?
            runtime_.registerUser(*this);
        }
        else
        {
            PIPC_LOG_ERROR() << "Couldn't register User with ProviderId " << providerId.toString() << std::endl;
        }
    }

    /** @brief Wrapper to receive a control msg. */
    static void Receive(User& obj, network::Socket& socket, protocol::Placeholder* msg)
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
    static void ReceiveData(User& obj, network::Socket&, protocol::Placeholder*)
    {
        obj.receiveData();
    }

    /**
     * @brief Receive a data message.
     *
     * @remark
     * This is a stubbed callback with a warning log:
     * If a data message is pending for a newly registered User at the same port
     * and the new User doesn't have a data link, this callback makes sure that
     * the message reception doesn't lead to a segfault.
     */
    void receiveData()
    {
        PIPC_LOG_WARN() << "User " << getSessionLayer().getProviderId().toString() << ": Unexpected data msg received."
                        << std::endl;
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

#endif // PIPC_RTE_USER_HPP
