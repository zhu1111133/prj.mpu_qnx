//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// Copyright © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_PIPC_METHODCLIENTSERIALIZEDBASE_HPP
#define COM_BINDING_PIPC_METHODCLIENTSERIALIZEDBASE_HPP

#include "ara/com/IProxyMethod.hpp"
#include "ara/core/error_code.h"
#include "binding/SerializedSample.hpp"
#include "binding_pipc/ProviderIdGenerator.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"
#include "pipc/loan/ClientConfiguration.hpp"
#include "pipc/rpc/LoanClientUntyped.hpp"
#include "pipc/sd/Runtime.hpp"
#include "serializer/AppErrorSerializers.hpp"
#include "serializer/ArgumentSerializerCarrier.hpp"
#include "serializer/IDeserializer.hpp"
#include "utils/Logger.hpp"

#include <ara/core/map.h>
#include <ara/core/pmr/self_managed_resource.h>
#include <limits>

namespace com
{
namespace binding_pipc
{
/**
 * @brief Base class for serialized method clients
 *
 * Provides callback routine variants and request map handling.
 * @tparam TOutput Output arg type
 * @tparam TArgs Input arg types
 */
template<typename TOutput, typename... TArgs>
class MethodClientSerializedBase : public ara::com::IProxyMethod<TOutput, TArgs...>
{
    static_assert(!std::is_polymorphic<TOutput>::value, "Polymorphic MethodOutput types not supported");

protected:
    template<typename T>
    using UniquePtr  = ara::com::UniquePtr<T>;
    using Logger     = com::utils::Logger;
    using E2ESMState = ara::com::e2e::SMState;
    // coverity[autosar_cpp14_m3_4_1_violation] Used in multiple places for ease of readability and maintainability
    using E2EErrc          = ara::com::e2e::E2EErrc;
    using PipcSamplePtr    = pipc::loan::SamplePtr<pipc::utils::Placeholder>;
    using PipcClient       = pipc::rpc::LoanClientUntyped<false>;
    using PipcClientConfig = pipc::loan::ClientConfiguration;
    using ReplyReceivedCbk = typename PipcClient::ReplyReceivedCbk;
    using BaseClass        = ara::com::IProxyMethod<TOutput, TArgs...>;

    /**
     * @brief Small struct containing information for a single request.
     *
     */
    struct RequestInfo
    {
        RequestInfo(ara::core::Promise<TOutput>&& p) : promise(std::move(p))
        {
        }

        RequestInfo(RequestInfo&& other) : promise(std::move(other.promise)), e2eCounter(other.e2eCounter)
        {
        }

        ara::core::Promise<TOutput> promise;
        uint32_t e2eCounter{0U};
    };

    using MapComp             = std::less<pipc::rpc::RequestId>;
    using MemoryResource      = ara::core::pmr::thread_safe_memory_resource;
    using SelfManagedResource = std::shared_ptr<ara::core::pmr::self_managed_resource>;
    template<typename T>
    using Alloc        = ara::core::pmr::polymorphic_allocator<T>;
    using MapAlloc     = Alloc<std::pair<const pipc::rpc::RequestId, RequestInfo>>;
    using PromiseAlloc = Alloc<TOutput>;

