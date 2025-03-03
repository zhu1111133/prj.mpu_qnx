/// @copyright : 2022 Robert Bosch GmbH/ETAS GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODSERVER_HPP
#define COM_BINDING_PIPC_METHODSERVER_HPP

#include "MethodServerBase.hpp"
#include "ara/com/ISkeletonMethod.hpp"
#include "binding/MethodQueue.hpp"
#include "config/Service.hpp"
#include "utils/Apply.hpp"
#include "utils/Logger.hpp"
#include "utils/Placeholder.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Class for implementing non-serialized method servers on top of pipc.
 *
 * @tparam TMethodQueue The type of the method queue.
 * @tparam TOutput The output data type of the method.
 * @tparam TArgs The input arguments of the method.
 */
template<typename TMethodQueue, typename TOutput, typename... TArgs>
class MethodServer : public MethodServerBase<TOutput>, public ara::com::ISkeletonMethod<TOutput, TArgs...>
{
private:
    using BaseClass    = MethodServerBase<TOutput>;
    using PipcServer   = typename BaseClass::PipcServer;

public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using PipcSessionId = pipc::session::SessionId;
    using CmdProcess    = pipc::utils::Command<void(utils::Placeholder&)>;
    using CmdDisconnect = pipc::utils::Command<void(utils::Placeholder&, PipcSessionId)>;
    using RequestTuple  = std::tuple<TArgs...>;
    using Logger        = com::utils::Logger;

    using Placeholder = pipc::utils::Placeholder;
    using Method      = typename ara::com::ISkeletonMethod<TOutput, TArgs...>::Method;
    using RpcRequest  = pipc::rpc::RequestMsg<pipc::loan::LoanId>;

    /** @brief Constructor for Implicit and IPC deployment. */
    template<typename MethodCfgT, typename = com::config::EnableIfIpcMethod<MethodCfgT>>
    MethodServer(const config::DeploymentContext& context, const MethodCfgT& methodConfig, TMethodQueue& methodQueue)
        : BaseClass(context, methodConfig, sizeof(RequestTuple), sizeof(TOutput)), methodQueue_(methodQueue)
    {
        this->pipcServer_.registerRequestReceivedCbk(
            {pipc::utils::CreateWithLambda{},
             [](MethodServer& obj) {
                 auto processCmd = CmdProcess::create<decltype(&MethodServer::processNextRequest),
                                                      &MethodServer::processNextRequest>(obj);
                 obj.methodQueue_.addMethodInvocation(processCmd);
             },
             *this});
    }

    void init() override
    {
        this->pipcServer_.doRegistration();
    }

    void deinit() override
    {
        this->pipcServer_.doUnregistration();
    }

    ara::core::Result<void> Offer() override
    {
        auto returnCode{this->pipcServer_.startOffer()};
        if (returnCode != pipc::ReturnCode::kOk)
        {
            Logger::GetInstance().LogError()
                << "MethodServer: Offer failed with internal error code: " << pipc::ToString(returnCode);
            return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
        }
        return ara::core::Result<void>::FromValue();
    }

    void StopOffer() override
    {
        this->pipcServer_.stopOffer();
    }

    /**
     * @brief Register a processing function.
     *
     * @param method The method to be called for processing.
     */
    void RegisterProcessingFunction(Method&& method) override
    {
        method_ = method;
    }

    /**
     * @brief Write the output of the future into shm.
     *
     * @param future Future containing the output.
     * @param output Reference to the output in shm.
     * @return true If the output was written successfully,
     * @return false if not.
     */
    static bool writeOutput(Future<TOutput>& future, TOutput& output)
    {
        auto result{future.GetResult()};
        if (!result.HasValue())
        {
            return false;
        }
        output = result.Value();
        return true;
    }

private:
    /**
     * @brief Process the next request of the method server.
     */
    void processNextRequest()
    {
        typename PipcServer::RpcRequest request;
        std::pair<RequestTuple*, TOutput*> dataPtrs;

        if (this->pipcServer_.getNextPendingRequest(request, dataPtrs) == pipc::ReturnCode::kOk)
        {
            Future<TOutput> future{execute(dataPtrs)};
            if (future.is_ready())
            {
                bool valid{this->writeOutput(future, *dataPtrs.second)};
                this->pipcServer_.reply(request, valid, false);
            }
            else
            {
                future.then([this, request, dataPtrs](Future<TOutput> future) {
                    this->processPendingReply(future, request, dataPtrs.second);
                });
            }
        }
    }

    /**
     * @brief Process a pending reply of a now-ready future.
     *
     * @param future The future, which has become ready.
     * @param request the rpc request.
     * @param ptr pointer to the reply.
     */
    inline void processPendingReply(Future<TOutput>& future, RpcRequest request, void* ptr)
    {
        auto outputPtr{reinterpret_cast<TOutput*>(ptr)};
        bool valid{this->writeOutput(future, *outputPtr)};
        this->pipcServer_.reply(request, valid, false);
    }

    /** @brief Call method with a request. */
    template<bool VoidReq = (sizeof...(TArgs) == 0)>
    inline typename std::enable_if<!VoidReq, Future<TOutput>>::type execute(
        std::pair<RequestTuple*, TOutput*>& castDataPtrs)
    {
        return utils::Apply(method_, *castDataPtrs.first);
    }

    /** @brief Call method with a void request. */
    template<bool VoidReq = (sizeof...(TArgs) == 0)>
    inline typename std::enable_if<VoidReq, Future<TOutput>>::type execute(std::pair<RequestTuple*, TOutput*>&)
    {
        return method_();
    }

    /** @brief The method to be called inside of the executor. */
    Method method_{};
    /** @brief The method queue, which handles request processing. */
    TMethodQueue& methodQueue_;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVER_HPP
