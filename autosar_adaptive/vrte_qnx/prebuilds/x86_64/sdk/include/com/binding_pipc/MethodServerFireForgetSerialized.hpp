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

#ifndef COM_BINDING_PIPC_METHODSERVERFIREFORGETSERIALIZED_HPP
#define COM_BINDING_PIPC_METHODSERVERFIREFORGETSERIALIZED_HPP

#include "ara/com/ISkeletonMethod.hpp"
#include "binding/CallerClassFireForgetSerialized.hpp"
#include "binding/MethodQueue.hpp"
#include "binding_pipc/ProviderIdGenerator.hpp"
#include "com/Types.hpp"
#include "config/Service.hpp"
#include "e2e/IE2EChecker.hpp"
#include "pipc/loan/ServerConfiguration.hpp"
#include "pipc/rpc/LoanServerFireAndForgetUntyped.hpp"
#include "pipc/sd/Runtime.hpp"
#include "serializer/ArgumentDeserializerCarrier.hpp"
#include "utils/Apply.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace binding_pipc
{
template<typename TMethodQueue, typename... TArgs>
class MethodServerFireForgetSerialized : public ara::com::ISkeletonMethodFireForget<TArgs...>
{
    static_assert(sizeof...(TArgs) > 0UL, "FF Method with no input arguments cannot be a serialized FF Method.");

public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using Command          = pipc::utils::Command<void(utils::Placeholder&)>;
    using ComErrc          = ara::com::ComErrc;
    using RequestTuple     = std::tuple<TArgs...>;
    using PipcServer       = pipc::rpc::LoanServerFireAndForgetUntyped<>;
    using PipcServerConfig = pipc::loan::ServerConfiguration;
    using Placeholder      = pipc::utils::Placeholder;
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    using Method                = std::function<void(const TArgs...)>;
    using E2EResult             = ara::com::e2e::Result;
    using E2EProfileCheckStatus = ara::com::e2e::ProfileCheckStatus;

    /** @brief Constructor for all deployments. */
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context' and 'methodCfg' are needed by constructor of 'pipcServer_'.
    // - Parameter 'methodQueue' is reference needed for instantiating the class, so builder-pattern or
    //   named-parameter-pattern is not feasible.
    // - Parameters 'argDeserializers' and 'argsChecker' is not meant to be changed, so removing from constructor
    //   parameter list and adding a setter is not a viable option.
    // RULECHECKER_comment(1, 1, check_max_parameters, "Parameters needed at instantiation time. See rationale.", true)
    template<typename MethodCfgT>
    // clang-format off
    /* RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "wi 57333 - All data member are initialized in the initializer list.", false); */
    // RULECHECKER_comment(2, 15, check_max_parameters, "Constructor of class  MethodServerFireForgetSerialized exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on  
    MethodServerFireForgetSerialized(
        const config::DeploymentContext& context,
        const MethodCfgT& methodCfg,
        TMethodQueue& methodQueue,
        UniquePtr<serializer::ArgumentDeserializerCarrier<sizeof...(TArgs), TArgs...>>&& argDeserializers,
        UniquePtr<e2e::IE2EChecker>&& argsChecker)
        : ara::com::ISkeletonMethodFireForget<TArgs...>(),
          method_{},
          methodQueue_(methodQueue),
          argDeserializers_(std::move(argDeserializers)),
          argsChecker_(std::move(argsChecker)),
          pipcServer_(ProviderIdGenerator::Generate(context, methodCfg),
                      pipc::sd::Runtime::GetInstance(),
                      PipcServerConfig{methodCfg.requestMaxSerializationSize()
                                           + binding::SerializedSample::GetHeaderSize(),
                                       methodCfg.maxSlots()})
    {
        /* pipcServer_ has just been instantiated, thus no executor can already be registered and the return value is
         * always kOk */
        static_cast<void>(pipcServer_.registerExecutor({
            pipc::utils::CreateWithLambda{},
            [](MethodServerFireForgetSerialized&obj, const Placeholder& requestData) { obj.execute(requestData); }, *this}));
        /* pipcServer_ has just been instantiated, thus no callback can already be registered and the return value is
         * always kOk */
        static_cast<void>(pipcServer_.registerRequestReceivedCbk({
                pipc::utils::CreateWithLambda{},
                [](MethodServerFireForgetSerialized&obj) {
                    auto processCmd{Command::create<decltype(&MethodServerFireForgetSerialized::processNextRequest), &MethodServerFireForgetSerialized::processNextRequest>(obj)};
                    obj.methodQueue_.addMethodInvocation(processCmd);
                },
                *this
            }));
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
    void processNextRequest()
    {
        // Info whether more requests are present is taken from method queue
        static_cast<void>(pipcServer_.processNextRequest());
    }

    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter points to variable sized data", true) */
    // clang-format on
    void execute(const Placeholder& requestData)
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The parameter 'requestData' contains a 'pipc::utils::Placeholder' object, which is a generic type that can
        represent anything. As a rule, a sample object is transferred to the method 'execute' at a different location,
        which was also previously casted into the generic placeholder type. Therefore, the following reinterpret-cast is
        well defined.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 2, check_reinterpret_cast, "A generic placeholder object is reinterpreted as a more specific SerialzedSample. See rationale.", true) */
        // clang-format on
        const binding::SerializedSample& requestSample = *reinterpret_cast<const binding::SerializedSample*>(
            &requestData);
        uint32_t dataId{0U};
        uint32_t sourceId{0U};
        uint32_t message_counter{0U};
        ::com::e2e::InternalResult checkResult = argsChecker_->check(e2e::MessageType::kRequest,
                                                                     e2e::MessageResult::kOk,
                                                                     dataId,
                                                                     sourceId,
                                                                     message_counter,
                                                                     requestSample.data(),
                                                                     requestSample.size());
        if ((checkResult.checkStatus == ::com::e2e::InternalProfileCheckStatus::kOk)
            || (checkResult.checkStatus == ::com::e2e::InternalProfileCheckStatus::kCheckDisabled))
        {
            binding::CallerClassFireForgetSerialized<TArgs...> callerc;
            uint64_t deserializeStart{static_cast<uint64_t>(argsChecker_->getE2EHeaderLength())};
            callerc.callerfunction(method_, deserializeStart, requestSample, argDeserializers_.get());
            return;
        }
        methodQueue_.invokeE2EErrorHandler(static_cast<ara::com::e2e::E2EErrc>(checkResult), dataId, message_counter);
    }

    /** @brief The method to be called inside of the executor. */
    Method method_;
    /** @brief The method queue, which handles request processing. */
    TMethodQueue& methodQueue_;
    /** @brief The argument deserializers. */
    UniquePtr<serializer::ArgumentDeserializerCarrier<sizeof...(TArgs), TArgs...>> argDeserializers_;
    /** @brief The E2E checker for the serialized arguments. */
    UniquePtr<e2e::IE2EChecker> argsChecker_;
    /** @brief The pipc server object. */
    PipcServer pipcServer_;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERFIREFORGETSERIALIZED_HPP
