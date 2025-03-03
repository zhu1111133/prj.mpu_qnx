/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_PUB_SUB_LOANSUBSCRIBERPTPLAYER_HPP
#define PIPC_PUB_SUB_LOANSUBSCRIBERPTPLAYER_HPP

#include "SubscriberPtpLayer.hpp"
#include "pipc/loan/Debitor.hpp"
#include "pipc/loan/LoanedSamplePtr.hpp"
#include "pipc/protocol/Message.hpp"
#include "pipc/queue/SpScQueue.hpp"

namespace pipc
{
namespace pub_sub
{
/**
 * @brief SubscriberPtpLayer for all subscribers.
 */
class LoanSubscriberPtpLayer : public SubscriberPtpLayer
{
    /** @brief Type-agnostic SamplePtr. */
    using SamplePtr = loan::LoanedSamplePtr<const utils::Placeholder>;
    /** @brief Type-agnostic Debitor class. */
    using Debitor = loan::Debitor<const utils::Placeholder, PIPC_MAX_CONCURRENT_PUBLISHER_MSGS>;
    /** @brief Type-agnostic Mailbox. */
    using Mailbox = SpScQueue<SamplePtr, PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS>;

public:
    LoanSubscriberPtpLayer() = default;

    Mailbox& getMailbox()
    {
        return mailbox_;
    }

    const Mailbox& getMailbox() const
    {
        return mailbox_;
    }

    Debitor& getDebitor()
    {
        return debitor_;
    }

    /** @brief Process a state change from the session layer. */
    template<size_t N, typename... TLayers>
    inline void onNotification(PtpEndpoint<TLayers...>& endpoint, StateChange change)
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

protected:
    /**
     * @brief Debitor class with access to SamplePool.
     */
    Debitor debitor_;
    /** @brief Mailbox with loaned sample ptrs. */
    Mailbox mailbox_;
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_LOANSUBSCRIBERPTPLAYER_HPP
