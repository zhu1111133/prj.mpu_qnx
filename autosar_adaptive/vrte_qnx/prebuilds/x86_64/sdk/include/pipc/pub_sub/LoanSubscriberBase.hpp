//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PUB_SUB_LOANSUBSCRIBERBASE_HPP
#define PIPC_PUB_SUB_LOANSUBSCRIBERBASE_HPP

#include "LoanSubscriberConfiguration.hpp"
#include "LoanSubscriberPtpLayer.hpp"
#include "SubscriberBase.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/loan/AdjustSampleSlots.hpp"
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
    /**
     * @brief Subscribe to the publisher.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    void subscribe(size_t maxSampleCount, utils::NoLock)
    {
        static_cast<void>(this->getAppLayer().maxSampleCount().set(maxSampleCount, maxSubscriberSlots_));
        BaseClass::subscribe(utils::NoLock{});
    }

    /**
     * @brief Subscribe to the publisher.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    void subscribe(size_t maxSampleCount)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        subscribe(maxSampleCount, utils::NoLock{});
    }

    /** @brief Constructor including size per sample slot. */
    LoanSubscriberBase(session::ProviderId providerId, rte::IRuntime& runtime, size_t stride)
        : LoanSubscriberBase(providerId,
                             runtime,
                             LoanSubscriberConfiguration{stride,
                                                         PIPC_MAX_CONCURRENT_PUBLISHER_MSGS,
                                                         PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS})
    {
    }

    /** @brief Constructor with explicit subscriber configuration */
    LoanSubscriberBase(session::ProviderId providerId,
                       rte::IRuntime& runtime,
                       const LoanSubscriberConfiguration& subscriberConfiguration)
        : BaseClass(providerId, runtime),
          maxSubscriberSlots_(
              loan::adjustSampleSlots(subscriberConfiguration.maxSubscriberSlots, PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS))
    {
        this->getAppLayer().getDebitor().init(static_cast<utils::StringView>(providerId.toString()),
                                              subscriberConfiguration.sampleSize,
                                              loan::adjustSampleSlots(subscriberConfiguration.maxPublisherSlots,
                                                                      PIPC_MAX_CONCURRENT_PUBLISHER_MSGS));
    }

    /**
     * @brief Do a registration at the runtime.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    void doRegistration()
    {
        auto callbackReceiveLoan = transport::MsgDispatcher::CallbackType::create<decltype(&ReceiveLoan), &ReceiveLoan>(
            *this);
        BaseClass::doRegistration(callbackReceiveLoan);
    }

    /** @brief Notify the subscriber that a provider is available. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    void onProviderOnline(network::Socket& socket, transport::Port port) override
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        BaseClass::onProviderOnline(socket, port, utils::NoLock{});

        /* Error is already logged in openSampleStorage, so we do not handle the returned error again here */
        static_cast<void>(this->getAppLayer().getDebitor().openSampleStorage());
    }

    /**
     * @brief Wrapper to receive a value.
     */
    static void ReceiveLoan(LoanSubscriberBase& obj, network::Socket& socket, transport::Datagram<LoanMsg>& msg)
    {
        obj.receiveLoan(socket, msg);
    }

    /** @brief Function for receiving a value. */
    inline void receiveLoan(network::Socket& socket, transport::Datagram<LoanMsg> msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_VERBOSE() << "LoanSubscriber " << getSessionLayer().getProviderId().toString()
                           << ": Received loan message" ;
        // clang-format on
        loan::LoanId loanId = msg.payload();
        typename SamplePtr::deleter_type deleter{&SendRestitution, this, loanId};
        auto samplePtr = getAppLayer().getDebitor().getSamplePtr(deleter);
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_WARN() << "LoanSubscriber " << getSessionLayer().getProviderId().toString()
                            << ": Got invalid loan msg." ;
            // clang-format on
            return;
        }
        // Assert for the correct identity of the publisher
        if (EXPECT_UNLIKELY(this->endpoint_.getNetworkLayer().getSocket() != &socket))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_WARN() << "LoanSubscriber " << getSessionLayer().getProviderId().toString()
                            << ": Got data message with invalid identity." ;
            // clang-format on
            return;
        }
        // Assert that we expect a message at all
        if (EXPECT_UNLIKELY(getSubscriptionState(utils::NoLock{}) != SubscriberPublicState::kSubscribed))
        {
            size_t publicState   = static_cast<size_t>(getAppLayer().getSubscriptionState());
            size_t internalState = static_cast<size_t>(getAppLayer().getState());
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_WARN() << "LoanSubscriber " << getSessionLayer().getProviderId().toString()
                            << ": Got loan msg while not subscribed (Public State " << publicState
                            << ", Internal State " << internalState << ")" ;
            // clang-format on
            return;
        }

        ReturnCode ret = getAppLayer().getMailbox().try_push(std::move(samplePtr));
        if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "LoanSubscriber " << getSessionLayer().getProviderId().toString()
                             << ": Mailbox is full, couldn't store message." ;
            // clang-format on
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
        if (nullptr != obj)
        {
            obj->sendRestitution(msg);
        }
    }

    /** @brief Function for sending a restitution. */
    inline void sendRestitution(LoanMsg msg)
    {
        auto resultSend = this->endpoint_.sendDatagram<LoanMsg>(msg);
        if (resultSend != ReturnCode::kOk)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "LoanSubscriber " << getSessionLayer().getProviderId().toString()
                             << ": Could not send restitution message." ;
            // clang-format on
        }
    }

private:
    /** @brief The max number of sample slots for the subscriber. */
    size_t maxSubscriberSlots_;
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_LOANSUBSCRIBERBASE_HPP
