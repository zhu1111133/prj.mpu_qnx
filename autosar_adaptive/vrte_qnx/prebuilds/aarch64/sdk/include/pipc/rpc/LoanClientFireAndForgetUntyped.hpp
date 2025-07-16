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

#ifndef PIPC_RPC_LOANCLIENTFIREANDFORGETUNTYPED_HPP
#define PIPC_RPC_LOANCLIENTFIREANDFORGETUNTYPED_HPP

#include "LoanClientBase.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief A base class for SHM RPC Fire And Forget clients.
 *
 * This class provides (untyped) base functionality for all SHM RPC F&F clients.
 *
 * @tparam MaxLoans Corresponds to the maximum no. of concurrent pending requests.
 */
template<size_t MaxLoans = PIPC_MAX_CONCURRENT_CLIENT_REQUESTS>
class LoanClientFireAndForgetUntyped : public LoanClientBase<MaxLoans>
{
private:
    using BaseClass = LoanClientBase<MaxLoans>;
    using LoanId    = loan::LoanId;
    using SamplePtr = loan::SamplePtr<utils::Placeholder>;

public:
    // coverity[autosar_cpp14_m3_4_1_violation] The definition is needed here in order to serve later.
    using Creditor      = loan::Creditor<MaxLoans>;
    using ReplyDatagram = transport::Datagram<ReplyMsg<LoanId>>;
    using LayerState    = protocol::LayerState;
    using Mutex         = typename BaseClass::Mutex;

    /**
     * @brief inherit constructors.
     */
    using LoanClientBase<MaxLoans>::LoanClientBase;

    /**
     * @brief Do a registration at the runtime.
     */

    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true);
    void doRegistration()
    {
        auto receiveReplyCallback
            = transport::MsgDispatcher::CallbackType::create<decltype(&ReceiveReply), &ReceiveReply>(*this);
        BaseClass::doRegistration(receiveReplyCallback);
    }

    /**
     * @brief Send a request based on a given sample pointer.
     */

    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false);
    inline ReturnCode sendRequest(SamplePtr&& sample)
    {
        return sendRequest(sample);
    }

    /**
     * @brief Send a request based on a given sample pointer.
     *
     * Variant without locking the mutex.
     */

    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false);
    inline ReturnCode sendRequest(SamplePtr&& sample, utils::NoLock)
    {
        return sendRequest(sample, utils::NoLock{});
    }

protected:
    /**
     * @brief Send a request based on a given sample pointer.
     *
     * Internal method, also used by inheriting classes.
     */

    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false);
    inline ReturnCode sendRequest(SamplePtr& sample)
    {
        RequestId requestId{};
        return BaseClass::sendRequest(sample, requestId);
    }

    /**
     * @brief Send a request based on a given sample pointer.
     *
     * Internal method, also used by inheriting classes.
     * Variant without locking the mutex.
     */

    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false);
    inline ReturnCode sendRequest(SamplePtr& sample, utils::NoLock)
    {
        RequestId requestId{};
        return BaseClass::sendRequest(sample, requestId, utils::NoLock{});
    }

private:
    /** @brief Static function wrapper to receive a reply. */
    static void ReceiveReply(LoanClientFireAndForgetUntyped& obj, network::Socket& socket, ReplyDatagram& msg)
    {
        obj.receiveReply(socket, msg);
    }

    /**
     * @brief Receive a reply to a prior request.
     */
    void receiveReply(network::Socket& socket, ReplyDatagram msg)
    {
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        if (EXPECT_UNLIKELY(this->getNetworkLayer().getSocket() != &socket))
        {
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client FF: Got reply msg with invalid identity.";
            return;
        }
        if (EXPECT_UNLIKELY(!this->isConnected()))
        {
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client FF: Got reply msg while not connected.";
            return;
        }

        LoanId loanId      = msg.payload().data;
        Creditor& creditor = this->getAppLayer().getCreditor();
        auto ret           = creditor.restitute(loanId);
        if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
        {
            // TODO: A loan might be stuck forever, what to do in such case?

            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client FF: Error restituting loan from reply msg: " << ToString(ret);
        }
    }
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANCLIENTFIREANDFORGETUNTYPED_HPP
