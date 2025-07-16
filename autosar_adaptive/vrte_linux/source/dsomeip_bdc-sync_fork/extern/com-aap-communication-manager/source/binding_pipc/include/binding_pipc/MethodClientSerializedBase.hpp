/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODCLIENTSERIALIZEDBASE_HPP
#define COM_BINDING_PIPC_METHODCLIENTSERIALIZEDBASE_HPP

#include "ara/com/IProxyMethod.hpp"
#include "binding/SerializedSample.hpp"
#include "binding_pipc/ProviderIdGenerator.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"
#include "pipc/rpc/LoanClientUntyped.hpp"
#include "pipc/sd/Runtime.hpp"
#include "serializer/ArgumentSerializerCarrier.hpp"
#include "serializer/IDeserializer.hpp"
#include "utils/Logger.hpp"

#include <map>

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
    using UniquePtr        = ara::com::UniquePtr<T>;
    using Logger           = com::utils::Logger;
    using E2ESMState       = ara::com::e2e::SMState;
    using E2EErrc          = ara::com::e2e::E2EErrc;
    using PipcSamplePtr    = pipc::loan::SamplePtr<pipc::utils::Placeholder>;
    using PipcClient       = pipc::rpc::LoanClientUntyped<std::is_void<TOutput>::value>;
    using ReplyReceivedCbk = typename PipcClient::ReplyReceivedCbk;

    /**
     * @brief Construct a new Method Client Serialized Base object for both SOME/IP and IPC deployment
     *
     * Doesn't use any special fields of the config, thius this works.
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
    template<typename TContext, typename TMethodCfg>
    MethodClientSerializedBase(const TContext& context,
                               const TMethodCfg& methodConfig,
                               UniquePtr<serializer::IDeserializer<TOutput>>&& deserializer,
                               UniquePtr<e2e::IE2EProtector>&& protector,
                               UniquePtr<e2e::IE2EChecker>&& checker)
        : maxRequestSize_(methodConfig.requestMaxSerializationSize + binding::SerializedSample::GetHeaderSize()),
          maxResponseSize_(methodConfig.responseMaxSerializationSize + binding::SerializedSample::GetHeaderSize()),
          methodClientImpl_(ProviderIdGenerator::Generate(context, methodConfig),
                            ReplyReceivedCbk::template Create<MethodClientSerializedBase,
                                                              &MethodClientSerializedBase::onPipcReplyReceived>(this),
                            pipc::sd::Runtime::GetInstance(),
                            maxRequestSize_ + maxResponseSize_,
                            maxRequestSize_),
          outputDeserializer(std::move(deserializer)),
          protector_(std::move(protector)),
          checker_(std::move(checker)),
          readableComponentId_({context, methodConfig.methodName}),
          buffer_()
    {
        this->methodClientImpl_.registerServerAvailabilityCbk(
            PipcClient::ServerAvailabilityCmd::template Create<MethodClientSerializedBase,
                                                               &MethodClientSerializedBase::onServerAvailabilityChange>(
                this));
        // Set initial SM state to kNoData in case we have a valid E2E checker
        if (checker_ && checker_->getE2EHeaderLength() != 0UL)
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
    ara::core::Future<TOutput> sendRequest(binding::SerializedSample& sample, PipcSamplePtr&& samplePtr)
    {
        RequestInfo requestInfo;
        e2e::ProtectStatus protectStatus = this->protector_->protect(e2e::MessageType::kRequest,
                                                                     e2e::MessageResult::kOk,
                                                                     requestInfo.e2eCounter,
                                                                     sample.data(),
                                                                     sample.size());

        if (EXPECT_UNLIKELY(protectStatus != e2e::ProtectStatus::kOk
                            && protectStatus != e2e::ProtectStatus::kProtectDisabled))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Protect function failed (protectStatus :" << static_cast<uint32_t>(protectStatus) << ")";
            // @ID{[SWS_CM_10440]}
            requestInfo.promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
            return requestInfo.promise.get_future();
        }

        std::lock_guard<typename PipcClient::Mutex> lock{this->methodClientImpl_.getMutex()};
        if (this->methodClientImpl_.isConnected())
        {
            pipc::rpc::RequestId requestId = 0U;
            pipc::ReturnCode result        = this->methodClientImpl_.sendRequest(std::move(samplePtr),
                                                                          requestId,
                                                                          pipc::utils::NoLock{});

            if (EXPECT_UNLIKELY(result != pipc::ReturnCode::kOk))
            {
                Logger::GetInstance().LogError()
                    << this->readableComponentId_
                    << " Sending message failed with pipc error code: " << pipc::ToString(result);
                // @ID{[SWS_CM_10440]}
                requestInfo.promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
                return requestInfo.promise.get_future();
            }

            auto future                  = requestInfo.promise.get_future();
            this->requestMap_[requestId] = std::move(requestInfo);
            return future;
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

    /**
     * @brief onPipcReplyReceived for a non-void serialized output type.
     *
     * @tparam T Selection parameter to determine if output type is void.
     * @tparam std::enable_if<!std::is_void<T>::value>::type
     * @param samplePtr Sample ptr containing serialized data.
     * @param requestId Request ID the response is associated with
     */
    template<typename T = TOutput, typename = typename std::enable_if<!std::is_void<T>::value>::type>
    void onPipcReplyReceived(PipcSamplePtr&& samplePtr, pipc::rpc::RequestId requestId)
    {
        auto foundPair = this->requestMap_.find(requestId);
        if (EXPECT_UNLIKELY((foundPair == this->requestMap_.end())))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " Received reply with unknown requestId: " << requestId;
            return;
        }

        RequestInfo& foundRequestInfo = foundPair->second;

        if (samplePtr)
        {
            auto& sample                         = *reinterpret_cast<binding::SerializedSample*>(samplePtr.get());
            com::e2e::InternalResult checkResult = checker_->check(e2e::MessageType::kResponse,
                                                                   e2e::MessageResult::kOk,
                                                                   foundRequestInfo.e2eCounter,
                                                                   sample.data(),
                                                                   sample.size());
            this->smState                        = checkResult.smStatus;

            E2EErrc errorCode = static_cast<E2EErrc>(checkResult);
            if (errorCode == E2EErrc::kOk)
            {
                T output{};
                uint32_t readbytes;
                size_t e2eHeaderLength = checker_->getE2EHeaderLength();

                if (outputDeserializer->deserialize(sample.data() + e2eHeaderLength,
                                                    static_cast<uint32_t>(sample.size() - e2eHeaderLength),
                                                    &output,
                                                    &readbytes))
                {
                    foundRequestInfo.promise.set_value(output);
                }
                else
                {
                    Logger::GetInstance().LogError()
                        << this->readableComponentId_ << " Deserialization on reply reception failed.";
                    foundRequestInfo.promise.SetError(ara::com::ComErrc::kCommunicationStackError);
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

    // TODO the function is not used currently (will be checked when we enable void output methods)
    /**
     * @brief Callback implementation for void outputs.
     *
     * @param executedOk The input argument, indicating if the method call was properly executed or not.
     * @param requestId The callback is being called with a specific request ID coming from the transport.
     */
    // template<typename T = TOutput, typename = typename std::enable_if<std::is_void<T>::value>::type>
    // void onPipcReplyReceived(pipc::utils::Optional<void> executedOk, pipc::rpc::RequestId requestId)
    // {

    //     auto foundPair = requestMap_.find(requestId);
    //     if (EXPECT_UNLIKELY(foundPair == requestMap_.end()))
    //     {
    //         Logger::GetInstance().LogWarn()
    //             << this->readableComponentId_ << " Received reply with unknown requestId: " << requestId;
    //         return;
    //     }

    //     RequestInfo& foundRequestInfo = foundPair->second;

    //     if (executedOk)
    //     {
    //         foundRequestInfo.promise.set_value();
    //     }
    //     else
    //     {
    //         Logger::GetInstance().LogError()
    //             << this->readableComponentId_ << " The server replied with a generic error.";
    //         foundRequestInfo.promise.SetError(ara::com::ComErrc::kCommunicationStackError);
    //     }
    //     requestMap_.erase(foundPair);
    // }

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
                pipc::rpc::RequestId requestId = 0U;
                pipc::ReturnCode result        = this->methodClientImpl_.sendRequest(std::move(buffer_->samplePtr),
                                                                              requestId,
                                                                              pipc::utils::NoLock{});

                if (result == pipc::ReturnCode::kOk)
                {
                    this->requestMap_[requestId] = std::move(buffer_->requestInfo);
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
     * @brief Small struct containing information for a single request.
     *
     */
    struct RequestInfo
    {
        ara::core::Promise<TOutput> promise;
        uint32_t e2eCounter{0U};
    };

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

    /** @brief Associate incoming replies with a given requestId with the initial request. */
    std::map<pipc::rpc::RequestId, RequestInfo> requestMap_;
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
    pipc::utils::Optional<BufferedReq> buffer_;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODCLIENTSERIALIZEDBASE_HPP
