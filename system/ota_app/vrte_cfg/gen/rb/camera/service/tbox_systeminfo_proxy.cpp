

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
 * \\file   tbox_systeminfo_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for TBOX_SystemInfo
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/tbox_systeminfo_proxy.h"
#include "rb/camera/service/tbox_systeminfo_serializer.h"
#include "rb/camera/service/tbox_systeminfo_mapping.h"
#include "rb/camera/service/tbox_systeminfo_s2sserializer.h"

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
static ::com::config::implicit::RequiredServiceInstance& GetTBOX_SystemInfoRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance TBOX_SystemInfo_RequiredImplicitServiceInstances
    {
        &(GetTBOX_SystemInfoServiceIntfCfg()),
        0U
    };
    return TBOX_SystemInfo_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode RR_TBoxVersionInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_BleModuleInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_VIN_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_SIMCardinfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_IMEIInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_CallNumberList_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_WorkModel_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_CertificateIssuedMark_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_SetCallNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_Cellinfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_VehicleDiag_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_CurrenMonthTalkTime_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_TSPConnectionState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_MicState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_ECUVersion_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_CanConfig_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_KL15State_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_SPKState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_AntState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RR_SimCardRegistraionSts_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
TBOX_SystemInfoProxy::TBOX_SystemInfoProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTBOX_SystemInfoRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = tbox_systeminfo_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventEvent_NetworkStatus,
          "EventEvent_NetworkStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NetworkStatus>>(std::make_unique<tbox_systeminfo_SD::Deserializer_EventEvent_NetworkStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NetworkStatus>>(::com::InstanceId)>(getS2SEventDeserializer_TBOX_SystemInfo_EventEvent_NetworkStatus));
      factory.createObject(this->EventEvent_VehicleDiagStatus,
          "EventEvent_VehicleDiagStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_VehicleDiagStatus>>(std::make_unique<tbox_systeminfo_SD::Deserializer_EventEvent_VehicleDiagStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_VehicleDiagStatus>>(::com::InstanceId)>(getS2SEventDeserializer_TBOX_SystemInfo_EventEvent_VehicleDiagStatus));
      factory.createObject(this->EventEvent_SimCardRegistraionSts,
          "EventEvent_SimCardRegistraionSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Enum_SimCardRegistraionStatus>>(std::make_unique<tbox_systeminfo_SD::Deserializer_EventEvent_SimCardRegistraionSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Enum_SimCardRegistraionStatus>>(::com::InstanceId)>(getS2SEventDeserializer_TBOX_SystemInfo_EventEvent_SimCardRegistraionSts));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->RR_TBoxVersionInfo,
            "RR_TBoxVersionInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_TBoxVersionInfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_TBoxVersionInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_TBoxVersionInfo_ResolveErrorCode));
        factory.createObject(this->RR_BleModuleInfo,
            "RR_BleModuleInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_BleModuleInfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_BleModuleInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_BleModuleInfo_ResolveErrorCode));
        factory.createObject(this->RR_VIN,
            "RR_VIN",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_VIN>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_VIN>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_VIN_ResolveErrorCode));
        factory.createObject(this->RR_SIMCardinfo,
            "RR_SIMCardinfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_SIMCardinfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_SIMCardinfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_SIMCardinfo_ResolveErrorCode));
        factory.createObject(this->RR_IMEIInfo,
            "RR_IMEIInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_IMEIInfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_IMEIInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_IMEIInfo_ResolveErrorCode));
        factory.createObject(this->RR_CallNumberList,
            "RR_CallNumberList",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_CallNumberList>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_CallNumberList>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_CallNumberList_ResolveErrorCode));
        factory.createObject(this->RR_WorkModel,
            "RR_WorkModel",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_WorkModel>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_WorkModel>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_WorkModel_ResolveErrorCode));
        factory.createObject(this->RR_CertificateIssuedMark,
            "RR_CertificateIssuedMark",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_CertificateIssuedMark>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_CertificateIssuedMark>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_CertificateIssuedMark_ResolveErrorCode));
        // (de-)serializers and carriers for TBOX_SystemInfo RR_SetCallNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, Struct_SetCallNumber1>> asc1p_RR_SetCallNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, Struct_SetCallNumber1>>(std::make_unique<tbox_systeminfo_SD::Serializer_RR_SetCallNumber_param>(settings), std::move(asc0up)));
        factory.createObject(this->RR_SetCallNumber,
            "RR_SetCallNumber", 
            std::move(asc1p_RR_SetCallNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_SetCallNumber>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_SetCallNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_SetCallNumber_ResolveErrorCode),
            false);
        factory.createObject(this->RR_Cellinfo,
            "RR_Cellinfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_Cellinfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_Cellinfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_Cellinfo_ResolveErrorCode));
        factory.createObject(this->RR_VehicleDiag,
            "RR_VehicleDiag",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_VehicleDiag>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_VehicleDiag>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_VehicleDiag_ResolveErrorCode));
        factory.createObject(this->RR_CurrenMonthTalkTime,
            "RR_CurrenMonthTalkTime",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_CurrenMonthTalkTime>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_CurrenMonthTalkTime>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_CurrenMonthTalkTime_ResolveErrorCode));
        factory.createObject(this->RR_TSPConnectionState,
            "RR_TSPConnectionState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_TSPConnectionState>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_TSPConnectionState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_TSPConnectionState_ResolveErrorCode));
        factory.createObject(this->RR_MicState,
            "RR_MicState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_MicState>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_MicState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_MicState_ResolveErrorCode));
        factory.createObject(this->RR_ECUVersion,
            "RR_ECUVersion",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_ECUVersion>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_ECUVersion>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_ECUVersion_ResolveErrorCode));
        factory.createObject(this->RR_CanConfig,
            "RR_CanConfig",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_CanConfig>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_CanConfig>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_CanConfig_ResolveErrorCode));
        factory.createObject(this->RR_KL15State,
            "RR_KL15State",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_KL15State>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_KL15State>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_KL15State_ResolveErrorCode));
        factory.createObject(this->RR_SPKState,
            "RR_SPKState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_SPKState>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_SPKState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_SPKState_ResolveErrorCode));
        factory.createObject(this->RR_AntState,
            "RR_AntState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_AntState>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_AntState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_AntState_ResolveErrorCode));
        factory.createObject(this->RR_SimCardRegistraionSts,
            "RR_SimCardRegistraionSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_SimCardRegistraionSts>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_SimCardRegistraionSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_SimCardRegistraionSts_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = tbox_systeminfo_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventEvent_NetworkStatus,
          "EventEvent_NetworkStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NetworkStatus>>(std::make_unique<tbox_systeminfo_SD::Deserializer_EventEvent_NetworkStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NetworkStatus>>(::com::InstanceId)>(getS2SEventDeserializer_TBOX_SystemInfo_EventEvent_NetworkStatus));
      factory.createObject(this->EventEvent_VehicleDiagStatus,
          "EventEvent_VehicleDiagStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_VehicleDiagStatus>>(std::make_unique<tbox_systeminfo_SD::Deserializer_EventEvent_VehicleDiagStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_VehicleDiagStatus>>(::com::InstanceId)>(getS2SEventDeserializer_TBOX_SystemInfo_EventEvent_VehicleDiagStatus));
      factory.createObject(this->EventEvent_SimCardRegistraionSts,
          "EventEvent_SimCardRegistraionSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Enum_SimCardRegistraionStatus>>(std::make_unique<tbox_systeminfo_SD::Deserializer_EventEvent_SimCardRegistraionSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Enum_SimCardRegistraionStatus>>(::com::InstanceId)>(getS2SEventDeserializer_TBOX_SystemInfo_EventEvent_SimCardRegistraionSts));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->RR_TBoxVersionInfo,
            "RR_TBoxVersionInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_TBoxVersionInfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_TBoxVersionInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_TBoxVersionInfo_ResolveErrorCode));
        factory.createObject(this->RR_BleModuleInfo,
            "RR_BleModuleInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_BleModuleInfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_BleModuleInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_BleModuleInfo_ResolveErrorCode));
        factory.createObject(this->RR_VIN,
            "RR_VIN",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_VIN>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_VIN>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_VIN_ResolveErrorCode));
        factory.createObject(this->RR_SIMCardinfo,
            "RR_SIMCardinfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_SIMCardinfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_SIMCardinfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_SIMCardinfo_ResolveErrorCode));
        factory.createObject(this->RR_IMEIInfo,
            "RR_IMEIInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_IMEIInfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_IMEIInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_IMEIInfo_ResolveErrorCode));
        factory.createObject(this->RR_CallNumberList,
            "RR_CallNumberList",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_CallNumberList>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_CallNumberList>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_CallNumberList_ResolveErrorCode));
        factory.createObject(this->RR_WorkModel,
            "RR_WorkModel",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_WorkModel>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_WorkModel>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_WorkModel_ResolveErrorCode));
        factory.createObject(this->RR_CertificateIssuedMark,
            "RR_CertificateIssuedMark",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_CertificateIssuedMark>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_CertificateIssuedMark>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_CertificateIssuedMark_ResolveErrorCode));
        // (de-)serializers and carriers for TBOX_SystemInfo RR_SetCallNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, Struct_SetCallNumber1>> asc1p_RR_SetCallNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, Struct_SetCallNumber1>>(std::make_unique<tbox_systeminfo_SD::Serializer_RR_SetCallNumber_param>(settings), std::move(asc0up)));
        factory.createObject(this->RR_SetCallNumber,
            "RR_SetCallNumber", 
            std::move(asc1p_RR_SetCallNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_SetCallNumber>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_SetCallNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_SetCallNumber_ResolveErrorCode),
            false);
        factory.createObject(this->RR_Cellinfo,
            "RR_Cellinfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_Cellinfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_Cellinfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_Cellinfo_ResolveErrorCode));
        factory.createObject(this->RR_VehicleDiag,
            "RR_VehicleDiag",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_VehicleDiag>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_VehicleDiag>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_VehicleDiag_ResolveErrorCode));
        factory.createObject(this->RR_CurrenMonthTalkTime,
            "RR_CurrenMonthTalkTime",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_CurrenMonthTalkTime>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_CurrenMonthTalkTime>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_CurrenMonthTalkTime_ResolveErrorCode));
        factory.createObject(this->RR_TSPConnectionState,
            "RR_TSPConnectionState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_TSPConnectionState>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_TSPConnectionState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_TSPConnectionState_ResolveErrorCode));
        factory.createObject(this->RR_MicState,
            "RR_MicState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_MicState>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_MicState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_MicState_ResolveErrorCode));
        factory.createObject(this->RR_ECUVersion,
            "RR_ECUVersion",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_ECUVersion>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_ECUVersion>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_ECUVersion_ResolveErrorCode));
        factory.createObject(this->RR_CanConfig,
            "RR_CanConfig",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_CanConfig>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_CanConfig>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_CanConfig_ResolveErrorCode));
        factory.createObject(this->RR_KL15State,
            "RR_KL15State",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_KL15State>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_KL15State>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_KL15State_ResolveErrorCode));
        factory.createObject(this->RR_SPKState,
            "RR_SPKState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_SPKState>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_SPKState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_SPKState_ResolveErrorCode));
        factory.createObject(this->RR_AntState,
            "RR_AntState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_AntState>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_AntState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_AntState_ResolveErrorCode));
        factory.createObject(this->RR_SimCardRegistraionSts,
            "RR_SimCardRegistraionSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_SimCardRegistraionSts>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_SimCardRegistraionSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_SimCardRegistraionSts_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = tbox_systeminfo_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventEvent_NetworkStatus,
          "EventEvent_NetworkStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_NetworkStatus>>(std::make_unique<tbox_systeminfo_SD::Deserializer_EventEvent_NetworkStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NetworkStatus>>(::com::InstanceId)>(getS2SEventDeserializer_TBOX_SystemInfo_EventEvent_NetworkStatus));
      factory.createObject(this->EventEvent_VehicleDiagStatus,
          "EventEvent_VehicleDiagStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Struct_VehicleDiagStatus>>(std::make_unique<tbox_systeminfo_SD::Deserializer_EventEvent_VehicleDiagStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_VehicleDiagStatus>>(::com::InstanceId)>(getS2SEventDeserializer_TBOX_SystemInfo_EventEvent_VehicleDiagStatus));
      factory.createObject(this->EventEvent_SimCardRegistraionSts,
          "EventEvent_SimCardRegistraionSts",
          ara::com::UniquePtr<::com::serializer::IDeserializer<Enum_SimCardRegistraionStatus>>(std::make_unique<tbox_systeminfo_SD::Deserializer_EventEvent_SimCardRegistraionSts>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Enum_SimCardRegistraionStatus>>(::com::InstanceId)>(getS2SEventDeserializer_TBOX_SystemInfo_EventEvent_SimCardRegistraionSts));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->RR_TBoxVersionInfo,
            "RR_TBoxVersionInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_TBoxVersionInfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_TBoxVersionInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_TBoxVersionInfo_ResolveErrorCode));
        factory.createObject(this->RR_BleModuleInfo,
            "RR_BleModuleInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_BleModuleInfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_BleModuleInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_BleModuleInfo_ResolveErrorCode));
        factory.createObject(this->RR_VIN,
            "RR_VIN",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_VIN>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_VIN>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_VIN_ResolveErrorCode));
        factory.createObject(this->RR_SIMCardinfo,
            "RR_SIMCardinfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_SIMCardinfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_SIMCardinfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_SIMCardinfo_ResolveErrorCode));
        factory.createObject(this->RR_IMEIInfo,
            "RR_IMEIInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_IMEIInfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_IMEIInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_IMEIInfo_ResolveErrorCode));
        factory.createObject(this->RR_CallNumberList,
            "RR_CallNumberList",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_CallNumberList>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_CallNumberList>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_CallNumberList_ResolveErrorCode));
        factory.createObject(this->RR_WorkModel,
            "RR_WorkModel",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_WorkModel>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_WorkModel>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_WorkModel_ResolveErrorCode));
        factory.createObject(this->RR_CertificateIssuedMark,
            "RR_CertificateIssuedMark",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_CertificateIssuedMark>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_CertificateIssuedMark>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_CertificateIssuedMark_ResolveErrorCode));
        // (de-)serializers and carriers for TBOX_SystemInfo RR_SetCallNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, Struct_SetCallNumber1>> asc1p_RR_SetCallNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, Struct_SetCallNumber1>>(std::make_unique<tbox_systeminfo_SD::Serializer_RR_SetCallNumber_param>(settings), std::move(asc0up)));
        factory.createObject(this->RR_SetCallNumber,
            "RR_SetCallNumber", 
            std::move(asc1p_RR_SetCallNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_SetCallNumber>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_SetCallNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_SetCallNumber_ResolveErrorCode),
            false);
        factory.createObject(this->RR_Cellinfo,
            "RR_Cellinfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_Cellinfo>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_Cellinfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_Cellinfo_ResolveErrorCode));
        factory.createObject(this->RR_VehicleDiag,
            "RR_VehicleDiag",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_VehicleDiag>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_VehicleDiag>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_VehicleDiag_ResolveErrorCode));
        factory.createObject(this->RR_CurrenMonthTalkTime,
            "RR_CurrenMonthTalkTime",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_CurrenMonthTalkTime>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_CurrenMonthTalkTime>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_CurrenMonthTalkTime_ResolveErrorCode));
        factory.createObject(this->RR_TSPConnectionState,
            "RR_TSPConnectionState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_TSPConnectionState>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_TSPConnectionState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_TSPConnectionState_ResolveErrorCode));
        factory.createObject(this->RR_MicState,
            "RR_MicState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_MicState>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_MicState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_MicState_ResolveErrorCode));
        factory.createObject(this->RR_ECUVersion,
            "RR_ECUVersion",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_ECUVersion>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_ECUVersion>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_ECUVersion_ResolveErrorCode));
        factory.createObject(this->RR_CanConfig,
            "RR_CanConfig",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_CanConfig>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_CanConfig>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_CanConfig_ResolveErrorCode));
        factory.createObject(this->RR_KL15State,
            "RR_KL15State",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_KL15State>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_KL15State>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_KL15State_ResolveErrorCode));
        factory.createObject(this->RR_SPKState,
            "RR_SPKState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_SPKState>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_SPKState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_SPKState_ResolveErrorCode));
        factory.createObject(this->RR_AntState,
            "RR_AntState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_AntState>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_AntState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_AntState_ResolveErrorCode));
        factory.createObject(this->RR_SimCardRegistraionSts,
            "RR_SimCardRegistraionSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_SimCardRegistraionSts>>(std::make_unique<tbox_systeminfo_SD::Deserializer_Output_RR_SimCardRegistraionSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_SimCardRegistraionSts_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->EventEvent_NetworkStatus);
    BaseClass::initComponent(this->EventEvent_VehicleDiagStatus);
    BaseClass::initComponent(this->EventEvent_SimCardRegistraionSts);
    BaseClass::initComponent(this->RR_TBoxVersionInfo);
    BaseClass::initComponent(this->RR_BleModuleInfo);
    BaseClass::initComponent(this->RR_VIN);
    BaseClass::initComponent(this->RR_SIMCardinfo);
    BaseClass::initComponent(this->RR_IMEIInfo);
    BaseClass::initComponent(this->RR_CallNumberList);
    BaseClass::initComponent(this->RR_WorkModel);
    BaseClass::initComponent(this->RR_CertificateIssuedMark);
    BaseClass::initComponent(this->RR_SetCallNumber);
    BaseClass::initComponent(this->RR_Cellinfo);
    BaseClass::initComponent(this->RR_VehicleDiag);
    BaseClass::initComponent(this->RR_CurrenMonthTalkTime);
    BaseClass::initComponent(this->RR_TSPConnectionState);
    BaseClass::initComponent(this->RR_MicState);
    BaseClass::initComponent(this->RR_ECUVersion);
    BaseClass::initComponent(this->RR_CanConfig);
    BaseClass::initComponent(this->RR_KL15State);
    BaseClass::initComponent(this->RR_SPKState);
    BaseClass::initComponent(this->RR_AntState);
    BaseClass::initComponent(this->RR_SimCardRegistraionSts);
}

TBOX_SystemInfoProxy::~TBOX_SystemInfoProxy()
{
    BaseClass::deinitComponent(this->EventEvent_NetworkStatus);
    BaseClass::deinitComponent(this->EventEvent_VehicleDiagStatus);
    BaseClass::deinitComponent(this->EventEvent_SimCardRegistraionSts);
    BaseClass::deinitComponent(this->RR_TBoxVersionInfo);
    BaseClass::deinitComponent(this->RR_BleModuleInfo);
    BaseClass::deinitComponent(this->RR_VIN);
    BaseClass::deinitComponent(this->RR_SIMCardinfo);
    BaseClass::deinitComponent(this->RR_IMEIInfo);
    BaseClass::deinitComponent(this->RR_CallNumberList);
    BaseClass::deinitComponent(this->RR_WorkModel);
    BaseClass::deinitComponent(this->RR_CertificateIssuedMark);
    BaseClass::deinitComponent(this->RR_SetCallNumber);
    BaseClass::deinitComponent(this->RR_Cellinfo);
    BaseClass::deinitComponent(this->RR_VehicleDiag);
    BaseClass::deinitComponent(this->RR_CurrenMonthTalkTime);
    BaseClass::deinitComponent(this->RR_TSPConnectionState);
    BaseClass::deinitComponent(this->RR_MicState);
    BaseClass::deinitComponent(this->RR_ECUVersion);
    BaseClass::deinitComponent(this->RR_CanConfig);
    BaseClass::deinitComponent(this->RR_KL15State);
    BaseClass::deinitComponent(this->RR_SPKState);
    BaseClass::deinitComponent(this->RR_AntState);
    BaseClass::deinitComponent(this->RR_SimCardRegistraionSts);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<TBOX_SystemInfoProxy::HandleType>>
TBOX_SystemInfoProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTBOX_SystemInfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<TBOX_SystemInfoProxy::HandleType>>
TBOX_SystemInfoProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.TBOX_SystemInfo");
}

ara::core::Result<ara::com::FindServiceHandle> TBOX_SystemInfoProxy::StartFindService(
    ara::com::FindServiceHandler<TBOX_SystemInfoProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetTBOX_SystemInfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> TBOX_SystemInfoProxy::StartFindService(
    ara::com::FindServiceHandler<TBOX_SystemInfoProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.TBOX_SystemInfo");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
