//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SOMEIP_METHODSERVER_FIREFORGET_DELEGATE_HPP
#define COM_SOMEIP_METHODSERVER_FIREFORGET_DELEGATE_HPP

#include "Runtime.hpp"
#include "binding/SerializedSample.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/loan/ServerConfiguration.hpp"
#include "pipc/rpc/LoanServerFireAndForgetUntyped.hpp"
#include "pipc/sd/Runtime.hpp"
#include "pipc/utils/Command.hpp"
#include "someip/logger/someip_log.hpp"

namespace com
{
namespace someip
{
using Logger = com::someip::Logger;

class MethodServerFireForgetDelegate
{
protected:
    using PipcRpcServer      = pipc::rpc::LoanServerFireAndForgetUntyped<>;
    using PipcServerConfig   = pipc::loan::ServerConfiguration;
    using Placeholder        = pipc::utils::Placeholder;
    using RequestReceivedCmd = PipcRpcServer::RequestReceivedCmd;

public:
    /**
     * @brief Construct a new Method Server FireAndForget Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the method id.
     * @param serializationSize The maximum sample size for request and return storage.
     * @param maxSlots The number of sample slots.
     * @param methodId The method id.
     * @param runtime The some/ip runtime.
     */
    MethodServerFireForgetDelegate(const PipcProviderId& baseProviderId,
                                   size_t serializationSize,
                                   size_t maxSlots,
                                   MethodId methodId,
                                   Runtime& runtime)
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
        : maxSampleSize_(serializationSize + binding::SerializedSample::GetHeaderSize()),
        // clang-format on
          runtime_(runtime),
          providerId_(baseProviderId, methodId),
          serviceId_(baseProviderId->serviceId),
          majorVer_(baseProviderId->majorVersion),
          instanceId_(baseProviderId->instanceId),
          methodId_(methodId),
          pipcRpcServer_(providerId_, pipc::sd::Runtime::GetInstance(), PipcServerConfig{maxSampleSize_, maxSlots})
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
            Logger::GetInstance().LogFatal()
                << "MethodServerFireForgetDelegate: Could not start offering: " << ToString(resultStartOffer);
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
        pipcRpcServer_.registerExecutor(
            {pipc::utils::CreateWithLambda{},
             [](MethodServerFireForgetDelegate& obj, const Placeholder& requestData) { obj.executorCbk(requestData); },
             *this});

        // ignoring return value, since here in 'init' the pipcRpcServer has just been created and the callback
        // cannot already be registered
        static_cast<void>(pipcRpcServer_.registerRequestReceivedCbk(
            RequestReceivedCmd::create<decltype(&MethodServerFireForgetDelegate::onPipcRequest),
                                       &MethodServerFireForgetDelegate::onPipcRequest>(*this)));
        pipcRpcServer_.doRegistration();
    }

    /**
     * @brief Callback to process a request received from rpc server.
     */
    void onPipcRequest()
    {
        static_cast<void>(pipcRpcServer_.processNextRequest(pipc::utils::NoLock{}));
    }

    /**
     * @brief Executor function for the incoming requests
     *
     * @param request The request to be executed.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter points to variable sized data", true) */
    // clang-format on
    void executorCbk(const Placeholder& requestData)
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The parameter 'requestData' contains a 'pipc::utils::Placeholder' object, which is a generic type that can
        represent anything. As a rule, a sample object is transferred to the method 'execute' at a different location,
        which was also previously casted into the generic placeholder type. Therefore, the following reinterpret-cast
        is well defined.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 2, check_reinterpret_cast, "A generic placeholder object is reinterpreted as a more specific SerialzedSample. See rationale.", true) */
        // clang-format on
        const binding::SerializedSample& requestSample = *reinterpret_cast<const binding::SerializedSample*>(
            &requestData);
        utils::const_array_ref<uint8_t> data{requestSample.data(), requestSample.size()};

        auto resultSend{runtime_.sendMethodRequest(serviceId_, majorVer_, instanceId_, methodId_, true, data)};
        if (!resultSend.HasValue())
        {
            Logger::GetInstance().LogError()
                << "MethodServerFireForgetDelegate: could not send method request: " << resultSend.Error().Value();
        }
    }

    /** @brief The max. sample size configured for the method. */
    size_t maxSampleSize_;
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
    /** @brief The pipc rpc server. */
    PipcRpcServer pipcRpcServer_;
};

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_METHODSERVER_FIREFORGET_DELEGATE_HPP
