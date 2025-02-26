/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODSERVERFIREANDFORGET_HPP
#define COM_BINDING_PIPC_METHODSERVERFIREANDFORGET_HPP

#include "ara/com/ISkeletonMethod.hpp"
#include "binding/MethodQueue.hpp"
#include "binding_pipc/ProviderIdGenerator.hpp"
#include "com/Types.hpp"
#include "config/Service.hpp"
#include "e2e/IE2EChecker.hpp"
#include "pipc/rpc/LoanServerFireAndForget.hpp"
#include "pipc/rpc/ServerFireAndForget.hpp"
#include "pipc/sd/Runtime.hpp"
#include "utils/Apply.hpp"
#include "utils/FixedCapacityData.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace binding_pipc
{
/** @brief PipcFFServerSelector to get a loan-based RPC Server. */
template<typename... TArgs>
struct PipcFFServerSelector
{
    using Server = pipc::rpc::LoanServerFireAndForget<std::tuple<TArgs...>>;
};

/**
 * @brief PipcFFServerSelector to get a RPC Server without input.
 */
template<>
struct PipcFFServerSelector<>
{
    using Server = pipc::rpc::ServerFireAndForget<utils::FixedCapacityData<MAX_E2E_PAYLOAD_SIZE>>;
};

template<typename... TArgs>
class MethodServerFireForget : public ara::com::ISkeletonMethodFireForget<TArgs...>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using FixedCapacityData = utils::FixedCapacityData<MAX_E2E_PAYLOAD_SIZE>;
    using Command      = pipc::utils::Command<void*, void(void*)>;
    using MethodCfgIpc = com::config::ipc::Method;
    using MethodQueue  = binding::MethodQueue;
    using RequestTuple = std::tuple<TArgs...>;
    using PipcServer   = typename PipcFFServerSelector<TArgs...>::Server;
    using Method       = std::function<void(const TArgs&...)>;

    // Constructor for IPC deployment.
    MethodServerFireForget(const config::ipc::DeploymentContext& context,
                           const MethodCfgIpc& methodConfig,
                           MethodQueue& methodQueue,
                           UniquePtr<e2e::IE2EChecker>&& argsChecker)
        : pipcServer_(ProviderIdGenerator::Generate(context, methodConfig), pipc::sd::Runtime::GetInstance()),
          method_(),
          methodQueue_(methodQueue),
          argsChecker_(std::move(argsChecker))
    {
        registerExecutor();
        pipcServer_.registerRequestReceivedCbk([this]() {
            Command processCmd{&ProcessNextRequest, this};
            methodQueue_.addMethodInvocation(processCmd);
        });
    }

    // Constructor for Some/Ip deployment.
    MethodServerFireForget(const config::someip::DeploymentContext& context,
                           const config::someip::Method& methodConfig,
                           MethodQueue& methodQueue,
                           UniquePtr<e2e::IE2EChecker>&& argsChecker)
        : pipcServer_(ProviderIdGenerator::Generate(context, methodConfig), pipc::sd::Runtime::GetInstance()),
          method_(),
          methodQueue_(methodQueue),
          argsChecker_(std::move(argsChecker))
    {
        static_assert(sizeof...(TArgs) == 0UL, "SomeIp Method with input arguments cannot be a non-serialized Method.");

        registerExecutor();
        pipcServer_.registerRequestReceivedCbk([this]() {
            Command processCmd{&ProcessNextRequest, this};
            methodQueue_.addMethodInvocation(processCmd);
        });
    }

    void init() override
    {
        pipcServer_.doRegistration();
    }

    void deinit() override
    {
        pipcServer_.doUnregistration();
    }

    ara::core::Result<void> Offer() override
    {
        auto returnCode = pipcServer_.startOffer();
        if (returnCode != pipc::ReturnCode::kOk)
        {
            utils::Logger::GetInstance().LogError()
                << "MethodServer: Offer failed with internal error code: " << pipc::ToString(returnCode);
            return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
        }
        return ara::core::Result<void>::FromValue();
    }

    void StopOffer() override
    {
        pipcServer_.stopOffer();
    }

    void RegisterProcessingFunction(std::function<void(const TArgs...)>&& method) override
    {
        method_ = method;
    }

private:
    /**
     * @brief Register an executor
     *
     * @tparam N
     */
    template<size_t N = sizeof...(TArgs)>
    typename std::enable_if<(N > 0U), void>::type registerExecutor()
    {
        pipcServer_.registerExecutor([this](const RequestTuple& requestData) { utils::Apply(method_, requestData); });
    }

    template<size_t N = sizeof...(TArgs)>
    typename std::enable_if<(N == 0U), void>::type registerExecutor()
    {
        pipcServer_.registerExecutor([this](const FixedCapacityData& requestData) { execute(requestData); });
    }

    static void ProcessNextRequest(MethodServerFireForget* obj)
    {
        obj->processNextRequest();
    }

    void processNextRequest()
    {
        // Info whether more requests are present is taken from method queue
        static_cast<void>(pipcServer_.processNextRequest());
    }

    void execute(const FixedCapacityData& requestData)
    {
        uint32_t dataId{0U};
        uint32_t sourceId{0U};
        uint32_t message_counter{0U};
        ::com::e2e::InternalResult checkResult = argsChecker_->check(e2e::MessageType::kRequest,
                                                                     e2e::MessageResult::kOk,
                                                                     dataId,
                                                                     sourceId,
                                                                     message_counter,
                                                                     requestData.data(),
                                                                     requestData.size());
        if (checkResult.checkStatus == ::com::e2e::InternalProfileCheckStatus::kOk
            || checkResult.checkStatus == ::com::e2e::InternalProfileCheckStatus::kCheckDisabled)
        {
            method_();
            return;
        }
        methodQueue_.invokeE2EErrorHandler(static_cast<ara::com::e2e::E2EErrc>(checkResult), dataId, message_counter);
    }

    /** @brief The pipc server object. */
    PipcServer pipcServer_;
    /** @brief The method to be called inside of the executor. */
    Method method_;
    /** @brief The method queue, which handles request processing. */
    MethodQueue& methodQueue_;
    /** @brief The E2E checker for the serialized arguments. */
    UniquePtr<e2e::IE2EChecker> argsChecker_;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERFIREANDFORGET_HPP
