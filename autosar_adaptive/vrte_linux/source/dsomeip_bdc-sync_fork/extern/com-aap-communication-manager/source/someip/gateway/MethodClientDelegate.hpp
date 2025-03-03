/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_METHOD_CLIENT_DELEGATE_HPP
#define COM_SOMEIP_METHOD_CLIENT_DELEGATE_HPP

#include "Runtime.hpp"
#include "Types.hpp"
#include "ara/core/map.h"
#include "binding/SerializedSample.hpp"
#include "pipc/rpc/LoanClientUntyped.hpp"
#include "pipc/sd/Runtime.hpp"
#include "someip/logger/someip_log.hpp"

namespace com
{
namespace someip
{
using Logger = com::someip::Logger;

/**
 * @brief Method client delegate implementation.
 *
 * The method client delegate acts as an method client on the local machine
 * and as an method server on the network.
 */
class MethodClientDelegate
{
    // For now we cannot have Methods with void returns.
    using MethodClient    = pipc::rpc::LoanClientUntyped<false>;
    using PipcRequestId   = pipc::rpc::RequestId;
    using PipcSamplePtr   = pipc::loan::SamplePtr<pipc::utils::Placeholder>;
    using SomeipRequestId = RequestId;
    using onPipcReplyCmd = pipc::utils::Command<void*, void(void*, PipcSamplePtr&& samplePtr, PipcRequestId requestId)>;
    using ServerAvailabilityCmd = MethodClient::ServerAvailabilityCmd;

public:
    /**
     * @brief Construct a new Method Client Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the method id.
     * @param serializationSize The maximum sample size for request and return storage.
     * @param methodId The method id.
     * @param runtime The some/ip runtime.
     */
    MethodClientDelegate(const PipcProviderId& baseProviderId,
                         size_t serializationSize,
                         MethodId methodId,
                         Runtime& runtime)
        : maxSampleSize_(serializationSize + binding::SerializedSample::GetHeaderSize()),
          methodClient_(PipcProviderId{baseProviderId, methodId},
                        onPipcReplyCmd::Create<MethodClientDelegate, &MethodClientDelegate::onPipcReply>(this),
                        pipc::sd::Runtime::GetInstance(),
                        maxSampleSize_ * 2UL,
                        maxSampleSize_),
          runtime_(runtime),
          serviceId_(baseProviderId->serviceId),
          majorVer_(baseProviderId->majorVersion),
          instanceId_(baseProviderId->instanceId),
          methodId_(methodId)
    {
        init();
    }

    /**
     * @brief Deinitialize the object.
     *
     * @remark
     * Is called during proxy delegate destruction to trigger thread synchronization
     * and prevent double deinit.
     */
    void deinit()
    {
        Logger::GetInstance().LogVerbose() << idString_ << ": Deinit";
        onServerAvailabilityChange(false);
        runtime_.unregisterMessageHandler(serviceId_, majorVer_, instanceId_, methodId_);
        methodClient_.doUnregistration();
    }

private:
    /** @brief Initialize the object. */
    void init()
    {
        idString_ = std::string("SIP MethodClientDelegate Id ") + std::to_string(static_cast<uint32_t>(serviceId_)) + std::string("|")
                    + std::to_string(static_cast<uint32_t>(instanceId_)) + std::string("|") + std::to_string(static_cast<uint32_t>(methodId_));
        Logger::GetInstance().LogVerbose() << idString_ << ": Ctor";
        methodClient_.registerServerAvailabilityCbk(
            ServerAvailabilityCmd::template Create<MethodClientDelegate,
                                                   &MethodClientDelegate::onServerAvailabilityChange>(this));
        runtime_.registerMessageHandler(serviceId_,
                                        majorVer_,
                                        instanceId_,
                                        methodId_,
                                        std::bind(&MethodClientDelegate::onSomeipRequest, this, std::placeholders::_1));
        methodClient_.doRegistration();
    }

    /**
     * @brief Function that will be called when we get a reply from the local Method Server.
     */
    void onPipcReply(PipcSamplePtr&& samplePtr, PipcRequestId requestId)
    {
        Logger::GetInstance().LogVerbose() << idString_ << "::onPipcReply: Got reply with requestId: " << requestId;

        auto it = requestIdMap_.find(requestId);
        if (it == requestIdMap_.end())
        {
            Logger::GetInstance().LogError() << idString_ << "::onPipcReply: Could not find requestId: " << requestId;
            return;
        }

        auto someipRequestId = it->second;

        // If we dont get a valid samplePtr that means that the server replied with an error.
        if (samplePtr)
        {
            Logger::GetInstance().LogVerbose() << idString_ << "::onPipcReply: sending Ok reply for: " << requestId;
            auto& sample = *reinterpret_cast<binding::SerializedSample*>(samplePtr.get());
            com::utils::const_array_ref<uint8_t> data(sample.data(), sample.size());
            runtime_
                .sendMethodReply(serviceId_, majorVer_, instanceId_, methodId_, someipRequestId, ReturnCode::E_OK, data);
        }
        else
        {
            Logger::GetInstance().LogVerbose() << idString_ << "::onPipcReply: sending Nok reply for: " << requestId;
            runtime_.sendMethodReply(serviceId_,
                                     majorVer_,
                                     instanceId_,
                                     methodId_,
                                     someipRequestId,
                                     ReturnCode::E_NOT_OK,
                                     nullptr);
        }

        requestIdMap_.erase(it);
    }

