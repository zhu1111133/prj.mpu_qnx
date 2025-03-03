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

#ifndef PIPC_RPC_LOANCLIENTBASE_HPP
#define PIPC_RPC_LOANCLIENTBASE_HPP

#include "ClientBase.hpp"
#include "LoanClientPtpLayer.hpp"
#include "ReplyMsg.hpp"
#include "RequestId.hpp"
#include "RequestMsg.hpp"
#include "pipc/loan/AdjustSampleSlots.hpp"
#include "pipc/loan/ClientConfiguration.hpp"
#include "pipc/loan/SamplePool.hpp"
#include "pipc/loan/SamplePtr.hpp"
#include "pipc/transport/Message.hpp"
#include "pipc/utils/Expect.hpp"
#include "pipc/utils/Optional.hpp"
#include "pipc/utils/Placeholder.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief Internal base class for all SHM RPC loan clients.
 *
 * @tparam MaxLoans Corresponds to the maximum no. of concurrent pending requests.
 */
template<size_t MaxLoans = PIPC_MAX_CONCURRENT_CLIENT_REQUESTS>
class LoanClientBase : public ClientBase<LoanClientPtpLayer<MaxLoans>>
{
private:
    using BaseClass = ClientBase<LoanClientPtpLayer<MaxLoans>>;
    using LoanId    = loan::LoanId;
    using SamplePtr = loan::SamplePtr<utils::Placeholder>;

public:
    using Creditor   = loan::Creditor<MaxLoans>;
    using SamplePool = loan::SamplePool<utils::Placeholder, MaxLoans>;
    using LayerState = protocol::LayerState;
    using Mutex      = typename BaseClass::Mutex;

    /**
     * @brief Construct the LoanClientBase and register it at the runtime.
     *
     * Protected constructor with callback passthrough for inheriting classes.
     *
     * @param providerId The ProviderId of the server.
     * @param runtime The runtime to be used.
     * @param sampleSize The size of one RPC sample (only the request).
     */
    LoanClientBase(const session::ProviderId& providerId, rte::IRuntime& runtime, size_t sampleSize)
        : LoanClientBase(providerId, runtime, loan::ClientConfiguration{sampleSize, MaxLoans})
    {
    }

    /**
     * @brief Construct the LoanClientBase and register it at the runtime.
     *
     * Protected constructor with callback passthrough for inheriting classes.
     *
     * @param providerId The ProviderId of the server.
     * @param runtime The runtime to be used.
     * @param clientConfiguration Struct containing the size of one RPC sample (only the request) and the number of
     * sample slots.
     */
    LoanClientBase(const session::ProviderId& providerId,
                   rte::IRuntime& runtime,
                   loan::ClientConfiguration clientConfiguration)
        : BaseClass::ClientBase(providerId, runtime),
          samplePool_(loan::adjustSampleSlots(clientConfiguration.sampleSlots, MaxLoans), clientConfiguration.sampleSize)
    {
        this->getAppLayer().getCreditor().init(loan::adjustSampleSlots(clientConfiguration.sampleSlots, MaxLoans));
    }

    /**
     * @brief Initialize the LoanClientBase.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_parameter_name_match, "Argument name is omitted in base class because it is not used. This is allowed according to the A0-1-5 example.", false) */
    // clang-format on
    void init(bool standalone) override
    {
        session::ProviderId& providerId = this->getSessionLayer().getProviderId();
        network::NodeId nodeId          = this->runtime_.getNodeId();
        transport::Port port            = this->getTransportLayer().getSrcPort();

        auto path = providerId.toString(static_cast<uint16_t>(nodeId), port);
        samplePool_.setPath(static_cast<utils::StringView>(path.data()));
        if (standalone)
        {
            samplePool_.create(0666U);
        }
        else
        {
            samplePool_.open();
        }
        BaseClass::init(standalone);
    }

    /** @brief Get the Segment Size. */
    size_t getSegmentSize() const override
    {
        return samplePool_.capacity();
    }

    /** @brief Allocate a RPC sample and cast it to the desired type. */
    template<typename T = utils::Placeholder>
    inline loan::SamplePtr<T> allocate()
    {
        auto sample = samplePool_.allocate();
        // TODO: Redundant move operator?
        return std::move(static_cast<loan::SamplePtr<T>&>(sample));
    }

    /** @brief Report the max. no. of samples this client manages. */
    static constexpr size_t MaxSamples()
    {
        return MaxLoans;
    }

protected:
    /**
     * @brief Send a request based on a given sample pointer.
     *
     * Internal method, also used by inheriting classes.
     */
    ReturnCode sendRequest(SamplePtr& sample, RequestId& requestId)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        return sendRequest(sample, requestId, utils::NoLock{});
    }

    /**
     * @brief Send a request based on a given sample pointer.
     *
     * Internal method, also used by inheriting classes.
     * Variant without locking the mutex.
     */
    ReturnCode sendRequest(SamplePtr& sample, RequestId& requestId, utils::NoLock)
    {
        if (this->isConnected())
        {
            auto& creditor = this->getAppLayer().getCreditor();
            auto loanId    = creditor.loan(sample, 1U);
            requestId      = loanId.getSeqCnt();

            RequestMsg<LoanId> msg;
            msg.requestId = requestId;
            msg.sessionId = this->getSessionLayer().getSessionId();
            msg.data      = loanId;

            auto ret = this->endpoint_.sendDatagram(msg);
            if (ret != ReturnCode::kOk)
            {
                // loan has just been acquired so that restitution cannot fail
                static_cast<void>(creditor.restitute(loanId));
            }
            return ret;
        }
        else
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "RPC Client " << this->getSessionLayer().getProviderId().toString()
                             << ": Tried to send a request while not connected" ;
            // clang-format on
            return ReturnCode::kNotConnected;
        }
    }

    /** @brief The sample pool with RPC samples. */
    SamplePool samplePool_;
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANCLIENTBASE_HPP
