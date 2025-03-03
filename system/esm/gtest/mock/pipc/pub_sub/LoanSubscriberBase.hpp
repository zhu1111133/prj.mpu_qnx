/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_PUB_SUB_LOANSUBSCRIBERBASE_HPP
#define PIPC_PUB_SUB_LOANSUBSCRIBERBASE_HPP

#include "LoanSubscriberPtpLayer.hpp"
#include "SubscriberBase.hpp"
#include "pipc/loan/LoanMsg.hpp"
#include "pipc/loan/LoanedSamplePtr.hpp"
#include "pipc/protocol/Message.hpp"

namespace pipc
{
namespace pub_sub
{
/**
 * @brief LoanSubscriberBase for all subscribers with loan-restitute messaging.
 */
class LoanSubscriberBase : public SubscriberBase<LoanSubscriberPtpLayer>
{
protected:
    using BaseClass = SubscriberBase<LoanSubscriberPtpLayer>;
    using LoanMsg   = loan::LoanMsg;
    using SamplePtr = loan::LoanedSamplePtr<const protocol::Placeholder>;

public:
    /** @brief Constructor including size per sample slot. */
    LoanSubscriberBase(session::ProviderId providerId, rte::IRuntime& runtime, size_t stride)
        : BaseClass(providerId, runtime)
    {
        this->getAppLayer().getDebitor().init(providerId.toString(), stride);
    }

    /**
     * @brief Do a registration at the runtime.
     */
    void doRegistration()
    {
        BaseClass::doRegistration(&ReceiveLoan);
    }

    /** @brief Notify the subscriber that a provider is available. */
    void onProviderOnline(network::Socket& socket, transport::Port port) override
    {
        std::lock_guard<Mutex> lock{mutex_};
        BaseClass::onProviderOnline(socket, port, utils::NoLock{});
        this->getAppLayer().getDebitor().openSampleStorage();
    }

    /**
     * @brief Wrapper to receive a value.
     */
    static void ReceiveLoan(LoanSubscriberBase& obj, network::Socket& socket, transport::Datagram<LoanMsg>* msg)
    {
        obj.receiveLoan(socket, *msg);
    }

    /** @brief Function for receiving a value. */
    inline void receiveLoan(network::Socket& socket, const transport::Datagram<LoanMsg>& msg)
    {
        std::lock_guard<Mutex> lock{this->mutex_};
        PIPC_LOG_VERBOSE() << "LoanSubscriber " << this->getSessionLayer().getProviderId().toString()
                           << ": Received loan message" << std::endl;
        loan::LoanId loanId = msg.payload();
        typename SamplePtr::deleter_type deleter{&SendRestitution, this, loanId};
        auto samplePtr = getAppLayer().getDebitor().getSamplePtr(deleter);
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            PIPC_LOG_WARN() << "LoanSubscriber " << getSessionLayer().getProviderId().toString()
                            << ": Got invalid loan msg." << std::endl;
            return;
        }
        // Assert for the correct identity of the publisher
        if (EXPECT_UNLIKELY(this->endpoint_.template getLayer<protocol::kNetwork>().getSocket() != &socket))
        {
            PIPC_LOG_WARN() << "LoanSubscriber " << getSessionLayer().getProviderId().toString()
                            << ": Got data message with invalid identity." << std::endl;
            return;
        }
        // Assert that we expect a message at all
        if (EXPECT_UNLIKELY(getSubscriptionState() != SubscriberPublicState::kSubscribed))
        {
            size_t publicState   = static_cast<size_t>(getAppLayer().getSubscriptionState());
            size_t internalState = static_cast<size_t>(getAppLayer().getState());
            PIPC_LOG_WARN() << "LoanSubscriber " << getSessionLayer().getProviderId().toString()
                            << ": Got loan msg while not subscribed (Public State " << publicState
                            << ", Internal State " << internalState << ")" << std::endl;
            return;
        }

        ReturnCode ret = getAppLayer().getMailbox().try_push(std::move(samplePtr));
        if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
        {
            PIPC_LOG_ERROR() << "LoanSubscriber " << getSessionLayer().getProviderId().toString()
                             << ": Mailbox is full, couldn't store message." << std::endl;
            // TODO: check if restitution is sent properly in this case
            return;
        }
        auto& callback = this->getAppLayer().getEventReceivedCbk().read();
        if (callback)
        {
            callback();
        }
    }

    /**
     * @brief Wrapper to send a restitution.
     */
    static void SendRestitution(LoanSubscriberBase* obj, LoanMsg msg)
    {
        obj->sendRestitution(msg);
    }

    /** @brief Function for sending a restitution. */
    inline void sendRestitution(LoanMsg msg)
    {
        this->endpoint_.sendDatagram<LoanMsg>(msg);
    }
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_LOANSUBSCRIBERBASE_HPP
