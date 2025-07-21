//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_PIPC_METHODSERVERSERIALIZEDBASE_HPP
#define COM_BINDING_PIPC_METHODSERVERSERIALIZEDBASE_HPP

#include "MethodServerBase.hpp"
#include "ara/com/ISkeletonMethod.hpp"
#include "ara/core/error_code.h"
#include "ara/core/pmr/internal/tlsf.h"
#include "ara/core/pmr/safe_memory_resource.h"
#include "binding/CallerClassSerialized.hpp"
#include "binding/MethodQueue.hpp"
#include "binding/ReadableComponentIdentifier.hpp"
#include "binding/SerializedSample.hpp"
#include "com/Types.hpp"
#include "config/Service.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"
#include "pipc/utils/Command.hpp"
#include "serializer/AppErrorSerializers.hpp"
#include "serializer/ISerializer.hpp"
#include "utils/Logger.hpp"

#include <limits>

namespace com
{
namespace binding_pipc
{
/**
 * @brief Base class for serialized method servers.
 *
 * @tparam TMethodQueue The type of the method queue.
 * @tparam TOutput Output arg type.
 * @tparam TArgs Input arg types.
 */
template<typename TMethodQueue, typename TOutput, typename... TArgs>
class MethodServerSerializedBase : public MethodServerBase<TOutput>, public ara::com::ISkeletonMethod<TOutput, TArgs...>
{
    static_assert(!std::is_polymorphic<TOutput>::value, "Polymorphic MethodOutput types not supported");
    using BaseClass  = MethodServerBase<TOutput>;
    using PipcServer = typename BaseClass::PipcServer;

protected:
    /** \brief Declarations for readability and forwarding to derived classes */
    using Command       = pipc::utils::Command<void(utils::Placeholder&)>;
    using Logger        = com::utils::Logger;
    using PipcSamplePtr = pipc::loan::SamplePtr<pipc::utils::Placeholder>;
    using Method        = typename ara::com::ISkeletonMethod<TOutput, TArgs...>::Method;
    // coverity[autosar_cpp14_m3_4_1_violation] The declaration is needed here for better readability.
    using E2EErrc     = ara::com::e2e::E2EErrc;
    using RpcRequest  = pipc::rpc::RequestMsg<pipc::loan::LoanId>;
    using MemResource = ara::core::pmr::thread_safe_memory_resource;

