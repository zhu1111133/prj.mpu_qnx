//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SOMEIP_METHOD_CLIENT_DELEGATE_HPP
#define COM_SOMEIP_METHOD_CLIENT_DELEGATE_HPP

#include "Runtime.hpp"
#include "ServiceDefinitionConfig.hpp"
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
    using onPipcReplyCmd
        = pipc::utils::Command<void(utils::Placeholder&, PipcSamplePtr&& samplePtr, PipcRequestId requestId, bool)>;
    using ServerAvailabilityCmd = MethodClient::ServerAvailabilityCmd;

public:
    /**
     * @brief Construct a new Method Client Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the method id.
     * @param serializationSize The maximum sample size for request and return storage.
     * @param maxSlots The number of sample slots.
     * @param methodId The method id.
     * @param runtime The some/ip runtime.
     */
    
    // clang-format off
    // RULECHECKER_comment(2, 6, check_max_parameters, "Constructor of the MethodClientDelegate class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    MethodClientDelegate(const PipcProviderId& baseProviderId,
                         size_t requestSerializationSize,
                         size_t responseSerializationSize,
                         size_t maxSlots,
                         MethodId methodId,
                         Runtime& runtime)
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        : maxReqSampleSize_(requestSerializationSize + binding::SerializedSample::GetHeaderSize()),
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
          maxRespSampleSize_(responseSerializationSize + binding::SerializedSample::GetHeaderSize()),
          // clang-format on 
          methodClient_(PipcProviderId{baseProviderId, methodId},
                        onPipcReplyCmd::create<decltype(&MethodClientDelegate::onPipcReply),
                                               &MethodClientDelegate::onPipcReply>(*this),
                        pipc::sd::Runtime::GetInstance(),
                        pipc::loan::ClientConfiguration{maxReqSampleSize_ + maxRespSampleSize_, maxSlots},
                        maxReqSampleSize_),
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
        idString_ = std::string("SIP MethodClientDelegate Id ") + std::to_string(static_cast<uint32_t>(serviceId_))
                    + std::string("|") + std::to_string(static_cast<uint32_t>(instanceId_)) + std::string("|")
                    + std::to_string(static_cast<uint32_t>(methodId_));
        Logger::GetInstance().LogVerbose() << idString_ << ": Ctor";
        methodClient_.registerServerAvailabilityCbk(
            ServerAvailabilityCmd::template create<decltype(&MethodClientDelegate::onServerAvailabilityChange),
                                                   &MethodClientDelegate::onServerAvailabilityChange>(*this));
        runtime_.registerMessageHandler(serviceId_,
                                        majorVer_,
                                        instanceId_,
                                        methodId_,
                                        [this](const std::shared_ptr<ara::com::someip::message>& message) -> void {
                                            onSomeipRequest(message);
                                        });
        methodClient_.doRegistration();
    }

    /**
     * @brief Function that will be called when we get a reply from the local Method Server.
     */
    void onPipcReply(PipcSamplePtr&& samplePtr, PipcRequestId requestId, bool isAppError)
    {
        Logger::GetInstance().LogVerbose() << idString_ << "::onPipcReply: Got reply with requestId: " << requestId;

        auto it{requestIdMap_.find(requestId)};
        if (it == requestIdMap_.end())
        {
            Logger::GetInstance().LogError() << idString_ << "::onPipcReply: Could not find requestId: " << requestId;
            return;
        }

        SomeipRequestId someipRequestId{it->second};

        if (samplePtr)
        {
            // Default message type and return code
            auto messageType{MessageType::RESPONSE};
            auto returnCode{ReturnCode::E_OK};

            if (isAppError)
            {
                // SWS_CM_EXT_10312_1
                messageType = MessageType::ERROR;
                returnCode  = ReturnCode::E_NOT_OK;
            }

            Logger::GetInstance().LogVerbose()
                << idString_ << "::onPipcReply: sending messageType " << static_cast<uint8_t>(messageType)
                << " with returnCode " << static_cast<uint8_t>(returnCode) << " reply for: " << requestId;
            /*
            Rationale for RULECHECKER_comment check_reinterpret_cast below:
            The parameter 'samplePtr' contains a 'ipc::loan::SamplePtr<pipc::utils::Placeholder>' object, which is
            represented internally by a 'unique_ptr<Placeholder,...>'. The local 'samplePtr' variable holds, so to
            speak, a generic pointer to any sample type. Therefore, the following reinterpret-cast is well defined.
            */
            // clang-format off
            /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "A generic sample pointer is interpreted as a more specific SerializedSample pointer. See rationale.", true) */
            // clang-format on
            auto& sample = *reinterpret_cast<binding::SerializedSample*>(samplePtr.get());
            com::utils::const_array_ref<uint8_t> data(sample.data(), sample.size());
            runtime_.sendMethodReply(serviceId_,
                                     majorVer_,
                                     instanceId_,
                                     methodId_,
                                     messageType,
                                     someipRequestId,
                                     returnCode,
                                     data);
        }
        else
        {
            Logger::GetInstance().LogVerbose() << idString_ << "::onPipcReply: sending Nok reply for: " << requestId;
            runtime_.sendMethodReply(serviceId_,
                                     majorVer_,
                                     instanceId_,
                                     methodId_,
                                     MessageType::RESPONSE,
                                     someipRequestId,
                                     ReturnCode::E_NOT_OK,
                                     nullptr);
        }

        static_cast<void>(requestIdMap_.erase(it));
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
                                         MessageType::RESPONSE,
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
    void onSomeipRequest(const std::shared_ptr<ara::com::someip::message>& msg)
    {
        auto message{msg->get_message()};
        constexpr uint32_t headerSize{16U};
        if (EXPECT_UNLIKELY(message.size() < headerSize))
        {
            Logger::GetInstance().LogError()
                << "SIP onSomeipRequest: Message size ("  << message.size() << ") too small:";
            return;
        }
        const uint64_t payloadSize{message.size() - headerSize};
        auto someipRequestId{msg->get_request_id()};

        Logger::GetInstance().LogVerbose()
            << idString_ << "::onSomeipRequest: Got request with someip request id: " << someipRequestId
            << " and a size of: " << payloadSize;

        size_t maxPayloadSize{maxReqSampleSize_ - binding::SerializedSample::GetHeaderSize()};
        if (EXPECT_UNLIKELY(payloadSize > maxPayloadSize))
        {
            Logger::GetInstance().LogError() << idString_ << "::onSomeipRequest: Request is too big: " << payloadSize
                                             << ", max allowed: " << maxPayloadSize;
            runtime_.sendMethodReply(serviceId_,
                                     majorVer_,
                                     instanceId_,
                                     methodId_,
                                     MessageType::RESPONSE,
                                     someipRequestId,
                                     ReturnCode::E_NOT_OK,
                                     nullptr);
            return;
        }

        auto samplePtr{methodClient_.allocate()};
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            Logger::GetInstance().LogError()
                << idString_ << "::onSomeipRequest: Could not allocate sample for request!";
            runtime_.sendMethodReply(serviceId_,
                                     majorVer_,
                                     instanceId_,
                                     methodId_,
                                     MessageType::RESPONSE,
                                     someipRequestId,
                                     ReturnCode::E_NOT_OK,
                                     nullptr);
            return;
        }
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The call 'methodClient_.allocate()' returns a 'loan::SamplePtr<Placeholder>' object, which is represented
        internally by a 'unique_ptr<Placeholder,...>'. In the 'allocate' method, a 'page-aligned' memory is created via
        a 'SamplePool' object and its member 'sampleStorage_' via an 'mmap'-call. The local 'samplePtr' variable holds,
        so to speak, a generic pointer to any sample type. Therefore, the following reinterpret-cast is well defined.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "A generic sample pointer is interpreted as a more specific SerializedSample pointer. See rationale.", true) */
        // clang-format on
        auto& sample = *reinterpret_cast<binding::SerializedSample*>(samplePtr.get());

        // return value ignored: the size has been checked before
        static_cast<void>(sample.resize(payloadSize));

        // rational for the rulechecker comment below (check_underlying_signedness_conversion): this warning is fixed
        // for numeric positive (unsigned) constants by postfixing them with an U. this is not the case here, however,
        // as the values are directly stored in unsigned_int and size_t variables. static_cast to their types does not
        // resolve the issue. the values are stored in variables for better readability of the code, and to keep the
        // informations clearly separated one of each other.

        // clang-format off
        // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "member already instantiated with const unsigned value.", true_no_defect)
        static_cast<void>(std::copy(message.begin() + headerSize, message.end(), sample.data()));
        // clang-format on
        PipcRequestId requestId{0U};

        std::lock_guard<typename MethodClient::Mutex> lock{methodClient_.getMutex()};
        auto result{methodClient_.sendRequest(std::move(samplePtr), requestId, pipc::utils::NoLock{})};
        if (EXPECT_UNLIKELY(result != pipc::ReturnCode::kOk))
        {
            Logger::GetInstance().LogError() << idString_ << "::onSomeipRequest: Could not send request to the server!";
            runtime_.sendMethodReply(serviceId_,
                                     majorVer_,
                                     instanceId_,
                                     methodId_,
                                     MessageType::RESPONSE,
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
    /** @brief The max. request sample size configured for the method. */
    size_t maxReqSampleSize_;
    /** @brief The max. response sample size configured for the method. */
    size_t maxRespSampleSize_;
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
    ara::core::Map<PipcRequestId, SomeipRequestId> requestIdMap_{};
    /** @brief Helper string for log messages. */
    std::string idString_{};
};

} // namespace someip
} // namespace com

#endif
