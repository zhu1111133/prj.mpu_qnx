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

#ifndef COM_BINDING_PIPC_METHODSERVERFIREANDFORGET_HPP
#define COM_BINDING_PIPC_METHODSERVERFIREANDFORGET_HPP

#include "ara/com/ISkeletonMethod.hpp"
#include "binding/MethodQueue.hpp"
#include "binding/SerializedSample.hpp"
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
#include "utils/Placeholder.hpp"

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

template<typename TMethodQueue, typename... TArgs>
class MethodServerFireForget : public ara::com::ISkeletonMethodFireForget<TArgs...>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using FixedCapacityData = utils::FixedCapacityData<MAX_E2E_PAYLOAD_SIZE>;
    using Command           = pipc::utils::Command<void(utils::Placeholder&)>;
    using RequestTuple      = std::tuple<TArgs...>;
    using PipcServer        = typename PipcFFServerSelector<TArgs...>::Server;
    // RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true)
    using Method    = std::function<void(const TArgs&...)>;
    using BaseClass = ara::com::ISkeletonMethodFireForget<TArgs...>;

    // Constructor for all deployments.
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context' and 'methodConfig' are needed by constructor of 'pipcServer_'.
    // - Parameter 'methodQueue' is reference needed for instantiating the class, so builder-pattern or
    //   named-parameter-pattern is not feasible.
    // - Parameter 'argsChecker' is not meant to be changed, so removing from constructor parameter list
    //   and adding a setter is not a viable option.
    // RULECHECKER_comment(2, 4, check_max_parameters, "Constructor of the MethodServerFireForget class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    template<typename MethodCfgT>
    MethodServerFireForget(const config::DeploymentContext& context,
                           const MethodCfgT& methodConfig,
                           TMethodQueue& methodQueue,
                           UniquePtr<e2e::IE2EChecker>&& argsChecker)
        : BaseClass(),
          pipcServer_(ProviderIdGenerator::Generate(context, methodConfig), pipc::sd::Runtime::GetInstance()),
          methodQueue_(methodQueue),
          argsChecker_(std::move(argsChecker))
    {
        registerExecutor();
        pipcServer_.registerRequestReceivedCbk(
            {pipc::utils::CreateWithLambda{},
             [](MethodServerFireForget& obj) {
                 auto processCmd
                     = TMethodQueue::Command::template create<decltype(&MethodServerFireForget::processNextRequest),
                                                              &MethodServerFireForget::processNextRequest>(obj);
                 obj.methodQueue_.addMethodInvocation(processCmd);
             },
             *this});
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
        auto returnCode{pipcServer_.startOffer()};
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
        pipcServer_.registerExecutor({pipc::utils::CreateWithLambda{},
                                      [](MethodServerFireForget& obj, const RequestTuple& requestData) {
                                          utils::Apply(obj.method_, requestData);
                                      },
                                      *this});
    }

    template<size_t N = sizeof...(TArgs)>
    typename std::enable_if<(N == 0U), void>::type registerExecutor()
    {
        pipcServer_.registerExecutor(
            {pipc::utils::CreateWithLambda{},
             [](MethodServerFireForget& obj, const FixedCapacityData& requestData) { obj.execute(requestData); },
             *this});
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
        ::com::e2e::InternalResult checkResult
            = argsChecker_->check(e2e::MessageType::kRequest,
                                  e2e::MessageResult::kOk,
                                  dataId,
                                  sourceId,
                                  message_counter,
                                  // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround available for using iterators with C-style arrays.
                                  requestData.data() + binding::SerializedSample::SOMEIP_HEADER_SIZE,
                                  // coverity[autosar_cpp14_a4_7_1_violation] No data loss since request size is at least equal with SOMEIP_HEADER_SIZE.
                                  requestData.size() - binding::SerializedSample::SOMEIP_HEADER_SIZE);
        if ((checkResult.checkStatus == ::com::e2e::InternalProfileCheckStatus::kOk)
            || (checkResult.checkStatus == ::com::e2e::InternalProfileCheckStatus::kCheckDisabled))
        {
            method_();
            return;
        }
        methodQueue_.invokeE2EErrorHandler(static_cast<ara::com::e2e::E2EErrc>(checkResult), dataId, message_counter);
    }

    /** @brief The pipc server object. */
    PipcServer pipcServer_;
    /** @brief The method to be called inside of the executor. */
    Method method_{};
    /** @brief The method queue, which handles request processing. */
    TMethodQueue& methodQueue_;
    /** @brief The E2E checker for the serialized arguments. */
    UniquePtr<e2e::IE2EChecker> argsChecker_;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERFIREANDFORGET_HPP
