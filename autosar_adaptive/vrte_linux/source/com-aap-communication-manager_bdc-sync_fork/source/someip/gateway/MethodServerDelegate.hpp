/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_METHODSERVERDELEGATE_HPP
#define COM_SOMEIP_METHODSERVERDELEGATE_HPP

#include "Runtime.hpp"
#include "binding/SerializedSample.hpp"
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
     * @param methodCfg The method config obtained from the config reader.
     * @param runtime The some/ip runtime.
     */
    MethodServerDelegate(const PipcProviderId& baseProviderId,
                         size_t serializationSize,
                         MethodId methodId,
                         Runtime& runtime)
        : maxSampleSize_(serializationSize + binding::SerializedSample::GetHeaderSize()),
          runtime_(runtime),
          providerId_(baseProviderId, methodId),
          serviceId_(baseProviderId->serviceId),
          majorVer_(baseProviderId->majorVersion),
          instanceId_(baseProviderId->instanceId),
          methodId_(methodId),
          pipcRpcServer_(providerId_, pipc::sd::Runtime::GetInstance(), 2UL * maxSampleSize_, maxSampleSize_)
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
        pipcRpcServer_.startOffer();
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
        idString_ = std::string("SIP MethodServerDelegate Id ") + std::to_string(static_cast<uint32_t>(serviceId_)) + std::string("|")
                    + std::to_string(static_cast<uint32_t>(instanceId_)) + std::string("|") + std::to_string(static_cast<uint32_t>(methodId_));
        Logger::GetInstance().LogVerbose() << idString_ << ": Ctor";
        pipcRpcServer_.registerRequestReceivedCbk(
            RequestReceivedCmd::Create<MethodServerDelegate, &MethodServerDelegate::onPipcRequest>(this));
        runtime_.registerMessageHandler(serviceId_,
                                        majorVer_,
                                        instanceId_,
                                        methodId_,
                                        std::bind(&MethodServerDelegate::onSomeIpReply, this, std::placeholders::_1));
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
        pipc::ReturnCode ret = pipcRpcServer_.getNextPendingRequest(request, dataPtrs, pipc::utils::NoLock{});
        if (ret == pipc::ReturnCode::kOk)
        {
            utils::const_array_ref<uint8_t> data{dataPtrs.first->data(), dataPtrs.first->size()};
            auto sendRequestResult = runtime_
                                         .sendMethodRequest(serviceId_, majorVer_, instanceId_, methodId_, false, data);
            if (sendRequestResult.HasValue())
            {
                SomeipRequestId someipRequestId = sendRequestResult.Value();
                RpcRequestData requestData      = std::make_pair(std::move(request), std::move(dataPtrs));
                requestIdMap_.insert(std::make_pair(someipRequestId, std::move(requestData)));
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
     * @param message The received some/ip message.
     *
     */
    void onSomeIpReply(const std::shared_ptr<ara::com::someip::message>& message)
    {
        Logger::GetInstance().LogVerbose() << idString_ << ": Received a method reply from some/ip.";

        SomeipRequestId someipRequestId = message->get_request_id();

        std::lock_guard<typename PipcRpcServer::Mutex> lock{pipcRpcServer_.getMutex()};
        auto foundPair = requestIdMap_.find(someipRequestId);
        if (EXPECT_UNLIKELY(foundPair == requestIdMap_.end()))
        {
            Logger::GetInstance().LogError()
                << idString_ << "::onSomeIpReply: Received a some/ip reply with unknown request id " << someipRequestId;
            return;
        }

        RpcRequestData& rpcRequestData = foundPair->second;
        auto returnCode                = message->get_return_code();
        if (EXPECT_UNLIKELY(returnCode != ara::com::someip::e_return_code::E_OK))
        {
            Logger::GetInstance().LogInfo() << idString_ << "::onSomeIpReply: Received reply message with error code"
                                            << static_cast<unsigned>(returnCode);
            pipcRpcServer_.reply(rpcRequestData.first, false, pipc::utils::NoLock{});
            requestIdMap_.erase(foundPair);
            return;
        }

        auto payload = message->get_payload();
        uint8_t* dst = foundPair->second.second.second->data();
        if (EXPECT_UNLIKELY(
                !rpcRequestData.second.second->resize(payload.size(),
                                                      maxSampleSize_ - binding::SerializedSample::GetHeaderSize())))
        {
            Logger::GetInstance().LogError()
                << idString_ << "::onSomeIpReply: Received method reply is bigger than the max sample size!";
            pipcRpcServer_.reply(rpcRequestData.first, false, pipc::utils::NoLock{});
            requestIdMap_.erase(foundPair);
            return;
        }

        std::copy(payload.begin(), payload.end(), dst);
        pipcRpcServer_.reply(rpcRequestData.first, true, pipc::utils::NoLock{});
        requestIdMap_.erase(foundPair);
    }

    /** @brief The max. sample size configured for the method. */
    size_t maxSampleSize_;
    /** @brief The some/ip runtime. */
    Runtime& runtime_;
    /** @brief The pipc provider id */
    PipcProviderId providerId_;
    /** @brief The some/ip service id. */
    ServiceId serviceId_;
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
    std::map<SomeipRequestId, RpcRequestData> requestIdMap_;
    /** @brief Helper string for log messages. */
    std::string idString_;
    /** @brief The pipc rpc server. */
    PipcRpcServer pipcRpcServer_;
};

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_METHODSERVERDELEGATE_HPP
