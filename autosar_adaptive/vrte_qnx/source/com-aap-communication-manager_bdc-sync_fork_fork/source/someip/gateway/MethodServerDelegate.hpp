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

#ifndef COM_SOMEIP_METHODSERVERDELEGATE_HPP
#define COM_SOMEIP_METHODSERVERDELEGATE_HPP

#include "Runtime.hpp"
#include "Types.hpp"
#include "binding/SerializedSample.hpp"
#include "com-someip/enumeration_types.h"
#include "pipc/loan/ServerConfiguration.hpp"
#include "pipc/rpc/LoanServerBase.hpp"
#include "pipc/sd/Runtime.hpp"
#include "pipc/utils/Optional.hpp"
#include "someip/logger/someip_log.hpp"

namespace com
{
namespace someip
{
using Logger = com::someip::Logger;

class MethodServerDelegate
{
protected:
    using PipcRpcServer      = pipc::rpc::LoanServerBase<>;
    using PipcServerConfig   = pipc::loan::ServerConfiguration;
    using DataPtrs           = std::pair<binding::SerializedSample*, binding::SerializedSample*>;
    using RpcRequest         = PipcRpcServer::RpcRequest;
    using RpcRequestData     = std::pair<RpcRequest, DataPtrs>;
    using SomeipRequestId    = RequestId;
    using RequestReceivedCmd = PipcRpcServer::RequestReceivedCmd;

public:
    /**
     * @brief Construct a new Method Server Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the method id.
     * @param serializationSize The maximum sample size for request and return storage.
     * @param maxSlots The number of sample slots.
     * @param methodId The method id.
     * @param runtime The some/ip runtime.
     */
    MethodServerDelegate(const PipcProviderId& baseProviderId,
                         size_t reqSerializationSize,
                         size_t respSerializationSize,
                         size_t maxSlots,
                         MethodId methodId,
                         Runtime& runtime)
          // clang-format off
          // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
        : maxReqSampleSize_(reqSerializationSize + binding::SerializedSample::GetHeaderSize()),
          // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
          maxRespSampleSize_(respSerializationSize + binding::SerializedSample::GetHeaderSize()),
          // clang-format on
          runtime_(runtime),
          providerId_(baseProviderId, methodId),
          serviceId_(baseProviderId->serviceId),
          majorVer_(baseProviderId->majorVersion),
          instanceId_(baseProviderId->instanceId),
          methodId_(methodId),
          pipcRpcServer_(providerId_,
                         pipc::sd::Runtime::GetInstance(),
                         PipcServerConfig{maxReqSampleSize_ + maxRespSampleSize_, maxSlots},
                         maxReqSampleSize_)
    {
        init();
    }

    /**
     * @brief Deinitialize the object.
     *
     * @remark
     * Is called during skeleton delegate destruction to trigger thread synchronization
     * and prevent double deinit.
     */
    void deinit()
    {
        runtime_.unregisterMessageHandler(serviceId_, majorVer_, instanceId_, methodId_);
        pipcRpcServer_.doUnregistration();
    }

    /**
     * @brief Start offering the rpc server corresponding to this method server delegate.
     */
    void startOffer()
    {
        auto resultStartOffer{pipcRpcServer_.startOffer()};
        if (resultStartOffer != pipc::ReturnCode::kOk)
        {
            Logger::GetInstance().LogError()
                << idString_ << ": Could not start offering: " << ToString(resultStartOffer);
        }
    }

    /**
     * @brief Stop offering the rpc server corresponding to this method server delegate.
     */
    void stopOffer()
    {
        pipcRpcServer_.stopOffer();
    }

private:
    /** @brief Initialize the object. */
    void init()
    {
        idString_ = std::string("SIP MethodServerDelegate Id ") + std::to_string(static_cast<uint32_t>(serviceId_))
                    + std::string("|") + std::to_string(static_cast<uint32_t>(instanceId_)) + std::string("|")
                    + std::to_string(static_cast<uint32_t>(methodId_));
        Logger::GetInstance().LogVerbose() << idString_ << ": Ctor";

        // ignoring return value, since here in 'init' the pipcRpcServer has just been created and the callback
        // cannot already be registered
        static_cast<void>(pipcRpcServer_.registerRequestReceivedCbk(
            RequestReceivedCmd::create<decltype(&MethodServerDelegate::onPipcRequest),
                                       &MethodServerDelegate::onPipcRequest>(*this)));

        runtime_.registerMessageHandler(serviceId_,
                                        majorVer_,
                                        instanceId_,
                                        methodId_,
                                        [this](const std::shared_ptr<ara::com::someip::message>& msg) -> void {
                                            onSomeIpReply(msg);
                                        });
        pipcRpcServer_.doRegistration();
    }

    /**
     * @brief Callback to process a request received from a Pipc Rpc Client.
     */
    void onPipcRequest()
    {
        Logger::GetInstance().LogVerbose() << idString_ << ": Received a method request from pipc.";

        RpcRequest request;
        DataPtrs dataPtrs;
        pipc::ReturnCode ret{pipcRpcServer_.getNextPendingRequest(request, dataPtrs, pipc::utils::NoLock{})};
        if (ret == pipc::ReturnCode::kOk)
        {
            utils::const_array_ref<uint8_t> data{dataPtrs.first->data(), dataPtrs.first->size()};
            auto sendRequestResult = runtime_
                                         .sendMethodRequest(serviceId_, majorVer_, instanceId_, methodId_, false, data);
            if (sendRequestResult.HasValue())
            {
                SomeipRequestId someipRequestId{sendRequestResult.Value()};
                RpcRequestData requestData{std::make_pair(std::move(request), std::move(dataPtrs))};

                auto existingRequestIdIterator{requestIdMap_.find(someipRequestId)};
                if (existingRequestIdIterator != requestIdMap_.end())
                {
                    Logger::GetInstance().LogWarn()
                        << idString_ << ": Got pipc request with already existing request id: " << someipRequestId
                        << ". Overwriting it.";
                    static_cast<void>(requestIdMap_.erase(existingRequestIdIterator));
                }

                static_cast<void>(requestIdMap_.insert(std::make_pair(someipRequestId, std::move(requestData))));
            }
        }
        else
        {
            Logger::GetInstance().LogError()
                << idString_ << ": Got no pipc request, though there should have been one.";
        }
    }