    /** @brief Constructor for all deployments. */
    // RULECHECKER_comment(2, 7, check_max_parameters, "Constructor of the FieldSubscriberSerialized class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    template<typename TContext, typename TConfig>
    MethodServerSerializedBase(const TContext& context,
                               const TConfig& methodConfig,
                               TMethodQueue& methodQueue,
                               UniquePtr<e2e::IE2EChecker>&& argsChecker,
                               UniquePtr<e2e::IE2EProtector>&& outputProtector,
                               UniquePtr<serializer::ISerializer<TOutput>> outputSerializer,
                               std::function<void(ara::core::ErrorCode)> abortIfInvalidErrorCode)
        : BaseClass(context,
                    methodConfig,
                    methodConfig.requestMaxSerializationSize() + binding::SerializedSample::GetTotalReserved(),
                    methodConfig.responseMaxSerializationSize() + binding::SerializedSample::GetTotalReserved()),
          ara::com::ISkeletonMethod<TOutput, TArgs...>(),
          maxReplySize_(methodConfig.responseMaxSerializationSize() + binding::SerializedSample::GetTotalReserved()),
          // coverity[cert_exp34_c_violation] The Adaptive Studio will check for valid configuration so conversion of methodConfig.name() to c_str cannot be nullptr in the code.
          // coverity[NULL_RETURNS] The Adaptive Studio will check for valid configuration so conversion of methodConfig.name() to c_str cannot be nullptr in the code.
          readableComponentId_{context, methodConfig.name()->c_str()},
          methodQueue_(methodQueue),
          argsChecker_(std::move(argsChecker)),
          outputProtector_(std::move(outputProtector)),
          outputSerializer_(std::move(outputSerializer)),
          abortIfInvalidErrorCode_(abortIfInvalidErrorCode)
    {
        this->pipcServer_.registerRequestReceivedCbk(
            {pipc::utils::CreateWithLambda{},
             [](MethodServerSerializedBase& obj) {
                 auto processCmd
                     = TMethodQueue::Command::template create<decltype(&MethodServerSerializedBase::processNextRequest),
                                                              &MethodServerSerializedBase::processNextRequest>(obj);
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
     * @param request the rpc request.
     * @param ptr pointer to the reply.
     * @param sourceId parameter required for E2E.
     * @param messageCounter parameter required for E2E.
     */
    // RULECHECKER_comment(1, 5, check_max_parameters, "Procedure processPendingReply() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    void processPendingReply(Future<TOutput>& future,
                             RpcRequest request,
                             void* ptr,
                             uint32_t sourceId,
                             uint32_t messageCounter)
    {
        bool isAppError{false};
        auto outputPtr{static_cast<binding::SerializedSample*>(ptr)};
        auto valid{writeOutput(sourceId, messageCounter, future, isAppError, *outputPtr)};
        this->pipcServer_.reply(request, valid, isAppError);
    }

    /**
     * @brief Write the given Error into shm.
     *
     * @param error Const reference to the error to write into shm.
     * @param isAppError Reference to the flag if error is valid ApApplicationError.
     * @param serializedOutput Reference to the output in shm.
     * @return true If the output was written successfully, false if not.
     */
    bool writeAppErrorOutput(ara::core::ErrorCode error, bool& isAppError, binding::SerializedSample& serializedOutput)
    {
        Logger::GetInstance().LogError() << this->readableComponentId_
                                         << " Error occurred during Method execution: " << error.Message();

        if (abortIfInvalidErrorCode_ == nullptr)
        {
            return false;
        }

        // Check for app error validity (modelled ApApplicationError) and abort if invalid
        abortIfInvalidErrorCode_(error);
        isAppError = true;

        // Serialize application error
        serializer::AppError appError{error.Domain().Id(), error.Value()};
        // coverity[autosar_cpp14_a4_7_1_violation] maxReplySize_ is bigger than GetHeaderSize(), so no wrap occurs.
        size_t maxSize{this->maxReplySize_ - binding::SerializedSample::GetHeaderSize()};
        // coverity[autosar_cpp14_a4_7_1_violation] Data loss is not caused because the maximum length of E2E header is 20.
        uint32_t e2eHeaderLen{static_cast<uint32_t>(outputProtector_->getE2EHeaderLength())};
        // coverity[autosar_cpp14_a4_7_1_violation] Data loss is not caused because minBufferSize is 19, the maximum length of E2E header is 20 and SOMEIP_HEADER_SIZE is 8.
        if (!serializedOutput.resize(serializer::minBufferSize + e2eHeaderLen
                                         + binding::SerializedSample::SOMEIP_HEADER_SIZE,
                                     maxSize))
        {
            Logger::GetInstance().LogError() << this->readableComponentId_
                                             << " Cannot serialize application error into shared memory!\n"
                                                "Required "
                                             << serializer::minBufferSize << ", configured " << this->maxReplySize_
                                             << ".\nConsider increasing sample size.";
            return false;
        }

        if (!serializer::appErrorSerialize(
                appError,
                serializedOutput.payload(e2eHeaderLen),
                // coverity[autosar_cpp14_a4_7_1_violation] No data loss occurs because payloadSize must be bigger than e2eHeaderLen.
                (static_cast<uint32_t>(serializedOutput.payloadSize()) - e2eHeaderLen)))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Cannot serialize application error into shared memory!\n"
                   "Required "
                << serializer::minBufferSize << ", available " << serializedOutput.size() << ".\n";
            return false;
        }
        return true;
    }

    /**
     * @brief Write the given Value into shm for method with non-void return.
     *
     * @param result Result of the future containing the output.
     * @param serializedOutput Reference to the output in shm.
     * @return true If the output was written successfuly, false if not.
     */
    template<typename TResult, typename T = TOutput, typename std::enable_if<!std::is_void<T>::value, bool>::type = true>
    bool writeValueOutput(TResult& result, binding::SerializedSample& serializedOutput)
    {
        const T& output = result.Value();
        uint32_t outputSize{outputSerializer_->computeSerializedSize(&output)};
        // coverity[autosar_cpp14_a4_7_1_violation] The maximum value of the return getE2EHeaderLength() is 20, so it will never exceed the limit.
        uint32_t serializeStart{static_cast<uint32_t>(outputProtector_->getE2EHeaderLength()
                                                      + binding::SerializedSample::SOMEIP_HEADER_SIZE)};
        // coverity[autosar_cpp14_a4_7_1_violation] maxReplySize_ is bigger than GetHeaderSize(), so no wrap occurs.
        size_t maxSize{this->maxReplySize_ - binding::SerializedSample::GetHeaderSize()};
        if (std::numeric_limits<uint32_t>::max() - outputSize < serializeStart)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << "Value will be wrap. [outputSize:" << outputSize
                << " serializeStart:" << serializeStart << "]";
            return false;
        }
        uint32_t totalSize{outputSize + serializeStart};
        if (!serializedOutput.resize(totalSize, maxSize))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Cannot serialize method output into shared memory!\n"
                   "Required "
                << totalSize << ", configured " << this->maxReplySize_ << ".\nConsider increasing sample size.";
            return false;
        }
        if (!outputSerializer_->serialize(serializedOutput.data(serializeStart), outputSize, &output))
        {
            // Errors printed by generated serializers
            return false;
        }
        return true;
    }

