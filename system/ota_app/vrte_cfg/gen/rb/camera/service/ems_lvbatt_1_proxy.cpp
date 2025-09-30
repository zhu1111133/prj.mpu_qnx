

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
 * \\file   ems_lvbatt_1_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for EMS_LVBatt_1
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/ems_lvbatt_1_proxy.h"
#include "rb/camera/service/ems_lvbatt_1_serializer.h"
#include "rb/camera/service/ems_lvbatt_1_mapping.h"
#include "rb/camera/service/ems_lvbatt_1_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace rb 
{
namespace camera 
{
namespace service 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetEMS_LVBatt_1RequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance EMS_LVBatt_1_RequiredImplicitServiceInstances
    {
        &(GetEMS_LVBatt_1ServiceIntfCfg()),
        0U
    };
    return EMS_LVBatt_1_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getSOC_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getSOE_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getSOH_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode setLowSocThrd_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getAccuStat_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getVolt_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
EMS_LVBatt_1Proxy::EMS_LVBatt_1Proxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEMS_LVBatt_1RequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = handle.GetInstanceId().getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(handle.GetInstanceId(), implicitInstance)};

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(requiredInstance)};
    if (!isValid)
    {
        // keyword-check-suppress
        ara::core::ErrorCode(ara::com::ComErrc::kErroneousFileHandle).ThrowAsException();
    }

    auto grantResult{::com::sd::Runtime::GetInstance().checkProxyGrant(requiredInstance)};
    if (!grantResult.HasValue())
    {
        Logger::GetInstance().LogError() << "Error during Proxy Creation: " << grantResult.Error().Message();
        // keyword-check-suppress
        grantResult.Error().ThrowAsException();
    }

    switch (static_cast<::com::config::VariantIndex>(requiredInstance.index()))
    {
    case ::com::config::VariantIndex::kImplicit:
    {
        ::com::serializer::SerializerSettings settings = ems_lvbatt_1_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNotifySOC,
          "EventNotifySOC",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_Percent>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifySOC>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_Percent>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifySOC));
      factory.createObject(this->EventNotifySOE,
          "EventNotifySOE",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_LvBattAccuStat>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifySOE>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvBattAccuStat>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifySOE));
      factory.createObject(this->EventNotifySOH,
          "EventNotifySOH",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_Percent>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifySOH>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_Percent>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifySOH));
      factory.createObject(this->EventNotifyAlarm,
          "EventNotifyAlarm",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_LvBattAlarmEvent>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifyAlarm>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvBattAlarmEvent>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifyAlarm));
      factory.createObject(this->EventNotifyVolt,
          "EventNotifyVolt",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_LvVoltage>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifyVolt>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvVoltage>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifyVolt));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for EMS_LVBatt_1 getSOC
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getSOC(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getSOC_param>(settings), std::move(asc0up)));
        factory.createObject(this->getSOC,
            "getSOC", 
            std::move(asc1p_getSOC),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSOC>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getSOC>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSOC_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 getSOE
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getSOE(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getSOE_param>(settings), std::move(asc0up)));
        factory.createObject(this->getSOE,
            "getSOE", 
            std::move(asc1p_getSOE),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSOE>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getSOE>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSOE_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 getSOH
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getSOH(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getSOH_param>(settings), std::move(asc0up)));
        factory.createObject(this->getSOH,
            "getSOH", 
            std::move(asc1p_getSOH),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSOH>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getSOH>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSOH_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 setLowSocThrd
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_Percent>> asc1p_setLowSocThrd(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_Percent>>(std::make_unique<ems_lvbatt_1_SD::Serializer_setLowSocThrd_param>(settings), std::move(asc0up)));
        factory.createObject(this->setLowSocThrd,
            "setLowSocThrd", 
            std::move(asc1p_setLowSocThrd),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetLowSocThrd>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_setLowSocThrd>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setLowSocThrd_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 getAccuStat
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getAccuStat(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getAccuStat_param>(settings), std::move(asc0up)));
        factory.createObject(this->getAccuStat,
            "getAccuStat", 
            std::move(asc1p_getAccuStat),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetAccuStat>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getAccuStat>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getAccuStat_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 getVolt
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getVolt(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getVolt_param>(settings), std::move(asc0up)));
        factory.createObject(this->getVolt,
            "getVolt", 
            std::move(asc1p_getVolt),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetVolt>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getVolt>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getVolt_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = ems_lvbatt_1_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNotifySOC,
          "EventNotifySOC",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_Percent>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifySOC>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_Percent>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifySOC));
      factory.createObject(this->EventNotifySOE,
          "EventNotifySOE",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_LvBattAccuStat>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifySOE>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvBattAccuStat>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifySOE));
      factory.createObject(this->EventNotifySOH,
          "EventNotifySOH",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_Percent>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifySOH>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_Percent>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifySOH));
      factory.createObject(this->EventNotifyAlarm,
          "EventNotifyAlarm",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_LvBattAlarmEvent>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifyAlarm>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvBattAlarmEvent>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifyAlarm));
      factory.createObject(this->EventNotifyVolt,
          "EventNotifyVolt",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_LvVoltage>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifyVolt>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvVoltage>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifyVolt));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for EMS_LVBatt_1 getSOC
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getSOC(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getSOC_param>(settings), std::move(asc0up)));
        factory.createObject(this->getSOC,
            "getSOC", 
            std::move(asc1p_getSOC),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSOC>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getSOC>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSOC_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 getSOE
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getSOE(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getSOE_param>(settings), std::move(asc0up)));
        factory.createObject(this->getSOE,
            "getSOE", 
            std::move(asc1p_getSOE),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSOE>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getSOE>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSOE_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 getSOH
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getSOH(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getSOH_param>(settings), std::move(asc0up)));
        factory.createObject(this->getSOH,
            "getSOH", 
            std::move(asc1p_getSOH),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSOH>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getSOH>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSOH_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 setLowSocThrd
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_Percent>> asc1p_setLowSocThrd(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_Percent>>(std::make_unique<ems_lvbatt_1_SD::Serializer_setLowSocThrd_param>(settings), std::move(asc0up)));
        factory.createObject(this->setLowSocThrd,
            "setLowSocThrd", 
            std::move(asc1p_setLowSocThrd),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetLowSocThrd>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_setLowSocThrd>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setLowSocThrd_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 getAccuStat
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getAccuStat(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getAccuStat_param>(settings), std::move(asc0up)));
        factory.createObject(this->getAccuStat,
            "getAccuStat", 
            std::move(asc1p_getAccuStat),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetAccuStat>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getAccuStat>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getAccuStat_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 getVolt
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getVolt(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getVolt_param>(settings), std::move(asc0up)));
        factory.createObject(this->getVolt,
            "getVolt", 
            std::move(asc1p_getVolt),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetVolt>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getVolt>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getVolt_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = ems_lvbatt_1_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNotifySOC,
          "EventNotifySOC",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_Percent>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifySOC>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_Percent>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifySOC));
      factory.createObject(this->EventNotifySOE,
          "EventNotifySOE",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_LvBattAccuStat>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifySOE>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvBattAccuStat>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifySOE));
      factory.createObject(this->EventNotifySOH,
          "EventNotifySOH",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_Percent>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifySOH>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_Percent>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifySOH));
      factory.createObject(this->EventNotifyAlarm,
          "EventNotifyAlarm",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_LvBattAlarmEvent>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifyAlarm>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvBattAlarmEvent>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifyAlarm));
      factory.createObject(this->EventNotifyVolt,
          "EventNotifyVolt",
          ara::com::UniquePtr<::com::serializer::IDeserializer<EMS_LvVoltage>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_EventNotifyVolt>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvVoltage>>(::com::InstanceId)>(getS2SEventDeserializer_EMS_LVBatt_1_EventNotifyVolt));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for EMS_LVBatt_1 getSOC
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getSOC(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getSOC_param>(settings), std::move(asc0up)));
        factory.createObject(this->getSOC,
            "getSOC", 
            std::move(asc1p_getSOC),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSOC>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getSOC>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSOC_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 getSOE
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getSOE(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getSOE_param>(settings), std::move(asc0up)));
        factory.createObject(this->getSOE,
            "getSOE", 
            std::move(asc1p_getSOE),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSOE>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getSOE>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSOE_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 getSOH
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getSOH(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getSOH_param>(settings), std::move(asc0up)));
        factory.createObject(this->getSOH,
            "getSOH", 
            std::move(asc1p_getSOH),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetSOH>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getSOH>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getSOH_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 setLowSocThrd
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_Percent>> asc1p_setLowSocThrd(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_Percent>>(std::make_unique<ems_lvbatt_1_SD::Serializer_setLowSocThrd_param>(settings), std::move(asc0up)));
        factory.createObject(this->setLowSocThrd,
            "setLowSocThrd", 
            std::move(asc1p_setLowSocThrd),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetLowSocThrd>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_setLowSocThrd>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setLowSocThrd_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 getAccuStat
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getAccuStat(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getAccuStat_param>(settings), std::move(asc0up)));
        factory.createObject(this->getAccuStat,
            "getAccuStat", 
            std::move(asc1p_getAccuStat),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetAccuStat>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getAccuStat>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getAccuStat_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EMS_LVBatt_1 getVolt
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>> asc1p_getVolt(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, EMS_RrInpPara>>(std::make_unique<ems_lvbatt_1_SD::Serializer_getVolt_param>(settings), std::move(asc0up)));
        factory.createObject(this->getVolt,
            "getVolt", 
            std::move(asc1p_getVolt),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetVolt>>(std::make_unique<ems_lvbatt_1_SD::Deserializer_Output_getVolt>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getVolt_ResolveErrorCode),
            false);
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->EventNotifySOC);
    BaseClass::initComponent(this->EventNotifySOE);
    BaseClass::initComponent(this->EventNotifySOH);
    BaseClass::initComponent(this->EventNotifyAlarm);
    BaseClass::initComponent(this->EventNotifyVolt);
    BaseClass::initComponent(this->getSOC);
    BaseClass::initComponent(this->getSOE);
    BaseClass::initComponent(this->getSOH);
    BaseClass::initComponent(this->setLowSocThrd);
    BaseClass::initComponent(this->getAccuStat);
    BaseClass::initComponent(this->getVolt);
}

