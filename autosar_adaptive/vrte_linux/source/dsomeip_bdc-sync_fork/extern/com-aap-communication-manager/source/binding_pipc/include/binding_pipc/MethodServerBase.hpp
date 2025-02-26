/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODSERVERBASE_HPP
#define COM_BINDING_PIPC_METHODSERVERBASE_HPP

#include "binding_pipc/ProviderIdGenerator.hpp"
#include "com/Types.hpp"
#include "pipc/rpc/LoanServerBase.hpp"
#include "pipc/sd/Runtime.hpp"
#include "utils/Tags.hpp"

#include <list>
#include <map>

namespace com
{
namespace binding_pipc
{
/**
 * @brief Base class for all method servers.
 *
 * @tparam TOutput The data type of the method output.
 */
template<typename TOutput>
class MethodServerBase
{
    using RpcRequest  = pipc::rpc::RequestMsg<pipc::loan::LoanId>;
    using Placeholder = pipc::utils::Placeholder;

protected:
    using PipcServer = pipc::rpc::LoanServerBase<>;

    /**
     * @brief Constructor for IPC & SOME/IP deployments.
     *
     * @tparam TContext Type of the deployment context.
     * @tparam TMethodCfg Type of the method config.
     * @param context Deployment context.
     * @param methodConfig Method config.
     * @param maxRequestSize Max size of a request sample.
     * @param maxReplySize Max size of reply sample.
     */
    template<typename TContext, typename TMethodCfg>
    MethodServerBase(const TContext& context, const TMethodCfg& methodConfig, size_t maxRequestSize, size_t maxReplySize)
        : pipcServer_(ProviderIdGenerator::Generate(context, methodConfig),
                      pipc::sd::Runtime::GetInstance(),
                      maxRequestSize + maxReplySize,
                      maxRequestSize)
    {
    }

    /**
     * @brief Struct for storing data related to a pending reply.
     */
    struct PendingReply
    {
        PendingReply(Future<TOutput>&& future, const RpcRequest& request, void* outputPtr)
            : future(std::move(future)), request(request), outputPtr(outputPtr)
        {
        }

        /**
         * @brief The future which will contain the value of the reply.
         *
         * @remark
         * Note that this future will be moved-from when the Future's then-continuation fires.
         */
        Future<TOutput> future;
        /** @brief The pipc rpc request structure. */
        RpcRequest request;
        /** @brief Pointer to the reply in shm. */
        void* outputPtr;
    };

    /**
     * @brief Write the output of the future into shm.
     *
     * @param future Future containing the output.
     * @param output Reference to the output in shm.
     * @return true If the output was written successfuly,
     * @return false if not.
     */
    bool writeOutput(Future<TOutput>& future, TOutput& output)
    {
        auto result = future.GetResult();
        if (!result.HasValue())
        {
            return false;
        }
        output = result.Value();
        return true;
    }

    /**
     * @brief Add a pending reply and return a reference to it.
     *
     * @param future The future of the pending reply.
     * @param request The pipc rpc request of the pending reply.
     * @param outputPtr Pointer to the reply in shm.
     * @return PendingReply& A reference to the added pending reply.
     */
    PendingReply& addPendingReply(Future<TOutput>&& future, const RpcRequest& request, void* outputPtr)
    {
        std::lock_guard<typename PipcServer::Mutex> lock{this->pipcServer_.getMutex()};
        pendingReplies_.emplace_back(std::move(future), request, outputPtr);
        return pendingReplies_.back();
    }

    /**
     * @brief Remove a pending reply.
     *
     * @param pendingReply The pending reply to be removed.
     */
    void removePendingReply(PendingReply& pendingReply)
    {
        std::lock_guard<typename PipcServer::Mutex> lock{pipcServer_.getMutex()};
        for (auto it = pendingReplies_.begin(); it != pendingReplies_.end(); it++)
        {
            if (&(*it) == &pendingReply)
            {
                pendingReplies_.erase(it);
                break;
            }
        }
    }

    /** @brief The pipc server object. */
    PipcServer pipcServer_;
    /**
     * @brief List with all currently pending replies.
     *
     * @remark
     * The container needs to guarantee that created objects
     * do not change their address like they would in a vector.
     * Background:
     * The Future needs to be set up with a then(..) continuation, which will complete the request.
     * This continuation needs to be set without locking the mutex for the container
     * to prevent a deadlock:
     * In rare conditions the continuation could fire immediately, leading to
     * a double lock of the mutex.
     */
    std::list<PendingReply> pendingReplies_;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERBASE_HPP
