//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PUB_SUB_SUBSCRIBER_HPP
#define PIPC_PUB_SUB_SUBSCRIBER_HPP

#include "SubscriberBase.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/queue/SpScQueue.hpp"
#include "pipc/session/ProviderId.hpp"

namespace pipc
{
namespace pub_sub
{
/**
 * @brief Subscriber for type T.
 */
template<typename T, size_t MaxMsgs = PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS>
class Subscriber : public SubscriberBase<>
{
protected:
    using BaseClass = SubscriberBase<>;

public:
    /** @brief Constructor. */
    Subscriber(const session::ProviderId& providerId, rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : SubscriberBase(providerId, runtime)
    {
    }

    /**
     * @brief Do a registration at the runtime.
     */
    void doRegistration()
    {
        auto callbackReceiveValue
            = transport::MsgDispatcher::CallbackType::create<decltype(&ReceiveValue), &ReceiveValue>(*this);
        BaseClass::doRegistration(callbackReceiveValue);
    }

    /** @brief Try to receive a value from the mailbox. */
    bool tryReceive(T& value)
    {
        auto ret = mailbox_.try_pop(value);
        if (ret == ReturnCode::kOk)
        {
            return true;
        }
        return false;
    }

    /**
     * @brief Subscribe to the publisher.
     */
    using BaseClass::subscribe;

private:
    /**
     * @brief Wrapper to receive a value.
     */
    static void ReceiveValue(Subscriber& obj, network::Socket& socket, transport::Datagram<T>& msg)
    {
        obj.receiveValue(socket, msg);
    }

    /** @brief Function for receiving a value. */
    void receiveValue(network::Socket& socket, const transport::Datagram<T>& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        // Assert for the correct identity of the publisher
        if (EXPECT_UNLIKELY(this->endpoint_.getNetworkLayer().getSocket() != &socket))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_INFO() << "Subscriber: Got data message with invalid identity." ;
            // clang-format on
            return;
        }
        // Assert that we expect a message at all
        if (EXPECT_UNLIKELY(getSubscriptionState(utils::NoLock{}) != SubscriberPublicState::kSubscribed))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_INFO() << "Subscriber: Unexpected data msg received." ;
            // clang-format on
            return;
        }
        // TODO: Handle mailbox full case
        mailbox_.try_push(msg.payload());
        auto& callback = this->getAppLayer().getEventReceivedCbk().read();
        if (callback)
        {
            callback();
        }
    }

    /** @brief Mailbox with received values. */
    queue::SpScQueue<T, MaxMsgs> mailbox_{};
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_SUBSCRIBER_HPP
