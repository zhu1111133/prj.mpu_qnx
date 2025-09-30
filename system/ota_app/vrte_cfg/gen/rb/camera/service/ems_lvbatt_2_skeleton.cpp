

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
 * \\file   ems_lvbatt_2_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for EMS_LVBatt_2
 *
 */
#include "rb/camera/service/ems_lvbatt_2_skeleton.h"
#include "rb/camera/service/ems_lvbatt_2_mapping.h"
#include "rb/camera/service/ems_lvbatt_2_serializer.h"
#include "rb/camera/service/ems_lvbatt_2_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetEMS_LVBatt_2ProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance EMS_LVBatt_2_ProvidedImplicitServiceInstances
    {
        &(GetEMS_LVBatt_2ServiceIntfCfg()),
        0U
    };
    return EMS_LVBatt_2_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for getSOC
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getSOC(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getSOE
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getSOE(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getSOH
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getSOH(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for setLowSocThrd
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_setLowSocThrd(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getAccuStat
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getAccuStat(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for getVolt
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_getVolt(ara::core::ErrorCode code){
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


EMS_LVBatt_2Skeleton::EMS_LVBatt_2Skeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

EMS_LVBatt_2Skeleton::EMS_LVBatt_2Skeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

EMS_LVBatt_2Skeleton::EMS_LVBatt_2Skeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void EMS_LVBatt_2Skeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetEMS_LVBatt_2ProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for EMS_LVBatt_2 Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = ems_lvbatt_2_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventNotifySOC, 
                "EventNotifySOC", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_Percent>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifySOC>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_Percent>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifySOC));
        factory.createObject(this->EventNotifySOE, 
                "EventNotifySOE", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_LvBattAccuStat>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifySOE>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvBattAccuStat>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifySOE));
        factory.createObject(this->EventNotifySOH, 
                "EventNotifySOH", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_Percent>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifySOH>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_Percent>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifySOH));
        factory.createObject(this->EventNotifyAlarm, 
                "EventNotifyAlarm", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_LvBattAlarmEvent>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifyAlarm>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvBattAlarmEvent>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifyAlarm));
        factory.createObject(this->EventNotifyVolt, 
                "EventNotifyVolt", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_LvVoltage>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifyVolt>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvVoltage>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifyVolt));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for EMS_LVBatt_2 getSOC
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getSOC(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getSOC_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetSOC,
            "getSOC",
            methodQueue_,
            std::move(adc1p_getSOC),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSOC>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getSOC>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSOC));
        // (de-)serializers and carriers for EMS_LVBatt_2 getSOE
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getSOE(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getSOE_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetSOE,
            "getSOE",
            methodQueue_,
            std::move(adc1p_getSOE),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSOE>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getSOE>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSOE));
        // (de-)serializers and carriers for EMS_LVBatt_2 getSOH
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getSOH(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getSOH_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetSOH,
            "getSOH",
            methodQueue_,
            std::move(adc1p_getSOH),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSOH>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getSOH>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSOH));
        // (de-)serializers and carriers for EMS_LVBatt_2 setLowSocThrd
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_Percent>> adc1p_setLowSocThrd(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_Percent>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_setLowSocThrd_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetLowSocThrd,
            "setLowSocThrd",
            methodQueue_,
            std::move(adc1p_setLowSocThrd),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetLowSocThrd>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_setLowSocThrd>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setLowSocThrd));
        // (de-)serializers and carriers for EMS_LVBatt_2 getAccuStat
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getAccuStat(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getAccuStat_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetAccuStat,
            "getAccuStat",
            methodQueue_,
            std::move(adc1p_getAccuStat),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetAccuStat>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getAccuStat>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getAccuStat));
        // (de-)serializers and carriers for EMS_LVBatt_2 getVolt
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getVolt(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getVolt_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetVolt,
            "getVolt",
            methodQueue_,
            std::move(adc1p_getVolt),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetVolt>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getVolt>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getVolt));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = ems_lvbatt_2_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventNotifySOC, 
                "EventNotifySOC", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_Percent>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifySOC>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_Percent>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifySOC));
        factory.createObject(this->EventNotifySOE, 
                "EventNotifySOE", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_LvBattAccuStat>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifySOE>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvBattAccuStat>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifySOE));
        factory.createObject(this->EventNotifySOH, 
                "EventNotifySOH", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_Percent>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifySOH>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_Percent>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifySOH));
        factory.createObject(this->EventNotifyAlarm, 
                "EventNotifyAlarm", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_LvBattAlarmEvent>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifyAlarm>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvBattAlarmEvent>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifyAlarm));
        factory.createObject(this->EventNotifyVolt, 
                "EventNotifyVolt", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_LvVoltage>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifyVolt>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvVoltage>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifyVolt));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for EMS_LVBatt_2 getSOC
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getSOC(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getSOC_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetSOC,
            "getSOC",
            methodQueue_,
            std::move(adc1p_getSOC),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSOC>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getSOC>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSOC));
        // (de-)serializers and carriers for EMS_LVBatt_2 getSOE
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getSOE(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getSOE_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetSOE,
            "getSOE",
            methodQueue_,
            std::move(adc1p_getSOE),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSOE>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getSOE>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSOE));
        // (de-)serializers and carriers for EMS_LVBatt_2 getSOH
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getSOH(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getSOH_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetSOH,
            "getSOH",
            methodQueue_,
            std::move(adc1p_getSOH),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSOH>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getSOH>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSOH));
        // (de-)serializers and carriers for EMS_LVBatt_2 setLowSocThrd
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_Percent>> adc1p_setLowSocThrd(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_Percent>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_setLowSocThrd_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetLowSocThrd,
            "setLowSocThrd",
            methodQueue_,
            std::move(adc1p_setLowSocThrd),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetLowSocThrd>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_setLowSocThrd>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setLowSocThrd));
        // (de-)serializers and carriers for EMS_LVBatt_2 getAccuStat
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getAccuStat(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getAccuStat_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetAccuStat,
            "getAccuStat",
            methodQueue_,
            std::move(adc1p_getAccuStat),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetAccuStat>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getAccuStat>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getAccuStat));
        // (de-)serializers and carriers for EMS_LVBatt_2 getVolt
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getVolt(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getVolt_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetVolt,
            "getVolt",
            methodQueue_,
            std::move(adc1p_getVolt),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetVolt>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getVolt>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getVolt));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = ems_lvbatt_2_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventNotifySOC, 
                "EventNotifySOC", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_Percent>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifySOC>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_Percent>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifySOC));
        factory.createObject(this->EventNotifySOE, 
                "EventNotifySOE", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_LvBattAccuStat>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifySOE>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvBattAccuStat>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifySOE));
        factory.createObject(this->EventNotifySOH, 
                "EventNotifySOH", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_Percent>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifySOH>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_Percent>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifySOH));
        factory.createObject(this->EventNotifyAlarm, 
                "EventNotifyAlarm", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_LvBattAlarmEvent>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifyAlarm>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvBattAlarmEvent>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifyAlarm));
        factory.createObject(this->EventNotifyVolt, 
                "EventNotifyVolt", 
                ara::com::UniquePtr<::com::serializer::ISerializer<EMS_LvVoltage>>(std::make_unique<ems_lvbatt_2_SD::Serializer_EventNotifyVolt>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvVoltage>>(::com::InstanceId)>(getS2SEventSerializer_EMS_LVBatt_2_EventNotifyVolt));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for EMS_LVBatt_2 getSOC
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getSOC(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getSOC_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetSOC,
            "getSOC",
            methodQueue_,
            std::move(adc1p_getSOC),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSOC>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getSOC>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSOC));
        // (de-)serializers and carriers for EMS_LVBatt_2 getSOE
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getSOE(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getSOE_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetSOE,
            "getSOE",
            methodQueue_,
            std::move(adc1p_getSOE),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSOE>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getSOE>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSOE));
        // (de-)serializers and carriers for EMS_LVBatt_2 getSOH
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getSOH(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getSOH_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetSOH,
            "getSOH",
            methodQueue_,
            std::move(adc1p_getSOH),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetSOH>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getSOH>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getSOH));
        // (de-)serializers and carriers for EMS_LVBatt_2 setLowSocThrd
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_Percent>> adc1p_setLowSocThrd(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_Percent>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_setLowSocThrd_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancesetLowSocThrd,
            "setLowSocThrd",
            methodQueue_,
            std::move(adc1p_setLowSocThrd),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputsetLowSocThrd>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_setLowSocThrd>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_setLowSocThrd));
        // (de-)serializers and carriers for EMS_LVBatt_2 getAccuStat
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getAccuStat(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getAccuStat_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetAccuStat,
            "getAccuStat",
            methodQueue_,
            std::move(adc1p_getAccuStat),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetAccuStat>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getAccuStat>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getAccuStat));
        // (de-)serializers and carriers for EMS_LVBatt_2 getVolt
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>> adc1p_getVolt(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_2_SD::Deserializer_getVolt_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancegetVolt,
            "getVolt",
            methodQueue_,
            std::move(adc1p_getVolt),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetVolt>>(std::make_unique<ems_lvbatt_2_SD::Serializer_Output_getVolt>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_getVolt));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstancegetSOC.RegisterProcessingFunction(std::bind(&EMS_LVBatt_2Skeleton::getSOC, this, std::placeholders::_1));
    executerInstancegetSOE.RegisterProcessingFunction(std::bind(&EMS_LVBatt_2Skeleton::getSOE, this, std::placeholders::_1));
    executerInstancegetSOH.RegisterProcessingFunction(std::bind(&EMS_LVBatt_2Skeleton::getSOH, this, std::placeholders::_1));
    executerInstancesetLowSocThrd.RegisterProcessingFunction(std::bind(&EMS_LVBatt_2Skeleton::setLowSocThrd, this, std::placeholders::_1));
    executerInstancegetAccuStat.RegisterProcessingFunction(std::bind(&EMS_LVBatt_2Skeleton::getAccuStat, this, std::placeholders::_1));
    executerInstancegetVolt.RegisterProcessingFunction(std::bind(&EMS_LVBatt_2Skeleton::getVolt, this, std::placeholders::_1));

    // Initialize all components
    BaseClass::initComponent(this->EventNotifySOC);
    BaseClass::initComponent(this->EventNotifySOE);
    BaseClass::initComponent(this->EventNotifySOH);
    BaseClass::initComponent(this->EventNotifyAlarm);
    BaseClass::initComponent(this->EventNotifyVolt);
    BaseClass::initComponent(this->executerInstancegetSOC);
    BaseClass::initComponent(this->executerInstancegetSOE);
    BaseClass::initComponent(this->executerInstancegetSOH);
    BaseClass::initComponent(this->executerInstancesetLowSocThrd);
    BaseClass::initComponent(this->executerInstancegetAccuStat);
    BaseClass::initComponent(this->executerInstancegetVolt);
}

