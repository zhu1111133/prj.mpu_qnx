/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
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
        : SubscriberBase(providerId, runtime), mailbox_()
    {
    }

    /**
     * @brief Do a registration at the runtime.
     */
    void doRegistration()
    {
        BaseClass::doRegistration(&ReceiveValue);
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

private:
    /**
     * @brief Wrapper to receive a value.
     */
    static void ReceiveValue(Subscriber& obj, network::Socket& socket, transport::Datagram<T>* msg)
    {
        obj.receiveValue(socket, *msg);
    }

    /** @brief Function for receiving a value. */
    void receiveValue(network::Socket& socket, const transport::Datagram<T>& msg)
    {
        std::lock_guard<Mutex> lock{this->mutex_};
        // Assert for the correct identity of the publisher
        if (EXPECT_UNLIKELY(this->endpoint_.template getLayer<protocol::kNetwork>().getSocket() != &socket))
        {
            PIPC_LOG_INFO() << "Subscriber: Got data message with invalid identity." << std::endl;
            return;
        }
        // Assert that we expect a message at all
        if (EXPECT_UNLIKELY(getSubscriptionState() != SubscriberPublicState::kSubscribed))
        {
            PIPC_LOG_INFO() << "Subscriber: Unexpected data msg received." << std::endl;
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
    SpScQueue<T, MaxMsgs> mailbox_;
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_SUBSCRIBER_HPP
