/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODSERVERSERIALIZEDBASE_HPP
#define COM_BINDING_PIPC_METHODSERVERSERIALIZEDBASE_HPP

#include "MethodServerBase.hpp"
#include "ara/com/ISkeletonMethod.hpp"
#include "binding/CallerClassSerialized.hpp"
#include "binding/MethodQueue.hpp"
#include "binding/ReadableComponentIdentifier.hpp"
#include "binding/SerializedSample.hpp"
#include "com/Types.hpp"
#include "config/Service.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"
#include "serializer/ISerializer.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Base class for serialized method servers.
 *
 * @tparam TOutput Output arg type.
 * @tparam TArgs Input arg types.
 */
template<typename TOutput, typename... TArgs>
class MethodServerSerializedBase : public MethodServerBase<TOutput>, public ara::com::ISkeletonMethod<TOutput, TArgs...>
{
    static_assert(!std::is_polymorphic<TOutput>::value, "Polymorphic MethodOutput types not supported");
    using BaseClass    = MethodServerBase<TOutput>;
    using PipcServer   = typename BaseClass::PipcServer;
    using PendingReply = typename BaseClass::PendingReply;

protected:
    /** \brief Declarations for readability and forwarding to derived classes */
    using Command       = pipc::utils::Command<void*, void(void*)>;
    using Logger        = com::utils::Logger;
    using PipcSamplePtr = pipc::loan::SamplePtr<pipc::utils::Placeholder>;
    using Method        = typename ara::com::ISkeletonMethod<TOutput, TArgs...>::Method;
    using MethodQueue   = binding::MethodQueue;
    using E2EErrc       = ara::com::e2e::E2EErrc;