EMS_LVBatt_2Skeleton::~EMS_LVBatt_2Skeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventNotifySOC);
    BaseClass::deinitComponent(this->EventNotifySOE);
    BaseClass::deinitComponent(this->EventNotifySOH);
    BaseClass::deinitComponent(this->EventNotifyAlarm);
    BaseClass::deinitComponent(this->EventNotifyVolt);
    BaseClass::deinitComponent(this->executerInstancegetSOC);
    BaseClass::deinitComponent(this->executerInstancegetSOE);
    BaseClass::deinitComponent(this->executerInstancegetSOH);
    BaseClass::deinitComponent(this->executerInstancesetLowSocThrd);
    BaseClass::deinitComponent(this->executerInstancegetAccuStat);
    BaseClass::deinitComponent(this->executerInstancegetVolt);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> EMS_LVBatt_2Skeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifySOC)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifySOE)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifySOH)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyAlarm)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventNotifyVolt)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetSOC)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetSOE)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetSOH)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancesetLowSocThrd)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetAccuStat)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancegetVolt)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void EMS_LVBatt_2Skeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventNotifySOC);
    BaseClass::stopOfferComponent(this->EventNotifySOE);
    BaseClass::stopOfferComponent(this->EventNotifySOH);
    BaseClass::stopOfferComponent(this->EventNotifyAlarm);
    BaseClass::stopOfferComponent(this->EventNotifyVolt);
    BaseClass::stopOfferComponent(this->executerInstancegetSOC);
    BaseClass::stopOfferComponent(this->executerInstancegetSOE);
    BaseClass::stopOfferComponent(this->executerInstancegetSOH);
    BaseClass::stopOfferComponent(this->executerInstancesetLowSocThrd);
    BaseClass::stopOfferComponent(this->executerInstancegetAccuStat);
    BaseClass::stopOfferComponent(this->executerInstancegetVolt);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
