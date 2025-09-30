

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
 * \\file   enh_trunlight_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for Enh_TrunLight
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/enh_trunlight_proxy.h"
#include "rb/camera/service/enh_trunlight_serializer.h"
#include "rb/camera/service/enh_trunlight_mapping.h"
#include "rb/camera/service/enh_trunlight_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetEnh_TrunLightRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance Enh_TrunLight_RequiredImplicitServiceInstances
    {
        &(GetEnh_TrunLightServiceIntfCfg()),
        0U
    };
    return Enh_TrunLight_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode RR_Req_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode get_LHTrunLightSts_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode get_RHTrunLightSts_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode get_DirectionIndLeft_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode get_DirectionIndRight_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode setFlowLampEnable_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getFlowLampEnableStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode get_TrunLightSrc_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getTrunLightFaults_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getLHTurnLiDrvSts_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getRHTurnLiDrvSts_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getCPDEnableStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
Enh_TrunLightProxy::Enh_TrunLightProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEnh_TrunLightRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = enh_trunlight_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNtf_LHTrunLightSts,
          "EventNtf_LHTrunLightSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_LHTrunLightSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_LHTrunLightSts));
      factory.createObject(this->EventNtf_RHTrunLightSts,
          "EventNtf_RHTrunLightSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_RHTrunLightSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_RHTrunLightSts));
      factory.createObject(this->EventNtf_DirectionIndLeft,
          "EventNtf_DirectionIndLeft",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_DirectionIndLeft>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_DirectionIndLeft));
      factory.createObject(this->EventNtf_DirectionIndRight,
          "EventNtf_DirectionIndRight",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_DirectionIndRight>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_DirectionIndRight));
      factory.createObject(this->EventNotifytFlowLampEnableStatus,
          "EventNotifytFlowLampEnableStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<FlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifytFlowLampEnableStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<FlowLampEnableStatus>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifytFlowLampEnableStatus));
      factory.createObject(this->EventNtf_TrunLightSrc,
          "EventNtf_TrunLightSrc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TrunSrc_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_TrunLightSrc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TrunSrc_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_TrunLightSrc));
      factory.createObject(this->EventNotifyTrunLightFaults,
          "EventNotifyTrunLightFaults",
          ara::com::UniquePtr<::com::serializer::IDeserializer<LightFaults_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyTrunLightFaults>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyTrunLightFaults));
      factory.createObject(this->EventNotifyLHTurnLiDrvSts,
          "EventNotifyLHTurnLiDrvSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyLHTurnLiDrvSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyLHTurnLiDrvSts));
      factory.createObject(this->EventNotifyRHTurnLiDrvSts,
          "EventNotifyRHTurnLiDrvSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyRHTurnLiDrvSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyRHTurnLiDrvSts));
      factory.createObject(this->EventNotifyCPDClosedWarning,
          "EventNotifyCPDClosedWarning",
          ara::com::UniquePtr<::com::serializer::IDeserializer<CPDClosedWarning>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyCPDClosedWarning>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CPDClosedWarning>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyCPDClosedWarning));
      factory.createObject(this->EventNotifyCPDEnableStatus,
          "EventNotifyCPDEnableStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<CPDEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyCPDEnableStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CPDEnableStatus>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyCPDEnableStatus));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Enh_TrunLight RR_Req
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TurnLightReq_S>> asc1p_RR_Req(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TurnLightReq_S>>(std::make_unique<enh_trunlight_SD::Serializer_RR_Req_param>(settings), std::move(asc0up)));
        factory.createObject(this->RR_Req,
            "RR_Req", 
            std::move(asc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_Req>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_RR_Req>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_Req_ResolveErrorCode),
            false);
        factory.createObject(this->get_LHTrunLightSts,
            "get_LHTrunLightSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_LHTrunLightSts>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_LHTrunLightSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_LHTrunLightSts_ResolveErrorCode));
        factory.createObject(this->get_RHTrunLightSts,
            "get_RHTrunLightSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_RHTrunLightSts>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_RHTrunLightSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_RHTrunLightSts_ResolveErrorCode));
        factory.createObject(this->get_DirectionIndLeft,
            "get_DirectionIndLeft",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_DirectionIndLeft>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_DirectionIndLeft>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_DirectionIndLeft_ResolveErrorCode));
        factory.createObject(this->get_DirectionIndRight,
            "get_DirectionIndRight",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_DirectionIndRight>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_DirectionIndRight>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_DirectionIndRight_ResolveErrorCode));
        // (de-)serializers and carriers for Enh_TrunLight setFlowLampEnable
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, FlowLampEnableStatus>> asc1p_setFlowLampEnable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, FlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_setFlowLampEnable_param>(settings), std::move(asc0up)));
        factory.createObject(this->setFlowLampEnable,
            "setFlowLampEnable", 
            std::move(asc1p_setFlowLampEnable),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetFlowLampEnable>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_setFlowLampEnable>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setFlowLampEnable_ResolveErrorCode),
            false);
        factory.createObject(this->getFlowLampEnableStatus,
            "getFlowLampEnableStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getFlowLampEnableStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFlowLampEnableStatus_ResolveErrorCode));
        factory.createObject(this->get_TrunLightSrc,
            "get_TrunLightSrc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_TrunLightSrc>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_TrunLightSrc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_TrunLightSrc_ResolveErrorCode));
        factory.createObject(this->getTrunLightFaults,
            "getTrunLightFaults",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetTrunLightFaults>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getTrunLightFaults>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getTrunLightFaults_ResolveErrorCode));
        factory.createObject(this->getLHTurnLiDrvSts,
            "getLHTurnLiDrvSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetLHTurnLiDrvSts>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getLHTurnLiDrvSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getLHTurnLiDrvSts_ResolveErrorCode));
        factory.createObject(this->getRHTurnLiDrvSts,
            "getRHTurnLiDrvSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRHTurnLiDrvSts>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getRHTurnLiDrvSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRHTurnLiDrvSts_ResolveErrorCode));
        factory.createObject(this->getCPDEnableStatus,
            "getCPDEnableStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetCPDEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getCPDEnableStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getCPDEnableStatus_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = enh_trunlight_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNtf_LHTrunLightSts,
          "EventNtf_LHTrunLightSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_LHTrunLightSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_LHTrunLightSts));
      factory.createObject(this->EventNtf_RHTrunLightSts,
          "EventNtf_RHTrunLightSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_RHTrunLightSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_RHTrunLightSts));
      factory.createObject(this->EventNtf_DirectionIndLeft,
          "EventNtf_DirectionIndLeft",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_DirectionIndLeft>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_DirectionIndLeft));
      factory.createObject(this->EventNtf_DirectionIndRight,
          "EventNtf_DirectionIndRight",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_DirectionIndRight>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_DirectionIndRight));
      factory.createObject(this->EventNotifytFlowLampEnableStatus,
          "EventNotifytFlowLampEnableStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<FlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifytFlowLampEnableStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<FlowLampEnableStatus>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifytFlowLampEnableStatus));
      factory.createObject(this->EventNtf_TrunLightSrc,
          "EventNtf_TrunLightSrc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TrunSrc_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_TrunLightSrc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TrunSrc_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_TrunLightSrc));
      factory.createObject(this->EventNotifyTrunLightFaults,
          "EventNotifyTrunLightFaults",
          ara::com::UniquePtr<::com::serializer::IDeserializer<LightFaults_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyTrunLightFaults>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyTrunLightFaults));
      factory.createObject(this->EventNotifyLHTurnLiDrvSts,
          "EventNotifyLHTurnLiDrvSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyLHTurnLiDrvSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyLHTurnLiDrvSts));
      factory.createObject(this->EventNotifyRHTurnLiDrvSts,
          "EventNotifyRHTurnLiDrvSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyRHTurnLiDrvSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyRHTurnLiDrvSts));
      factory.createObject(this->EventNotifyCPDClosedWarning,
          "EventNotifyCPDClosedWarning",
          ara::com::UniquePtr<::com::serializer::IDeserializer<CPDClosedWarning>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyCPDClosedWarning>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CPDClosedWarning>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyCPDClosedWarning));
      factory.createObject(this->EventNotifyCPDEnableStatus,
          "EventNotifyCPDEnableStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<CPDEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyCPDEnableStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CPDEnableStatus>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyCPDEnableStatus));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Enh_TrunLight RR_Req
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TurnLightReq_S>> asc1p_RR_Req(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TurnLightReq_S>>(std::make_unique<enh_trunlight_SD::Serializer_RR_Req_param>(settings), std::move(asc0up)));
        factory.createObject(this->RR_Req,
            "RR_Req", 
            std::move(asc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_Req>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_RR_Req>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_Req_ResolveErrorCode),
            false);
        factory.createObject(this->get_LHTrunLightSts,
            "get_LHTrunLightSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_LHTrunLightSts>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_LHTrunLightSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_LHTrunLightSts_ResolveErrorCode));
        factory.createObject(this->get_RHTrunLightSts,
            "get_RHTrunLightSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_RHTrunLightSts>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_RHTrunLightSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_RHTrunLightSts_ResolveErrorCode));
        factory.createObject(this->get_DirectionIndLeft,
            "get_DirectionIndLeft",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_DirectionIndLeft>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_DirectionIndLeft>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_DirectionIndLeft_ResolveErrorCode));
        factory.createObject(this->get_DirectionIndRight,
            "get_DirectionIndRight",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_DirectionIndRight>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_DirectionIndRight>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_DirectionIndRight_ResolveErrorCode));
        // (de-)serializers and carriers for Enh_TrunLight setFlowLampEnable
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, FlowLampEnableStatus>> asc1p_setFlowLampEnable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, FlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_setFlowLampEnable_param>(settings), std::move(asc0up)));
        factory.createObject(this->setFlowLampEnable,
            "setFlowLampEnable", 
            std::move(asc1p_setFlowLampEnable),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetFlowLampEnable>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_setFlowLampEnable>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setFlowLampEnable_ResolveErrorCode),
            false);
        factory.createObject(this->getFlowLampEnableStatus,
            "getFlowLampEnableStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getFlowLampEnableStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFlowLampEnableStatus_ResolveErrorCode));
        factory.createObject(this->get_TrunLightSrc,
            "get_TrunLightSrc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_TrunLightSrc>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_TrunLightSrc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_TrunLightSrc_ResolveErrorCode));
        factory.createObject(this->getTrunLightFaults,
            "getTrunLightFaults",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetTrunLightFaults>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getTrunLightFaults>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getTrunLightFaults_ResolveErrorCode));
        factory.createObject(this->getLHTurnLiDrvSts,
            "getLHTurnLiDrvSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetLHTurnLiDrvSts>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getLHTurnLiDrvSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getLHTurnLiDrvSts_ResolveErrorCode));
        factory.createObject(this->getRHTurnLiDrvSts,
            "getRHTurnLiDrvSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRHTurnLiDrvSts>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getRHTurnLiDrvSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRHTurnLiDrvSts_ResolveErrorCode));
        factory.createObject(this->getCPDEnableStatus,
            "getCPDEnableStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetCPDEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getCPDEnableStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getCPDEnableStatus_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = enh_trunlight_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNtf_LHTrunLightSts,
          "EventNtf_LHTrunLightSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_LHTrunLightSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_LHTrunLightSts));
      factory.createObject(this->EventNtf_RHTrunLightSts,
          "EventNtf_RHTrunLightSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_RHTrunLightSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_RHTrunLightSts));
      factory.createObject(this->EventNtf_DirectionIndLeft,
          "EventNtf_DirectionIndLeft",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_DirectionIndLeft>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_DirectionIndLeft));
      factory.createObject(this->EventNtf_DirectionIndRight,
          "EventNtf_DirectionIndRight",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_DirectionIndRight>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_DirectionIndRight));
      factory.createObject(this->EventNotifytFlowLampEnableStatus,
          "EventNotifytFlowLampEnableStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<FlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifytFlowLampEnableStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<FlowLampEnableStatus>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifytFlowLampEnableStatus));
      factory.createObject(this->EventNtf_TrunLightSrc,
          "EventNtf_TrunLightSrc",
          ara::com::UniquePtr<::com::serializer::IDeserializer<TrunSrc_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNtf_TrunLightSrc>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TrunSrc_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNtf_TrunLightSrc));
      factory.createObject(this->EventNotifyTrunLightFaults,
          "EventNotifyTrunLightFaults",
          ara::com::UniquePtr<::com::serializer::IDeserializer<LightFaults_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyTrunLightFaults>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyTrunLightFaults));
      factory.createObject(this->EventNotifyLHTurnLiDrvSts,
          "EventNotifyLHTurnLiDrvSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyLHTurnLiDrvSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyLHTurnLiDrvSts));
      factory.createObject(this->EventNotifyRHTurnLiDrvSts,
          "EventNotifyRHTurnLiDrvSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyRHTurnLiDrvSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyRHTurnLiDrvSts));
      factory.createObject(this->EventNotifyCPDClosedWarning,
          "EventNotifyCPDClosedWarning",
          ara::com::UniquePtr<::com::serializer::IDeserializer<CPDClosedWarning>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyCPDClosedWarning>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CPDClosedWarning>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyCPDClosedWarning));
      factory.createObject(this->EventNotifyCPDEnableStatus,
          "EventNotifyCPDEnableStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<CPDEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_EventNotifyCPDEnableStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CPDEnableStatus>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_TrunLight_EventNotifyCPDEnableStatus));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Enh_TrunLight RR_Req
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TurnLightReq_S>> asc1p_RR_Req(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TurnLightReq_S>>(std::make_unique<enh_trunlight_SD::Serializer_RR_Req_param>(settings), std::move(asc0up)));
        factory.createObject(this->RR_Req,
            "RR_Req", 
            std::move(asc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_Req>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_RR_Req>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_Req_ResolveErrorCode),
            false);
        factory.createObject(this->get_LHTrunLightSts,
            "get_LHTrunLightSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_LHTrunLightSts>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_LHTrunLightSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_LHTrunLightSts_ResolveErrorCode));
        factory.createObject(this->get_RHTrunLightSts,
            "get_RHTrunLightSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_RHTrunLightSts>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_RHTrunLightSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_RHTrunLightSts_ResolveErrorCode));
        factory.createObject(this->get_DirectionIndLeft,
            "get_DirectionIndLeft",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_DirectionIndLeft>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_DirectionIndLeft>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_DirectionIndLeft_ResolveErrorCode));
        factory.createObject(this->get_DirectionIndRight,
            "get_DirectionIndRight",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_DirectionIndRight>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_DirectionIndRight>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_DirectionIndRight_ResolveErrorCode));
        // (de-)serializers and carriers for Enh_TrunLight setFlowLampEnable
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, FlowLampEnableStatus>> asc1p_setFlowLampEnable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, FlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Serializer_setFlowLampEnable_param>(settings), std::move(asc0up)));
        factory.createObject(this->setFlowLampEnable,
            "setFlowLampEnable", 
            std::move(asc1p_setFlowLampEnable),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetFlowLampEnable>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_setFlowLampEnable>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setFlowLampEnable_ResolveErrorCode),
            false);
        factory.createObject(this->getFlowLampEnableStatus,
            "getFlowLampEnableStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetFlowLampEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getFlowLampEnableStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getFlowLampEnableStatus_ResolveErrorCode));
        factory.createObject(this->get_TrunLightSrc,
            "get_TrunLightSrc",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_TrunLightSrc>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_get_TrunLightSrc>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_TrunLightSrc_ResolveErrorCode));
        factory.createObject(this->getTrunLightFaults,
            "getTrunLightFaults",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetTrunLightFaults>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getTrunLightFaults>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getTrunLightFaults_ResolveErrorCode));
        factory.createObject(this->getLHTurnLiDrvSts,
            "getLHTurnLiDrvSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetLHTurnLiDrvSts>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getLHTurnLiDrvSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getLHTurnLiDrvSts_ResolveErrorCode));
        factory.createObject(this->getRHTurnLiDrvSts,
            "getRHTurnLiDrvSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetRHTurnLiDrvSts>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getRHTurnLiDrvSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getRHTurnLiDrvSts_ResolveErrorCode));
        factory.createObject(this->getCPDEnableStatus,
            "getCPDEnableStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetCPDEnableStatus>>(std::make_unique<enh_trunlight_SD::Deserializer_Output_getCPDEnableStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getCPDEnableStatus_ResolveErrorCode));
        break;
    }
    default:;
    }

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
    BaseClass::initComponent(this->RR_Req);
    BaseClass::initComponent(this->get_LHTrunLightSts);
    BaseClass::initComponent(this->get_RHTrunLightSts);
    BaseClass::initComponent(this->get_DirectionIndLeft);
    BaseClass::initComponent(this->get_DirectionIndRight);
    BaseClass::initComponent(this->setFlowLampEnable);
    BaseClass::initComponent(this->getFlowLampEnableStatus);
    BaseClass::initComponent(this->get_TrunLightSrc);
    BaseClass::initComponent(this->getTrunLightFaults);
    BaseClass::initComponent(this->getLHTurnLiDrvSts);
    BaseClass::initComponent(this->getRHTurnLiDrvSts);
    BaseClass::initComponent(this->getCPDEnableStatus);
}

Enh_TrunLightProxy::~Enh_TrunLightProxy()
{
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
    BaseClass::deinitComponent(this->RR_Req);
    BaseClass::deinitComponent(this->get_LHTrunLightSts);
    BaseClass::deinitComponent(this->get_RHTrunLightSts);
    BaseClass::deinitComponent(this->get_DirectionIndLeft);
    BaseClass::deinitComponent(this->get_DirectionIndRight);
    BaseClass::deinitComponent(this->setFlowLampEnable);
    BaseClass::deinitComponent(this->getFlowLampEnableStatus);
    BaseClass::deinitComponent(this->get_TrunLightSrc);
    BaseClass::deinitComponent(this->getTrunLightFaults);
    BaseClass::deinitComponent(this->getLHTurnLiDrvSts);
    BaseClass::deinitComponent(this->getRHTurnLiDrvSts);
    BaseClass::deinitComponent(this->getCPDEnableStatus);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<Enh_TrunLightProxy::HandleType>>
Enh_TrunLightProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEnh_TrunLightRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<Enh_TrunLightProxy::HandleType>>
Enh_TrunLightProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.Enh_TrunLight");
}

ara::core::Result<ara::com::FindServiceHandle> Enh_TrunLightProxy::StartFindService(
    ara::com::FindServiceHandler<Enh_TrunLightProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEnh_TrunLightRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> Enh_TrunLightProxy::StartFindService(
    ara::com::FindServiceHandler<Enh_TrunLightProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.Enh_TrunLight");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
