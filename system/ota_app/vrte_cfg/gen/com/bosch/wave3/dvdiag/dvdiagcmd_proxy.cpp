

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
 * \\file   dvdiagcmd_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for DvDiagCmd
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/dvdiag/dvdiagcmd_proxy.h"
#include "com/bosch/wave3/dvdiag/dvdiagcmd_serializer.h"
#include "com/bosch/wave3/dvdiag/dvdiagcmd_mapping.h"
#include "com/bosch/wave3/dvdiag/dvdiagcmd_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace dvdiag 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetDvDiagCmdRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance DvDiagCmd_RequiredImplicitServiceInstances
    {
        &(GetDvDiagCmdServiceIntfCfg()),
        0U
    };
    return DvDiagCmd_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode SetLedState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetLedState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SlayCamera_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetCameraTestPattern_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode ShowCameraOnDisplay_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode DumpCameraYuv_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PullCameraYuv_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode DeleteCameraYuv_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode CombineAllCamerasToDisplay_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode CombineCameraGroupToDisplay_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode StopCameraPreview_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RequestDumpResult_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetDisplayTestPattern_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GnssPpsinStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GnssAvailableSatellites_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GnssBand_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GnssPositionInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GnssGyro_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GnssAccele_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode HsmStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetVlan69Ip_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetPocStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetCpuLoad_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode StopCpuLoad_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetGpuLoad_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode StopGpuLoad_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetBpuLoad_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode StopBpuLoad_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
