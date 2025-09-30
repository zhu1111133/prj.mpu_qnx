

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
 * \\file   triggerinout_vmstate_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for TriggerInOut_VmState
 *
 */
#include "ara/sm/triggerinout_vmstate_skeleton.h"
#include "ara/sm/triggerinout_vmstate_mapping.h"
#include "ara/sm/triggerinout_vmstate_serializer.h"
#include "ara/sm/triggerinout_vmstate_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetTriggerInOut_VmStateProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance TriggerInOut_VmState_ProvidedImplicitServiceInstances
    {
        &(GetTriggerInOut_VmStateServiceIntfCfg()),
        0U
    };
    return TriggerInOut_VmState_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for registVMClient
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_registVMClient(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for reportVMClientState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_reportVMClientState(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getVMState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getVMState(ara::core::ErrorCode code){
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


TriggerInOut_VmStateSkeleton::TriggerInOut_VmStateSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

TriggerInOut_VmStateSkeleton::TriggerInOut_VmStateSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

TriggerInOut_VmStateSkeleton::TriggerInOut_VmStateSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void TriggerInOut_VmStateSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetTriggerInOut_VmStateProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for TriggerInOut_VmState Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = triggerinout_vmstate_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->Ev_NotifyVMStates, 
                "Ev_NotifyVMStates", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::VMServerNotifyData>>(std::make_unique<triggerinout_vmstate_SD::Serializer_Ev_NotifyVMStates>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ara::sm::VMServerNotifyData>>(::com::InstanceId)>(getS2SEventSerializer_TriggerInOut_VmState_Ev_NotifyVMStates));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputregistVMClient>> nps_Output_registVMClient(nullptr);
        // (de-)serializers and carriers for TriggerInOut_VmState registVMClient
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_registVMClient(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_registVMClient_reserved>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, uint8_t>> adc2p_registVMClient(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, uint8_t>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_registVMClient_regist_client_name>(settings), std::move(adc1p_registVMClient)));
        factory.createObject(this->executerInstanceregistVMClient,
            "registVMClient",
            methodQueue_,
            std::move(adc2p_registVMClient),
            std::move(nps_Output_registVMClient),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_registVMClient));
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputreportVMClientState>> nps_Output_reportVMClientState(nullptr);
        // (de-)serializers and carriers for TriggerInOut_VmState reportVMClientState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::VMClientReportType>> adc1p_reportVMClientState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::VMClientReportType>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_reportVMClientState_report_type>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, ara::sm::VMClientReportType>> adc2p_reportVMClientState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, ara::sm::VMClientReportType>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_reportVMClientState_report_client_name>(settings), std::move(adc1p_reportVMClientState)));
        factory.createObject(this->executerInstancereportVMClientState,
            "reportVMClientState",
            methodQueue_,
            std::move(adc2p_reportVMClientState),
            std::move(nps_Output_reportVMClientState),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_reportVMClientState));
        factory.createObject(this->executerInstancegetVMState,
            "getVMState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetVMState>>(std::make_unique<triggerinout_vmstate_SD::Serializer_Output_getVMState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getVMState));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = triggerinout_vmstate_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->Ev_NotifyVMStates, 
                "Ev_NotifyVMStates", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::VMServerNotifyData>>(std::make_unique<triggerinout_vmstate_SD::Serializer_Ev_NotifyVMStates>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ara::sm::VMServerNotifyData>>(::com::InstanceId)>(getS2SEventSerializer_TriggerInOut_VmState_Ev_NotifyVMStates));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputregistVMClient>> nps_Output_registVMClient(nullptr);
        // (de-)serializers and carriers for TriggerInOut_VmState registVMClient
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_registVMClient(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_registVMClient_reserved>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, uint8_t>> adc2p_registVMClient(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, uint8_t>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_registVMClient_regist_client_name>(settings), std::move(adc1p_registVMClient)));
        factory.createObject(this->executerInstanceregistVMClient,
            "registVMClient",
            methodQueue_,
            std::move(adc2p_registVMClient),
            std::move(nps_Output_registVMClient),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_registVMClient));
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputreportVMClientState>> nps_Output_reportVMClientState(nullptr);
        // (de-)serializers and carriers for TriggerInOut_VmState reportVMClientState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::VMClientReportType>> adc1p_reportVMClientState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::VMClientReportType>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_reportVMClientState_report_type>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, ara::sm::VMClientReportType>> adc2p_reportVMClientState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, ara::sm::VMClientReportType>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_reportVMClientState_report_client_name>(settings), std::move(adc1p_reportVMClientState)));
        factory.createObject(this->executerInstancereportVMClientState,
            "reportVMClientState",
            methodQueue_,
            std::move(adc2p_reportVMClientState),
            std::move(nps_Output_reportVMClientState),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_reportVMClientState));
        factory.createObject(this->executerInstancegetVMState,
            "getVMState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetVMState>>(std::make_unique<triggerinout_vmstate_SD::Serializer_Output_getVMState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getVMState));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = triggerinout_vmstate_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->Ev_NotifyVMStates, 
                "Ev_NotifyVMStates", 
                ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::VMServerNotifyData>>(std::make_unique<triggerinout_vmstate_SD::Serializer_Ev_NotifyVMStates>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<ara::sm::VMServerNotifyData>>(::com::InstanceId)>(getS2SEventSerializer_TriggerInOut_VmState_Ev_NotifyVMStates));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputregistVMClient>> nps_Output_registVMClient(nullptr);
        // (de-)serializers and carriers for TriggerInOut_VmState registVMClient
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_registVMClient(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_registVMClient_reserved>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, uint8_t>> adc2p_registVMClient(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, uint8_t>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_registVMClient_regist_client_name>(settings), std::move(adc1p_registVMClient)));
        factory.createObject(this->executerInstanceregistVMClient,
            "registVMClient",
            methodQueue_,
            std::move(adc2p_registVMClient),
            std::move(nps_Output_registVMClient),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_registVMClient));
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputreportVMClientState>> nps_Output_reportVMClientState(nullptr);
        // (de-)serializers and carriers for TriggerInOut_VmState reportVMClientState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::VMClientReportType>> adc1p_reportVMClientState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::VMClientReportType>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_reportVMClientState_report_type>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, ara::sm::VMClientReportType>> adc2p_reportVMClientState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, ara::sm::VMClientReportType>>(std::make_unique<triggerinout_vmstate_SD::Deserializer_reportVMClientState_report_client_name>(settings), std::move(adc1p_reportVMClientState)));
        factory.createObject(this->executerInstancereportVMClientState,
            "reportVMClientState",
            methodQueue_,
            std::move(adc2p_reportVMClientState),
            std::move(nps_Output_reportVMClientState),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_reportVMClientState));
        factory.createObject(this->executerInstancegetVMState,
            "getVMState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetVMState>>(std::make_unique<triggerinout_vmstate_SD::Serializer_Output_getVMState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getVMState));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceregistVMClient.RegisterProcessingFunction(std::bind(&TriggerInOut_VmStateSkeleton::registVMClient, this, std::placeholders::_1, std::placeholders::_2));
    executerInstancereportVMClientState.RegisterProcessingFunction(std::bind(&TriggerInOut_VmStateSkeleton::reportVMClientState, this, std::placeholders::_1, std::placeholders::_2));
    executerInstancegetVMState.RegisterProcessingFunction(std::bind(&TriggerInOut_VmStateSkeleton::getVMState, this));

    // Initialize all components
    BaseClass::initComponent(this->Ev_NotifyVMStates);
    BaseClass::initComponent(this->executerInstanceregistVMClient);
    BaseClass::initComponent(this->executerInstancereportVMClientState);
    BaseClass::initComponent(this->executerInstancegetVMState);
}

TriggerInOut_VmStateSkeleton::~TriggerInOut_VmStateSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->Ev_NotifyVMStates);
    BaseClass::deinitComponent(this->executerInstanceregistVMClient);
    BaseClass::deinitComponent(this->executerInstancereportVMClientState);
    BaseClass::deinitComponent(this->executerInstancegetVMState);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> TriggerInOut_VmStateSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->Ev_NotifyVMStates)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceregistVMClient)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancereportVMClientState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetVMState)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void TriggerInOut_VmStateSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->Ev_NotifyVMStates);
    BaseClass::stopOfferComponent(this->executerInstanceregistVMClient);
    BaseClass::stopOfferComponent(this->executerInstancereportVMClientState);
    BaseClass::stopOfferComponent(this->executerInstancegetVMState);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace sm
} // namespace ara
