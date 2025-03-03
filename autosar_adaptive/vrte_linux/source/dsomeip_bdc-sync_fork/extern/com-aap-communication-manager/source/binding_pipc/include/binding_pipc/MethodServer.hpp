/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODSERVER_HPP
#define COM_BINDING_PIPC_METHODSERVER_HPP

#include "MethodServerBase.hpp"
#include "ara/com/ISkeletonMethod.hpp"
#include "binding/MethodQueue.hpp"
#include "config/Service.hpp"
#include "utils/Apply.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Class for implementing non-serialized method servers on top of pipc.
 *
 * @tparam TOutput The output data type of the method.
 * @tparam TArgs The input arguments of the method.
 */
template<typename TOutput, typename... TArgs>
class MethodServer : public MethodServerBase<TOutput>, public ara::com::ISkeletonMethod<TOutput, TArgs...>
{
    using BaseClass    = MethodServerBase<TOutput>;
    using PipcServer   = typename BaseClass::PipcServer;
    using PendingReply = typename BaseClass::PendingReply;

public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using PipcSessionId = pipc::session::SessionId;
    using CmdProcess    = pipc::utils::Command<void*, void(void*)>;
    using CmdDisconnect = pipc::utils::Command<void*, void(void*, PipcSessionId)>;
    using MethodCfgIpc  = com::config::ipc::Method;
    using MethodQueue   = binding::MethodQueue;
    using RequestTuple  = std::tuple<TArgs...>;
    using Logger        = com::utils::Logger;

    using Placeholder = pipc::utils::Placeholder;
    using Method      = typename ara::com::ISkeletonMethod<TOutput, TArgs...>::Method;

    /** @brief Constructor for IPC deployment. */
    MethodServer(const config::ipc::DeploymentContext& context, const MethodCfgIpc& methodConfig, MethodQueue& methodQueue)
        : BaseClass(context, methodConfig, sizeof(RequestTuple), sizeof(TOutput)), method_(), methodQueue_(methodQueue)
    {
        this->pipcServer_.registerRequestReceivedCbk([this]() {
            CmdProcess processCmd{&ProcessNextRequest, this};
            methodQueue_.addMethodInvocation(processCmd);
        });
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
        auto returnCode = this->pipcServer_.startOffer();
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

private:
    /** @brief Static function wrapper for processNextRequest. */
    static void ProcessNextRequest(MethodServer* obj)
    {
        obj->processNextRequest();
    }

    /**
     * @brief Process the next request of the method server.
     */
    void processNextRequest()
    {
        typename PipcServer::RpcRequest request;
        std::pair<RequestTuple*, TOutput*> dataPtrs;

        if (this->pipcServer_.getNextPendingRequest(request, dataPtrs) == pipc::ReturnCode::kOk)
        {
            Future<TOutput> future = execute(dataPtrs);
            if (future.is_ready())
            {
                bool valid = this->writeOutput(future, *dataPtrs.second);
                this->pipcServer_.reply(request, valid);
            }
            else
            {
                PendingReply& pendingReply = this->addPendingReply(std::move(future), request, dataPtrs.second);
                pendingReply.future.then(
                    [this, &pendingReply](Future<TOutput> future) { this->processPendingReply(future, pendingReply); });
            }
        }
    }

    /**
     * @brief Process a pending reply of a now-ready future.
     *
     * @param future The future, which has become ready.
     * @param pendingReply The pending reply related to the future.
     */
    inline void processPendingReply(Future<TOutput>& future, PendingReply& pendingReply)
    {
        auto outputPtr = reinterpret_cast<TOutput*>(pendingReply.outputPtr);
        bool valid     = this->writeOutput(future, *outputPtr);
        this->pipcServer_.reply(pendingReply.request, valid);
        this->removePendingReply(pendingReply);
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
    Method method_;
    /** @brief The method queue, which handles request processing. */
    MethodQueue& methodQueue_;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVER_HPP
