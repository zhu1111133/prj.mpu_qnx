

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
 * \\file   esminterface_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for EsmInterface
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/esm/esminterface_proxy.h"
#include "com/bosch/wave3/esm/esminterface_serializer.h"
#include "com/bosch/wave3/esm/esminterface_mapping.h"
#include "com/bosch/wave3/esm/esminterface_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace esm 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetEsmInterfaceRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance EsmInterface_RequiredImplicitServiceInstances
    {
        &(GetEsmInterfaceServiceIntfCfg()),
        0U
    };
    return EsmInterface_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode GetEsmSwitchFwVersion_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSwitchEfuseStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetPortLinkStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetPortCurSqiValue_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetPortMinSqiValue_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetPortPolarityStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetPortMode_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetPortMode_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetPortSpeed_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetPortSpeed_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetPortTestMode_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetPortTestMode_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetPortLineStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetPortDropPktNum_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode EnableTcpdump_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode DisableTcpDump_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode EnableSwitchPortMirror_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode DisableSwitchPortMirror_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetPortMibStatistics_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSwitchATU_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetMgbe0_0WorkState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode ReadSwitchReg_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode WriteSwitchReg_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode ReadPhyReg_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode WritePhyReg_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode ReadPortFramLoseRate_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode EthWildcardCmd_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SwitchFwUpdate_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSwitchFwUpdateState_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