    /**
     * @brief Function that will be called when the local MethodServer state toggles (offline - online).
     */
    void onServerAvailabilityChange(bool available)
    {
        if (!available)
        {
            Logger::GetInstance().LogInfo() << idString_ << ": Local method server has gone offline.";
            for (auto it = requestIdMap_.begin(); it != requestIdMap_.end(); it++)
            {
                runtime_.sendMethodReply(serviceId_,
                                         majorVer_,
                                         instanceId_,
                                         methodId_,
                                         it->second,
                                         ReturnCode::E_NOT_OK,
                                         nullptr);
            }
            requestIdMap_.clear();
        }
    }

    /**
     * @brief Function that will be called when we have a request from the network.
     */
    void onSomeipRequest(const std::shared_ptr<ara::com::someip::message>& message)
    {
        auto payload         = message->get_payload();
        auto someipRequestId = message->get_request_id();

        Logger::GetInstance().LogVerbose()
            << idString_ << "::onSomeipRequest: Got request with someip request id: " << someipRequestId
            << " and a size of: " << payload.size();

        size_t maxPayloadSize = maxSampleSize_ - binding::SerializedSample::GetHeaderSize();
        if (EXPECT_UNLIKELY(payload.size() > maxPayloadSize))
        {
            Logger::GetInstance().LogError() << idString_ << "::onSomeipRequest: Request is too big: " << payload.size()
                                             << ", max allowed: " << maxPayloadSize;
            runtime_.sendMethodReply(serviceId_,
                                     majorVer_,
                                     instanceId_,
                                     methodId_,
                                     someipRequestId,
                                     ReturnCode::E_NOT_OK,
                                     nullptr);
            return;
        }

        auto samplePtr = methodClient_.allocate();
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            Logger::GetInstance().LogError()
                << idString_ << "::onSomeipRequest: Could not allocate sample for request!";
            runtime_.sendMethodReply(serviceId_,
                                     majorVer_,
                                     instanceId_,
                                     methodId_,
                                     someipRequestId,
                                     ReturnCode::E_NOT_OK,
                                     nullptr);
            return;
        }

        auto& sample = *reinterpret_cast<binding::SerializedSample*>(samplePtr.get());
        sample.resize(payload.size());
        std::copy(payload.begin(), payload.end(), sample.data());
        PipcRequestId requestId = 0U;

        std::lock_guard<typename MethodClient::Mutex> lock{methodClient_.getMutex()};
        auto result = methodClient_.sendRequest(std::move(samplePtr), requestId, pipc::utils::NoLock{});
        if (EXPECT_UNLIKELY(result != pipc::ReturnCode::kOk))
        {
            Logger::GetInstance().LogError() << idString_ << "::onSomeipRequest: Could not send request to the server!";
            runtime_.sendMethodReply(serviceId_,
                                     majorVer_,
                                     instanceId_,
                                     methodId_,
                                     someipRequestId,
                                     ReturnCode::E_NOT_OK,
                                     nullptr);
            return;
        }

        Logger::GetInstance().LogVerbose() << idString_ << "::onSomeipRequest: Map pipc requestId: " << requestId
                                           << " with someip requestId: " << someipRequestId;
        requestIdMap_[requestId] = someipRequestId;
    }

private:
    /** @brief The max. sample size configured for the method. */
    size_t maxSampleSize_;
    /** @brief The pipc method client. */
    MethodClient methodClient_;
    /** @brief The some/ip runtime. */
    Runtime& runtime_;
    /** @brief The some/ip service id. */
    ServiceId serviceId_;
    /** @brief The some/ip major version. */
    MajorVersion majorVer_;
    /** @brief The some/ip instance id. */
    InstanceId instanceId_;
    /** @brief The some/ip method id. */
    MethodId methodId_;
    /** @brief Map from pipc request id to someip request id. */
    ara::core::Map<PipcRequestId, SomeipRequestId> requestIdMap_;
    /** @brief Helper string for log messages. */
    std::string idString_;
};

} // namespace someip
} // namespace com

#endif
