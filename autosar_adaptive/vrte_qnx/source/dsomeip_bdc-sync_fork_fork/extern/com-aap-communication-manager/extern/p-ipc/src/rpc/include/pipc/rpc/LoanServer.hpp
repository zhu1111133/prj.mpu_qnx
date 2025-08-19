//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_LOANSERVER_HPP
#define PIPC_RPC_LOANSERVER_HPP

#include "LoanServerUntyped.hpp"
#include "Sample.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief Class for processing Remote Procedure Calls using
 *
 *  This class can be used whenever the server is expecting requests and sending a reply.
 *  shared memory (loan-restitute) - Request & Reply
 */
template<typename TReply, typename TRequest, size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
class LoanServer
    : public LoanServerUntyped<std::is_void<TReply>::value, std::is_void<TRequest>::value, RpcRequestsQueueSize>
{
private:
    using BaseClass = LoanServerUntyped<std::is_void<TReply>::value, std::is_void<TRequest>::value, RpcRequestsQueueSize>;
    using Executor        = typename ExecutorSelector<TReply, TRequest>::Executor;
    using GenericExecutor = typename BaseClass::Executor;
    using RpcSample       = Sample<TRequest, TReply>;

public:
    /**
     * @brief Constructor for registering this class with a runtime.
     *
     * @param providerId The Id used to identify the Client.
     * @param runtime The runtime used for this LoanServer.
     */
    LoanServer(const session::ProviderId& providerId, rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : BaseClass::LoanServerUntyped(providerId, runtime, sizeof(RpcSample), RpcSample::GetReplyOffset())
    {
    }

    /**
     * @brief Constructor for registering this class with a runtime.
     *
     * Constructor with custom values for stride and no. of slots.
     *
     * @param providerId The Id used to identify the Client.
     * @param serverConfiguration Struct containing the size of one RPC sample (request & reply combined) and the number
     * of sample slots.
     * @param runtime The runtime used for this LoanServer.
     */
    LoanServer(const session::ProviderId& providerId,
               loan::ServerConfiguration serverConfiguration,
               rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : BaseClass::LoanServerUntyped(providerId, runtime, serverConfiguration, RpcSample::GetReplyOffset())
    {
    }

    /**
     * @brief Register the Executor function for the incoming requests.
     *
     * @param executor The executor function.
     * @return ReturnCode
     *   - kOk
     *   - kExecutorAlreadyRegistered
     */
    inline ReturnCode registerExecutor(Executor executor)
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The type 'utils::Command<void(utils::Placeholder&, TRep&, const TReq&)>' and the type 'GenericExecutor' are followed by
        the type 'utils::Command<void(utils::Placeholder&, utils:::Placeholder&, t consutils:placeholder:>'. Both are related
        and can be transferred into each other without problems by a reinterpret_cast.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "A special executor is interpreted as an generic executor. See rationale.", true) */
        // clang-format on
        GenericExecutor* tmp = reinterpret_cast<GenericExecutor*>(&executor);
        return BaseClass::registerExecutor(*tmp);
    }
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANSERVER_HPP