    template<typename TContext, typename TMethodCfg>
    MethodServerSerializedBase(const TContext& context,
                               const TMethodCfg& methodConfig,
                               MethodQueue& methodQueue,
                               UniquePtr<e2e::IE2EChecker>&& argsChecker,
                               UniquePtr<e2e::IE2EProtector>&& outputProtector,
                               UniquePtr<serializer::ISerializer<TOutput>> outputSerializer)
        : BaseClass(context,
                    methodConfig,
                    methodConfig.requestMaxSerializationSize + binding::SerializedSample::GetHeaderSize(),
                    methodConfig.responseMaxSerializationSize + binding::SerializedSample::GetHeaderSize()),
          maxReplySize_(methodConfig.responseMaxSerializationSize + binding::SerializedSample::GetHeaderSize()),
          readableComponentId_{context, methodConfig.methodName},
          method_(),
          methodQueue_(methodQueue),
          argsChecker_(std::move(argsChecker)),
          outputProtector_(std::move(outputProtector)),
          outputSerializer_(std::move(outputSerializer))
    {
        this->pipcServer_.registerRequestReceivedCbk([this]() {
            Command processCmd{&ProcessNextRequest, this};
            this->methodQueue_.addMethodInvocation(processCmd);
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
            utils::Logger::GetInstance().LogError()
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
     * @brief Process a pending reply of a now-ready future.
     *
     * @param future The future, which has become ready.
     * @param pendingReply The pending reply related to the future.
     * @param sourceId parameter required for E2E.
     * @param messageCounter parameter required for E2E.
     */
    void processPendingReply(Future<TOutput>& future,
                             PendingReply& pendingReply,
                             uint32_t sourceId,
                             uint32_t messageCounter)
    {
        auto outputPtr = reinterpret_cast<binding::SerializedSample*>(pendingReply.outputPtr);
        auto valid     = writeOutput(sourceId, messageCounter, future, *outputPtr);
        this->pipcServer_.reply(pendingReply.request, valid);
        this->removePendingReply(pendingReply);
    }

    /**
     * @brief Write the output of the future into shm.
     *
     * @param sourceId Value from the E2E check.
     * @param messageCounter Value from the E2E check.
     * @param future Future containing the output.
     * @param serializedOutput Reference to the output in shm.
     * @return true If the output was written successfuly,
     * @return false if not.
     */
    bool writeOutput(uint32_t sourceId,
                     uint32_t messageCounter,
                     Future<TOutput>& future,
                     binding::SerializedSample& serializedOutput)
    {
        auto result = future.GetResult();
        if (!result.HasValue())
        {
            return false;
        }
        auto& output            = result.Value();
        uint32_t outputSize     = outputSerializer_->computeSerializedSize(&output);
        uint32_t serializeStart = static_cast<uint32_t>(outputProtector_->getE2EHeaderLength());
        uint32_t totalSize      = outputSize + serializeStart;
        if (!serializedOutput.resize(totalSize, this->maxReplySize_ - binding::SerializedSample::GetHeaderSize()))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Cannot serialize method output into shared memory!\n"
                   "Required "
                << totalSize << ", configured " << this->maxReplySize_ << ".\nConsider increasing sample size.";
            return false;
        }
        if (!outputSerializer_->serialize(serializedOutput.data() + serializeStart, outputSize, &output))
        {
            // Errors printed by generated serializers
            return false;
        }
        e2e::ProtectStatus protectStatus = outputProtector_->protect(e2e::MessageType::kResponse,
                                                                     e2e::MessageResult::kOk,
                                                                     sourceId,
                                                                     messageCounter,
                                                                     serializedOutput.data(),
                                                                     serializedOutput.size());
        if (protectStatus != e2e::ProtectStatus::kOk && protectStatus != e2e::ProtectStatus::kProtectDisabled)
        {
            // TODO: How can a protect fail, if the check was successful?
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " Protect function for method response failed (protectStatus :"
                << static_cast<uint32_t>(protectStatus) << ")";
            return false;
        }
        return true;
    }

    /** @brief Static function wrapper for processNextRequest. */
    static void ProcessNextRequest(MethodServerSerializedBase* obj)
    {
        obj->processNextRequest();
    }

    /**
     * @brief Process the next request of the method server.
     */
    void processNextRequest()
    {
        typename PipcServer::RpcRequest request;
        std::pair<binding::SerializedSample*, binding::SerializedSample*> dataPtrs;

        if (EXPECT_UNLIKELY(this->pipcServer_.getNextPendingRequest(request, dataPtrs) != pipc::ReturnCode::kOk))
        {
            return;
        }
        uint32_t dataId{0U};
        uint32_t sourceId{0U};
        uint32_t messageCounter{0U};
        E2EErrc errorCode = this->argsChecker_->check(e2e::MessageType::kRequest,
                                                      e2e::MessageResult::kOk,
                                                      dataId,
                                                      sourceId,
                                                      messageCounter,
                                                      dataPtrs.first->data(),
                                                      dataPtrs.first->size());

        if (EXPECT_UNLIKELY(errorCode != E2EErrc::kOk))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << "E2E check failed with error: " << static_cast<uint32_t>(errorCode);
            /* @ID{[SWS_CM_00131]} */
            this->methodQueue_.invokeE2EErrorHandler(errorCode, dataId, messageCounter);

            // TODO: Send back an E2E error, further investigation needed
            /* @ID{[SWS_CM_90481]} */
            this->pipcServer_.reply(request, false);
            return;
        }

        Future<TOutput> future = callExecutor(dataPtrs.first);
        if (EXPECT_UNLIKELY(!future.valid()))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Deserialization error or method caller function has not returned a valid future";
            // TODO: Send back an error, further investigation needed
            this->pipcServer_.reply(request, false);
            return;
        }

        if (future.is_ready())
        {
            auto validReply = this->writeOutput(sourceId, messageCounter, future, *dataPtrs.second);
            this->pipcServer_.reply(request, validReply);
        }
        else
        {
            PendingReply& pendingReply = this->addPendingReply(std::move(future), request, dataPtrs.second);
            pendingReply.future.then([this, &pendingReply, sourceId, messageCounter](Future<TOutput> future) {
                this->processPendingReply(future, pendingReply, sourceId, messageCounter);
            });
        }
    }

    /** @brief Call the executor. */
    virtual Future<TOutput> callExecutor(binding::SerializedSample* requestData) = 0;

    /** @brief Max size of the reply message. */
    size_t maxReplySize_;
    /** @brief Identifier for human-friendly printouts. */
    binding::ReadableComponentIdentifier readableComponentId_;
    /** @brief The method to be called inside of the executor. */
    Method method_;
    /** @brief The method queue, which handles request processing. */
    MethodQueue& methodQueue_;
    /** @brief The E2E checker for the serialized arguments. */
    UniquePtr<e2e::IE2EChecker> argsChecker_;
    /** @brief The E2E protector for the method output. */
    UniquePtr<e2e::IE2EProtector> outputProtector_;
    /** @brief The output serializer. */
    UniquePtr<serializer::ISerializer<TOutput>> outputSerializer_;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERSERIALIZEDBASE_HPP
