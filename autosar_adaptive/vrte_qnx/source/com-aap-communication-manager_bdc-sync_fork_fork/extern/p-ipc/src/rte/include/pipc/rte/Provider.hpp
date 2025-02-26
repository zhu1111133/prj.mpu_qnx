//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH & ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RTE_PROVIDER_HPP
#define PIPC_RTE_PROVIDER_HPP

#include "IApp.hpp"
#include "ProviderEndpoint.hpp"
#include "StandaloneRuntime.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/utils/Expect.hpp"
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

protected:
    /** @brief Endpoint info. */
    Endpoint endpoint_{};

public:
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
    constexpr auto getTransportLayer() -> decltype(endpoint_.getTransportLayer())&
    {
        return endpoint_.getTransportLayer();
    }

    /** @brief Shortcut to get the session layer. */
    constexpr auto getSessionLayer() -> decltype(endpoint_.getSessionLayer())&
    {
        return endpoint_.getSessionLayer();
    }

    /** @brief Shortcut to get the app layer. */
    constexpr TAppPtmpLayer& getAppLayer()
    {
        return endpoint_.getAppLayer();
    }

    /**
     * @brief Function to get the provider's port.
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

    /** @brief Get the ProviderId the Provider is offering. */
    const ProviderId& getProviderId() override
    {
        return endpoint_.getSessionLayer().getProviderId();
    }

    /** @brief Check whether this App is a Provider or a User. */
    bool isProvider() override
    {
        return true;
    }

    /** @brief Inform the app that a Provider has become available. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_parameter_name_match, "Argument names are omitted in derived class because they are not used. This is allowed according to the A0-1-5 example.", false) */
    // clang-format on  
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
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        endpoint_.disconnect(socket);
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
     * @brief Function to initialize the provider.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_parameter_name_match, "Argument name is omitted in derived class because it is not used. This is allowed according to the A0-1-5 example.", false) */
    // clang-format on
    void init(bool) override
    {
        // Start from the session layer, as network & transport are irrelevant
        protocol::ForwardNotification<static_cast<size_t>(
            protocol::LayerType::kTransport)>(endpoint_, protocol::LayerStateChange::kValid);
    }

    /**
     * @brief Start offering the service.
     */
    ReturnCode startOffer()
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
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
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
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
    // clang-format off
    /* RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "std::mutex object cannot be initialized with default initializer in c++14.", true_no_defect) */
    // clang-format on
    /** @brief Protected constructor, only called by inherited classes. */
    Provider(session::ProviderId providerId, rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : IApp(), runtime_(runtime), grantDenied_(false)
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
        auto& dispatcher = runtime_.getDispatcher();
        auto port        = dispatcher.registerCbk(callbacks...);
        getTransportLayer().setSrcPort(port);
        if (port != transport::INVALID_PORT)
        {
            auto registerResult = runtime_.registerProvider(*this);
            if (EXPECT_UNLIKELY(registerResult != ReturnCode::kOk))
            {
                // TODO: it needs to be investigated what to do in this case. Logging an error is not enough.
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "Couldn't register Provider with ProviderId "
                                 << getSessionLayer().getProviderId().toString()
                                 << "(registerProvider failed with error: " << ToString(registerResult) << ")";
                // clang-format on
            }
        }
        else
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Couldn't register Provider with ProviderId "
                             << getSessionLayer().getProviderId().toString() << "(invalid port)" ;
            // clang-format on
        }
    }

    /** @brief Wrapper to receive a control msg. */
    static void Receive(Provider& obj, network::Socket& socket, protocol::Placeholder& msg)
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
        auto receiveResult = endpoint_.receive(msg, socket);
        if (EXPECT_UNLIKELY(receiveResult != ReturnCode::kOk))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Error while receiving a message from socket: " << ToString(receiveResult) ;
            // clang-format on
        }
    }

    /** @brief Wrapper to receive a data msg. */
    static void ReceiveData(Provider& obj, network::Socket&, protocol::Placeholder&)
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
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_WARN() << "Provider " << getSessionLayer().getProviderId().toString()
                        << ": Unexpected data msg received." ;
        // clang-format on
    }

protected:
    // clang-format off
    /* RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "std::mutex object cannot be initialized with default initializer in c++14.", true_no_defect) */
    // clang-format on
    /** @brief Mutex for critical sections. */
    Mutex mutex_;
    /** @brief Associated runtime. */
    rte::IRuntime& runtime_;

private:
    /** @brief IAM grant flag. */
    bool grantDenied_;
};

} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_PROVIDER_HPP