    /**
     * @brief Callback for handling a method reply received from the network.
     *
     * @param msg The received some/ip message.
     *
     */
    void onSomeIpReply(const std::shared_ptr<ara::com::someip::message>& msg)
    {
        Logger::GetInstance().LogVerbose() << idString_ << ": Received a method reply from some/ip.";

        SomeipRequestId someipRequestId{msg->get_request_id()};

        std::lock_guard<typename PipcRpcServer::Mutex> lock{pipcRpcServer_.getMutex()};
        auto foundPair{requestIdMap_.find(someipRequestId)};
        if (EXPECT_UNLIKELY(foundPair == requestIdMap_.end()))
        {
            Logger::GetInstance().LogError()
                << idString_ << "::onSomeIpReply: Received a some/ip reply with unknown request id " << someipRequestId;
            return;
        }

        RpcRequestData& rpcRequestData = foundPair->second;
        auto messageType{msg->get_message_type()};
        auto returnCode{msg->get_return_code()};
        auto message{msg->get_message()};
        constexpr uint32_t headerSize{16U};
        if (EXPECT_UNLIKELY(message.size() < headerSize))
        {
            Logger::GetInstance().LogError()
                << "SIP onSomeIpReply: Message size ("  << message.size() << ") too small:";
            return;
        }
        const uint64_t payloadSize{message.size() - headerSize};

        bool isValueResponse{((messageType == MessageType::RESPONSE) && (returnCode == ReturnCode::E_OK))};
        bool isAppErrorResponse{((messageType == MessageType::ERROR) && (returnCode == ReturnCode::E_NOT_OK))};
        isAppErrorResponse |= ((messageType == MessageType::RESPONSE) && (static_cast<uint8_t>(returnCode) > 0x1FU));

        bool isInvalid{(!(isValueResponse || isAppErrorResponse) || (isAppErrorResponse && payloadSize == 0UL))};

        if (EXPECT_UNLIKELY(isInvalid))
        {
            Logger::GetInstance().LogInfo()
                << idString_ << "::onSomeIpReply: Received invalid reply message with error code"
                << static_cast<unsigned>(returnCode);
            pipcRpcServer_.reply(rpcRequestData.first, false, false, pipc::utils::NoLock{});
            static_cast<void>(requestIdMap_.erase(foundPair));
            return;
        }

        if (EXPECT_UNLIKELY(
                !rpcRequestData.second.second->resize(payloadSize,
                                                      maxRespSampleSize_ - binding::SerializedSample::GetHeaderSize())))
        {
            Logger::GetInstance().LogError()
                << idString_ << "::onSomeIpReply: Received method reply is bigger than the max sample size!";
            pipcRpcServer_.reply(rpcRequestData.first, false, false, pipc::utils::NoLock{});
            static_cast<void>(requestIdMap_.erase(foundPair));
            return;
        }

        uint8_t* dst = foundPair->second.second.second->data();
        
        // rational for the rulechecker comment below (check_underlying_signedness_conversion): this warning is fixed
        // for numeric positive (unsigned) constants by postfixing them with an U. this is not the case here, however,
        // as the values are directly stored in unsigned_int and size_t variables. static_cast to their types does not
        // resolve the issue. the values are stored in variables for better readability of the code, and to keep the
        // informations clearly separated one of each other.

        // clang-format off
        // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "member already instantiated with const unsigned value.", true_no_defect)
        static_cast<void>(std::copy(message.begin() + headerSize, message.end(), dst));
        // clang-format on
        pipcRpcServer_.reply(rpcRequestData.first, true, isAppErrorResponse, pipc::utils::NoLock{});
        static_cast<void>(requestIdMap_.erase(foundPair));
    }

    /** @brief The max. request sample size configured for the method. */
    size_t maxReqSampleSize_;
    /** @brief The max. response sample size configured for the method. */
    size_t maxRespSampleSize_;
    /** @brief The some/ip runtime. */
    Runtime& runtime_;
    /** @brief The pipc provider id */
    PipcProviderId providerId_;
    /** @brief The some/ip service id. */
    ServiceId serviceId_;
    /** @brief The some/ip major version. */
    MajorVersion majorVer_;
    /** @brief The some/ip instance id. */
    InstanceId instanceId_;
    /** @brief The some/ip method id. */
    MethodId methodId_;

    /**
     * @brief Map from someip request id to pipc request data.
     *
     * @remark
     * Requests of locally disconnected clients are not deleted from the request map.
     * We could consider this by adding another API like server.invalidate(sessionId) to
     * reset the client endpoint's refCount. But this would lead to error messages
     * in onSomeIpReply, as we cannot forward the invalidation of already-sent requests
     * to the remote server.
     */
    std::map<SomeipRequestId, RpcRequestData> requestIdMap_{};
    /** @brief Helper string for log messages. */
    std::string idString_{};
    /** @brief The pipc rpc server. */
    PipcRpcServer pipcRpcServer_;
};

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_METHODSERVERDELEGATE_HPP
