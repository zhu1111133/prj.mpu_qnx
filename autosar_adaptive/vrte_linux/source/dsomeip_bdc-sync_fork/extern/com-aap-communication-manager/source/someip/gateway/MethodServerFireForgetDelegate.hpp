/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_METHODSERVER_FIREFORGET_DELEGATE_HPP
#define COM_SOMEIP_METHODSERVER_FIREFORGET_DELEGATE_HPP

#include "Runtime.hpp"
#include "binding/SerializedSample.hpp"
#include "pipc/rpc/LoanServerFireAndForgetUntyped.hpp"
#include "pipc/sd/Runtime.hpp"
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
    using Placeholder        = pipc::utils::Placeholder;
    using RequestReceivedCmd = PipcRpcServer::RequestReceivedCmd;

public:
    /**
     * @brief Construct a new Method Server FireAndForget Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the method id.
     * @param methodCfg The method config obtained from the config reader.
     * @param runtime The some/ip runtime.
     */
    MethodServerFireForgetDelegate(const PipcProviderId& baseProviderId,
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
          pipcRpcServer_(providerId_, pipc::sd::Runtime::GetInstance(), maxSampleSize_)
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
        pipcRpcServer_.registerExecutor([this](const Placeholder& requestData) { executorCbk(requestData); });
        pipcRpcServer_.registerRequestReceivedCbk(
            RequestReceivedCmd::Create<MethodServerFireForgetDelegate, &MethodServerFireForgetDelegate::onPipcRequest>(
                this));
        pipcRpcServer_.doRegistration();
    }

    /**
     * @brief Callback to process a request received from rpc server.
     */
    void onPipcRequest()
    {
        pipcRpcServer_.processNextRequest(pipc::utils::NoLock{});
    }

    /**
     * @brief Executor function for the incoming requests
     *
     * @param request The request to be executed.
     */
    void executorCbk(const Placeholder& requestData)
    {
        const binding::SerializedSample& requestSample = *reinterpret_cast<const binding::SerializedSample*>(
            &requestData);
        utils::const_array_ref<uint8_t> data{requestSample.data(), requestSample.size()};
        runtime_.sendMethodRequest(serviceId_, majorVer_, instanceId_, methodId_, true, data);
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
