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

#ifndef COM_SOMEIP_METHOD_CLIENT_FIREFORGET_DELEGATE_HPP
#define COM_SOMEIP_METHOD_CLIENT_FIREFORGET_DELEGATE_HPP

#include "Runtime.hpp"
#include "Types.hpp"
#include "binding/SerializedSample.hpp"
#include "pipc/loan/ClientConfiguration.hpp"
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
    using Logger             = com::someip::Logger;
    using MethodClient       = pipc::rpc::LoanClientFireAndForgetUntyped<>;
    using MethodClientConfig = pipc::loan::ClientConfiguration;

public:
    /**
     * @brief Construct a new Method Client Fire and Forget Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the method id.
     * @param serializationSize The maximum sample size for request and return storage.
     * @param maxSlots The number of sample slots.
     * @param methodId The method id.
     * @param runtime The some/ip runtime.
     */
    MethodClientFireForgetDelegate(const PipcProviderId& baseProviderId,
                                   size_t serializationSize,
                                   size_t maxSlots,
                                   MethodId methodId,
                                   Runtime& runtime)
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        : maxSampleSize_(serializationSize + binding::SerializedSample::GetHeaderSize()),
          // clang-format on
          methodClient_(PipcProviderId{baseProviderId, methodId},
                        pipc::sd::Runtime::GetInstance(),
                        MethodClientConfig{maxSampleSize_, maxSlots}),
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
                                        [this](const std::shared_ptr<ara::com::someip::message>& msg) -> void {
                                            onSomeipMethodRequest(msg);
                                        });
        methodClient_.doRegistration();
    }

    /**
     * @brief Function that will be called when we have a request from the network.
     */
    void onSomeipMethodRequest(const std::shared_ptr<ara::com::someip::message>& msg)
    {
        auto message{msg->get_message()};
        constexpr uint32_t headerSize{16U};
        if (EXPECT_UNLIKELY(message.size() < headerSize))
        {
            Logger::GetInstance().LogError()
                << "SIP onSomeipMethodRequest: Message size (" << message.size() << ") too small:";
            return;
        }
        const uint64_t payloadSize{message.size() - headerSize};

        Logger::GetInstance().LogVerbose()
            << "MethodClientFireAndForgetDelegate::onSomeipMethodRequest [serviceId_: " << serviceId_
            << " instanceId_: " << instanceId_ << " methodId_: " << methodId_
            << "] Got request with a size of: " << payloadSize;

        // rational for the rulechecker below: maxRequestSize_ expands to serializationSize +
        // binding::SerializedSample::GetHeaderSize() thus the only remaining
        // comparison to be done is if payloadSize > serializationSize even if the lvalue is
        // capped (not currently possible in a real scenario due to the configuration), the comparison is not affected
        // (it still stands true since it is greater) than the rvalue member.

        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
        if (EXPECT_UNLIKELY(payloadSize + binding::SerializedSample::GetHeaderSize() > maxSampleSize_))
        // clang-format on
        {
            Logger::GetInstance().LogError()
                << "MethodClientFireAndForgetDelegate::onSomeipMethodRequest [serviceId_: " << serviceId_
                << " instanceId_: " << instanceId_ << " methodId_: " << methodId_
                << "] Request is too big. Request size: " << payloadSize
                << " Max allowed: " << (maxSampleSize_ - binding::SerializedSample::GetHeaderSize());
            return;
        }

        auto samplePtr{methodClient_.allocate()};
        if (!samplePtr)
        {
            Logger::GetInstance().LogError()
                << "MethodClientFireAndForgetDelegate::onSomeipMethodRequest [serviceId_: " << serviceId_
                << " instanceId_: " << instanceId_ << " methodId_: " << methodId_
                << "] Could not allocate sample for request!";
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

        auto result{methodClient_.sendRequest(std::move(samplePtr))};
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
