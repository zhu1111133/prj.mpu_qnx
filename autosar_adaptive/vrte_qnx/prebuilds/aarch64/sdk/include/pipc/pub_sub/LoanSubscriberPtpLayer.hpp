//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PUB_SUB_LOANSUBSCRIBERPTPLAYER_HPP
#define PIPC_PUB_SUB_LOANSUBSCRIBERPTPLAYER_HPP

#include "MaxSampleCount.hpp"
#include "SubscriberPtpLayer.hpp"
#include "pipc/Config.hpp"
#include "pipc/loan/Debitor.hpp"
#include "pipc/loan/LoanedSamplePtr.hpp"
#include "pipc/protocol/Message.hpp"
#include "pipc/queue/SpScQueue.hpp"

namespace pipc
{
namespace pub_sub
{
/** @brief SubscriberPtpLayer for all subscribers.*/
class LoanSubscriberPtpLayer : public SubscriberPtpLayer<LoanSubscriberPtpLayer>
{
    /** @brief Type-agnostic SamplePtr. */
    using SamplePtr = loan::LoanedSamplePtr<const utils::Placeholder>;
    /** @brief Type-agnostic Debitor class. */
    using Debitor = loan::Debitor<const utils::Placeholder>;
    /** @brief Type-agnostic Mailbox. */
    using Mailbox = queue::SpScQueue<SamplePtr, PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS>;

public:
    /** @brief Default constructor. */
    LoanSubscriberPtpLayer() = default;

    /** @brief Getter for the mailbox. */
    Mailbox& getMailbox()
    {
        return mailbox_;
    }

    /** @brief Getter for the debitor. */
    Debitor& getDebitor()
    {
        return debitor_;
    }

    /** @brief Process a state change from the session layer. */
    template<size_t N, typename... TLayers>
    inline void onNotification(protocol::PtpEndpoint<TLayers...>& endpoint, StateChange change)
    {
        if (change == StateChange::kInvalid)
        {
            // Samples are invalid now, clean out the mailbox
            SamplePtr samplePtr;
            ReturnCode ret;
            do
            {
                ret = mailbox_.try_pop(samplePtr);
            } while (ret != ReturnCode::kQueueEmpty);
        }
        SubscriberPtpLayer::onNotification<N>(endpoint, change);
    }

    /**
     * @brief Handle the received max sample count encapsulated in the PublisherMsg.
     *
     * Its the Impl function of BaseClass::handleReceivedMaxSampleCount().
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    void handleReceivedMaxSampleCountImpl(PublisherMsg& msg)
    {
        size_t receivedMaxSampleCount
            = utils::Get<static_cast<size_t>(PublisherMsgs::Type::kSubscriptionAcknowledge)>(msg).maxSampleCount;
        if (receivedMaxSampleCount != maxSampleCount_.get())
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_WARN() << "SubscriberPtpLayer: Subscription acknowledged with maxSampleCount = "
                            << receivedMaxSampleCount << ", instead of the requested Count with value "
                            << maxSampleCount_.get() << "." ;
            // clang-format on
            maxSampleCount_.set(receivedMaxSampleCount);
        }
    }

    /** @brief Get the max sample Count for the Subscription Indication Pdu. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    size_t getMaxSampleCountForSubscriptionIndicationImpl()
    {
        return maxSampleCount_.get();
    }

    /**
     * @brief Get the reference to maxSampleCount_.
     */
    constexpr MaxSampleCount& maxSampleCount()
    {
        return maxSampleCount_;
    }

    constexpr const MaxSampleCount& maxSampleCount() const
    {
        return maxSampleCount_;
    }

protected:
    /** @brief Debitor class with access to SamplePool. */
    Debitor debitor_{};
    /** @brief Mailbox with loaned sample ptrs. */
    Mailbox mailbox_{};
    /** @brief The object of MaxSampleCount for calling common processing. */
    MaxSampleCount maxSampleCount_{};
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_LOANSUBSCRIBERPTPLAYER_HPP