EMS_LVBatt_1Proxy::~EMS_LVBatt_1Proxy()
{
    BaseClass::deinitComponent(this->EventNotifySOC);
    BaseClass::deinitComponent(this->EventNotifySOE);
    BaseClass::deinitComponent(this->EventNotifySOH);
    BaseClass::deinitComponent(this->EventNotifyAlarm);
    BaseClass::deinitComponent(this->EventNotifyVolt);
    BaseClass::deinitComponent(this->getSOC);
    BaseClass::deinitComponent(this->getSOE);
    BaseClass::deinitComponent(this->getSOH);
    BaseClass::deinitComponent(this->setLowSocThrd);
    BaseClass::deinitComponent(this->getAccuStat);
    BaseClass::deinitComponent(this->getVolt);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<EMS_LVBatt_1Proxy::HandleType>>
EMS_LVBatt_1Proxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEMS_LVBatt_1RequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<EMS_LVBatt_1Proxy::HandleType>>
EMS_LVBatt_1Proxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.EMS_LVBatt_1");
}

ara::core::Result<ara::com::FindServiceHandle> EMS_LVBatt_1Proxy::StartFindService(
    ara::com::FindServiceHandler<EMS_LVBatt_1Proxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEMS_LVBatt_1RequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> EMS_LVBatt_1Proxy::StartFindService(
    ara::com::FindServiceHandler<EMS_LVBatt_1Proxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.EMS_LVBatt_1");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
