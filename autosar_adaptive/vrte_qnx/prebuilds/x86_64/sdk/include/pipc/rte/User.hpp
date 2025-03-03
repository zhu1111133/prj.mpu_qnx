//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RTE_USER_HPP
#define PIPC_RTE_USER_HPP

#include "IApp.hpp"
#include "StandaloneRuntime.hpp"
#include "UserEndpoint.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/logger/Logger.hpp"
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
        auto callbackReceive     = transport::MsgDispatcher::CallbackType::create<decltype(&Receive), &Receive>(*this);
        auto callbackReceiveData = transport::MsgDispatcher::CallbackType::create<decltype(&ReceiveData), &ReceiveData>(
            *this);
        doRegistration(callbackReceive, callbackReceiveData);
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
        return endpoint_.getNetworkLayer();
    }

    /** @brief Shortcut to get the transport layer. */
    constexpr typename Endpoint::TransportLayer& getTransportLayer()
    {
        return endpoint_.getTransportLayer();
    }

    /** @brief Shortcut to get the session layer. */
    constexpr typename Endpoint::SessionLayer& getSessionLayer()
    {
        return endpoint_.getSessionLayer();
    }

    /** @brief Shortcut to get the app layer. */
    constexpr TAppLayer& getAppLayer()
    {
        return endpoint_.getAppLayer();
    }

    /** @brief Shortcut to get a const app layer. */
    constexpr const TAppLayer& getAppLayer() const
    {
        return endpoint_.getAppLayer();
    }

    /**
     * @brief Function to get the user's port.
     */
    transport::Port getPort() const override
    {
        return endpoint_.getTransportLayer().getSrcPort();
    }

    /** @brief Get the segment size. */
    size_t getSegmentSize() const override
    {
        return 0UL;
    }

    /** @brief Get the ProviderId the User relates to. */
    const ProviderId& getProviderId() override
    {
        return endpoint_.getSessionLayer().getProviderId();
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
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        onProviderOnline(socket, port, utils::NoLock{});
    }

    /** @brief Inform the app that a Provider has become unavailable. */
    void onProviderOffline() override
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        if (getSessionLayer().getState() != protocol::LayerState::kInvalid)
        {
            protocol::ForwardNotification<static_cast<size_t>(
                protocol::LayerType::kTransport)>(endpoint_, protocol::LayerStateChange::kInvalid);
        }
    }

    /** @brief Inform the app that a socket has become unavailable. */
    void onSocketOffline(Socket& socket) override
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        if ((getNetworkLayer().getSocket() == &socket)
            && (getSessionLayer().getState() != protocol::LayerState::kInvalid))
        {
            protocol::ForwardNotification<static_cast<size_t>(
                protocol::LayerType::kTransport)>(endpoint_, protocol::LayerStateChange::kInvalid);
        }
    }

    /** @brief Get grant flag. This method should be used by the com-layer. */
    bool isGrantDenied() const override
    {
        return grantDenied_;
    }

    /** @brief Set that the grant has been denied. */
    void setGrantDenied() override
    {
        grantDenied_ = true;
    }

    /**
     * @brief Function to initialize the user.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_parameter_name_match, "Argument name is omitted in derived class because it is not used. This is allowed according to the A0-1-5 example.", false) */
    // clang-format on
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
        : IApp(), mutex_{}, endpoint_{}, runtime_(runtime)
    {
        endpoint_.getSessionLayer().init(providerId);
    }

    /**
     * @brief Do a registration at the runtime with a custom data callback.
     *
     * @tparam TCallback The data callback to be registered at the Dispatcher.
     */
    template<typename TCallback>
    void doRegistration(TCallback callback)
    {
        auto callbackReceive = transport::MsgDispatcher::CallbackType::create<decltype(&Receive), &Receive>(*this);
        doRegistration(callbackReceive, callback);
    }

    /**
     * @brief Inform the app that a Provider has become available.
     *
     * Variant without locking the mutex.
     */
    void onProviderOnline(Socket& socket, Port port, utils::NoLock)
    {
        endpoint_.init(socket, port);
        protocol::ForwardNotification<static_cast<size_t>(
            protocol::LayerType::kTransport)>(endpoint_, protocol::LayerStateChange::kValid);
    }

private:
    /**
     * @brief Do a registration at the runtime with specific callbacks.
     *
     * @tparam TCallbacks The callback types to be registered at the Dispatcher.
     * @param callbacks The callbacks to be registered at the Dispatcher.
     */
    template<typename... TCallbacks>
    void doRegistration(TCallbacks... callbacks)
    {
        auto& providerId = getSessionLayer().getProviderId();
        auto& dispatcher = runtime_.getDispatcher();
        auto port        = dispatcher.registerCbk(callbacks...);
        getTransportLayer().setSrcPort(port);
        if (port != transport::INVALID_PORT)
        {
            // The ReturnCode highly depends on the Runtime (which we do not know, since we get only an IRuntime) and
            // possibly on the AppContainer, which has a limited number of entries.
            auto resultRegister = runtime_.registerUser(*this);
            if (resultRegister != ReturnCode::kOk)
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "Couldn't register User with ProviderId " << providerId.toString()
                                 << ". Error: " << ToString(resultRegister) ;
                // clang-format on

                dispatcher.unregisterCbk(port);
                getTransportLayer().setSrcPort(transport::INVALID_PORT);
            }
        }
        else
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Couldn't register User with ProviderId " << providerId.toString() ;
            // clang-format on
        }
    }

    /** @brief Wrapper to receive a control msg. */
    static void Receive(User& obj, network::Socket& socket, protocol::Placeholder& msg)
    {
        obj.receive(socket, msg);
    }

    /** @brief Receive a control msg. */
    void receive(network::Socket& socket, protocol::Placeholder& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        auto resultReceive = endpoint_.receive(msg, socket);
        if (resultReceive != ReturnCode::kOk)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_WARN() << "Error in receiving a message: " << ToString(resultReceive) ;
            // clang-format on
        }
    }

    /** @brief Wrapper to receive a data msg. */
    static void ReceiveData(User& obj, network::Socket&, protocol::Placeholder&)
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
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_WARN() << "User " << getSessionLayer().getProviderId().toString() << ": Unexpected data msg received.";
        // clang-format on
    }

protected:
    // clang-format off
    /* RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "std::mutex cannot be initialized with the default initializer in C++14.", true_no_defect) */
    // clang-format on
    /** @brief Mutex for critical sections. */
    mutable Mutex mutex_;
    /** @brief Endpoint info. */
    Endpoint endpoint_{};
    /** @brief Associated runtime. */
    rte::IRuntime& runtime_;

private:
    /** @brief IAM grant flag. */
    bool grantDenied_{false};
};

} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_USER_HPP