    /**
     * @brief Construct a new Method Client Serialized Base object for both SOME/IP and IPC deployment
     *
     * Doesn't use any special fields of the config, thus this works.
     * @tparam TContext     Exact type of the deployment context. Must match TMethodCfg
     * @tparam TMethodCfg      Exact type of the configuration. Must match TContext
     * @param context       Service information (Deployment Context).
     * @param methodConfig  Configuration parameter pack.
     * @param deserializer  The deserializer for output deserialization.
     * @param checker     The checker_ to check the arriving content.
     *
     * @todo
     * Currently methods with void output are generated as fire and forget
     */
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context' and 'methodConfig' are needed by constructor of impl-class.
    // - Parameters 'deserializer', 'protector' and 'checker' are not meant to be changed, so removing from constructor
    //   parameter list and adding a setter is not a viable option.
    // RULECHECKER_comment(2, 6, check_max_parameters, "Parameters needed at instantiation time. See rationale.", true)
    template<typename TContext, typename TMethodCfg>
    MethodClientSerializedBase(const TContext& context,
                               const TMethodCfg& methodConfig,
                               UniquePtr<serializer::IDeserializer<TOutput>>&& deserializer,
                               UniquePtr<e2e::IE2EProtector>&& protector,
                               UniquePtr<e2e::IE2EChecker>&& checker,
                               std::function<ara::core::ErrorCode(uint64_t, uint32_t)> resolveAppErrorCode)
        : BaseClass(),
          mapResource_(ara::core::pmr::calculate_map_capacity_in_bytes<pipc::rpc::RequestId, RequestInfo>(
              methodConfig.maxSlots())),
          maxRequestSize_(methodConfig.requestMaxSerializationSize() + binding::SerializedSample::GetTotalReserved()),
          maxResponseSize_(methodConfig.responseMaxSerializationSize() + binding::SerializedSample::GetTotalReserved()),
          methodClientImpl_(ProviderIdGenerator::Generate(context, methodConfig),
                            ReplyReceivedCbk::template create<decltype(&MethodClientSerializedBase::onPipcReplyReceived),
                                                              &MethodClientSerializedBase::onPipcReplyReceived>(*this),
                            pipc::sd::Runtime::GetInstance(),
                            PipcClientConfig{maxRequestSize_ + maxResponseSize_, methodConfig.maxSlots()},
                            maxRequestSize_),
          outputDeserializer(std::move(deserializer)),
          protector_(std::move(protector)),
          checker_(std::move(checker)),
          // coverity[cert_exp34_c_violation] The Adaptive Studio will check for valid configuration so conversion of methodConfig.name() to c_str cannot be nullptr in the code.
          // coverity[NULL_RETURNS] The Adaptive Studio will check for valid configuration so conversion of methodConfig.name() to c_str cannot be nullptr in the code.
          readableComponentId_({context, methodConfig.name()->c_str()}),
          resolveAppErrorCode_(resolveAppErrorCode)
    {
        this->methodClientImpl_.registerServerAvailabilityCbk(
            PipcClient::ServerAvailabilityCmd::template create<
                decltype(&MethodClientSerializedBase::onServerAvailabilityChange),
                &MethodClientSerializedBase::onServerAvailabilityChange>(*this));
        // Set initial SM state to kNoData in case we have a valid E2E checker
        if (checker_ && (checker_->getE2EHeaderLength() != 0UL))
        {
            this->smState = E2ESMState::kNoData;
        }
    }

    void init() override
    {
        methodClientImpl_.doRegistration();
    }

    void deinit() override
    {
        methodClientImpl_.doUnregistration();
    }

    /**
     * @brief Send a request sample to the server.
     *
     * @return ara::core::Future<TOutput> A future to handle incoming responses.
     */
    ara::core::Future<TOutput> sendRequest(binding::SerializedSample& sample,
                                           PipcSamplePtr&& samplePtr,
                                           ara::core::Promise<TOutput>&& promise)
    {
        RequestInfo requestInfo{std::move(promise)};
        e2e::ProtectStatus protectStatus = this->protector_->protect(e2e::MessageType::kRequest,
                                                                     e2e::MessageResult::kOk,
                                                                     requestInfo.e2eCounter,
                                                                     sample.payload(),
                                                                     sample.payloadSize());

        if (EXPECT_UNLIKELY((protectStatus != e2e::ProtectStatus::kOk)
                            && (protectStatus != e2e::ProtectStatus::kProtectDisabled)))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Protect function failed (protectStatus :" << static_cast<uint32_t>(protectStatus) << ")";
            // @ID{[SWS_CM_EXT_10440]}
            requestInfo.promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
            return requestInfo.promise.get_future();
        }

