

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
 * \\file   sysinfointerface_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for SysInfoInterface
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/sysinfo/sysinfointerface_proxy.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_serializer.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_mapping.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace sysinfo 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetSysInfoInterfaceRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance SysInfoInterface_RequiredImplicitServiceInstances
    {
        &(GetSysInfoInterfaceServiceIntfCfg()),
        0U
    };
    return SysInfoInterface_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode GetSysInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSparePartNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetSparePartNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSoftwarePartNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetSoftwarePartNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetEcuSerialNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetEcuSerialNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetVinDataIdentifier_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetVinDataIdentifier_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetProductPartNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetProductPartNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetProductSerialNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetProductSerialNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetHardwareNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetHardwareNumber_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetByDID_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetByDID_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetUpdateInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
SysInfoInterfaceProxy::SysInfoInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSysInfoInterfaceRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = sysinfointerface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->SysInfoEvent,
          "SysInfoEvent",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SysInfo>>(std::make_unique<sysinfointerface_SD::Deserializer_SysInfoEvent>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SysInfo>>(::com::InstanceId)>(getS2SEventDeserializer_SysInfoInterface_SysInfoEvent));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->GetSysInfo,
            "GetSysInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSysInfo>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetSysInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSysInfo_ResolveErrorCode));
        factory.createObject(this->GetSparePartNumber,
            "GetSparePartNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetSparePartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSparePartNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetSparePartNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetSparePartNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetSparePartNumber_sparePartNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetSparePartNumber,
            "SetSparePartNumber", 
            std::move(asc1p_SetSparePartNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetSparePartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetSparePartNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetSoftwarePartNumber,
            "GetSoftwarePartNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetSoftwarePartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSoftwarePartNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetSoftwarePartNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetSoftwarePartNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetSoftwarePartNumber_softwarePartNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetSoftwarePartNumber,
            "SetSoftwarePartNumber", 
            std::move(asc1p_SetSoftwarePartNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetSoftwarePartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetSoftwarePartNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetEcuSerialNumber,
            "GetEcuSerialNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetEcuSerialNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetEcuSerialNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetEcuSerialNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetEcuSerialNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetEcuSerialNumber_ecuSerialNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetEcuSerialNumber,
            "SetEcuSerialNumber", 
            std::move(asc1p_SetEcuSerialNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetEcuSerialNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetEcuSerialNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetVinDataIdentifier,
            "GetVinDataIdentifier",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetVinDataIdentifier>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetVinDataIdentifier_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetVinDataIdentifier
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetVinDataIdentifier(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetVinDataIdentifier_vinDataIdentifier>(settings), std::move(asc0up)));
        factory.createObject(this->SetVinDataIdentifier,
            "SetVinDataIdentifier", 
            std::move(asc1p_SetVinDataIdentifier),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetVinDataIdentifier>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetVinDataIdentifier_ResolveErrorCode),
            false);
        factory.createObject(this->GetProductPartNumber,
            "GetProductPartNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetProductPartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetProductPartNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetProductPartNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetProductPartNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetProductPartNumber_productPartNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetProductPartNumber,
            "SetProductPartNumber", 
            std::move(asc1p_SetProductPartNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetProductPartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetProductPartNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetProductSerialNumber,
            "GetProductSerialNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetProductSerialNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetProductSerialNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetProductSerialNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetProductSerialNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetProductSerialNumber_productSerialNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetProductSerialNumber,
            "SetProductSerialNumber", 
            std::move(asc1p_SetProductSerialNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetProductSerialNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetProductSerialNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetHardwareNumber,
            "GetHardwareNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetHardwareNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetHardwareNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetHardwareNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetHardwareNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetHardwareNumber_hardwareNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetHardwareNumber,
            "SetHardwareNumber", 
            std::move(asc1p_SetHardwareNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetHardwareNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetHardwareNumber_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SysInfoInterface GetByDID
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_GetByDID(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_GetByDID_DID>(settings), std::move(asc0up)));
        factory.createObject(this->GetByDID,
            "GetByDID", 
            std::move(asc1p_GetByDID),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetByDID>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetByDID>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetByDID_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SysInfoInterface SetByDID
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UNION_Type>> asc1p_SetByDID(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UNION_Type>>(std::make_unique<sysinfointerface_SD::Serializer_SetByDID_dataUnion>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, UNION_Type>> asc2p_SetByDID(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, UNION_Type>>(std::make_unique<sysinfointerface_SD::Serializer_SetByDID_DID>(settings), std::move(asc1p_SetByDID)));
        factory.createObject(this->SetByDID,
            "SetByDID", 
            std::move(asc2p_SetByDID),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetByDID>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetByDID>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetByDID_ResolveErrorCode),
            false);
        factory.createObject(this->GetUpdateInfo,
            "GetUpdateInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetUpdateInfo>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetUpdateInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetUpdateInfo_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = sysinfointerface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->SysInfoEvent,
          "SysInfoEvent",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SysInfo>>(std::make_unique<sysinfointerface_SD::Deserializer_SysInfoEvent>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SysInfo>>(::com::InstanceId)>(getS2SEventDeserializer_SysInfoInterface_SysInfoEvent));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->GetSysInfo,
            "GetSysInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSysInfo>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetSysInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSysInfo_ResolveErrorCode));
        factory.createObject(this->GetSparePartNumber,
            "GetSparePartNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetSparePartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSparePartNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetSparePartNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetSparePartNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetSparePartNumber_sparePartNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetSparePartNumber,
            "SetSparePartNumber", 
            std::move(asc1p_SetSparePartNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetSparePartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetSparePartNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetSoftwarePartNumber,
            "GetSoftwarePartNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetSoftwarePartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSoftwarePartNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetSoftwarePartNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetSoftwarePartNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetSoftwarePartNumber_softwarePartNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetSoftwarePartNumber,
            "SetSoftwarePartNumber", 
            std::move(asc1p_SetSoftwarePartNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetSoftwarePartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetSoftwarePartNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetEcuSerialNumber,
            "GetEcuSerialNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetEcuSerialNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetEcuSerialNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetEcuSerialNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetEcuSerialNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetEcuSerialNumber_ecuSerialNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetEcuSerialNumber,
            "SetEcuSerialNumber", 
            std::move(asc1p_SetEcuSerialNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetEcuSerialNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetEcuSerialNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetVinDataIdentifier,
            "GetVinDataIdentifier",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetVinDataIdentifier>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetVinDataIdentifier_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetVinDataIdentifier
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetVinDataIdentifier(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetVinDataIdentifier_vinDataIdentifier>(settings), std::move(asc0up)));
        factory.createObject(this->SetVinDataIdentifier,
            "SetVinDataIdentifier", 
            std::move(asc1p_SetVinDataIdentifier),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetVinDataIdentifier>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetVinDataIdentifier_ResolveErrorCode),
            false);
        factory.createObject(this->GetProductPartNumber,
            "GetProductPartNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetProductPartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetProductPartNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetProductPartNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetProductPartNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetProductPartNumber_productPartNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetProductPartNumber,
            "SetProductPartNumber", 
            std::move(asc1p_SetProductPartNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetProductPartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetProductPartNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetProductSerialNumber,
            "GetProductSerialNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetProductSerialNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetProductSerialNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetProductSerialNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetProductSerialNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetProductSerialNumber_productSerialNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetProductSerialNumber,
            "SetProductSerialNumber", 
            std::move(asc1p_SetProductSerialNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetProductSerialNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetProductSerialNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetHardwareNumber,
            "GetHardwareNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetHardwareNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetHardwareNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetHardwareNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetHardwareNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetHardwareNumber_hardwareNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetHardwareNumber,
            "SetHardwareNumber", 
            std::move(asc1p_SetHardwareNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetHardwareNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetHardwareNumber_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SysInfoInterface GetByDID
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_GetByDID(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_GetByDID_DID>(settings), std::move(asc0up)));
        factory.createObject(this->GetByDID,
            "GetByDID", 
            std::move(asc1p_GetByDID),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetByDID>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetByDID>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetByDID_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SysInfoInterface SetByDID
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UNION_Type>> asc1p_SetByDID(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UNION_Type>>(std::make_unique<sysinfointerface_SD::Serializer_SetByDID_dataUnion>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, UNION_Type>> asc2p_SetByDID(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, UNION_Type>>(std::make_unique<sysinfointerface_SD::Serializer_SetByDID_DID>(settings), std::move(asc1p_SetByDID)));
        factory.createObject(this->SetByDID,
            "SetByDID", 
            std::move(asc2p_SetByDID),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetByDID>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetByDID>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetByDID_ResolveErrorCode),
            false);
        factory.createObject(this->GetUpdateInfo,
            "GetUpdateInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetUpdateInfo>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetUpdateInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetUpdateInfo_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = sysinfointerface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->SysInfoEvent,
          "SysInfoEvent",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SysInfo>>(std::make_unique<sysinfointerface_SD::Deserializer_SysInfoEvent>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SysInfo>>(::com::InstanceId)>(getS2SEventDeserializer_SysInfoInterface_SysInfoEvent));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->GetSysInfo,
            "GetSysInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSysInfo>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetSysInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSysInfo_ResolveErrorCode));
        factory.createObject(this->GetSparePartNumber,
            "GetSparePartNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetSparePartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSparePartNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetSparePartNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetSparePartNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetSparePartNumber_sparePartNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetSparePartNumber,
            "SetSparePartNumber", 
            std::move(asc1p_SetSparePartNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetSparePartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetSparePartNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetSoftwarePartNumber,
            "GetSoftwarePartNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetSoftwarePartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSoftwarePartNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetSoftwarePartNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetSoftwarePartNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetSoftwarePartNumber_softwarePartNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetSoftwarePartNumber,
            "SetSoftwarePartNumber", 
            std::move(asc1p_SetSoftwarePartNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetSoftwarePartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetSoftwarePartNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetEcuSerialNumber,
            "GetEcuSerialNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetEcuSerialNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetEcuSerialNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetEcuSerialNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetEcuSerialNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetEcuSerialNumber_ecuSerialNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetEcuSerialNumber,
            "SetEcuSerialNumber", 
            std::move(asc1p_SetEcuSerialNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetEcuSerialNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetEcuSerialNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetVinDataIdentifier,
            "GetVinDataIdentifier",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetVinDataIdentifier>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetVinDataIdentifier_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetVinDataIdentifier
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetVinDataIdentifier(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetVinDataIdentifier_vinDataIdentifier>(settings), std::move(asc0up)));
        factory.createObject(this->SetVinDataIdentifier,
            "SetVinDataIdentifier", 
            std::move(asc1p_SetVinDataIdentifier),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetVinDataIdentifier>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetVinDataIdentifier_ResolveErrorCode),
            false);
        factory.createObject(this->GetProductPartNumber,
            "GetProductPartNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetProductPartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetProductPartNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetProductPartNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetProductPartNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetProductPartNumber_productPartNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetProductPartNumber,
            "SetProductPartNumber", 
            std::move(asc1p_SetProductPartNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetProductPartNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetProductPartNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetProductSerialNumber,
            "GetProductSerialNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetProductSerialNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetProductSerialNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetProductSerialNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetProductSerialNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetProductSerialNumber_productSerialNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetProductSerialNumber,
            "SetProductSerialNumber", 
            std::move(asc1p_SetProductSerialNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetProductSerialNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetProductSerialNumber_ResolveErrorCode),
            false);
        factory.createObject(this->GetHardwareNumber,
            "GetHardwareNumber",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetHardwareNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetHardwareNumber_ResolveErrorCode));
        // (de-)serializers and carriers for SysInfoInterface SetHardwareNumber
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetHardwareNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_SetHardwareNumber_hardwareNumber>(settings), std::move(asc0up)));
        factory.createObject(this->SetHardwareNumber,
            "SetHardwareNumber", 
            std::move(asc1p_SetHardwareNumber),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetHardwareNumber>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetHardwareNumber_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SysInfoInterface GetByDID
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_GetByDID(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Serializer_GetByDID_DID>(settings), std::move(asc0up)));
        factory.createObject(this->GetByDID,
            "GetByDID", 
            std::move(asc1p_GetByDID),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetByDID>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetByDID>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetByDID_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SysInfoInterface SetByDID
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, UNION_Type>> asc1p_SetByDID(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, UNION_Type>>(std::make_unique<sysinfointerface_SD::Serializer_SetByDID_dataUnion>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, UNION_Type>> asc2p_SetByDID(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, UNION_Type>>(std::make_unique<sysinfointerface_SD::Serializer_SetByDID_DID>(settings), std::move(asc1p_SetByDID)));
        factory.createObject(this->SetByDID,
            "SetByDID", 
            std::move(asc2p_SetByDID),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetByDID>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetByDID>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetByDID_ResolveErrorCode),
            false);
        factory.createObject(this->GetUpdateInfo,
            "GetUpdateInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetUpdateInfo>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetUpdateInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetUpdateInfo_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->SysInfoEvent);
    BaseClass::initComponent(this->GetSysInfo);
    BaseClass::initComponent(this->GetSparePartNumber);
    BaseClass::initComponent(this->SetSparePartNumber);
    BaseClass::initComponent(this->GetSoftwarePartNumber);
    BaseClass::initComponent(this->SetSoftwarePartNumber);
    BaseClass::initComponent(this->GetEcuSerialNumber);
    BaseClass::initComponent(this->SetEcuSerialNumber);
    BaseClass::initComponent(this->GetVinDataIdentifier);
    BaseClass::initComponent(this->SetVinDataIdentifier);
    BaseClass::initComponent(this->GetProductPartNumber);
    BaseClass::initComponent(this->SetProductPartNumber);
    BaseClass::initComponent(this->GetProductSerialNumber);
    BaseClass::initComponent(this->SetProductSerialNumber);
    BaseClass::initComponent(this->GetHardwareNumber);
    BaseClass::initComponent(this->SetHardwareNumber);
    BaseClass::initComponent(this->GetByDID);
    BaseClass::initComponent(this->SetByDID);
    BaseClass::initComponent(this->GetUpdateInfo);
}

SysInfoInterfaceProxy::~SysInfoInterfaceProxy()
{
    BaseClass::deinitComponent(this->SysInfoEvent);
    BaseClass::deinitComponent(this->GetSysInfo);
    BaseClass::deinitComponent(this->GetSparePartNumber);
    BaseClass::deinitComponent(this->SetSparePartNumber);
    BaseClass::deinitComponent(this->GetSoftwarePartNumber);
    BaseClass::deinitComponent(this->SetSoftwarePartNumber);
    BaseClass::deinitComponent(this->GetEcuSerialNumber);
    BaseClass::deinitComponent(this->SetEcuSerialNumber);
    BaseClass::deinitComponent(this->GetVinDataIdentifier);
    BaseClass::deinitComponent(this->SetVinDataIdentifier);
    BaseClass::deinitComponent(this->GetProductPartNumber);
    BaseClass::deinitComponent(this->SetProductPartNumber);
    BaseClass::deinitComponent(this->GetProductSerialNumber);
    BaseClass::deinitComponent(this->SetProductSerialNumber);
    BaseClass::deinitComponent(this->GetHardwareNumber);
    BaseClass::deinitComponent(this->SetHardwareNumber);
    BaseClass::deinitComponent(this->GetByDID);
    BaseClass::deinitComponent(this->SetByDID);
    BaseClass::deinitComponent(this->GetUpdateInfo);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<SysInfoInterfaceProxy::HandleType>>
SysInfoInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSysInfoInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<SysInfoInterfaceProxy::HandleType>>
SysInfoInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.wave3.sysinfo.SysInfoInterface");
}

ara::core::Result<ara::com::FindServiceHandle> SysInfoInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<SysInfoInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSysInfoInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> SysInfoInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<SysInfoInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.wave3.sysinfo.SysInfoInterface");
}

} // namespace proxy
} // namespace sysinfo
} // namespace wave3
} // namespace bosch
} // namespace com