    /**
     * @brief Write the given Value into shm for method with void return.
     *
     * @param serializedOutput Reference to the output in shm.
     * @return true If the output was written successful, false if not.
     */
    template<typename TResult, typename T = TOutput, typename std::enable_if<std::is_void<T>::value, bool>::type = true>
    bool writeValueOutput(TResult&, binding::SerializedSample& serializedOutput)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] The maximum value of the return getE2EHeaderLength() is 20, so it will never exceed the limit.
        uint32_t e2eHeaderLen{static_cast<uint32_t>(outputProtector_->getE2EHeaderLength())};
        // coverity[autosar_cpp14_a4_7_1_violation] maxReplySize_ is bigger than GetHeaderSize(), so no wrap occurs.
        size_t maxSize{this->maxReplySize_ - binding::SerializedSample::GetHeaderSize()};
        size_t totalSize{e2eHeaderLen + binding::SerializedSample::SOMEIP_HEADER_SIZE};
        if (!serializedOutput.resize(totalSize, maxSize))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Cannot serialize method output into shared memory!\n"
                   "Required "
                << totalSize << ", configured " << this->maxReplySize_ << ".\nConsider increasing sample size.";
            return false;
        }
        return true;
    }

    /**
     * @brief Write either the output or the error of the future into shm.
     *
     * @param sourceId Value from the E2E check.
     * @param messageCounter Value from the E2E check.
     * @param future Future containing the output.
     * @param serializedOutput Reference to the output in shm.
     * @return true If the output was written successful, false if not.
     */
    // RULECHECKER_comment(1, 5, check_max_parameters, "Function writeOutput() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    bool writeOutput(uint32_t sourceId,
                     uint32_t messageCounter,
                     Future<TOutput>& future,
                     bool& isAppError,
                     binding::SerializedSample& serializedOutput)
    {
        auto result{future.GetResult()};
        bool isSuccess{false};
        e2e::MessageResult msgResult{e2e::MessageResult::kError};
        if (!result.HasValue())
        {
            isSuccess = writeAppErrorOutput(result.Error(), isAppError, serializedOutput);
        }
        else
        {
            msgResult = e2e::MessageResult::kOk;
            isSuccess = writeValueOutput(result, serializedOutput);
        }
        if (!isSuccess)
        {
            return false;
        }

        e2e::ProtectStatus protectStatus = outputProtector_->protect(e2e::MessageType::kResponse,
                                                                     msgResult,
                                                                     sourceId,
                                                                     messageCounter,
                                                                     serializedOutput.payload(),
                                                                     serializedOutput.payloadSize());
        if ((protectStatus != e2e::ProtectStatus::kOk) && (protectStatus != e2e::ProtectStatus::kProtectDisabled))
        {
            // TODO: How can a protect fail, if the check was successful?
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " Protect function for method write app error failed (protectStatus :"
                << static_cast<uint32_t>(protectStatus) << ")";
            return false;
        }
        return true;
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
        E2EErrc errorCode = static_cast<E2EErrc>(this->argsChecker_->check(e2e::MessageType::kRequest,
                                                                           e2e::MessageResult::kOk,
                                                                           dataId,
                                                                           sourceId,
                                                                           messageCounter,
                                                                           dataPtrs.first->payload(),
                                                                           dataPtrs.first->payloadSize()));

        if (EXPECT_UNLIKELY(errorCode != E2EErrc::kOk))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << "E2E check failed with error: " << static_cast<uint32_t>(errorCode);
            /* @ID{[SWS_CM_EXT_00131_1]} */
            this->methodQueue_.invokeE2EErrorHandler(errorCode, dataId, messageCounter);

            // TODO: Send back an E2E error, further investigation needed
            /* @ID{[SWS_CM_EXT_90481_2]} */
            this->pipcServer_.reply(request, false, false);
            return;
        }

        Future<TOutput> future{callExecutor(dataPtrs.first)};
        if (EXPECT_UNLIKELY(!future.valid()))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Deserialization error or method caller function has not returned a valid future";
            // TODO: Send back an error, further investigation needed
            this->pipcServer_.reply(request, false, false);
            return;
        }

        if (future.is_ready())
        {
            bool isAppError{false};
            auto validReply{this->writeOutput(sourceId, messageCounter, future, isAppError, *dataPtrs.second)};
            this->pipcServer_.reply(request, validReply, isAppError);
        }
        else
        {
            // coverity[autosar_cpp14_m0_1_3_violation] The mutex lock is used as it acts as a lock guard.
            std::lock_guard<std::mutex> lk(callableMutex_);
            if (callableResource_.probe_allocation(requiredCallableSize_))
            {
                auto ptr{dataPtrs.second};
                FutureCallable cw{this, request, ptr, sourceId, messageCounter};
                future.then(callableAllocator_, cw);
            }
            else
            {
                Logger::GetInstance().LogError() << "Memory resource is occupied.";
                this->pipcServer_.reply(request, false, false);
            }
        }
    }

    struct FutureCallable
    {
        /** @brief MethodServerSerializedBase object. */
        MethodServerSerializedBase* obj{};
        /** @brief Method request info. */
        typename PipcServer::RpcRequest request{};
        /** @brief Shared memory pointer of the method. */
        binding::SerializedSample* ptr{};
        /** @brief SourceId of the method. */
        uint32_t sourceId{};
        /** @brief MessageCounter of the method. */
        uint32_t messageCounter{};

        void operator()(Future<TOutput> future)
        {
            obj->processPendingReply(future, request, ptr, sourceId, messageCounter);
        }
    };

    /** @brief Mutex to protect concurrent continuations. */
    std::mutex callableMutex_{};
    /** @brief The required callable size. */
    static constexpr size_t requiredCallableSize_{ara::core::pmr::get_size_of_callable_instance<FutureCallable>()};
    /** @brief The callable resource. */
    MemResource callableResource_{
        ara::core::pmr::get_storage_requirement_of_callable<FutureCallable, pipc::PIPC_MAX_PENDING_RPC_REQUESTS>()};
    /** @brief The callable allocator. */
    ara::core::pmr::polymorphic_allocator<FutureCallable> callableAllocator_{&callableResource_};

    /** @brief Call the executor. */
    virtual Future<TOutput> callExecutor(binding::SerializedSample* requestData) = 0;

    /** @brief Max size of the reply message. */
    size_t maxReplySize_;
    /** @brief Identifier for human-friendly printouts. */
    binding::ReadableComponentIdentifier readableComponentId_;
    /** @brief The method to be called inside of the executor. */
    Method method_{};
    /** @brief The method queue, which handles request processing. */
    TMethodQueue& methodQueue_;
    /** @brief The E2E checker for the serialized arguments. */
    UniquePtr<e2e::IE2EChecker> argsChecker_;
    /** @brief The E2E protector for the method output. */
    UniquePtr<e2e::IE2EProtector> outputProtector_;
    /** @brief The output serializer. */
    UniquePtr<serializer::ISerializer<TOutput>> outputSerializer_;
    /** @brief Function pointer to the function to check for modelled application errors */
    std::function<void(ara::core::ErrorCode)> abortIfInvalidErrorCode_;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERSERIALIZEDBASE_HPP