        {
            // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
            std::lock_guard<typename PipcClient::Mutex> lock{this->methodClientImpl_.getMutex()};
            if (this->methodClientImpl_.isConnected())
            {
                pipc::rpc::RequestId requestId{0U};
                pipc::ReturnCode result = this->methodClientImpl_.sendRequest(std::move(samplePtr),
                                                                              requestId,
                                                                              pipc::utils::NoLock{});

                if (EXPECT_UNLIKELY(result != pipc::ReturnCode::kOk))
                {
                    Logger::GetInstance().LogError()
                        << this->readableComponentId_
                        << " Sending message failed with pipc error code: " << pipc::ToString(result);
                    // @ID{[SWS_CM_EXT_10440]}
                    requestInfo.promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
                    return requestInfo.promise.get_future();
                }

                auto future{requestInfo.promise.get_future()};
                this->requestMap_.emplace(std::make_pair(requestId, std::move(requestInfo)));
                return future;
            }
            else if (atLeastOnceConnected_)
            {
                Logger::GetInstance().LogError()
                    << this->readableComponentId_ << " Sending message failed because server is not available";
                requestInfo.promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
                return requestInfo.promise.get_future();
            }
            else
            {
                // Set the promise error if another request comes while there's one in the buffer
                if (this->buffer_)
                {
                    Logger::GetInstance().LogWarn()
                        << this->readableComponentId_
                        << " Overriding send buffer and invalidating future of previous method call";
                    this->buffer_->requestInfo.promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
                }
                // Now buffer the new request and return its future
                this->buffer_.emplace(std::move(samplePtr), std::move(requestInfo));
                return this->buffer_->requestInfo.promise.get_future();
            }
        }
    }

    /**
     * @brief onPipcReplyReceived for serialized output type.
     *
     * @param samplePtr Sample ptr containing serialized data.
     * @param requestId Request ID the response is associated with.
     * @param isAppError Reference to the flag if error is valid ApApplicationError.
     */
    void onPipcReplyReceived(PipcSamplePtr&& samplePtr, pipc::rpc::RequestId requestId, bool isAppError)
    {
        auto foundPair{this->requestMap_.find(requestId)};
        if (EXPECT_UNLIKELY((foundPair == this->requestMap_.end())))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " Received reply with unknown requestId: " << requestId;
            return;
        }

        RequestInfo& foundRequestInfo = foundPair->second;

        if (samplePtr)
        {
            /*
            Rationale for RULECHECKER_comment check_reinterpret_cast below:
            The parameter 'samplePtr' contains a 'ipc::loan::SamplePtr<pipc::utils::Placeholder>' object, which is
            represented internally by a 'unique_ptr<Placeholder,...>'. The local 'samplePtr' variable holds, so to
            speak, a generic pointer to any sample type. For this reason, the following reinterpret-cast is well defined.
            */
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "A generic sample pointer is interpreted as a more specific SerializedSample pointer. See rationale.", true)
            auto& sample = *reinterpret_cast<binding::SerializedSample*>(samplePtr.get());

            e2e::MessageResult msgResult{(isAppError ? e2e::MessageResult::kError : e2e::MessageResult::kOk)};
            com::e2e::InternalResult checkResult = checker_->check(e2e::MessageType::kResponse,
                                                                   msgResult,
                                                                   foundRequestInfo.e2eCounter,
                                                                   sample.payload(),
                                                                   sample.payloadSize());
            this->smState                        = checkResult.smStatus;

            E2EErrc errorCode{static_cast<E2EErrc>(checkResult)};

