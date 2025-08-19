/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_METHODSERVERFIREFORGETVOIDDELEGATE_HPP
#define COM_SOMEIP_METHODSERVERFIREFORGETVOIDDELEGATE_HPP

#include "Runtime.hpp"
#include "pipc/rpc/ServerFireAndForget.hpp"
#include "pipc/sd/Runtime.hpp"
#include "pipc/utils/Command.hpp"
#include "someip/logger/someip_log.hpp"
#include "utils/FixedCapacityData.hpp"

namespace com
{
namespace someip
{
using Logger = com::someip::Logger;

class MethodServerFireForgetVoidDelegate
{
protected:
    using FixedCapacityData  = utils::FixedCapacityData<MAX_E2E_PAYLOAD_SIZE>;
    using PipcRpcServer      = pipc::rpc::ServerFireAndForget<FixedCapacityData>;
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
    MethodServerFireForgetVoidDelegate(const PipcProviderId& baseProviderId, MethodId methodId, Runtime& runtime)
        : runtime_(runtime),
          providerId_(baseProviderId, methodId),
          serviceId_(baseProviderId->serviceId),
          majorVer_(baseProviderId->majorVersion),
          instanceId_(baseProviderId->instanceId),
          methodId_(methodId),
          pipcRpcServer_(providerId_, pipc::sd::Runtime::GetInstance())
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
                << "MethodServerFireForgetVoidDelegate: Could not start offering: " << ToString(resultStartOffer);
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
        pipcRpcServer_.registerExecutor({pipc::utils::CreateWithLambda{},
                                         [](MethodServerFireForgetVoidDelegate& obj,
                                            const FixedCapacityData& requestData) { obj.executorCbk(requestData); },
                                         *this});

        // ignoring return value, since here in 'init' the pipcRpcServer has just been created and the callback
        // cannot already be registered
        static_cast<void>(pipcRpcServer_.registerRequestReceivedCbk(
            RequestReceivedCmd::create<decltype(&MethodServerFireForgetVoidDelegate::onPipcRequest),
                                       &MethodServerFireForgetVoidDelegate::onPipcRequest>(*this)));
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
    void executorCbk(const FixedCapacityData& requestData)
    {
        utils::const_array_ref<uint8_t> data{requestData.data(), requestData.size()};
        auto resultSend{runtime_.sendMethodRequest(serviceId_, majorVer_, instanceId_, methodId_, true, data)};
        if (!resultSend.HasValue())
        {
            Logger::GetInstance().LogError()
                << "MethodServerFireForgetVoidDelegate: could not send method request: " << resultSend.Error().Value();
        }
    }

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

#endif // COM_SOMEIP_METHODSERVERFIREFORGETVOIDDELEGATE_HPP
