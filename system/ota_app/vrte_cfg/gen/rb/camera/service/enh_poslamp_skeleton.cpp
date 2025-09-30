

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
 * \\file   enh_poslamp_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for Enh_PosLamp
 *
 */
#include "rb/camera/service/enh_poslamp_skeleton.h"
#include "rb/camera/service/enh_poslamp_mapping.h"
#include "rb/camera/service/enh_poslamp_serializer.h"
#include "rb/camera/service/enh_poslamp_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetEnh_PosLampProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance Enh_PosLamp_ProvidedImplicitServiceInstances
    {
        &(GetEnh_PosLampServiceIntfCfg()),
        0U
    };
    return Enh_PosLamp_ProvidedImplicitServiceInstances;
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

// Method to check for unmodelled application error codes for get_PosLampSts
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_get_PosLampSts(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for setPosLampEnable
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_setPosLampEnable(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getPosLampEnableStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getPosLampEnableStatus(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getPosLampFaults
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getPosLampFaults(ara::core::ErrorCode code){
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


Enh_PosLampSkeleton::Enh_PosLampSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

Enh_PosLampSkeleton::Enh_PosLampSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

Enh_PosLampSkeleton::Enh_PosLampSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void Enh_PosLampSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetEnh_PosLampProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for Enh_PosLamp Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = enh_poslamp_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNtf_PosLampSt, 
                "EventNtf_PosLampSt", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_poslamp_SD::Serializer_EventNtf_PosLampSt>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_PosLamp_EventNtf_PosLampSt));
        factory.createObject(this->EventNotifyPosLampEnableStatus, 
                "EventNotifyPosLampEnableStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<PosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Serializer_EventNotifyPosLampEnableStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<PosLampEnableStatus>>(::com::InstanceId)>(getS2SEventSerializer_Enh_PosLamp_EventNotifyPosLampEnableStatus));
        factory.createObject(this->EventNotifyPosLampFaults, 
                "EventNotifyPosLampFaults", 
                ara::com::UniquePtr<::com::serializer::ISerializer<LightFaults_E>>(std::make_unique<enh_poslamp_SD::Serializer_EventNotifyPosLampFaults>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_PosLamp_EventNotifyPosLampFaults));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Enh_PosLamp RR_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PosLampReq_S>> adc1p_RR_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PosLampReq_S>>(std::make_unique<enh_poslamp_SD::Deserializer_RR_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_Req,
            "RR_Req",
            methodQueue_,
            std::move(adc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Req>>(std::make_unique<enh_poslamp_SD::Serializer_Output_RR_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Req));
        factory.createObject(this->executerInstanceget_PosLampSts,
            "get_PosLampSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_PosLampSts>>(std::make_unique<enh_poslamp_SD::Serializer_Output_get_PosLampSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_PosLampSts));
        // (de-)serializers and carriers for Enh_PosLamp setPosLampEnable
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PosLampEnableStatus>> adc1p_setPosLampEnable(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Deserializer_setPosLampEnable_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetPosLampEnable,
            "setPosLampEnable",
            methodQueue_,
            std::move(adc1p_setPosLampEnable),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetPosLampEnable>>(std::make_unique<enh_poslamp_SD::Serializer_Output_setPosLampEnable>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setPosLampEnable));
        factory.createObject(this->executerInstancegetPosLampEnableStatus,
            "getPosLampEnableStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Serializer_Output_getPosLampEnableStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPosLampEnableStatus));
        factory.createObject(this->executerInstancegetPosLampFaults,
            "getPosLampFaults",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPosLampFaults>>(std::make_unique<enh_poslamp_SD::Serializer_Output_getPosLampFaults>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPosLampFaults));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = enh_poslamp_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNtf_PosLampSt, 
                "EventNtf_PosLampSt", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_poslamp_SD::Serializer_EventNtf_PosLampSt>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_PosLamp_EventNtf_PosLampSt));
        factory.createObject(this->EventNotifyPosLampEnableStatus, 
                "EventNotifyPosLampEnableStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<PosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Serializer_EventNotifyPosLampEnableStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<PosLampEnableStatus>>(::com::InstanceId)>(getS2SEventSerializer_Enh_PosLamp_EventNotifyPosLampEnableStatus));
        factory.createObject(this->EventNotifyPosLampFaults, 
                "EventNotifyPosLampFaults", 
                ara::com::UniquePtr<::com::serializer::ISerializer<LightFaults_E>>(std::make_unique<enh_poslamp_SD::Serializer_EventNotifyPosLampFaults>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_PosLamp_EventNotifyPosLampFaults));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Enh_PosLamp RR_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PosLampReq_S>> adc1p_RR_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PosLampReq_S>>(std::make_unique<enh_poslamp_SD::Deserializer_RR_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_Req,
            "RR_Req",
            methodQueue_,
            std::move(adc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Req>>(std::make_unique<enh_poslamp_SD::Serializer_Output_RR_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Req));
        factory.createObject(this->executerInstanceget_PosLampSts,
            "get_PosLampSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_PosLampSts>>(std::make_unique<enh_poslamp_SD::Serializer_Output_get_PosLampSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_PosLampSts));
        // (de-)serializers and carriers for Enh_PosLamp setPosLampEnable
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PosLampEnableStatus>> adc1p_setPosLampEnable(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Deserializer_setPosLampEnable_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetPosLampEnable,
            "setPosLampEnable",
            methodQueue_,
            std::move(adc1p_setPosLampEnable),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetPosLampEnable>>(std::make_unique<enh_poslamp_SD::Serializer_Output_setPosLampEnable>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setPosLampEnable));
        factory.createObject(this->executerInstancegetPosLampEnableStatus,
            "getPosLampEnableStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Serializer_Output_getPosLampEnableStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPosLampEnableStatus));
        factory.createObject(this->executerInstancegetPosLampFaults,
            "getPosLampFaults",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPosLampFaults>>(std::make_unique<enh_poslamp_SD::Serializer_Output_getPosLampFaults>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPosLampFaults));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = enh_poslamp_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNtf_PosLampSt, 
                "EventNtf_PosLampSt", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SwitchSts_E>>(std::make_unique<enh_poslamp_SD::Serializer_EventNtf_PosLampSt>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_PosLamp_EventNtf_PosLampSt));
        factory.createObject(this->EventNotifyPosLampEnableStatus, 
                "EventNotifyPosLampEnableStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<PosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Serializer_EventNotifyPosLampEnableStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<PosLampEnableStatus>>(::com::InstanceId)>(getS2SEventSerializer_Enh_PosLamp_EventNotifyPosLampEnableStatus));
        factory.createObject(this->EventNotifyPosLampFaults, 
                "EventNotifyPosLampFaults", 
                ara::com::UniquePtr<::com::serializer::ISerializer<LightFaults_E>>(std::make_unique<enh_poslamp_SD::Serializer_EventNotifyPosLampFaults>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventSerializer_Enh_PosLamp_EventNotifyPosLampFaults));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Enh_PosLamp RR_Req
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PosLampReq_S>> adc1p_RR_Req(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PosLampReq_S>>(std::make_unique<enh_poslamp_SD::Deserializer_RR_Req_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_Req,
            "RR_Req",
            methodQueue_,
            std::move(adc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Req>>(std::make_unique<enh_poslamp_SD::Serializer_Output_RR_Req>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Req));
        factory.createObject(this->executerInstanceget_PosLampSts,
            "get_PosLampSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<Outputget_PosLampSts>>(std::make_unique<enh_poslamp_SD::Serializer_Output_get_PosLampSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_get_PosLampSts));
        // (de-)serializers and carriers for Enh_PosLamp setPosLampEnable
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PosLampEnableStatus>> adc1p_setPosLampEnable(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Deserializer_setPosLampEnable_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetPosLampEnable,
            "setPosLampEnable",
            methodQueue_,
            std::move(adc1p_setPosLampEnable),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetPosLampEnable>>(std::make_unique<enh_poslamp_SD::Serializer_Output_setPosLampEnable>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setPosLampEnable));
        factory.createObject(this->executerInstancegetPosLampEnableStatus,
            "getPosLampEnableStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Serializer_Output_getPosLampEnableStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPosLampEnableStatus));
        factory.createObject(this->executerInstancegetPosLampFaults,
            "getPosLampFaults",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetPosLampFaults>>(std::make_unique<enh_poslamp_SD::Serializer_Output_getPosLampFaults>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getPosLampFaults));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceRR_Req.RegisterProcessingFunction(std::bind(&Enh_PosLampSkeleton::RR_Req, this, std::placeholders::_1));
    executerInstanceget_PosLampSts.RegisterProcessingFunction(std::bind(&Enh_PosLampSkeleton::get_PosLampSts, this));
    executerInstancesetPosLampEnable.RegisterProcessingFunction(std::bind(&Enh_PosLampSkeleton::setPosLampEnable, this, std::placeholders::_1));
    executerInstancegetPosLampEnableStatus.RegisterProcessingFunction(std::bind(&Enh_PosLampSkeleton::getPosLampEnableStatus, this));
    executerInstancegetPosLampFaults.RegisterProcessingFunction(std::bind(&Enh_PosLampSkeleton::getPosLampFaults, this));

    // Initialize all components
    BaseClass::initComponent(this->EventNtf_PosLampSt);
    BaseClass::initComponent(this->EventNotifyPosLampEnableStatus);
    BaseClass::initComponent(this->EventNotifyPosLampFaults);
    BaseClass::initComponent(this->executerInstanceRR_Req);
    BaseClass::initComponent(this->executerInstanceget_PosLampSts);
    BaseClass::initComponent(this->executerInstancesetPosLampEnable);
    BaseClass::initComponent(this->executerInstancegetPosLampEnableStatus);
    BaseClass::initComponent(this->executerInstancegetPosLampFaults);
}

Enh_PosLampSkeleton::~Enh_PosLampSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNtf_PosLampSt);
    BaseClass::deinitComponent(this->EventNotifyPosLampEnableStatus);
    BaseClass::deinitComponent(this->EventNotifyPosLampFaults);
    BaseClass::deinitComponent(this->executerInstanceRR_Req);
    BaseClass::deinitComponent(this->executerInstanceget_PosLampSts);
    BaseClass::deinitComponent(this->executerInstancesetPosLampEnable);
    BaseClass::deinitComponent(this->executerInstancegetPosLampEnableStatus);
    BaseClass::deinitComponent(this->executerInstancegetPosLampFaults);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> Enh_PosLampSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNtf_PosLampSt)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyPosLampEnableStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyPosLampFaults)};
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
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceget_PosLampSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancesetPosLampEnable)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetPosLampEnableStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetPosLampFaults)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void Enh_PosLampSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNtf_PosLampSt);
    BaseClass::stopOfferComponent(this->EventNotifyPosLampEnableStatus);
    BaseClass::stopOfferComponent(this->EventNotifyPosLampFaults);
    BaseClass::stopOfferComponent(this->executerInstanceRR_Req);
    BaseClass::stopOfferComponent(this->executerInstanceget_PosLampSts);
    BaseClass::stopOfferComponent(this->executerInstancesetPosLampEnable);
    BaseClass::stopOfferComponent(this->executerInstancegetPosLampEnableStatus);
    BaseClass::stopOfferComponent(this->executerInstancegetPosLampFaults);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