            // In case the E2E counter is different, no further processing is done.[SWS_CM_EXT_10465_1]
            if (errorCode == E2EErrc::kOk)
            {
                if (!isAppError)
                {
                    receivedValue(sample, foundRequestInfo);
                }
                else
                {
                    receivedAppError(sample, foundRequestInfo);
                }
            }
            else
            {
                foundRequestInfo.promise.SetError(errorCode);
            }
        }
        else
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " The server replied with a generic error.";
            foundRequestInfo.promise.SetError(ara::com::ComErrc::kCommunicationStackError);
        }

        // Remove entry from map.
        static_cast<void>(this->requestMap_.erase(foundPair));
    }

    /**
     * @brief receivedValue for a non-void serialized output type.
     *
     * @param sample Sample containing serialized data.
     * @param request Request info the response is associated with.
     */
    template<typename TRequestInfo,
             typename T                                                   = TOutput,
             typename std::enable_if<!std::is_void<T>::value, bool>::type = true>
    void receivedValue(binding::SerializedSample& sample, TRequestInfo& request)
    {
        TOutput output{};
        uint32_t readbytes{};
        size_t e2eHeaderLength{checker_->getE2EHeaderLength()};

        if (sample.payloadSize() < e2eHeaderLength)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << "Value will be wrap. [sample.payloadSize():" << sample.payloadSize()
                << " e2eHeaderLength:" << e2eHeaderLength << "]";
            request.promise.SetError(ara::com::ComErrc::kCommunicationStackError);
            return;
        }
        size_t length{sample.payloadSize() - e2eHeaderLength};
        if (length > std::numeric_limits<uint32_t>::max())
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << "Value will lead to data loss. [sample.payloadSize():" << sample.payloadSize()
                << " e2eHeaderLength:" << e2eHeaderLength << "]";
            request.promise.SetError(ara::com::ComErrc::kCommunicationStackError);
            return;
        }

        // rational for the rulechecker below: in the first case, even if the argument is over uint32_t max value,
        // capping is intended (to avoid un allowed values). if the size of the sample is below the minimum value
        // accepted for size_t, then the value is set to 0.
        if (outputDeserializer->deserialize(
                sample.payload(e2eHeaderLength),
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uin32_t or beyond the min of size_t.
                static_cast<uint32_t>(sample.payloadSize() - e2eHeaderLength),
                &output,
                readbytes))
        {
            request.promise.set_value(output);
        }
        else
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " Deserialization on reply reception failed.";
            request.promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
        }
    }

    /**
     * @brief receivedValue for a void output type.
     *
     * @param request Request info the response is associated with.
     */
    template<typename TRequestInfo, typename T = TOutput, typename std::enable_if<std::is_void<T>::value, bool>::type = true>
    void receivedValue(binding::SerializedSample&, TRequestInfo& request)
    {
        request.promise.set_value();
    }

    /**
     * @brief receivedAppError for serialized application error.
     *
     * @param sample Sample containing serialized data.
     * @param request Request ID the response is associated with.
     */
    template<typename TRequestInfo>
    void receivedAppError(binding::SerializedSample& sample, TRequestInfo& request)
    {
        uint32_t readbytes{};
        serializer::AppError appError{};
        size_t e2eHeaderLength{checker_->getE2EHeaderLength()};
        size_t bufSize{sample.payloadSize() - e2eHeaderLength};
        if (bufSize > std::numeric_limits<uint32_t>::max())
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << "Value will lead to data loss. [sample.payloadSize():" << sample.payloadSize()
                << ", e2eHeaderLength:" << e2eHeaderLength << "]";
            request.promise.SetError(ara::com::ComErrc::kCommunicationStackError);
            return;
        }
        if (serializer::appErrorDeserialize(appError,
                                            sample.payload(e2eHeaderLength),
                                            static_cast<uint32_t>(bufSize),
                                            readbytes))
        {
            auto error{resolveAppErrorCode_(appError.domain, static_cast<uint32_t>(appError.code))};
            request.promise.SetError(error);
        }
        else
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " Deserialization of application error reception failed.";
            request.promise.SetError(ara::com::ComErrc::kCommunicationStackError);
        }
    }

    /**
     * @brief Callback invoked when the server availability changes - offline/online.
     *
     * @param available Whether the server has become available.
     */
    void onServerAvailabilityChange(bool available)
    {
        if (!available)
        {
            for (auto& request : this->requestMap_)
            {
                request.second.promise.SetError(ara::com::ComErrc::kCommunicationLinkError);
            }
            this->requestMap_.clear();
        }
        else
        {
            if (buffer_)
            {
                pipc::rpc::RequestId requestId{0U};
                pipc::ReturnCode result = this->methodClientImpl_.sendRequest(std::move(buffer_->samplePtr),
                                                                              requestId,
                                                                              pipc::utils::NoLock{});

                if (result == pipc::ReturnCode::kOk)
                {
                    this->requestMap_.emplace(std::make_pair(requestId, std::move(buffer_->requestInfo)));
                }
                else
                {
                    Logger::GetInstance().LogError()
                        << this->readableComponentId_
                        << " Sending message failed with pipc error code: " << pipc::ToString(result);
                    buffer_->requestInfo.promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
                }
                buffer_.reset();
            }

            atLeastOnceConnected_ = true;
        }
    }

    /**
     * @brief Getter for E2E state machine state.
     * @return E2ESMState The current state of the E2E state machine.
     */
    E2ESMState GetE2EStateMachineState() const noexcept override
    {
        return smState;
    }

    /**
     * @brief Create a Promise object
     *
     * @return ara::core::Result<ara::core::Promise<TOutput>>
     */
    ara::core::Result<ara::core::Promise<TOutput>> createPromise()
    {
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(promiseMutex_);
        if (promiseResource_->probe_allocation(requiredPromiseStorage_))
        {
            ara::core::Promise<TOutput> promise(std::allocator_arg, promiseAllocator_);
            return ara::core::Result<ara::core::Promise<TOutput>>::FromValue(std::move(promise));
        }
        else
        {
            return ara::core::Result<ara::core::Promise<TOutput>>::FromError(ara::com::ComErrc::kMaxSamplesExceeded);
        }
    }

    /** @brief Buffered Request data */
    struct BufferedReq
    {
        BufferedReq(pipc::loan::SamplePtr<pipc::utils::Placeholder>&& samplePtr, RequestInfo&& requestInfo)
            : samplePtr(std::move(samplePtr)), requestInfo(std::move(requestInfo))
        {
        }
        /** @brief The buffered samplePtr */
        pipc::loan::SamplePtr<pipc::utils::Placeholder> samplePtr;
        /** @brief The buffered request's promise */
        RequestInfo requestInfo;
    };

    /** @brief Mutex to protect concurrent promise creation. */
    std::mutex promiseMutex_{};
    /** @brief Required storage space to create a promise. */
    static constexpr size_t requiredPromiseStorage_{ara::core::pmr::get_size_of_promise_instance<TOutput>()};
    /** @brief The safe memory resource for map. */
    MemoryResource mapResource_;
    /** @brief Promise Memory resource. */
    SelfManagedResource promiseResource_{ara::core::pmr::self_managed_resource::CreateInstance(
        ara::core::pmr::get_storage_requirement_of_promise<TOutput, pipc::PIPC_MAX_CONCURRENT_CLIENT_REQUESTS>())};
    /** @brief The polymorphic allocator for map. */
    MapAlloc mapAllocator_{&mapResource_};
    /** @brief Promise allocator. */
    PromiseAlloc promiseAllocator_{promiseResource_.get()};
    /** @brief Associate incoming replies with a given requestId with the initial request. */
    ara::core::Map<pipc::rpc::RequestId, RequestInfo, MapComp, MapAlloc> requestMap_{mapAllocator_};
    /** @brief Most recent state of the E2E State Machine. */
    E2ESMState smState{E2ESMState::kStateMDisabled};
    /** @brief Stored maximum size of the request. */
    size_t maxRequestSize_;
    /** @brief Stored maximum size of the reply. */
    size_t maxResponseSize_;
    /** @brief The underlying pipc method client implementation. */
    PipcClient methodClientImpl_;
    /** @brief Deserializer for the method output. */
    UniquePtr<::com::serializer::IDeserializer<TOutput>> outputDeserializer;
    /** @brief E2E protector for protecting requests. */
    UniquePtr<e2e::IE2EProtector> protector_;
    /** @brief E2E checker for checking replies. */
    UniquePtr<e2e::IE2EChecker> checker_;
    /** @brief Identifier for human-readable printouts. */
    binding::ReadableComponentIdentifier readableComponentId_;
    /** @brief Buffer to store a pending request. */
    pipc::utils::Optional<BufferedReq> buffer_{};
    /** @brief Function pointer to the function to re-construct the received ErrorCode */
    std::function<ara::core::ErrorCode(uint64_t, uint32_t)> resolveAppErrorCode_;
    /** @brief true if the server was at least once connected. */
    bool atLeastOnceConnected_{false};
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODCLIENTSERIALIZEDBASE_HPP
