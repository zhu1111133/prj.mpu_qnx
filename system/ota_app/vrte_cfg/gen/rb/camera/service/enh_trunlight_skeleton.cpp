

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
 * \\file   enh_trunlight_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for Enh_TrunLight
 *
 */
#include "rb/camera/service/enh_trunlight_skeleton.h"
#include "rb/camera/service/enh_trunlight_mapping.h"
#include "rb/camera/service/enh_trunlight_serializer.h"
#include "rb/camera/service/enh_trunlight_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace rb 
{
namespace camera 
{
namespace service 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetEnh_TrunLightProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance Enh_TrunLight_ProvidedImplicitServiceInstances
    {
        &(GetEnh_TrunLightServiceIntfCfg()),
        0U
    };
    return Enh_TrunLight_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for RR_Req
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_Req(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for get_LHTrunLightSts
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_get_LHTrunLightSts(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for get_RHTrunLightSts
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_get_RHTrunLightSts(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for get_DirectionIndLeft
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_get_DirectionIndLeft(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for get_DirectionIndRight
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_get_DirectionIndRight(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for setFlowLampEnable
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_setFlowLampEnable(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getFlowLampEnableStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getFlowLampEnableStatus(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for get_TrunLightSrc
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_get_TrunLightSrc(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getTrunLightFaults
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getTrunLightFaults(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getLHTurnLiDrvSts
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getLHTurnLiDrvSts(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getRHTurnLiDrvSts
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getRHTurnLiDrvSts(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getCPDEnableStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getCPDEnableStatus(ara::core::ErrorCode code){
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


Enh_TrunLightSkeleton::Enh_TrunLightSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

Enh_TrunLightSkeleton::Enh_TrunLightSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

Enh_TrunLightSkeleton::Enh_TrunLightSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void Enh_TrunLightSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetEnh_TrunLightProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for Enh_TrunLight Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = enh_trunlight_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNtf_LHTrunLightSts, 
                "EventNtf_LHTrunLightSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_LHTrunLightSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_LHTrunLightSts));
        factory.createObject(this->EventNtf_RHTrunLightSts, 
                "EventNtf_RHTrunLightSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_RHTrunLightSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_RHTrunLightSts));
        factory.createObject(this->EventNtf_DirectionIndLeft, 
                "EventNtf_DirectionIndLeft", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_DirectionIndLeft>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_DirectionIndLeft));
        factory.createObject(this->EventNtf_DirectionIndRight, 
                "EventNtf_DirectionIndRight", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_DirectionIndRight>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_DirectionIndRight));
        factory.createObject(this->EventNotifytFlowLampEnableStatus, 
                "EventNotifytFlowLampEnableStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<FlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifytFlowLampEnableStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<FlowLampEnableStatus>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifytFlowLampEnableStatus));
        factory.createObject(this->EventNtf_TrunLightSrc, 
                "EventNtf_TrunLightSrc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TrunSrc_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_TrunLightSrc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TrunSrc_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_TrunLightSrc));
        factory.createObject(this->EventNotifyTrunLightFaults, 
                "EventNotifyTrunLightFaults", 
                ara::com::UniquePtr<::com::serializer::ISerializer<LightFaults_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyTrunLightFaults>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyTrunLightFaults));
        factory.createObject(this->EventNotifyLHTurnLiDrvSts, 
                "EventNotifyLHTurnLiDrvSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyLHTurnLiDrvSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyLHTurnLiDrvSts));
        factory.createObject(this->EventNotifyRHTurnLiDrvSts, 
                "EventNotifyRHTurnLiDrvSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyRHTurnLiDrvSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyRHTurnLiDrvSts));
        factory.createObject(this->EventNotifyCPDClosedWarning, 
                "EventNotifyCPDClosedWarning", 
                ara::com::UniquePtr<::com::serializer::ISerializer<CPDClosedWarning>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyCPDClosedWarning>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<CPDClosedWarning>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyCPDClosedWarning));
        factory.createObject(this->EventNotifyCPDEnableStatus, 
                "EventNotifyCPDEnableStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<CPDEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyCPDEnableStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<CPDEnableStatus>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyCPDEnableStatus));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Enh_TrunLight RR_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TurnLightReq_S>> adc1p_RR_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TurnLightReq_S>>(std::make_unique<enh_trunlight_SD::Deserializer_RR_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_Req,
            "RR_Req",
            methodQueue_,
            std::move(adc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Req>>(std::make_unique<enh_trunlight_SD::Serializer_Output_RR_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Req));
        factory.createObject(this->executerInstanceget_LHTrunLightSts,
            "get_LHTrunLightSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_LHTrunLightSts>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_LHTrunLightSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_LHTrunLightSts));
        factory.createObject(this->executerInstanceget_RHTrunLightSts,
            "get_RHTrunLightSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_RHTrunLightSts>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_RHTrunLightSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_RHTrunLightSts));
        factory.createObject(this->executerInstanceget_DirectionIndLeft,
            "get_DirectionIndLeft",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_DirectionIndLeft>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_DirectionIndLeft>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_DirectionIndLeft));
        factory.createObject(this->executerInstanceget_DirectionIndRight,
            "get_DirectionIndRight",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_DirectionIndRight>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_DirectionIndRight>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_DirectionIndRight));
        // (de-)serializers and carriers for Enh_TrunLight setFlowLampEnable
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, FlowLampEnableStatus>> adc1p_setFlowLampEnable(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, FlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_setFlowLampEnable_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetFlowLampEnable,
            "setFlowLampEnable",
            methodQueue_,
            std::move(adc1p_setFlowLampEnable),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetFlowLampEnable>>(std::make_unique<enh_trunlight_SD::Serializer_Output_setFlowLampEnable>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setFlowLampEnable));
        factory.createObject(this->executerInstancegetFlowLampEnableStatus,
            "getFlowLampEnableStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getFlowLampEnableStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFlowLampEnableStatus));
        factory.createObject(this->executerInstanceget_TrunLightSrc,
            "get_TrunLightSrc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_TrunLightSrc>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_TrunLightSrc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_TrunLightSrc));
        factory.createObject(this->executerInstancegetTrunLightFaults,
            "getTrunLightFaults",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetTrunLightFaults>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getTrunLightFaults>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getTrunLightFaults));
        factory.createObject(this->executerInstancegetLHTurnLiDrvSts,
            "getLHTurnLiDrvSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetLHTurnLiDrvSts>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getLHTurnLiDrvSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getLHTurnLiDrvSts));
        factory.createObject(this->executerInstancegetRHTurnLiDrvSts,
            "getRHTurnLiDrvSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRHTurnLiDrvSts>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getRHTurnLiDrvSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRHTurnLiDrvSts));
        factory.createObject(this->executerInstancegetCPDEnableStatus,
            "getCPDEnableStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetCPDEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getCPDEnableStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getCPDEnableStatus));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = enh_trunlight_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNtf_LHTrunLightSts, 
                "EventNtf_LHTrunLightSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_LHTrunLightSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_LHTrunLightSts));
        factory.createObject(this->EventNtf_RHTrunLightSts, 
                "EventNtf_RHTrunLightSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_RHTrunLightSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_RHTrunLightSts));
        factory.createObject(this->EventNtf_DirectionIndLeft, 
                "EventNtf_DirectionIndLeft", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_DirectionIndLeft>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_DirectionIndLeft));
        factory.createObject(this->EventNtf_DirectionIndRight, 
                "EventNtf_DirectionIndRight", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_DirectionIndRight>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_DirectionIndRight));
        factory.createObject(this->EventNotifytFlowLampEnableStatus, 
                "EventNotifytFlowLampEnableStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<FlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifytFlowLampEnableStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<FlowLampEnableStatus>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifytFlowLampEnableStatus));
        factory.createObject(this->EventNtf_TrunLightSrc, 
                "EventNtf_TrunLightSrc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TrunSrc_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_TrunLightSrc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TrunSrc_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_TrunLightSrc));
        factory.createObject(this->EventNotifyTrunLightFaults, 
                "EventNotifyTrunLightFaults", 
                ara::com::UniquePtr<::com::serializer::ISerializer<LightFaults_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyTrunLightFaults>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyTrunLightFaults));
        factory.createObject(this->EventNotifyLHTurnLiDrvSts, 
                "EventNotifyLHTurnLiDrvSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyLHTurnLiDrvSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyLHTurnLiDrvSts));
        factory.createObject(this->EventNotifyRHTurnLiDrvSts, 
                "EventNotifyRHTurnLiDrvSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyRHTurnLiDrvSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyRHTurnLiDrvSts));
        factory.createObject(this->EventNotifyCPDClosedWarning, 
                "EventNotifyCPDClosedWarning", 
                ara::com::UniquePtr<::com::serializer::ISerializer<CPDClosedWarning>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyCPDClosedWarning>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<CPDClosedWarning>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyCPDClosedWarning));
        factory.createObject(this->EventNotifyCPDEnableStatus, 
                "EventNotifyCPDEnableStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<CPDEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyCPDEnableStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<CPDEnableStatus>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyCPDEnableStatus));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Enh_TrunLight RR_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TurnLightReq_S>> adc1p_RR_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TurnLightReq_S>>(std::make_unique<enh_trunlight_SD::Deserializer_RR_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_Req,
            "RR_Req",
            methodQueue_,
            std::move(adc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Req>>(std::make_unique<enh_trunlight_SD::Serializer_Output_RR_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Req));
        factory.createObject(this->executerInstanceget_LHTrunLightSts,
            "get_LHTrunLightSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_LHTrunLightSts>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_LHTrunLightSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_LHTrunLightSts));
        factory.createObject(this->executerInstanceget_RHTrunLightSts,
            "get_RHTrunLightSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_RHTrunLightSts>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_RHTrunLightSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_RHTrunLightSts));
        factory.createObject(this->executerInstanceget_DirectionIndLeft,
            "get_DirectionIndLeft",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_DirectionIndLeft>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_DirectionIndLeft>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_DirectionIndLeft));
        factory.createObject(this->executerInstanceget_DirectionIndRight,
            "get_DirectionIndRight",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_DirectionIndRight>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_DirectionIndRight>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_DirectionIndRight));
        // (de-)serializers and carriers for Enh_TrunLight setFlowLampEnable
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, FlowLampEnableStatus>> adc1p_setFlowLampEnable(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, FlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_setFlowLampEnable_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetFlowLampEnable,
            "setFlowLampEnable",
            methodQueue_,
            std::move(adc1p_setFlowLampEnable),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetFlowLampEnable>>(std::make_unique<enh_trunlight_SD::Serializer_Output_setFlowLampEnable>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setFlowLampEnable));
        factory.createObject(this->executerInstancegetFlowLampEnableStatus,
            "getFlowLampEnableStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getFlowLampEnableStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFlowLampEnableStatus));
        factory.createObject(this->executerInstanceget_TrunLightSrc,
            "get_TrunLightSrc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_TrunLightSrc>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_TrunLightSrc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_TrunLightSrc));
        factory.createObject(this->executerInstancegetTrunLightFaults,
            "getTrunLightFaults",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetTrunLightFaults>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getTrunLightFaults>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getTrunLightFaults));
        factory.createObject(this->executerInstancegetLHTurnLiDrvSts,
            "getLHTurnLiDrvSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetLHTurnLiDrvSts>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getLHTurnLiDrvSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getLHTurnLiDrvSts));
        factory.createObject(this->executerInstancegetRHTurnLiDrvSts,
            "getRHTurnLiDrvSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRHTurnLiDrvSts>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getRHTurnLiDrvSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRHTurnLiDrvSts));
        factory.createObject(this->executerInstancegetCPDEnableStatus,
            "getCPDEnableStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetCPDEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getCPDEnableStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getCPDEnableStatus));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = enh_trunlight_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNtf_LHTrunLightSts, 
                "EventNtf_LHTrunLightSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_LHTrunLightSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_LHTrunLightSts));
        factory.createObject(this->EventNtf_RHTrunLightSts, 
                "EventNtf_RHTrunLightSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_RHTrunLightSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_RHTrunLightSts));
        factory.createObject(this->EventNtf_DirectionIndLeft, 
                "EventNtf_DirectionIndLeft", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_DirectionIndLeft>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_DirectionIndLeft));
        factory.createObject(this->EventNtf_DirectionIndRight, 
                "EventNtf_DirectionIndRight", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_DirectionIndRight>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_DirectionIndRight));
        factory.createObject(this->EventNotifytFlowLampEnableStatus, 
                "EventNotifytFlowLampEnableStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<FlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifytFlowLampEnableStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<FlowLampEnableStatus>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifytFlowLampEnableStatus));
        factory.createObject(this->EventNtf_TrunLightSrc, 
                "EventNtf_TrunLightSrc", 
                ara::com::UniquePtr<::com::serializer::ISerializer<TrunSrc_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNtf_TrunLightSrc>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<TrunSrc_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNtf_TrunLightSrc));
        factory.createObject(this->EventNotifyTrunLightFaults, 
                "EventNotifyTrunLightFaults", 
                ara::com::UniquePtr<::com::serializer::ISerializer<LightFaults_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyTrunLightFaults>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyTrunLightFaults));
        factory.createObject(this->EventNotifyLHTurnLiDrvSts, 
                "EventNotifyLHTurnLiDrvSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyLHTurnLiDrvSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyLHTurnLiDrvSts));
        factory.createObject(this->EventNotifyRHTurnLiDrvSts, 
                "EventNotifyRHTurnLiDrvSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyRHTurnLiDrvSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyRHTurnLiDrvSts));
        factory.createObject(this->EventNotifyCPDClosedWarning, 
                "EventNotifyCPDClosedWarning", 
                ara::com::UniquePtr<::com::serializer::ISerializer<CPDClosedWarning>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyCPDClosedWarning>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<CPDClosedWarning>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyCPDClosedWarning));
        factory.createObject(this->EventNotifyCPDEnableStatus, 
                "EventNotifyCPDEnableStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<CPDEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_EventNotifyCPDEnableStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<CPDEnableStatus>>(::com::InstanceId)>(getS2SEventSerializer_Enh_TrunLight_EventNotifyCPDEnableStatus));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Enh_TrunLight RR_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TurnLightReq_S>> adc1p_RR_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TurnLightReq_S>>(std::make_unique<enh_trunlight_SD::Deserializer_RR_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_Req,
            "RR_Req",
            methodQueue_,
            std::move(adc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Req>>(std::make_unique<enh_trunlight_SD::Serializer_Output_RR_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Req));
        factory.createObject(this->executerInstanceget_LHTrunLightSts,
            "get_LHTrunLightSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_LHTrunLightSts>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_LHTrunLightSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_LHTrunLightSts));
        factory.createObject(this->executerInstanceget_RHTrunLightSts,
            "get_RHTrunLightSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_RHTrunLightSts>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_RHTrunLightSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_RHTrunLightSts));
        factory.createObject(this->executerInstanceget_DirectionIndLeft,
            "get_DirectionIndLeft",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_DirectionIndLeft>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_DirectionIndLeft>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_DirectionIndLeft));
        factory.createObject(this->executerInstanceget_DirectionIndRight,
            "get_DirectionIndRight",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_DirectionIndRight>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_DirectionIndRight>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_DirectionIndRight));
        // (de-)serializers and carriers for Enh_TrunLight setFlowLampEnable
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, FlowLampEnableStatus>> adc1p_setFlowLampEnable(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, FlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_setFlowLampEnable_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetFlowLampEnable,
            "setFlowLampEnable",
            methodQueue_,
            std::move(adc1p_setFlowLampEnable),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetFlowLampEnable>>(std::make_unique<enh_trunlight_SD::Serializer_Output_setFlowLampEnable>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setFlowLampEnable));
        factory.createObject(this->executerInstancegetFlowLampEnableStatus,
            "getFlowLampEnableStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetFlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getFlowLampEnableStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getFlowLampEnableStatus));
        factory.createObject(this->executerInstanceget_TrunLightSrc,
            "get_TrunLightSrc",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_TrunLightSrc>>(std::make_unique<enh_trunlight_SD::Serializer_Output_get_TrunLightSrc>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_TrunLightSrc));
        factory.createObject(this->executerInstancegetTrunLightFaults,
            "getTrunLightFaults",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetTrunLightFaults>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getTrunLightFaults>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getTrunLightFaults));
        factory.createObject(this->executerInstancegetLHTurnLiDrvSts,
            "getLHTurnLiDrvSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetLHTurnLiDrvSts>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getLHTurnLiDrvSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getLHTurnLiDrvSts));
        factory.createObject(this->executerInstancegetRHTurnLiDrvSts,
            "getRHTurnLiDrvSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetRHTurnLiDrvSts>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getRHTurnLiDrvSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getRHTurnLiDrvSts));
        factory.createObject(this->executerInstancegetCPDEnableStatus,
            "getCPDEnableStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetCPDEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_Output_getCPDEnableStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getCPDEnableStatus));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceRR_Req.RegisterProcessingFunction(std::bind(&Enh_TrunLightSkeleton::RR_Req, this, std::placeholders::_1));
    executerInstanceget_LHTrunLightSts.RegisterProcessingFunction(std::bind(&Enh_TrunLightSkeleton::get_LHTrunLightSts, this));
    executerInstanceget_RHTrunLightSts.RegisterProcessingFunction(std::bind(&Enh_TrunLightSkeleton::get_RHTrunLightSts, this));
    executerInstanceget_DirectionIndLeft.RegisterProcessingFunction(std::bind(&Enh_TrunLightSkeleton::get_DirectionIndLeft, this));
    executerInstanceget_DirectionIndRight.RegisterProcessingFunction(std::bind(&Enh_TrunLightSkeleton::get_DirectionIndRight, this));
    executerInstancesetFlowLampEnable.RegisterProcessingFunction(std::bind(&Enh_TrunLightSkeleton::setFlowLampEnable, this, std::placeholders::_1));
    executerInstancegetFlowLampEnableStatus.RegisterProcessingFunction(std::bind(&Enh_TrunLightSkeleton::getFlowLampEnableStatus, this));
    executerInstanceget_TrunLightSrc.RegisterProcessingFunction(std::bind(&Enh_TrunLightSkeleton::get_TrunLightSrc, this));
    executerInstancegetTrunLightFaults.RegisterProcessingFunction(std::bind(&Enh_TrunLightSkeleton::getTrunLightFaults, this));
    executerInstancegetLHTurnLiDrvSts.RegisterProcessingFunction(std::bind(&Enh_TrunLightSkeleton::getLHTurnLiDrvSts, this));
    executerInstancegetRHTurnLiDrvSts.RegisterProcessingFunction(std::bind(&Enh_TrunLightSkeleton::getRHTurnLiDrvSts, this));
    executerInstancegetCPDEnableStatus.RegisterProcessingFunction(std::bind(&Enh_TrunLightSkeleton::getCPDEnableStatus, this));

    // Initialize all components
    BaseClass::initComponent(this->EventNtf_LHTrunLightSts);
    BaseClass::initComponent(this->EventNtf_RHTrunLightSts);
    BaseClass::initComponent(this->EventNtf_DirectionIndLeft);
    BaseClass::initComponent(this->EventNtf_DirectionIndRight);
    BaseClass::initComponent(this->EventNotifytFlowLampEnableStatus);
    BaseClass::initComponent(this->EventNtf_TrunLightSrc);
    BaseClass::initComponent(this->EventNotifyTrunLightFaults);
    BaseClass::initComponent(this->EventNotifyLHTurnLiDrvSts);
    BaseClass::initComponent(this->EventNotifyRHTurnLiDrvSts);
    BaseClass::initComponent(this->EventNotifyCPDClosedWarning);
    BaseClass::initComponent(this->EventNotifyCPDEnableStatus);
    BaseClass::initComponent(this->executerInstanceRR_Req);
    BaseClass::initComponent(this->executerInstanceget_LHTrunLightSts);
    BaseClass::initComponent(this->executerInstanceget_RHTrunLightSts);
    BaseClass::initComponent(this->executerInstanceget_DirectionIndLeft);
    BaseClass::initComponent(this->executerInstanceget_DirectionIndRight);
    BaseClass::initComponent(this->executerInstancesetFlowLampEnable);
    BaseClass::initComponent(this->executerInstancegetFlowLampEnableStatus);
    BaseClass::initComponent(this->executerInstanceget_TrunLightSrc);
    BaseClass::initComponent(this->executerInstancegetTrunLightFaults);
    BaseClass::initComponent(this->executerInstancegetLHTurnLiDrvSts);
    BaseClass::initComponent(this->executerInstancegetRHTurnLiDrvSts);
    BaseClass::initComponent(this->executerInstancegetCPDEnableStatus);
}

Enh_TrunLightSkeleton::~Enh_TrunLightSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNtf_LHTrunLightSts);
    BaseClass::deinitComponent(this->EventNtf_RHTrunLightSts);
    BaseClass::deinitComponent(this->EventNtf_DirectionIndLeft);
    BaseClass::deinitComponent(this->EventNtf_DirectionIndRight);
    BaseClass::deinitComponent(this->EventNotifytFlowLampEnableStatus);
    BaseClass::deinitComponent(this->EventNtf_TrunLightSrc);
    BaseClass::deinitComponent(this->EventNotifyTrunLightFaults);
    BaseClass::deinitComponent(this->EventNotifyLHTurnLiDrvSts);
    BaseClass::deinitComponent(this->EventNotifyRHTurnLiDrvSts);
    BaseClass::deinitComponent(this->EventNotifyCPDClosedWarning);
    BaseClass::deinitComponent(this->EventNotifyCPDEnableStatus);
    BaseClass::deinitComponent(this->executerInstanceRR_Req);
    BaseClass::deinitComponent(this->executerInstanceget_LHTrunLightSts);
    BaseClass::deinitComponent(this->executerInstanceget_RHTrunLightSts);
    BaseClass::deinitComponent(this->executerInstanceget_DirectionIndLeft);
    BaseClass::deinitComponent(this->executerInstanceget_DirectionIndRight);
    BaseClass::deinitComponent(this->executerInstancesetFlowLampEnable);
    BaseClass::deinitComponent(this->executerInstancegetFlowLampEnableStatus);
    BaseClass::deinitComponent(this->executerInstanceget_TrunLightSrc);
    BaseClass::deinitComponent(this->executerInstancegetTrunLightFaults);
    BaseClass::deinitComponent(this->executerInstancegetLHTurnLiDrvSts);
    BaseClass::deinitComponent(this->executerInstancegetRHTurnLiDrvSts);
    BaseClass::deinitComponent(this->executerInstancegetCPDEnableStatus);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> Enh_TrunLightSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtf_LHTrunLightSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtf_RHTrunLightSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtf_DirectionIndLeft)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtf_DirectionIndRight)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifytFlowLampEnableStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtf_TrunLightSrc)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyTrunLightFaults)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyLHTurnLiDrvSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyRHTurnLiDrvSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyCPDClosedWarning)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyCPDEnableStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_Req)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceget_LHTrunLightSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceget_RHTrunLightSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceget_DirectionIndLeft)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceget_DirectionIndRight)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancesetFlowLampEnable)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetFlowLampEnableStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceget_TrunLightSrc)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetTrunLightFaults)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetLHTurnLiDrvSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetRHTurnLiDrvSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetCPDEnableStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void Enh_TrunLightSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNtf_LHTrunLightSts);
    BaseClass::stopOfferComponent(this->EventNtf_RHTrunLightSts);
    BaseClass::stopOfferComponent(this->EventNtf_DirectionIndLeft);
    BaseClass::stopOfferComponent(this->EventNtf_DirectionIndRight);
    BaseClass::stopOfferComponent(this->EventNotifytFlowLampEnableStatus);
    BaseClass::stopOfferComponent(this->EventNtf_TrunLightSrc);
    BaseClass::stopOfferComponent(this->EventNotifyTrunLightFaults);
    BaseClass::stopOfferComponent(this->EventNotifyLHTurnLiDrvSts);
    BaseClass::stopOfferComponent(this->EventNotifyRHTurnLiDrvSts);
    BaseClass::stopOfferComponent(this->EventNotifyCPDClosedWarning);
    BaseClass::stopOfferComponent(this->EventNotifyCPDEnableStatus);
    BaseClass::stopOfferComponent(this->executerInstanceRR_Req);
    BaseClass::stopOfferComponent(this->executerInstanceget_LHTrunLightSts);
    BaseClass::stopOfferComponent(this->executerInstanceget_RHTrunLightSts);
    BaseClass::stopOfferComponent(this->executerInstanceget_DirectionIndLeft);
    BaseClass::stopOfferComponent(this->executerInstanceget_DirectionIndRight);
    BaseClass::stopOfferComponent(this->executerInstancesetFlowLampEnable);
    BaseClass::stopOfferComponent(this->executerInstancegetFlowLampEnableStatus);
    BaseClass::stopOfferComponent(this->executerInstanceget_TrunLightSrc);
    BaseClass::stopOfferComponent(this->executerInstancegetTrunLightFaults);
    BaseClass::stopOfferComponent(this->executerInstancegetLHTurnLiDrvSts);
    BaseClass::stopOfferComponent(this->executerInstancegetRHTurnLiDrvSts);
    BaseClass::stopOfferComponent(this->executerInstancegetCPDEnableStatus);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