DvDiagCmdProxy::DvDiagCmdProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetDvDiagCmdRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = dvdiagcmd_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for DvDiagCmd SetLedState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, STATE_OF_LED>> asc1p_SetLedState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, STATE_OF_LED>>(std::make_unique<dvdiagcmd_SD::Serializer_SetLedState_led_state>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, LED_ID, STATE_OF_LED>> asc2p_SetLedState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, LED_ID, STATE_OF_LED>>(std::make_unique<dvdiagcmd_SD::Serializer_SetLedState_led_id>(settings), std::move(asc1p_SetLedState)));
        factory.createObject(this->SetLedState,
            "SetLedState", 
            std::move(asc2p_SetLedState),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetLedState>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetLedState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetLedState_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd GetLedState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, LED_ID>> asc1p_GetLedState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, LED_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_GetLedState_led_id>(settings), std::move(asc0up)));
        factory.createObject(this->GetLedState,
            "GetLedState", 
            std::move(asc1p_GetLedState),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetLedState>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GetLedState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetLedState_ResolveErrorCode),
            false);
        factory.createObject(this->SlayCamera,
            "SlayCamera",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSlayCamera>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SlayCamera>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SlayCamera_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetCameraTestPattern
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TP_STATE>> asc1p_SetCameraTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetCameraTestPattern_state>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_ID, TP_STATE>> asc2p_SetCameraTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_ID, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetCameraTestPattern_camera_id>(settings), std::move(asc1p_SetCameraTestPattern)));
        factory.createObject(this->SetCameraTestPattern,
            "SetCameraTestPattern", 
            std::move(asc2p_SetCameraTestPattern),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetCameraTestPattern>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetCameraTestPattern>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetCameraTestPattern_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd ShowCameraOnDisplay
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>> asc1p_ShowCameraOnDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_ShowCameraOnDisplay_display_id>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_ID, DISPLAY_ID>> asc2p_ShowCameraOnDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_ID, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_ShowCameraOnDisplay_camera_id>(settings), std::move(asc1p_ShowCameraOnDisplay)));
        factory.createObject(this->ShowCameraOnDisplay,
            "ShowCameraOnDisplay", 
            std::move(asc2p_ShowCameraOnDisplay),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputShowCameraOnDisplay>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_ShowCameraOnDisplay>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ShowCameraOnDisplay_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd DumpCameraYuv
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, CAMERA_ID>> asc1p_DumpCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, CAMERA_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_DumpCameraYuv_camera_id>(settings), std::move(asc0up)));
        factory.createObject(this->DumpCameraYuv,
            "DumpCameraYuv", 
            std::move(asc1p_DumpCameraYuv),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDumpCameraYuv>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_DumpCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DumpCameraYuv_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd PullCameraYuv
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_sftp_port>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, uint32_t>> asc2p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_sftp_ip>(settings), std::move(asc1p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, string, string, uint32_t>> asc3p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_pass_word>(settings), std::move(asc2p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, string, string, string, uint32_t>> asc4p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, string, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_user_name>(settings), std::move(asc3p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<5, string, string, string, string, uint32_t>> asc5p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<5, string, string, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_path>(settings), std::move(asc4p_PullCameraYuv)));
        factory.createObject(this->PullCameraYuv,
            "PullCameraYuv", 
            std::move(asc5p_PullCameraYuv),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPullCameraYuv>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_PullCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PullCameraYuv_ResolveErrorCode),
            false);
        factory.createObject(this->DeleteCameraYuv,
            "DeleteCameraYuv",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDeleteCameraYuv>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_DeleteCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DeleteCameraYuv_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd CombineAllCamerasToDisplay
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>> asc1p_CombineAllCamerasToDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_CombineAllCamerasToDisplay_display_id>(settings), std::move(asc0up)));
        factory.createObject(this->CombineAllCamerasToDisplay,
            "CombineAllCamerasToDisplay", 
            std::move(asc1p_CombineAllCamerasToDisplay),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCombineAllCamerasToDisplay>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_CombineAllCamerasToDisplay>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(CombineAllCamerasToDisplay_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd CombineCameraGroupToDisplay
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>> asc1p_CombineCameraGroupToDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_CombineCameraGroupToDisplay_display_id>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_GROUP_ID, DISPLAY_ID>> asc2p_CombineCameraGroupToDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_GROUP_ID, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_CombineCameraGroupToDisplay_camera_group_id>(settings), std::move(asc1p_CombineCameraGroupToDisplay)));
        factory.createObject(this->CombineCameraGroupToDisplay,
            "CombineCameraGroupToDisplay", 
            std::move(asc2p_CombineCameraGroupToDisplay),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCombineCameraGroupToDisplay>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_CombineCameraGroupToDisplay>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(CombineCameraGroupToDisplay_ResolveErrorCode),
            false);
        factory.createObject(this->StopCameraPreview,
            "StopCameraPreview",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopCameraPreview>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_StopCameraPreview>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(StopCameraPreview_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd RequestDumpResult
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, CAMERA_ID>> asc1p_RequestDumpResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, CAMERA_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_RequestDumpResult_camera_id>(settings), std::move(asc0up)));
        factory.createObject(this->RequestDumpResult,
            "RequestDumpResult", 
            std::move(asc1p_RequestDumpResult),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRequestDumpResult>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_RequestDumpResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RequestDumpResult_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd SetDisplayTestPattern
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TP_STATE>> asc1p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetDisplayTestPattern_state>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, COLOR, TP_STATE>> asc2p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, COLOR, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetDisplayTestPattern_color>(settings), std::move(asc1p_SetDisplayTestPattern)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, DISPLAY_ID, COLOR, TP_STATE>> asc3p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, DISPLAY_ID, COLOR, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetDisplayTestPattern_display_id>(settings), std::move(asc2p_SetDisplayTestPattern)));
        factory.createObject(this->SetDisplayTestPattern,
            "SetDisplayTestPattern", 
            std::move(asc3p_SetDisplayTestPattern),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetDisplayTestPattern>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetDisplayTestPattern>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetDisplayTestPattern_ResolveErrorCode),
            false);
        factory.createObject(this->GnssPpsinStatus,
            "GnssPpsinStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssPpsinStatus>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssPpsinStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssPpsinStatus_ResolveErrorCode));
        factory.createObject(this->GnssAvailableSatellites,
            "GnssAvailableSatellites",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssAvailableSatellites>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssAvailableSatellites>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssAvailableSatellites_ResolveErrorCode));
        factory.createObject(this->GnssBand,
            "GnssBand",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssBand>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssBand>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssBand_ResolveErrorCode));
        factory.createObject(this->GnssPositionInfo,
            "GnssPositionInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssPositionInfo>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssPositionInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssPositionInfo_ResolveErrorCode));
        factory.createObject(this->GnssGyro,
            "GnssGyro",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssGyro>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssGyro>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssGyro_ResolveErrorCode));
        factory.createObject(this->GnssAccele,
            "GnssAccele",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssAccele>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssAccele>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssAccele_ResolveErrorCode));
        factory.createObject(this->HsmStatus,
            "HsmStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputHsmStatus>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_HsmStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(HsmStatus_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetVlan69Ip
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetVlan69Ip(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<dvdiagcmd_SD::Serializer_SetVlan69Ip_ip>(settings), std::move(asc0up)));
        factory.createObject(this->SetVlan69Ip,
            "SetVlan69Ip", 
            std::move(asc1p_SetVlan69Ip),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetVlan69Ip>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetVlan69Ip>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetVlan69Ip_ResolveErrorCode),
            false);
        factory.createObject(this->GetPocStatus,
            "GetPocStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPocStatus>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GetPocStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPocStatus_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetCpuLoad
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, LoadVector>> asc1p_SetCpuLoad(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, LoadVector>>(std::make_unique<dvdiagcmd_SD::Serializer_SetCpuLoad_load>(settings), std::move(asc0up)));
        factory.createObject(this->SetCpuLoad,
            "SetCpuLoad", 
            std::move(asc1p_SetCpuLoad),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetCpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetCpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetCpuLoad_ResolveErrorCode),
            false);
        factory.createObject(this->StopCpuLoad,
            "StopCpuLoad",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopCpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_StopCpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(StopCpuLoad_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetGpuLoad
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, LOAD_LEVEL>> asc1p_SetGpuLoad(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, LOAD_LEVEL>>(std::make_unique<dvdiagcmd_SD::Serializer_SetGpuLoad_load>(settings), std::move(asc0up)));
        factory.createObject(this->SetGpuLoad,
            "SetGpuLoad", 
            std::move(asc1p_SetGpuLoad),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetGpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetGpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetGpuLoad_ResolveErrorCode),
            false);
        factory.createObject(this->StopGpuLoad,
            "StopGpuLoad",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopGpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_StopGpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(StopGpuLoad_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetBpuLoad
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_SetBpuLoad(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<dvdiagcmd_SD::Serializer_SetBpuLoad_level>(settings), std::move(asc0up)));
        factory.createObject(this->SetBpuLoad,
            "SetBpuLoad", 
            std::move(asc1p_SetBpuLoad),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetBpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetBpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetBpuLoad_ResolveErrorCode),
            false);
        factory.createObject(this->StopBpuLoad,
            "StopBpuLoad",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopBpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_StopBpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(StopBpuLoad_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = dvdiagcmd_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for DvDiagCmd SetLedState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, STATE_OF_LED>> asc1p_SetLedState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, STATE_OF_LED>>(std::make_unique<dvdiagcmd_SD::Serializer_SetLedState_led_state>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, LED_ID, STATE_OF_LED>> asc2p_SetLedState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, LED_ID, STATE_OF_LED>>(std::make_unique<dvdiagcmd_SD::Serializer_SetLedState_led_id>(settings), std::move(asc1p_SetLedState)));
        factory.createObject(this->SetLedState,
            "SetLedState", 
            std::move(asc2p_SetLedState),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetLedState>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetLedState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetLedState_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd GetLedState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, LED_ID>> asc1p_GetLedState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, LED_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_GetLedState_led_id>(settings), std::move(asc0up)));
        factory.createObject(this->GetLedState,
            "GetLedState", 
            std::move(asc1p_GetLedState),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetLedState>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GetLedState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetLedState_ResolveErrorCode),
            false);
        factory.createObject(this->SlayCamera,
            "SlayCamera",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSlayCamera>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SlayCamera>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SlayCamera_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetCameraTestPattern
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TP_STATE>> asc1p_SetCameraTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetCameraTestPattern_state>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_ID, TP_STATE>> asc2p_SetCameraTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_ID, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetCameraTestPattern_camera_id>(settings), std::move(asc1p_SetCameraTestPattern)));
        factory.createObject(this->SetCameraTestPattern,
            "SetCameraTestPattern", 
            std::move(asc2p_SetCameraTestPattern),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetCameraTestPattern>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetCameraTestPattern>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetCameraTestPattern_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd ShowCameraOnDisplay
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>> asc1p_ShowCameraOnDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_ShowCameraOnDisplay_display_id>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_ID, DISPLAY_ID>> asc2p_ShowCameraOnDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_ID, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_ShowCameraOnDisplay_camera_id>(settings), std::move(asc1p_ShowCameraOnDisplay)));
        factory.createObject(this->ShowCameraOnDisplay,
            "ShowCameraOnDisplay", 
            std::move(asc2p_ShowCameraOnDisplay),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputShowCameraOnDisplay>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_ShowCameraOnDisplay>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ShowCameraOnDisplay_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd DumpCameraYuv
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, CAMERA_ID>> asc1p_DumpCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, CAMERA_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_DumpCameraYuv_camera_id>(settings), std::move(asc0up)));
        factory.createObject(this->DumpCameraYuv,
            "DumpCameraYuv", 
            std::move(asc1p_DumpCameraYuv),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDumpCameraYuv>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_DumpCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DumpCameraYuv_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd PullCameraYuv
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_sftp_port>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, uint32_t>> asc2p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_sftp_ip>(settings), std::move(asc1p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, string, string, uint32_t>> asc3p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_pass_word>(settings), std::move(asc2p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, string, string, string, uint32_t>> asc4p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, string, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_user_name>(settings), std::move(asc3p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<5, string, string, string, string, uint32_t>> asc5p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<5, string, string, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_path>(settings), std::move(asc4p_PullCameraYuv)));
        factory.createObject(this->PullCameraYuv,
            "PullCameraYuv", 
            std::move(asc5p_PullCameraYuv),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPullCameraYuv>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_PullCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PullCameraYuv_ResolveErrorCode),
            false);
        factory.createObject(this->DeleteCameraYuv,
            "DeleteCameraYuv",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDeleteCameraYuv>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_DeleteCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DeleteCameraYuv_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd CombineAllCamerasToDisplay
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>> asc1p_CombineAllCamerasToDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_CombineAllCamerasToDisplay_display_id>(settings), std::move(asc0up)));
        factory.createObject(this->CombineAllCamerasToDisplay,
            "CombineAllCamerasToDisplay", 
            std::move(asc1p_CombineAllCamerasToDisplay),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCombineAllCamerasToDisplay>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_CombineAllCamerasToDisplay>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(CombineAllCamerasToDisplay_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd CombineCameraGroupToDisplay
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>> asc1p_CombineCameraGroupToDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_CombineCameraGroupToDisplay_display_id>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_GROUP_ID, DISPLAY_ID>> asc2p_CombineCameraGroupToDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_GROUP_ID, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_CombineCameraGroupToDisplay_camera_group_id>(settings), std::move(asc1p_CombineCameraGroupToDisplay)));
        factory.createObject(this->CombineCameraGroupToDisplay,
            "CombineCameraGroupToDisplay", 
            std::move(asc2p_CombineCameraGroupToDisplay),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCombineCameraGroupToDisplay>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_CombineCameraGroupToDisplay>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(CombineCameraGroupToDisplay_ResolveErrorCode),
            false);
        factory.createObject(this->StopCameraPreview,
            "StopCameraPreview",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopCameraPreview>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_StopCameraPreview>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(StopCameraPreview_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd RequestDumpResult
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, CAMERA_ID>> asc1p_RequestDumpResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, CAMERA_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_RequestDumpResult_camera_id>(settings), std::move(asc0up)));
        factory.createObject(this->RequestDumpResult,
            "RequestDumpResult", 
            std::move(asc1p_RequestDumpResult),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRequestDumpResult>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_RequestDumpResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RequestDumpResult_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd SetDisplayTestPattern
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TP_STATE>> asc1p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetDisplayTestPattern_state>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, COLOR, TP_STATE>> asc2p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, COLOR, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetDisplayTestPattern_color>(settings), std::move(asc1p_SetDisplayTestPattern)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, DISPLAY_ID, COLOR, TP_STATE>> asc3p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, DISPLAY_ID, COLOR, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetDisplayTestPattern_display_id>(settings), std::move(asc2p_SetDisplayTestPattern)));
        factory.createObject(this->SetDisplayTestPattern,
            "SetDisplayTestPattern", 
            std::move(asc3p_SetDisplayTestPattern),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetDisplayTestPattern>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetDisplayTestPattern>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetDisplayTestPattern_ResolveErrorCode),
            false);
        factory.createObject(this->GnssPpsinStatus,
            "GnssPpsinStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssPpsinStatus>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssPpsinStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssPpsinStatus_ResolveErrorCode));
        factory.createObject(this->GnssAvailableSatellites,
            "GnssAvailableSatellites",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssAvailableSatellites>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssAvailableSatellites>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssAvailableSatellites_ResolveErrorCode));
        factory.createObject(this->GnssBand,
            "GnssBand",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssBand>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssBand>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssBand_ResolveErrorCode));
        factory.createObject(this->GnssPositionInfo,
            "GnssPositionInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssPositionInfo>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssPositionInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssPositionInfo_ResolveErrorCode));
        factory.createObject(this->GnssGyro,
            "GnssGyro",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssGyro>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssGyro>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssGyro_ResolveErrorCode));
        factory.createObject(this->GnssAccele,
            "GnssAccele",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssAccele>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssAccele>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssAccele_ResolveErrorCode));
        factory.createObject(this->HsmStatus,
            "HsmStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputHsmStatus>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_HsmStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(HsmStatus_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetVlan69Ip
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetVlan69Ip(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<dvdiagcmd_SD::Serializer_SetVlan69Ip_ip>(settings), std::move(asc0up)));
        factory.createObject(this->SetVlan69Ip,
            "SetVlan69Ip", 
            std::move(asc1p_SetVlan69Ip),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetVlan69Ip>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetVlan69Ip>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetVlan69Ip_ResolveErrorCode),
            false);
        factory.createObject(this->GetPocStatus,
            "GetPocStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPocStatus>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GetPocStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPocStatus_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetCpuLoad
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, LoadVector>> asc1p_SetCpuLoad(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, LoadVector>>(std::make_unique<dvdiagcmd_SD::Serializer_SetCpuLoad_load>(settings), std::move(asc0up)));
        factory.createObject(this->SetCpuLoad,
            "SetCpuLoad", 
            std::move(asc1p_SetCpuLoad),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetCpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetCpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetCpuLoad_ResolveErrorCode),
            false);
        factory.createObject(this->StopCpuLoad,
            "StopCpuLoad",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopCpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_StopCpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(StopCpuLoad_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetGpuLoad
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, LOAD_LEVEL>> asc1p_SetGpuLoad(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, LOAD_LEVEL>>(std::make_unique<dvdiagcmd_SD::Serializer_SetGpuLoad_load>(settings), std::move(asc0up)));
        factory.createObject(this->SetGpuLoad,
            "SetGpuLoad", 
            std::move(asc1p_SetGpuLoad),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetGpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetGpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetGpuLoad_ResolveErrorCode),
            false);
        factory.createObject(this->StopGpuLoad,
            "StopGpuLoad",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopGpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_StopGpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(StopGpuLoad_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetBpuLoad
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_SetBpuLoad(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<dvdiagcmd_SD::Serializer_SetBpuLoad_level>(settings), std::move(asc0up)));
        factory.createObject(this->SetBpuLoad,
            "SetBpuLoad", 
            std::move(asc1p_SetBpuLoad),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetBpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetBpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetBpuLoad_ResolveErrorCode),
            false);
        factory.createObject(this->StopBpuLoad,
            "StopBpuLoad",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopBpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_StopBpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(StopBpuLoad_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = dvdiagcmd_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for DvDiagCmd SetLedState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, STATE_OF_LED>> asc1p_SetLedState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, STATE_OF_LED>>(std::make_unique<dvdiagcmd_SD::Serializer_SetLedState_led_state>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, LED_ID, STATE_OF_LED>> asc2p_SetLedState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, LED_ID, STATE_OF_LED>>(std::make_unique<dvdiagcmd_SD::Serializer_SetLedState_led_id>(settings), std::move(asc1p_SetLedState)));
        factory.createObject(this->SetLedState,
            "SetLedState", 
            std::move(asc2p_SetLedState),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetLedState>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetLedState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetLedState_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd GetLedState
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, LED_ID>> asc1p_GetLedState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, LED_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_GetLedState_led_id>(settings), std::move(asc0up)));
        factory.createObject(this->GetLedState,
            "GetLedState", 
            std::move(asc1p_GetLedState),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetLedState>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GetLedState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetLedState_ResolveErrorCode),
            false);
        factory.createObject(this->SlayCamera,
            "SlayCamera",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSlayCamera>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SlayCamera>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SlayCamera_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetCameraTestPattern
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TP_STATE>> asc1p_SetCameraTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetCameraTestPattern_state>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_ID, TP_STATE>> asc2p_SetCameraTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_ID, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetCameraTestPattern_camera_id>(settings), std::move(asc1p_SetCameraTestPattern)));
        factory.createObject(this->SetCameraTestPattern,
            "SetCameraTestPattern", 
            std::move(asc2p_SetCameraTestPattern),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetCameraTestPattern>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetCameraTestPattern>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetCameraTestPattern_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd ShowCameraOnDisplay
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>> asc1p_ShowCameraOnDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_ShowCameraOnDisplay_display_id>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_ID, DISPLAY_ID>> asc2p_ShowCameraOnDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_ID, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_ShowCameraOnDisplay_camera_id>(settings), std::move(asc1p_ShowCameraOnDisplay)));
        factory.createObject(this->ShowCameraOnDisplay,
            "ShowCameraOnDisplay", 
            std::move(asc2p_ShowCameraOnDisplay),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputShowCameraOnDisplay>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_ShowCameraOnDisplay>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ShowCameraOnDisplay_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd DumpCameraYuv
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, CAMERA_ID>> asc1p_DumpCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, CAMERA_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_DumpCameraYuv_camera_id>(settings), std::move(asc0up)));
        factory.createObject(this->DumpCameraYuv,
            "DumpCameraYuv", 
            std::move(asc1p_DumpCameraYuv),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDumpCameraYuv>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_DumpCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DumpCameraYuv_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd PullCameraYuv
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_sftp_port>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, uint32_t>> asc2p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_sftp_ip>(settings), std::move(asc1p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, string, string, uint32_t>> asc3p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_pass_word>(settings), std::move(asc2p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, string, string, string, uint32_t>> asc4p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, string, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_user_name>(settings), std::move(asc3p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<5, string, string, string, string, uint32_t>> asc5p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<5, string, string, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Serializer_PullCameraYuv_path>(settings), std::move(asc4p_PullCameraYuv)));
        factory.createObject(this->PullCameraYuv,
            "PullCameraYuv", 
            std::move(asc5p_PullCameraYuv),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPullCameraYuv>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_PullCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PullCameraYuv_ResolveErrorCode),
            false);
        factory.createObject(this->DeleteCameraYuv,
            "DeleteCameraYuv",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDeleteCameraYuv>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_DeleteCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DeleteCameraYuv_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd CombineAllCamerasToDisplay
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>> asc1p_CombineAllCamerasToDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_CombineAllCamerasToDisplay_display_id>(settings), std::move(asc0up)));
        factory.createObject(this->CombineAllCamerasToDisplay,
            "CombineAllCamerasToDisplay", 
            std::move(asc1p_CombineAllCamerasToDisplay),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCombineAllCamerasToDisplay>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_CombineAllCamerasToDisplay>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(CombineAllCamerasToDisplay_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd CombineCameraGroupToDisplay
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>> asc1p_CombineCameraGroupToDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_CombineCameraGroupToDisplay_display_id>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_GROUP_ID, DISPLAY_ID>> asc2p_CombineCameraGroupToDisplay(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, CAMERA_GROUP_ID, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_CombineCameraGroupToDisplay_camera_group_id>(settings), std::move(asc1p_CombineCameraGroupToDisplay)));
        factory.createObject(this->CombineCameraGroupToDisplay,
            "CombineCameraGroupToDisplay", 
            std::move(asc2p_CombineCameraGroupToDisplay),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCombineCameraGroupToDisplay>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_CombineCameraGroupToDisplay>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(CombineCameraGroupToDisplay_ResolveErrorCode),
            false);
        factory.createObject(this->StopCameraPreview,
            "StopCameraPreview",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopCameraPreview>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_StopCameraPreview>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(StopCameraPreview_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd RequestDumpResult
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, CAMERA_ID>> asc1p_RequestDumpResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, CAMERA_ID>>(std::make_unique<dvdiagcmd_SD::Serializer_RequestDumpResult_camera_id>(settings), std::move(asc0up)));
        factory.createObject(this->RequestDumpResult,
            "RequestDumpResult", 
            std::move(asc1p_RequestDumpResult),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRequestDumpResult>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_RequestDumpResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RequestDumpResult_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for DvDiagCmd SetDisplayTestPattern
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TP_STATE>> asc1p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetDisplayTestPattern_state>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, COLOR, TP_STATE>> asc2p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, COLOR, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetDisplayTestPattern_color>(settings), std::move(asc1p_SetDisplayTestPattern)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, DISPLAY_ID, COLOR, TP_STATE>> asc3p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, DISPLAY_ID, COLOR, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Serializer_SetDisplayTestPattern_display_id>(settings), std::move(asc2p_SetDisplayTestPattern)));
        factory.createObject(this->SetDisplayTestPattern,
            "SetDisplayTestPattern", 
            std::move(asc3p_SetDisplayTestPattern),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetDisplayTestPattern>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetDisplayTestPattern>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetDisplayTestPattern_ResolveErrorCode),
            false);
        factory.createObject(this->GnssPpsinStatus,
            "GnssPpsinStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssPpsinStatus>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssPpsinStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssPpsinStatus_ResolveErrorCode));
        factory.createObject(this->GnssAvailableSatellites,
            "GnssAvailableSatellites",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssAvailableSatellites>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssAvailableSatellites>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssAvailableSatellites_ResolveErrorCode));
        factory.createObject(this->GnssBand,
            "GnssBand",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssBand>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssBand>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssBand_ResolveErrorCode));
        factory.createObject(this->GnssPositionInfo,
            "GnssPositionInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssPositionInfo>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssPositionInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssPositionInfo_ResolveErrorCode));
        factory.createObject(this->GnssGyro,
            "GnssGyro",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssGyro>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssGyro>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssGyro_ResolveErrorCode));
        factory.createObject(this->GnssAccele,
            "GnssAccele",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGnssAccele>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GnssAccele>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GnssAccele_ResolveErrorCode));
        factory.createObject(this->HsmStatus,
            "HsmStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputHsmStatus>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_HsmStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(HsmStatus_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetVlan69Ip
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetVlan69Ip(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<dvdiagcmd_SD::Serializer_SetVlan69Ip_ip>(settings), std::move(asc0up)));
        factory.createObject(this->SetVlan69Ip,
            "SetVlan69Ip", 
            std::move(asc1p_SetVlan69Ip),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetVlan69Ip>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetVlan69Ip>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetVlan69Ip_ResolveErrorCode),
            false);
        factory.createObject(this->GetPocStatus,
            "GetPocStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPocStatus>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_GetPocStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPocStatus_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetCpuLoad
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, LoadVector>> asc1p_SetCpuLoad(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, LoadVector>>(std::make_unique<dvdiagcmd_SD::Serializer_SetCpuLoad_load>(settings), std::move(asc0up)));
        factory.createObject(this->SetCpuLoad,
            "SetCpuLoad", 
            std::move(asc1p_SetCpuLoad),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetCpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetCpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetCpuLoad_ResolveErrorCode),
            false);
        factory.createObject(this->StopCpuLoad,
            "StopCpuLoad",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopCpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_StopCpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(StopCpuLoad_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetGpuLoad
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, LOAD_LEVEL>> asc1p_SetGpuLoad(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, LOAD_LEVEL>>(std::make_unique<dvdiagcmd_SD::Serializer_SetGpuLoad_load>(settings), std::move(asc0up)));
        factory.createObject(this->SetGpuLoad,
            "SetGpuLoad", 
            std::move(asc1p_SetGpuLoad),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetGpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetGpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetGpuLoad_ResolveErrorCode),
            false);
        factory.createObject(this->StopGpuLoad,
            "StopGpuLoad",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopGpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_StopGpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(StopGpuLoad_ResolveErrorCode));
        // (de-)serializers and carriers for DvDiagCmd SetBpuLoad
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_SetBpuLoad(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<dvdiagcmd_SD::Serializer_SetBpuLoad_level>(settings), std::move(asc0up)));
        factory.createObject(this->SetBpuLoad,
            "SetBpuLoad", 
            std::move(asc1p_SetBpuLoad),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetBpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_SetBpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetBpuLoad_ResolveErrorCode),
            false);
        factory.createObject(this->StopBpuLoad,
            "StopBpuLoad",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputStopBpuLoad>>(std::make_unique<dvdiagcmd_SD::Deserializer_Output_StopBpuLoad>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(StopBpuLoad_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->SetLedState);
    BaseClass::initComponent(this->GetLedState);
    BaseClass::initComponent(this->SlayCamera);
    BaseClass::initComponent(this->SetCameraTestPattern);
    BaseClass::initComponent(this->ShowCameraOnDisplay);
    BaseClass::initComponent(this->DumpCameraYuv);
    BaseClass::initComponent(this->PullCameraYuv);
    BaseClass::initComponent(this->DeleteCameraYuv);
    BaseClass::initComponent(this->CombineAllCamerasToDisplay);
    BaseClass::initComponent(this->CombineCameraGroupToDisplay);
    BaseClass::initComponent(this->StopCameraPreview);
    BaseClass::initComponent(this->RequestDumpResult);
    BaseClass::initComponent(this->SetDisplayTestPattern);
    BaseClass::initComponent(this->GnssPpsinStatus);
    BaseClass::initComponent(this->GnssAvailableSatellites);
    BaseClass::initComponent(this->GnssBand);
    BaseClass::initComponent(this->GnssPositionInfo);
    BaseClass::initComponent(this->GnssGyro);
    BaseClass::initComponent(this->GnssAccele);
    BaseClass::initComponent(this->HsmStatus);
    BaseClass::initComponent(this->SetVlan69Ip);
    BaseClass::initComponent(this->GetPocStatus);
    BaseClass::initComponent(this->SetCpuLoad);
    BaseClass::initComponent(this->StopCpuLoad);
    BaseClass::initComponent(this->SetGpuLoad);
    BaseClass::initComponent(this->StopGpuLoad);
    BaseClass::initComponent(this->SetBpuLoad);
    BaseClass::initComponent(this->StopBpuLoad);
}

DvDiagCmdProxy::~DvDiagCmdProxy()
{
    BaseClass::deinitComponent(this->SetLedState);
    BaseClass::deinitComponent(this->GetLedState);
    BaseClass::deinitComponent(this->SlayCamera);
    BaseClass::deinitComponent(this->SetCameraTestPattern);
    BaseClass::deinitComponent(this->ShowCameraOnDisplay);
    BaseClass::deinitComponent(this->DumpCameraYuv);
    BaseClass::deinitComponent(this->PullCameraYuv);
    BaseClass::deinitComponent(this->DeleteCameraYuv);
    BaseClass::deinitComponent(this->CombineAllCamerasToDisplay);
    BaseClass::deinitComponent(this->CombineCameraGroupToDisplay);
    BaseClass::deinitComponent(this->StopCameraPreview);
    BaseClass::deinitComponent(this->RequestDumpResult);
    BaseClass::deinitComponent(this->SetDisplayTestPattern);
    BaseClass::deinitComponent(this->GnssPpsinStatus);
    BaseClass::deinitComponent(this->GnssAvailableSatellites);
    BaseClass::deinitComponent(this->GnssBand);
    BaseClass::deinitComponent(this->GnssPositionInfo);
    BaseClass::deinitComponent(this->GnssGyro);
    BaseClass::deinitComponent(this->GnssAccele);
    BaseClass::deinitComponent(this->HsmStatus);
    BaseClass::deinitComponent(this->SetVlan69Ip);
    BaseClass::deinitComponent(this->GetPocStatus);
    BaseClass::deinitComponent(this->SetCpuLoad);
    BaseClass::deinitComponent(this->StopCpuLoad);
    BaseClass::deinitComponent(this->SetGpuLoad);
    BaseClass::deinitComponent(this->StopGpuLoad);
    BaseClass::deinitComponent(this->SetBpuLoad);
    BaseClass::deinitComponent(this->StopBpuLoad);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<DvDiagCmdProxy::HandleType>>
DvDiagCmdProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetDvDiagCmdRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<DvDiagCmdProxy::HandleType>>
DvDiagCmdProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.wave3.dvdiag.DvDiagCmd");
}

ara::core::Result<ara::com::FindServiceHandle> DvDiagCmdProxy::StartFindService(
    ara::com::FindServiceHandler<DvDiagCmdProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetDvDiagCmdRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> DvDiagCmdProxy::StartFindService(
    ara::com::FindServiceHandler<DvDiagCmdProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.wave3.dvdiag.DvDiagCmd");
}

} // namespace proxy
} // namespace dvdiag
} // namespace wave3
} // namespace bosch
} // namespace com
