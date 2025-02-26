//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_LOANCLIENTUNTYPED_HPP
#define PIPC_RPC_LOANCLIENTUNTYPED_HPP

#include "LoanClientBase.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief A class for SHM RPC clients without type safety.
 *
 * This class serves as an untyped SHM RPC client. It can be either used directly
 * (for internal use cases like binding implementations) or be enhanced to provide
 * a type-safe RPC SHM Client.
 *
 * @tparam MaxLoans Corresponds to the maximum no. of concurrent pending requests.
 * @tparam VoidReply Info whether a reply contains data or not.
 */
template<bool VoidReply = false, size_t MaxLoans = PIPC_MAX_CONCURRENT_CLIENT_REQUESTS>
class LoanClientUntyped : public LoanClientBase<MaxLoans>
{
protected:
    using BaseClass = LoanClientBase<MaxLoans>;
    /** @brief Make the BaseClass' sendRequest available to direct inheritors. */
    using BaseClass::sendRequest;

public:
    using SamplePtr = loan::SamplePtr<utils::Placeholder>;

    // CbkSelector is needed for ReplyReceivedCbk with a void reply.
    // C++14 doesn't allow explicit template specialization in a class, the fake parameter is a needed workaround.

    // CbkSelector for VoidReply == false
    template<bool B, typename fake = void>
    struct CbkSelector
    {
        using Callback = utils::Command<void(utils::Placeholder&, SamplePtr&&, RequestId, bool)>;
    };

    // CbkSelector for VoidReply == true
    template<typename fake>
    struct CbkSelector<true, fake>
    {
        using Callback = utils::Command<void(utils::Placeholder&, utils::Optional<void>, RequestId, bool)>;
    };

    using Creditor         = loan::Creditor<MaxLoans>;
    using LayerState       = protocol::LayerState;
    using LoanId           = loan::LoanId;
    using ReplyDatagram    = transport::Datagram<ReplyMsg<LoanId>>;
    using ReplyReceivedCbk = typename CbkSelector<VoidReply>::Callback;
    using SamplePool       = loan::SamplePool<utils::Placeholder, MaxLoans>;
    using Mutex            = typename BaseClass::Mutex;

    /**
     * @brief Construct the LoanClientUntyped and register it at the runtime.
     *
     * @param providerId The ProviderId of the server.
     * @param replyReceivedCbk The callback invoked when receiving a reply.
     * @param runtime The runtime to be used.
     * @param sampleSize The size of one RPC sample (request & reply combined).
     * @param replyOffset The offset in the sample, where the reply starts.
     */
    // clang-format off
    // RULECHECKER_comment(3, 5, check_max_parameters, "Constructor of class LoanClientUntyped exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    /* RULECHECKER_comment(2, 5, check_cheap_to_copy_in_parameter, "Parameters would require more than 6 registers", true) */
    // clang-format on
    LoanClientUntyped(const session::ProviderId& providerId,
                      const ReplyReceivedCbk& replyReceivedCbk,
                      rte::IRuntime& runtime,
                      size_t sampleSize,
                      size_t replyOffset = 0UL)
        : BaseClass(providerId, runtime, sampleSize), replyReceivedCbk_(replyReceivedCbk), replyOffset_(replyOffset)
    {
    }

    /**
     * @brief Construct the LoanClientUntyped and register it at the runtime.
     *
     * @param providerId The ProviderId of the server.
     * @param replyReceivedCbk The callback invoked when receiving a reply.
     * @param runtime The runtime to be used.
     * @param clientConfiguration Struct containing the size of one RPC sample (request & reply combined) and the number
     * of sample slots.
     * @param replyOffset The offset in the sample, where the reply starts.
     */
    // clang-format off
    // RULECHECKER_comment(3, 5, check_max_parameters, "Constructor of class LoanClientUntyped exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    /* RULECHECKER_comment(2, 5, check_cheap_to_copy_in_parameter, "Parameters would require more than 6 registers", true) */
    // clang-format on
    LoanClientUntyped(const session::ProviderId& providerId,
                      const ReplyReceivedCbk& replyReceivedCbk,
                      rte::IRuntime& runtime,
                      const loan::ClientConfiguration& clientConfiguration,
                      size_t replyOffset = 0UL)
        : BaseClass(providerId, runtime, clientConfiguration),
          replyReceivedCbk_(replyReceivedCbk),
          replyOffset_(replyOffset)
    {
    }

    /**
     * @brief Do a registration at the runtime.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    void doRegistration()
    {
        auto callbackReceiveReply
            = transport::MsgDispatcher::CallbackType::create<decltype(&ReceiveReply), &ReceiveReply>(*this);
        BaseClass::doRegistration(callbackReceiveReply);
    }

    /**
     * @brief Send a request based on a given sample pointer.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    inline ReturnCode sendRequest(SamplePtr&& sample, RequestId& requestId)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        return sendRequest(sample, requestId, utils::NoLock{});
    }

    /**
     * @brief Send a request based on a given sample pointer.
     *
     * Variant without locking the mutex.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    inline ReturnCode sendRequest(SamplePtr&& sample, RequestId& requestId, utils::NoLock)
    {
        return BaseClass::sendRequest(sample, requestId, utils::NoLock{});
    }

private:
    /** @brief Static function wrapper to receive a reply. */
    static void ReceiveReply(LoanClientUntyped& obj, network::Socket& socket, ReplyDatagram& msg)
    {
        obj.receiveReply(socket, msg);
    }

