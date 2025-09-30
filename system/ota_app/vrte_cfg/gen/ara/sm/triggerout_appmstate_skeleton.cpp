

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file   triggerout_appmstate_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for TriggerOut_AppMState
 *
 */
#include "ara/sm/triggerout_appmstate_skeleton.h"
#include "ara/sm/triggerout_appmstate_mapping.h"
#include "ara/sm/triggerout_appmstate_serializer.h"
#include "ara/sm/triggerout_appmstate_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace ara 
{
namespace sm 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetTriggerOut_AppMStateProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance TriggerOut_AppMState_ProvidedImplicitServiceInstances
    {
        &(GetTriggerOut_AppMStateServiceIntfCfg()),
        0U
    };
    return TriggerOut_AppMState_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for reportClientState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_reportClientState(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for getAppMState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getAppMState(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}


TriggerOut_AppMStateSkeleton::TriggerOut_AppMStateSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

TriggerOut_AppMStateSkeleton::TriggerOut_AppMStateSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

TriggerOut_AppMStateSkeleton::TriggerOut_AppMStateSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void TriggerOut_AppMStateSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetTriggerOut_AppMStateProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for TriggerOut_AppMState Skeleton not configured."}
            .c_str()
        );
    }

    // Check processing mode and check if skeleton has e2e methods
    if (methodQueue_.getMethodMode() == ara::com::MethodCallProcessingMode::kEvent && ::com::config::Service::HasE2EMethods(providedInstance_))
    {
        ara::com::ComErrorDomain ComErr;
        // keyword-check-suppress
        ComErr.ThrowAsException(ara::com::ComErrc::kWrongMethodCallProcessingMode);
    }

    // Set the method queue's E2E error handler
    methodQueue_.setE2EErrorHandler([this](auto... params){E2EErrorHandler(params...);});

    auto result{::com::sd::Runtime::GetInstance().registerSkeleton(providedInstance_)};
    if (!result.HasValue())
    {
      auto error{result.Error()};
      Logger::GetInstance().LogError() << "Error during Skeleton registration: " << error.Message();
      // keyword-check-suppress
      error.ThrowAsException();
    }

    switch (static_cast<::com::config::VariantIndex>(providedInstance_.index()))
    {
    case ::com::config::VariantIndex::kImplicit:
    {
        ::com::serializer::SerializerSettings settings = triggerout_appmstate_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->Ev_NotifyAppMState, 
                "Ev_NotifyAppMState", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::AppMNotifyData>>(std::make_unique<triggerout_appmstate_SD::Serializer_Ev_NotifyAppMState>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ara::sm::AppMNotifyData>>(::com::InstanceId)>(getS2SEventSerializer_TriggerOut_AppMState_Ev_NotifyAppMState));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputreportClientState>> nps_Output_reportClientState(nullptr);
        // (de-)serializers and carriers for TriggerOut_AppMState reportClientState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::ClientReportType>> adc1p_reportClientState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::ClientReportType>>(std::make_unique<triggerout_appmstate_SD::Deserializer_reportClientState_report_type>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, ara::sm::ClientReportType>> adc2p_reportClientState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, ara::sm::ClientReportType>>(std::make_unique<triggerout_appmstate_SD::Deserializer_reportClientState_client_name>(settings), std::move(adc1p_reportClientState)));
        factory.createObject(this->executerInstancereportClientState,
            "reportClientState",
            methodQueue_,
            std::move(adc2p_reportClientState),
            std::move(nps_Output_reportClientState),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_reportClientState));
        factory.createObject(this->executerInstancegetAppMState,
            "getAppMState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetAppMState>>(std::make_unique<triggerout_appmstate_SD::Serializer_Output_getAppMState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getAppMState));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = triggerout_appmstate_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->Ev_NotifyAppMState, 
                "Ev_NotifyAppMState", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::AppMNotifyData>>(std::make_unique<triggerout_appmstate_SD::Serializer_Ev_NotifyAppMState>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ara::sm::AppMNotifyData>>(::com::InstanceId)>(getS2SEventSerializer_TriggerOut_AppMState_Ev_NotifyAppMState));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputreportClientState>> nps_Output_reportClientState(nullptr);
        // (de-)serializers and carriers for TriggerOut_AppMState reportClientState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::ClientReportType>> adc1p_reportClientState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::ClientReportType>>(std::make_unique<triggerout_appmstate_SD::Deserializer_reportClientState_report_type>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, ara::sm::ClientReportType>> adc2p_reportClientState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, ara::sm::ClientReportType>>(std::make_unique<triggerout_appmstate_SD::Deserializer_reportClientState_client_name>(settings), std::move(adc1p_reportClientState)));
        factory.createObject(this->executerInstancereportClientState,
            "reportClientState",
            methodQueue_,
            std::move(adc2p_reportClientState),
            std::move(nps_Output_reportClientState),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_reportClientState));
        factory.createObject(this->executerInstancegetAppMState,
            "getAppMState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetAppMState>>(std::make_unique<triggerout_appmstate_SD::Serializer_Output_getAppMState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getAppMState));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = triggerout_appmstate_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->Ev_NotifyAppMState, 
                "Ev_NotifyAppMState", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::AppMNotifyData>>(std::make_unique<triggerout_appmstate_SD::Serializer_Ev_NotifyAppMState>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ara::sm::AppMNotifyData>>(::com::InstanceId)>(getS2SEventSerializer_TriggerOut_AppMState_Ev_NotifyAppMState));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputreportClientState>> nps_Output_reportClientState(nullptr);
        // (de-)serializers and carriers for TriggerOut_AppMState reportClientState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::ClientReportType>> adc1p_reportClientState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::ClientReportType>>(std::make_unique<triggerout_appmstate_SD::Deserializer_reportClientState_report_type>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, ara::sm::ClientReportType>> adc2p_reportClientState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, ara::sm::ClientReportType>>(std::make_unique<triggerout_appmstate_SD::Deserializer_reportClientState_client_name>(settings), std::move(adc1p_reportClientState)));
        factory.createObject(this->executerInstancereportClientState,
            "reportClientState",
            methodQueue_,
            std::move(adc2p_reportClientState),
            std::move(nps_Output_reportClientState),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_reportClientState));
        factory.createObject(this->executerInstancegetAppMState,
            "getAppMState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetAppMState>>(std::make_unique<triggerout_appmstate_SD::Serializer_Output_getAppMState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getAppMState));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstancereportClientState.RegisterProcessingFunction(std::bind(&TriggerOut_AppMStateSkeleton::reportClientState, this, std::placeholders::_1, std::placeholders::_2));
    executerInstancegetAppMState.RegisterProcessingFunction(std::bind(&TriggerOut_AppMStateSkeleton::getAppMState, this));

    // Initialize all components
    BaseClass::initComponent(this->Ev_NotifyAppMState);
    BaseClass::initComponent(this->executerInstancereportClientState);
    BaseClass::initComponent(this->executerInstancegetAppMState);
}

TriggerOut_AppMStateSkeleton::~TriggerOut_AppMStateSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->Ev_NotifyAppMState);
    BaseClass::deinitComponent(this->executerInstancereportClientState);
    BaseClass::deinitComponent(this->executerInstancegetAppMState);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> TriggerOut_AppMStateSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->Ev_NotifyAppMState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancereportClientState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetAppMState)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void TriggerOut_AppMStateSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->Ev_NotifyAppMState);
    BaseClass::stopOfferComponent(this->executerInstancereportClientState);
    BaseClass::stopOfferComponent(this->executerInstancegetAppMState);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace sm
} // namespace ara
