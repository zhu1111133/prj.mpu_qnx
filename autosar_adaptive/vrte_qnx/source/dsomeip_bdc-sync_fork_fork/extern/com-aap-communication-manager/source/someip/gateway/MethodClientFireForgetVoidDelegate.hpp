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

#ifndef COM_SOMEIP_METHODCLIENTFIREFORGETVOIDDELEGATE_HPP
#define COM_SOMEIP_METHODCLIENTFIREFORGETVOIDDELEGATE_HPP

#include "Runtime.hpp"
#include "Types.hpp"
#include "pipc/rpc/ClientFireAndForget.hpp"
#include "pipc/sd/Runtime.hpp"
#include "someip/logger/someip_log.hpp"
#include "utils/FixedCapacityData.hpp"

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
class MethodClientFireForgetVoidDelegate
{
    using FixedCapacityData = utils::FixedCapacityData<MAX_E2E_PAYLOAD_SIZE>;
    using Logger            = com::someip::Logger;
    using MethodClient      = pipc::rpc::ClientFireAndForget<FixedCapacityData>;

public:
    /**
     * @brief Construct a new Method Client Fire and Forget Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the method id.
     * @param serializationSize The maximum sample size for request and return storage.
     * @param methodId The method id.
     * @param runtime The some/ip runtime.
     */
    MethodClientFireForgetVoidDelegate(const PipcProviderId& baseProviderId, MethodId methodId, Runtime& runtime)
        : methodClient_(PipcProviderId{baseProviderId, methodId}, pipc::sd::Runtime::GetInstance()),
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
        Logger::GetInstance().LogVerbose() << "MethodClientFireForgetVoidDelegate Dtor, serviceId_: " << serviceId_
                                           << " instanceId_: " << instanceId_ << " methodId_: " << methodId_;
        runtime_.unregisterMessageHandler(serviceId_, majorVer_, instanceId_, methodId_);
        methodClient_.doUnregistration();
    }

private:
    /** @brief Initialize the object. */
    void init()
    {
        Logger::GetInstance().LogVerbose() << "MethodClientFireForgetVoidDelegate Init, serviceId_: " << serviceId_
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
                << "SIP onSomeipMethodRequest: Message size ("  << message.size() << ") too small:";
            return;
        }
        const uint64_t payloadSize{message.size() -headerSize};

        Logger::GetInstance().LogVerbose()
            << "MethodClientFireForgetVoidDelegate::onSomeipMethodRequest [serviceId_: " << serviceId_
            << " instanceId_: " << instanceId_ << " methodId_: " << methodId_
            << "] Got request with a size of: " << payloadSize;

        if (EXPECT_UNLIKELY(payloadSize > MAX_E2E_PAYLOAD_SIZE))
        {
            Logger::GetInstance().LogError()
                << "MethodClientFireForgetVoidDelegate::onSomeipMethodRequest [serviceId_: " << serviceId_
                << " instanceId_: " << instanceId_ << " methodId_: " << methodId_
                << "] Request is too big. Request size: " << payloadSize << " Max allowed: " << MAX_E2E_PAYLOAD_SIZE;
            return;
        }

        FixedCapacityData request(payloadSize);

        // rational for the rulechecker comment below (check_underlying_signedness_conversion): this warning is fixed
        // for numeric positive (unsigned) constants by postfixing them with an U. this is not the case here, however,
        // as the values are directly stored in unsigned_int and size_t variables. static_cast to their types does not
        // resolve the issue. the values are stored in variables for better readability of the code, and to keep the
        // informations clearly separated one of each other.

        // clang-format off
        // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "member already instantiated with const unsigned value.", true_no_defect)
        static_cast<void>(std::copy(message.begin() + headerSize, message.end(), request.data()));
        // clang-format on
        
        auto result{methodClient_.sendRequest(request)};
        if (EXPECT_UNLIKELY(result != pipc::ReturnCode::kOk))
        {
            Logger::GetInstance().LogError()
                << "MethodClientFireForgetVoidDelegate::onSomeipMethodRequest [serviceId_: " << serviceId_
                << " instanceId_: " << instanceId_ << " methodId_: " << methodId_
                << "] Could not send request to the server!";
            return;
        }
    }

private:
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

#endif // COM_SOMEIP_METHODCLIENTFIREFORGETVOIDDELEGATE_HPP