    /**
     * @brief Receive a reply to a prior request.
     *
     * Variant for replies with data.
     */
    template<bool B = VoidReply>
    typename std::enable_if<!B, void>::type receiveReply(network::Socket& socket, ReplyDatagram msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        if (EXPECT_UNLIKELY(!this->isConnected()))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client: Got reply msg while not connected." ;
            // clang-format on
            return;
        }
        if (EXPECT_UNLIKELY(this->getNetworkLayer().getSocket() != &socket))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client: Got reply msg with invalid identity." ;
            // clang-format on
            return;
        }
        if (EXPECT_UNLIKELY(!msg.payload().hasValidReply))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client: Got reply msg with empty payload." ;
            // clang-format on
            LoanId loanId      = msg.payload().data;
            Creditor& creditor = this->getAppLayer().getCreditor();
            auto ret           = creditor.restitute(loanId);
            if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
            {
                // TODO: A loan might be stuck forever, crash?
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "Rpc Client: Error restituting loan from reply msg: " << ToString(ret) ;
                // clang-format on
            }
            SamplePtr emptyReplySample;
            replyReceivedCbk_(std::move(emptyReplySample), msg.payload().requestId, msg.payload().isApplicationError);
            return;
        }

        Creditor& creditor = this->getAppLayer().getCreditor();
        typename Creditor::Deleter reclaimCmd;
        LoanId loanId = msg.payload().data;
        auto ret      = creditor.release(loanId, reclaimCmd);
        if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
        {
            // TODO: A loan might be stuck forever, crash?
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client: Error releasing loan from reply msg: " << ToString(ret) ;
            // clang-format on
            SamplePtr emptyReplySample;
            replyReceivedCbk_(std::move(emptyReplySample), msg.payload().requestId, msg.payload().isApplicationError);
            return;
        }
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The type of the 'samplePool_'-member-variable is 'loan::SamplePool<utils::Placeholder, MaxLoans>', 'MaxLoans' is
        set to 20 (PIPC_MAX_CONCURRENT_CLIENT_REQUESTS) by default. In the type 'loan::SamplePool<utils::Placeholder,
        MaxLoans>', a queue with 'MaxLoans' elements is created. This queue is then stored in the member variable
        'sampleStorage_' behind it again hides a 4096 byte (page-aligned) memory that was reserved by mmap. The call of
        getSampleId(...) returns the address from the queue for the correct entry. replyOffset_ contains the offset to
        the response within the queue. Since the queue stores 'utils::Placeholder' pointers, the memory can also be
        interpreted as 'utils::Placeholder' pointers without problems at the calculated reply address.
        */
        // clang-format off
        /* RULECHECKER_comment(3, 2, check_reinterpret_cast, "The reply address is calculated and interpreted as a more generic placeholder address. See rationale.", true) */
        // clang-format on
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] This reinterpret_cast is well defined.
        auto replyAddress = reinterpret_cast<utils::Placeholder*>(this->samplePool_.getAddress(loanId.getSampleId())
                                                                  + replyOffset_);
        SamplePtr replySample{replyAddress,
                              static_cast<pipc::loan::internal::SampleDeleter<utils::Placeholder>&>(reclaimCmd)};
        replyReceivedCbk_(std::move(replySample), msg.payload().requestId, msg.payload().isApplicationError);
    }

    /**
     * @brief Receive a reply to a prior request.
     *
     * Variant for void replies.
     */
    template<bool B = VoidReply>
    typename std::enable_if<B, void>::type receiveReply(network::Socket& socket, ReplyDatagram msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        if (EXPECT_UNLIKELY(!this->isConnected()))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client: Got reply msg while not connected." ;
            // clang-format on
            return;
        }
        if (EXPECT_UNLIKELY(this->getNetworkLayer().getSocket() != &socket))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client: Got reply msg with invalid identity." ;
            // clang-format on
            return;
        }
        if (EXPECT_UNLIKELY(!msg.payload().hasValidReply))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client: Got reply msg with empty payload." ;
            // clang-format on
            LoanId loanId      = msg.payload().data;
            Creditor& creditor = this->getAppLayer().getCreditor();
            auto ret           = creditor.restitute(loanId);
            if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
            {
                // TODO: A loan might be stuck forever, crash?
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "Rpc Client: Error restituting loan from reply msg: " << ToString(ret) ;
                // clang-format on
            }
            replyReceivedCbk_(utils::Optional<void>{false}, msg.payload().requestId, msg.payload().isApplicationError);
            return;
        }

        Creditor& creditor = this->getAppLayer().getCreditor();
        LoanId loanId      = msg.payload().data;
        auto ret           = creditor.restitute(loanId);
        if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
        {
            // TODO: A loan might be stuck forever, crash?
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client: Error restituting loan from reply msg: " << ToString(ret) ;
            // clang-format on
            replyReceivedCbk_(utils::Optional<void>{false}, msg.payload().requestId, msg.payload().isApplicationError);
            return;
        }

        replyReceivedCbk_(utils::Optional<void>{true}, msg.payload().requestId, msg.payload().isApplicationError);
    }

    /** @brief The callback to be registered by the user to handle replies. */
    ReplyReceivedCbk replyReceivedCbk_;
    /** @brief The offset used to find the start of the reply in a sample. */
    size_t replyOffset_;
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANCLIENTUNTYPED_HPP
