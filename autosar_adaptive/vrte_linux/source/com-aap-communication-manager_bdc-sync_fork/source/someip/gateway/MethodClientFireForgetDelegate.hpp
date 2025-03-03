/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_METHOD_CLIENT_FIREFORGET_DELEGATE_HPP
#define COM_SOMEIP_METHOD_CLIENT_FIREFORGET_DELEGATE_HPP

#include "Runtime.hpp"
#include "Types.hpp"
#include "binding/SerializedSample.hpp"
#include "pipc/rpc/LoanClientFireAndForgetUntyped.hpp"
#include "pipc/sd/Runtime.hpp"
#include "someip/logger/someip_log.hpp"

namespace com
{
namespace someip
{
using Logger = com::someip::Logger;

/**
 * @brief Method client fire and forget delegate implementation.
 *
 * The method client fire and forget delegate acts as an method client on the local machine
 * and as an method server on the network.
 */
class MethodClientFireForgetDelegate
{
    using Logger       = com::someip::Logger;
    using MethodClient = pipc::rpc::LoanClientFireAndForgetUntyped<>;

public:
    /**
     * @brief Construct a new Method Client Fire and Forget Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the method id.
     * @param serializationSize The maximum sample size for request and return storage.
     * @param methodId The method id.
     * @param runtime The some/ip runtime.
     */
    MethodClientFireForgetDelegate(const PipcProviderId& baseProviderId,
                                   size_t serializationSize,
                                   MethodId methodId,
                                   Runtime& runtime)
        : maxSampleSize_(serializationSize + binding::SerializedSample::GetHeaderSize()),
          methodClient_(PipcProviderId{baseProviderId, methodId}, pipc::sd::Runtime::GetInstance(), maxSampleSize_),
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
        Logger::GetInstance().LogVerbose() << "MethodClientFireAndForgetDelegate Dtor, serviceId_: " << serviceId_
                                           << " instanceId_: " << instanceId_ << " methodId_: " << methodId_;
        runtime_.unregisterMessageHandler(serviceId_, majorVer_, instanceId_, methodId_);
        methodClient_.doUnregistration();
    }

private:
    /** @brief Initialize the object. */
    void init()
    {
        Logger::GetInstance().LogVerbose() << "MethodClientFireAndForgetDelegate Init, serviceId_: " << serviceId_
                                           << " instanceId_: " << instanceId_ << " methodId_: " << methodId_;
        runtime_.registerMessageHandler(serviceId_,
                                        majorVer_,
                                        instanceId_,
                                        methodId_,
                                        std::bind(&MethodClientFireForgetDelegate::onSomeipMethodRequest,
                                                  this,
                                                  std::placeholders::_1));
        methodClient_.doRegistration();
    }

    /**
     * @brief Function that will be called when we have a request from the network.
     */
    void onSomeipMethodRequest(const std::shared_ptr<ara::com::someip::message>& message)
    {
        auto payload = message->get_payload();

        Logger::GetInstance().LogVerbose()
            << "MethodClientFireAndForgetDelegate::onSomeipMethodRequest [serviceId_: " << serviceId_
            << " instanceId_: " << instanceId_ << " methodId_: " << methodId_
            << "] Got request with a size of: " << payload.size();

        if (EXPECT_UNLIKELY(payload.size() + binding::SerializedSample::GetHeaderSize() > maxSampleSize_))
        {
            Logger::GetInstance().LogError()
                << "MethodClientFireAndForgetDelegate::onSomeipMethodRequest [serviceId_: " << serviceId_
                << " instanceId_: " << instanceId_ << " methodId_: " << methodId_
                << "] Request is to big. Request size: " << payload.size()
                << " Max allowed: " << (maxSampleSize_ - binding::SerializedSample::GetHeaderSize());
            return;
        }

        auto samplePtr = methodClient_.allocate();
        if (!samplePtr)
        {
            Logger::GetInstance().LogError()
                << "MethodClientFireAndForgetDelegate::onSomeipMethodRequest [serviceId_: " << serviceId_
                << " instanceId_: " << instanceId_ << " methodId_: " << methodId_
                << "] Could not allocate sample for request!";
            return;
        }

        auto& sample = *reinterpret_cast<binding::SerializedSample*>(samplePtr.get());
        sample.resize(payload.size());
        std::copy(payload.begin(), payload.end(), sample.data());

        auto result = methodClient_.sendRequest(std::move(samplePtr));
        if (EXPECT_UNLIKELY(result != pipc::ReturnCode::kOk))
        {
            Logger::GetInstance().LogError()
                << "MethodClientFireAndForgetDelegate::onSomeipMethodRequest [serviceId_: " << serviceId_
                << " instanceId_: " << instanceId_ << " methodId_: " << methodId_
                << "] Could not send request to the server!";
            return;
        }
    }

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
};

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_METHOD_CLIENT_FIREFORGET_DELEGATE_HPP