EsmInterfaceProxy::EsmInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEsmInterfaceRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = esminterface_SD::ipcSettings;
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
        factory.createObject(this->GetEsmSwitchFwVersion,
            "GetEsmSwitchFwVersion",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetEsmSwitchFwVersion>>(std::make_unique<esminterface_SD::Deserializer_Output_GetEsmSwitchFwVersion>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetEsmSwitchFwVersion_ResolveErrorCode));
        factory.createObject(this->GetSwitchEfuseStatus,
            "GetSwitchEfuseStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwitchEfuseStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetSwitchEfuseStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwitchEfuseStatus_ResolveErrorCode));
        // (de-)serializers and carriers for EsmInterface GetPortLinkStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortLinkStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortLinkStatus_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortLinkStatus,
            "GetPortLinkStatus", 
            std::move(asc1p_GetPortLinkStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortLinkStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortLinkStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortLinkStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortCurSqiValue
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortCurSqiValue(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortCurSqiValue_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortCurSqiValue,
            "GetPortCurSqiValue", 
            std::move(asc1p_GetPortCurSqiValue),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortCurSqiValue>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortCurSqiValue>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortCurSqiValue_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortMinSqiValue
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortMinSqiValue(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortMinSqiValue_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortMinSqiValue,
            "GetPortMinSqiValue", 
            std::move(asc1p_GetPortMinSqiValue),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortMinSqiValue>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortMinSqiValue>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortMinSqiValue_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortPolarityStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortPolarityStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortPolarityStatus_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortPolarityStatus,
            "GetPortPolarityStatus", 
            std::move(asc1p_GetPortPolarityStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortPolarityStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortPolarityStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortPolarityStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortMode_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortMode,
            "GetPortMode", 
            std::move(asc1p_GetPortMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortMode>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortMode_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface SetPortMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_PortMode>> asc1p_SetPortMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_PortMode>>(std::make_unique<esminterface_SD::Serializer_SetPortMode_mode>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortMode>> asc2p_SetPortMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortMode>>(std::make_unique<esminterface_SD::Serializer_SetPortMode_portNo>(settings), std::move(asc1p_SetPortMode)));
        factory.createObject(this->SetPortMode,
            "SetPortMode", 
            std::move(asc2p_SetPortMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetPortMode>>(std::make_unique<esminterface_SD::Deserializer_Output_SetPortMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetPortMode_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortSpeed
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortSpeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortSpeed_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortSpeed,
            "GetPortSpeed", 
            std::move(asc1p_GetPortSpeed),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortSpeed>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortSpeed>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortSpeed_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface SetPortSpeed
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_PortSpeed>> asc1p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_PortSpeed>>(std::make_unique<esminterface_SD::Serializer_SetPortSpeed_speed>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortSpeed>> asc2p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortSpeed>>(std::make_unique<esminterface_SD::Serializer_SetPortSpeed_portNo>(settings), std::move(asc1p_SetPortSpeed)));
        factory.createObject(this->SetPortSpeed,
            "SetPortSpeed", 
            std::move(asc2p_SetPortSpeed),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetPortSpeed>>(std::make_unique<esminterface_SD::Deserializer_Output_SetPortSpeed>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetPortSpeed_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortTestMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortTestMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortTestMode_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortTestMode,
            "GetPortTestMode", 
            std::move(asc1p_GetPortTestMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortTestMode>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortTestMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortTestMode_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface SetPortTestMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_SetPortTestMode_mode>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>> asc2p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_SetPortTestMode_portNo>(settings), std::move(asc1p_SetPortTestMode)));
        factory.createObject(this->SetPortTestMode,
            "SetPortTestMode", 
            std::move(asc2p_SetPortTestMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetPortTestMode>>(std::make_unique<esminterface_SD::Deserializer_Output_SetPortTestMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetPortTestMode_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortLineStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortLineStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortLineStatus_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortLineStatus,
            "GetPortLineStatus", 
            std::move(asc1p_GetPortLineStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortLineStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortLineStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortLineStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortDropPktNum
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortDropPktNum(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortDropPktNum_port>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortDropPktNum,
            "GetPortDropPktNum", 
            std::move(asc1p_GetPortDropPktNum),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortDropPktNum>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortDropPktNum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortDropPktNum_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface EnableTcpdump
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableTcpdump_time>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableTcpdump_dumpPort>(settings), std::move(asc1p_EnableTcpdump)));
        factory.createObject(this->EnableTcpdump,
            "EnableTcpdump", 
            std::move(asc2p_EnableTcpdump),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEnableTcpdump>>(std::make_unique<esminterface_SD::Deserializer_Output_EnableTcpdump>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EnableTcpdump_ResolveErrorCode),
            false);
        factory.createObject(this->DisableTcpDump,
            "DisableTcpDump",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDisableTcpDump>>(std::make_unique<esminterface_SD::Deserializer_Output_DisableTcpDump>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DisableTcpDump_ResolveErrorCode));
        // (de-)serializers and carriers for EsmInterface EnableSwitchPortMirror
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableSwitchPortMirror_time>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint16_t>> asc2p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableSwitchPortMirror_srcPortMask>(settings), std::move(asc1p_EnableSwitchPortMirror)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint16_t>> asc3p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableSwitchPortMirror_dstPort>(settings), std::move(asc2p_EnableSwitchPortMirror)));
        factory.createObject(this->EnableSwitchPortMirror,
            "EnableSwitchPortMirror", 
            std::move(asc3p_EnableSwitchPortMirror),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEnableSwitchPortMirror>>(std::make_unique<esminterface_SD::Deserializer_Output_EnableSwitchPortMirror>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EnableSwitchPortMirror_ResolveErrorCode),
            false);
        factory.createObject(this->DisableSwitchPortMirror,
            "DisableSwitchPortMirror",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDisableSwitchPortMirror>>(std::make_unique<esminterface_SD::Deserializer_Output_DisableSwitchPortMirror>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DisableSwitchPortMirror_ResolveErrorCode));
        // (de-)serializers and carriers for EsmInterface GetPortMibStatistics
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_GetPortMibStatistics(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortMibStatistics_port>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortMibStatistics,
            "GetPortMibStatistics", 
            std::move(asc1p_GetPortMibStatistics),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortMibStatistics>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortMibStatistics>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortMibStatistics_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwitchATU,
            "GetSwitchATU",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwitchATU>>(std::make_unique<esminterface_SD::Deserializer_Output_GetSwitchATU>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwitchATU_ResolveErrorCode));
        factory.createObject(this->GetMgbe0_0WorkState,
            "GetMgbe0_0WorkState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetMgbe0_0WorkState>>(std::make_unique<esminterface_SD::Deserializer_Output_GetMgbe0_0WorkState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetMgbe0_0WorkState_ResolveErrorCode));
        // (de-)serializers and carriers for EsmInterface ReadSwitchReg
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadSwitchReg_regAddr>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadSwitchReg_port>(settings), std::move(asc1p_ReadSwitchReg)));
        factory.createObject(this->ReadSwitchReg,
            "ReadSwitchReg", 
            std::move(asc2p_ReadSwitchReg),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadSwitchReg>>(std::make_unique<esminterface_SD::Deserializer_Output_ReadSwitchReg>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ReadSwitchReg_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface WriteSwitchReg
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WriteSwitchReg_regVal>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>> asc2p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WriteSwitchReg_regAddr>(settings), std::move(asc1p_WriteSwitchReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>> asc3p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WriteSwitchReg_port>(settings), std::move(asc2p_WriteSwitchReg)));
        factory.createObject(this->WriteSwitchReg,
            "WriteSwitchReg", 
            std::move(asc3p_WriteSwitchReg),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputWriteSwitchReg>>(std::make_unique<esminterface_SD::Deserializer_Output_WriteSwitchReg>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(WriteSwitchReg_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface ReadPhyReg
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadPhyReg_regAddr>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadPhyReg_devAddr>(settings), std::move(asc1p_ReadPhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, uint16_t>> asc3p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadPhyReg_port>(settings), std::move(asc2p_ReadPhyReg)));
        factory.createObject(this->ReadPhyReg,
            "ReadPhyReg", 
            std::move(asc3p_ReadPhyReg),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadPhyReg>>(std::make_unique<esminterface_SD::Deserializer_Output_ReadPhyReg>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ReadPhyReg_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface WritePhyReg
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WritePhyReg_regVal>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>> asc2p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WritePhyReg_regAddr>(settings), std::move(asc1p_WritePhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>> asc3p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WritePhyReg_devAddr>(settings), std::move(asc2p_WritePhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>> asc4p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WritePhyReg_port>(settings), std::move(asc3p_WritePhyReg)));
        factory.createObject(this->WritePhyReg,
            "WritePhyReg", 
            std::move(asc4p_WritePhyReg),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputWritePhyReg>>(std::make_unique<esminterface_SD::Deserializer_Output_WritePhyReg>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(WritePhyReg_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface ReadPortFramLoseRate
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_ReadPortFramLoseRate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_ReadPortFramLoseRate_port>(settings), std::move(asc0up)));
        factory.createObject(this->ReadPortFramLoseRate,
            "ReadPortFramLoseRate", 
            std::move(asc1p_ReadPortFramLoseRate),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadPortFramLoseRate>>(std::make_unique<esminterface_SD::Deserializer_Output_ReadPortFramLoseRate>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ReadPortFramLoseRate_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface EthWildcardCmd
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_EthWildcardCmd(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<esminterface_SD::Serializer_EthWildcardCmd_reqCmd>(settings), std::move(asc0up)));
        factory.createObject(this->EthWildcardCmd,
            "EthWildcardCmd", 
            std::move(asc1p_EthWildcardCmd),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEthWildcardCmd>>(std::make_unique<esminterface_SD::Deserializer_Output_EthWildcardCmd>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EthWildcardCmd_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSwitchFwUpdate>> npd_Output_SwitchFwUpdate(nullptr);
        // (de-)serializers and carriers for EsmInterface SwitchFwUpdate
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SwitchFwUpdate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<esminterface_SD::Serializer_SwitchFwUpdate_FwFileName>(settings), std::move(asc0up)));
        factory.createObject(this->SwitchFwUpdate,
            "SwitchFwUpdate", 
            std::move(asc1p_SwitchFwUpdate),
            std::move(npd_Output_SwitchFwUpdate),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SwitchFwUpdate_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwitchFwUpdateState,
            "GetSwitchFwUpdateState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwitchFwUpdateState>>(std::make_unique<esminterface_SD::Deserializer_Output_GetSwitchFwUpdateState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwitchFwUpdateState_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = esminterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->GetEsmSwitchFwVersion,
            "GetEsmSwitchFwVersion",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetEsmSwitchFwVersion>>(std::make_unique<esminterface_SD::Deserializer_Output_GetEsmSwitchFwVersion>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetEsmSwitchFwVersion_ResolveErrorCode));
        factory.createObject(this->GetSwitchEfuseStatus,
            "GetSwitchEfuseStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwitchEfuseStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetSwitchEfuseStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwitchEfuseStatus_ResolveErrorCode));
        // (de-)serializers and carriers for EsmInterface GetPortLinkStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortLinkStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortLinkStatus_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortLinkStatus,
            "GetPortLinkStatus", 
            std::move(asc1p_GetPortLinkStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortLinkStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortLinkStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortLinkStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortCurSqiValue
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortCurSqiValue(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortCurSqiValue_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortCurSqiValue,
            "GetPortCurSqiValue", 
            std::move(asc1p_GetPortCurSqiValue),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortCurSqiValue>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortCurSqiValue>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortCurSqiValue_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortMinSqiValue
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortMinSqiValue(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortMinSqiValue_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortMinSqiValue,
            "GetPortMinSqiValue", 
            std::move(asc1p_GetPortMinSqiValue),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortMinSqiValue>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortMinSqiValue>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortMinSqiValue_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortPolarityStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortPolarityStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortPolarityStatus_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortPolarityStatus,
            "GetPortPolarityStatus", 
            std::move(asc1p_GetPortPolarityStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortPolarityStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortPolarityStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortPolarityStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortMode_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortMode,
            "GetPortMode", 
            std::move(asc1p_GetPortMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortMode>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortMode_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface SetPortMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_PortMode>> asc1p_SetPortMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_PortMode>>(std::make_unique<esminterface_SD::Serializer_SetPortMode_mode>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortMode>> asc2p_SetPortMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortMode>>(std::make_unique<esminterface_SD::Serializer_SetPortMode_portNo>(settings), std::move(asc1p_SetPortMode)));
        factory.createObject(this->SetPortMode,
            "SetPortMode", 
            std::move(asc2p_SetPortMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetPortMode>>(std::make_unique<esminterface_SD::Deserializer_Output_SetPortMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetPortMode_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortSpeed
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortSpeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortSpeed_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortSpeed,
            "GetPortSpeed", 
            std::move(asc1p_GetPortSpeed),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortSpeed>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortSpeed>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortSpeed_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface SetPortSpeed
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_PortSpeed>> asc1p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_PortSpeed>>(std::make_unique<esminterface_SD::Serializer_SetPortSpeed_speed>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortSpeed>> asc2p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortSpeed>>(std::make_unique<esminterface_SD::Serializer_SetPortSpeed_portNo>(settings), std::move(asc1p_SetPortSpeed)));
        factory.createObject(this->SetPortSpeed,
            "SetPortSpeed", 
            std::move(asc2p_SetPortSpeed),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetPortSpeed>>(std::make_unique<esminterface_SD::Deserializer_Output_SetPortSpeed>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetPortSpeed_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortTestMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortTestMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortTestMode_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortTestMode,
            "GetPortTestMode", 
            std::move(asc1p_GetPortTestMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortTestMode>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortTestMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortTestMode_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface SetPortTestMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_SetPortTestMode_mode>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>> asc2p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_SetPortTestMode_portNo>(settings), std::move(asc1p_SetPortTestMode)));
        factory.createObject(this->SetPortTestMode,
            "SetPortTestMode", 
            std::move(asc2p_SetPortTestMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetPortTestMode>>(std::make_unique<esminterface_SD::Deserializer_Output_SetPortTestMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetPortTestMode_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortLineStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortLineStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortLineStatus_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortLineStatus,
            "GetPortLineStatus", 
            std::move(asc1p_GetPortLineStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortLineStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortLineStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortLineStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortDropPktNum
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortDropPktNum(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortDropPktNum_port>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortDropPktNum,
            "GetPortDropPktNum", 
            std::move(asc1p_GetPortDropPktNum),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortDropPktNum>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortDropPktNum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortDropPktNum_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface EnableTcpdump
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableTcpdump_time>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableTcpdump_dumpPort>(settings), std::move(asc1p_EnableTcpdump)));
        factory.createObject(this->EnableTcpdump,
            "EnableTcpdump", 
            std::move(asc2p_EnableTcpdump),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEnableTcpdump>>(std::make_unique<esminterface_SD::Deserializer_Output_EnableTcpdump>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EnableTcpdump_ResolveErrorCode),
            false);
        factory.createObject(this->DisableTcpDump,
            "DisableTcpDump",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDisableTcpDump>>(std::make_unique<esminterface_SD::Deserializer_Output_DisableTcpDump>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DisableTcpDump_ResolveErrorCode));
        // (de-)serializers and carriers for EsmInterface EnableSwitchPortMirror
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableSwitchPortMirror_time>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint16_t>> asc2p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableSwitchPortMirror_srcPortMask>(settings), std::move(asc1p_EnableSwitchPortMirror)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint16_t>> asc3p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableSwitchPortMirror_dstPort>(settings), std::move(asc2p_EnableSwitchPortMirror)));
        factory.createObject(this->EnableSwitchPortMirror,
            "EnableSwitchPortMirror", 
            std::move(asc3p_EnableSwitchPortMirror),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEnableSwitchPortMirror>>(std::make_unique<esminterface_SD::Deserializer_Output_EnableSwitchPortMirror>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EnableSwitchPortMirror_ResolveErrorCode),
            false);
        factory.createObject(this->DisableSwitchPortMirror,
            "DisableSwitchPortMirror",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDisableSwitchPortMirror>>(std::make_unique<esminterface_SD::Deserializer_Output_DisableSwitchPortMirror>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DisableSwitchPortMirror_ResolveErrorCode));
        // (de-)serializers and carriers for EsmInterface GetPortMibStatistics
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_GetPortMibStatistics(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortMibStatistics_port>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortMibStatistics,
            "GetPortMibStatistics", 
            std::move(asc1p_GetPortMibStatistics),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortMibStatistics>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortMibStatistics>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortMibStatistics_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwitchATU,
            "GetSwitchATU",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwitchATU>>(std::make_unique<esminterface_SD::Deserializer_Output_GetSwitchATU>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwitchATU_ResolveErrorCode));
        factory.createObject(this->GetMgbe0_0WorkState,
            "GetMgbe0_0WorkState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetMgbe0_0WorkState>>(std::make_unique<esminterface_SD::Deserializer_Output_GetMgbe0_0WorkState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetMgbe0_0WorkState_ResolveErrorCode));
        // (de-)serializers and carriers for EsmInterface ReadSwitchReg
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadSwitchReg_regAddr>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadSwitchReg_port>(settings), std::move(asc1p_ReadSwitchReg)));
        factory.createObject(this->ReadSwitchReg,
            "ReadSwitchReg", 
            std::move(asc2p_ReadSwitchReg),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadSwitchReg>>(std::make_unique<esminterface_SD::Deserializer_Output_ReadSwitchReg>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ReadSwitchReg_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface WriteSwitchReg
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WriteSwitchReg_regVal>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>> asc2p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WriteSwitchReg_regAddr>(settings), std::move(asc1p_WriteSwitchReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>> asc3p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WriteSwitchReg_port>(settings), std::move(asc2p_WriteSwitchReg)));
        factory.createObject(this->WriteSwitchReg,
            "WriteSwitchReg", 
            std::move(asc3p_WriteSwitchReg),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputWriteSwitchReg>>(std::make_unique<esminterface_SD::Deserializer_Output_WriteSwitchReg>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(WriteSwitchReg_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface ReadPhyReg
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadPhyReg_regAddr>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadPhyReg_devAddr>(settings), std::move(asc1p_ReadPhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, uint16_t>> asc3p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadPhyReg_port>(settings), std::move(asc2p_ReadPhyReg)));
        factory.createObject(this->ReadPhyReg,
            "ReadPhyReg", 
            std::move(asc3p_ReadPhyReg),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadPhyReg>>(std::make_unique<esminterface_SD::Deserializer_Output_ReadPhyReg>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ReadPhyReg_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface WritePhyReg
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WritePhyReg_regVal>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>> asc2p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WritePhyReg_regAddr>(settings), std::move(asc1p_WritePhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>> asc3p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WritePhyReg_devAddr>(settings), std::move(asc2p_WritePhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>> asc4p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WritePhyReg_port>(settings), std::move(asc3p_WritePhyReg)));
        factory.createObject(this->WritePhyReg,
            "WritePhyReg", 
            std::move(asc4p_WritePhyReg),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputWritePhyReg>>(std::make_unique<esminterface_SD::Deserializer_Output_WritePhyReg>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(WritePhyReg_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface ReadPortFramLoseRate
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_ReadPortFramLoseRate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_ReadPortFramLoseRate_port>(settings), std::move(asc0up)));
        factory.createObject(this->ReadPortFramLoseRate,
            "ReadPortFramLoseRate", 
            std::move(asc1p_ReadPortFramLoseRate),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadPortFramLoseRate>>(std::make_unique<esminterface_SD::Deserializer_Output_ReadPortFramLoseRate>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ReadPortFramLoseRate_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface EthWildcardCmd
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_EthWildcardCmd(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<esminterface_SD::Serializer_EthWildcardCmd_reqCmd>(settings), std::move(asc0up)));
        factory.createObject(this->EthWildcardCmd,
            "EthWildcardCmd", 
            std::move(asc1p_EthWildcardCmd),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEthWildcardCmd>>(std::make_unique<esminterface_SD::Deserializer_Output_EthWildcardCmd>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EthWildcardCmd_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSwitchFwUpdate>> npd_Output_SwitchFwUpdate(nullptr);
        // (de-)serializers and carriers for EsmInterface SwitchFwUpdate
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SwitchFwUpdate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<esminterface_SD::Serializer_SwitchFwUpdate_FwFileName>(settings), std::move(asc0up)));
        factory.createObject(this->SwitchFwUpdate,
            "SwitchFwUpdate", 
            std::move(asc1p_SwitchFwUpdate),
            std::move(npd_Output_SwitchFwUpdate),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SwitchFwUpdate_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwitchFwUpdateState,
            "GetSwitchFwUpdateState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwitchFwUpdateState>>(std::make_unique<esminterface_SD::Deserializer_Output_GetSwitchFwUpdateState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwitchFwUpdateState_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = esminterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->GetEsmSwitchFwVersion,
            "GetEsmSwitchFwVersion",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetEsmSwitchFwVersion>>(std::make_unique<esminterface_SD::Deserializer_Output_GetEsmSwitchFwVersion>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetEsmSwitchFwVersion_ResolveErrorCode));
        factory.createObject(this->GetSwitchEfuseStatus,
            "GetSwitchEfuseStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwitchEfuseStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetSwitchEfuseStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwitchEfuseStatus_ResolveErrorCode));
        // (de-)serializers and carriers for EsmInterface GetPortLinkStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortLinkStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortLinkStatus_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortLinkStatus,
            "GetPortLinkStatus", 
            std::move(asc1p_GetPortLinkStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortLinkStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortLinkStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortLinkStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortCurSqiValue
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortCurSqiValue(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortCurSqiValue_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortCurSqiValue,
            "GetPortCurSqiValue", 
            std::move(asc1p_GetPortCurSqiValue),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortCurSqiValue>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortCurSqiValue>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortCurSqiValue_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortMinSqiValue
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortMinSqiValue(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortMinSqiValue_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortMinSqiValue,
            "GetPortMinSqiValue", 
            std::move(asc1p_GetPortMinSqiValue),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortMinSqiValue>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortMinSqiValue>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortMinSqiValue_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortPolarityStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortPolarityStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortPolarityStatus_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortPolarityStatus,
            "GetPortPolarityStatus", 
            std::move(asc1p_GetPortPolarityStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortPolarityStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortPolarityStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortPolarityStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortMode_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortMode,
            "GetPortMode", 
            std::move(asc1p_GetPortMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortMode>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortMode_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface SetPortMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_PortMode>> asc1p_SetPortMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_PortMode>>(std::make_unique<esminterface_SD::Serializer_SetPortMode_mode>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortMode>> asc2p_SetPortMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortMode>>(std::make_unique<esminterface_SD::Serializer_SetPortMode_portNo>(settings), std::move(asc1p_SetPortMode)));
        factory.createObject(this->SetPortMode,
            "SetPortMode", 
            std::move(asc2p_SetPortMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetPortMode>>(std::make_unique<esminterface_SD::Deserializer_Output_SetPortMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetPortMode_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortSpeed
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortSpeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortSpeed_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortSpeed,
            "GetPortSpeed", 
            std::move(asc1p_GetPortSpeed),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortSpeed>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortSpeed>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortSpeed_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface SetPortSpeed
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_PortSpeed>> asc1p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_PortSpeed>>(std::make_unique<esminterface_SD::Serializer_SetPortSpeed_speed>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortSpeed>> asc2p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortSpeed>>(std::make_unique<esminterface_SD::Serializer_SetPortSpeed_portNo>(settings), std::move(asc1p_SetPortSpeed)));
        factory.createObject(this->SetPortSpeed,
            "SetPortSpeed", 
            std::move(asc2p_SetPortSpeed),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetPortSpeed>>(std::make_unique<esminterface_SD::Deserializer_Output_SetPortSpeed>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetPortSpeed_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortTestMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortTestMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortTestMode_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortTestMode,
            "GetPortTestMode", 
            std::move(asc1p_GetPortTestMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortTestMode>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortTestMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortTestMode_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface SetPortTestMode
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_SetPortTestMode_mode>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>> asc2p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_SetPortTestMode_portNo>(settings), std::move(asc1p_SetPortTestMode)));
        factory.createObject(this->SetPortTestMode,
            "SetPortTestMode", 
            std::move(asc2p_SetPortTestMode),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetPortTestMode>>(std::make_unique<esminterface_SD::Deserializer_Output_SetPortTestMode>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetPortTestMode_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortLineStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortLineStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortLineStatus_portNo>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortLineStatus,
            "GetPortLineStatus", 
            std::move(asc1p_GetPortLineStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortLineStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortLineStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortLineStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface GetPortDropPktNum
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortDropPktNum(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortDropPktNum_port>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortDropPktNum,
            "GetPortDropPktNum", 
            std::move(asc1p_GetPortDropPktNum),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortDropPktNum>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortDropPktNum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortDropPktNum_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface EnableTcpdump
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableTcpdump_time>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableTcpdump_dumpPort>(settings), std::move(asc1p_EnableTcpdump)));
        factory.createObject(this->EnableTcpdump,
            "EnableTcpdump", 
            std::move(asc2p_EnableTcpdump),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEnableTcpdump>>(std::make_unique<esminterface_SD::Deserializer_Output_EnableTcpdump>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EnableTcpdump_ResolveErrorCode),
            false);
        factory.createObject(this->DisableTcpDump,
            "DisableTcpDump",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDisableTcpDump>>(std::make_unique<esminterface_SD::Deserializer_Output_DisableTcpDump>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DisableTcpDump_ResolveErrorCode));
        // (de-)serializers and carriers for EsmInterface EnableSwitchPortMirror
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableSwitchPortMirror_time>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint16_t>> asc2p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableSwitchPortMirror_srcPortMask>(settings), std::move(asc1p_EnableSwitchPortMirror)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint16_t>> asc3p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_EnableSwitchPortMirror_dstPort>(settings), std::move(asc2p_EnableSwitchPortMirror)));
        factory.createObject(this->EnableSwitchPortMirror,
            "EnableSwitchPortMirror", 
            std::move(asc3p_EnableSwitchPortMirror),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEnableSwitchPortMirror>>(std::make_unique<esminterface_SD::Deserializer_Output_EnableSwitchPortMirror>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EnableSwitchPortMirror_ResolveErrorCode),
            false);
        factory.createObject(this->DisableSwitchPortMirror,
            "DisableSwitchPortMirror",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDisableSwitchPortMirror>>(std::make_unique<esminterface_SD::Deserializer_Output_DisableSwitchPortMirror>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DisableSwitchPortMirror_ResolveErrorCode));
        // (de-)serializers and carriers for EsmInterface GetPortMibStatistics
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_GetPortMibStatistics(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<esminterface_SD::Serializer_GetPortMibStatistics_port>(settings), std::move(asc0up)));
        factory.createObject(this->GetPortMibStatistics,
            "GetPortMibStatistics", 
            std::move(asc1p_GetPortMibStatistics),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortMibStatistics>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortMibStatistics>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPortMibStatistics_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwitchATU,
            "GetSwitchATU",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwitchATU>>(std::make_unique<esminterface_SD::Deserializer_Output_GetSwitchATU>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwitchATU_ResolveErrorCode));
        factory.createObject(this->GetMgbe0_0WorkState,
            "GetMgbe0_0WorkState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetMgbe0_0WorkState>>(std::make_unique<esminterface_SD::Deserializer_Output_GetMgbe0_0WorkState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetMgbe0_0WorkState_ResolveErrorCode));
        // (de-)serializers and carriers for EsmInterface ReadSwitchReg
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadSwitchReg_regAddr>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadSwitchReg_port>(settings), std::move(asc1p_ReadSwitchReg)));
        factory.createObject(this->ReadSwitchReg,
            "ReadSwitchReg", 
            std::move(asc2p_ReadSwitchReg),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadSwitchReg>>(std::make_unique<esminterface_SD::Deserializer_Output_ReadSwitchReg>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ReadSwitchReg_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface WriteSwitchReg
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WriteSwitchReg_regVal>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>> asc2p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WriteSwitchReg_regAddr>(settings), std::move(asc1p_WriteSwitchReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>> asc3p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WriteSwitchReg_port>(settings), std::move(asc2p_WriteSwitchReg)));
        factory.createObject(this->WriteSwitchReg,
            "WriteSwitchReg", 
            std::move(asc3p_WriteSwitchReg),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputWriteSwitchReg>>(std::make_unique<esminterface_SD::Deserializer_Output_WriteSwitchReg>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(WriteSwitchReg_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface ReadPhyReg
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadPhyReg_regAddr>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadPhyReg_devAddr>(settings), std::move(asc1p_ReadPhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, uint16_t>> asc3p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Serializer_ReadPhyReg_port>(settings), std::move(asc2p_ReadPhyReg)));
        factory.createObject(this->ReadPhyReg,
            "ReadPhyReg", 
            std::move(asc3p_ReadPhyReg),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadPhyReg>>(std::make_unique<esminterface_SD::Deserializer_Output_ReadPhyReg>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ReadPhyReg_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface WritePhyReg
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WritePhyReg_regVal>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>> asc2p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WritePhyReg_regAddr>(settings), std::move(asc1p_WritePhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>> asc3p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WritePhyReg_devAddr>(settings), std::move(asc2p_WritePhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>> asc4p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Serializer_WritePhyReg_port>(settings), std::move(asc3p_WritePhyReg)));
        factory.createObject(this->WritePhyReg,
            "WritePhyReg", 
            std::move(asc4p_WritePhyReg),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputWritePhyReg>>(std::make_unique<esminterface_SD::Deserializer_Output_WritePhyReg>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(WritePhyReg_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface ReadPortFramLoseRate
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_ReadPortFramLoseRate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Serializer_ReadPortFramLoseRate_port>(settings), std::move(asc0up)));
        factory.createObject(this->ReadPortFramLoseRate,
            "ReadPortFramLoseRate", 
            std::move(asc1p_ReadPortFramLoseRate),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadPortFramLoseRate>>(std::make_unique<esminterface_SD::Deserializer_Output_ReadPortFramLoseRate>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ReadPortFramLoseRate_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for EsmInterface EthWildcardCmd
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_EthWildcardCmd(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<esminterface_SD::Serializer_EthWildcardCmd_reqCmd>(settings), std::move(asc0up)));
        factory.createObject(this->EthWildcardCmd,
            "EthWildcardCmd", 
            std::move(asc1p_EthWildcardCmd),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEthWildcardCmd>>(std::make_unique<esminterface_SD::Deserializer_Output_EthWildcardCmd>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EthWildcardCmd_ResolveErrorCode),
            false);
        ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSwitchFwUpdate>> npd_Output_SwitchFwUpdate(nullptr);
        // (de-)serializers and carriers for EsmInterface SwitchFwUpdate
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SwitchFwUpdate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<esminterface_SD::Serializer_SwitchFwUpdate_FwFileName>(settings), std::move(asc0up)));
        factory.createObject(this->SwitchFwUpdate,
            "SwitchFwUpdate", 
            std::move(asc1p_SwitchFwUpdate),
            std::move(npd_Output_SwitchFwUpdate),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SwitchFwUpdate_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwitchFwUpdateState,
            "GetSwitchFwUpdateState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwitchFwUpdateState>>(std::make_unique<esminterface_SD::Deserializer_Output_GetSwitchFwUpdateState>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwitchFwUpdateState_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->GetEsmSwitchFwVersion);
    BaseClass::initComponent(this->GetSwitchEfuseStatus);
    BaseClass::initComponent(this->GetPortLinkStatus);
    BaseClass::initComponent(this->GetPortCurSqiValue);
    BaseClass::initComponent(this->GetPortMinSqiValue);
    BaseClass::initComponent(this->GetPortPolarityStatus);
    BaseClass::initComponent(this->GetPortMode);
    BaseClass::initComponent(this->SetPortMode);
    BaseClass::initComponent(this->GetPortSpeed);
    BaseClass::initComponent(this->SetPortSpeed);
    BaseClass::initComponent(this->GetPortTestMode);
    BaseClass::initComponent(this->SetPortTestMode);
    BaseClass::initComponent(this->GetPortLineStatus);
    BaseClass::initComponent(this->GetPortDropPktNum);
    BaseClass::initComponent(this->EnableTcpdump);
    BaseClass::initComponent(this->DisableTcpDump);
    BaseClass::initComponent(this->EnableSwitchPortMirror);
    BaseClass::initComponent(this->DisableSwitchPortMirror);
    BaseClass::initComponent(this->GetPortMibStatistics);
    BaseClass::initComponent(this->GetSwitchATU);
    BaseClass::initComponent(this->GetMgbe0_0WorkState);
    BaseClass::initComponent(this->ReadSwitchReg);
    BaseClass::initComponent(this->WriteSwitchReg);
    BaseClass::initComponent(this->ReadPhyReg);
    BaseClass::initComponent(this->WritePhyReg);
    BaseClass::initComponent(this->ReadPortFramLoseRate);
    BaseClass::initComponent(this->EthWildcardCmd);
    BaseClass::initComponent(this->SwitchFwUpdate);
    BaseClass::initComponent(this->GetSwitchFwUpdateState);
}

EsmInterfaceProxy::~EsmInterfaceProxy()
{
    BaseClass::deinitComponent(this->GetEsmSwitchFwVersion);
    BaseClass::deinitComponent(this->GetSwitchEfuseStatus);
    BaseClass::deinitComponent(this->GetPortLinkStatus);
    BaseClass::deinitComponent(this->GetPortCurSqiValue);
    BaseClass::deinitComponent(this->GetPortMinSqiValue);
    BaseClass::deinitComponent(this->GetPortPolarityStatus);
    BaseClass::deinitComponent(this->GetPortMode);
    BaseClass::deinitComponent(this->SetPortMode);
    BaseClass::deinitComponent(this->GetPortSpeed);
    BaseClass::deinitComponent(this->SetPortSpeed);
    BaseClass::deinitComponent(this->GetPortTestMode);
    BaseClass::deinitComponent(this->SetPortTestMode);
    BaseClass::deinitComponent(this->GetPortLineStatus);
    BaseClass::deinitComponent(this->GetPortDropPktNum);
    BaseClass::deinitComponent(this->EnableTcpdump);
    BaseClass::deinitComponent(this->DisableTcpDump);
    BaseClass::deinitComponent(this->EnableSwitchPortMirror);
    BaseClass::deinitComponent(this->DisableSwitchPortMirror);
    BaseClass::deinitComponent(this->GetPortMibStatistics);
    BaseClass::deinitComponent(this->GetSwitchATU);
    BaseClass::deinitComponent(this->GetMgbe0_0WorkState);
    BaseClass::deinitComponent(this->ReadSwitchReg);
    BaseClass::deinitComponent(this->WriteSwitchReg);
    BaseClass::deinitComponent(this->ReadPhyReg);
    BaseClass::deinitComponent(this->WritePhyReg);
    BaseClass::deinitComponent(this->ReadPortFramLoseRate);
    BaseClass::deinitComponent(this->EthWildcardCmd);
    BaseClass::deinitComponent(this->SwitchFwUpdate);
    BaseClass::deinitComponent(this->GetSwitchFwUpdateState);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<EsmInterfaceProxy::HandleType>>
EsmInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEsmInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<EsmInterfaceProxy::HandleType>>
EsmInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.wave3.esm.EsmInterface");
}

ara::core::Result<ara::com::FindServiceHandle> EsmInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<EsmInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEsmInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> EsmInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<EsmInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.wave3.esm.EsmInterface");
}

} // namespace proxy
} // namespace esm
} // namespace wave3
} // namespace bosch
} // namespace com
