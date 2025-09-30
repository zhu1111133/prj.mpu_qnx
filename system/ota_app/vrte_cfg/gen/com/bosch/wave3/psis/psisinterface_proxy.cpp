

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
 * \\file   psisinterface_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for PsisInterface
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/psis/psisinterface_proxy.h"
#include "com/bosch/wave3/psis/psisinterface_serializer.h"
#include "com/bosch/wave3/psis/psisinterface_mapping.h"
#include "com/bosch/wave3/psis/psisinterface_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace psis 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetPsisInterfaceRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance PsisInterface_RequiredImplicitServiceInstances
    {
        &(GetPsisInterfaceServiceIntfCfg()),
        0U
    };
    return PsisInterface_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode PsisWriteKey_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisReadKey_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisResetKey_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisResetModule_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisResetLevel_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisProgKey_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisOpenFile_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisDeleteFile_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisResetFile_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisFileExists_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisGetFilePosition_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisGetFileSize_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisFileWriteText_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisFileReadText_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisFileWriteBinary_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisFileReadBinary_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode PsisFileSync_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
PsisInterfaceProxy::PsisInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetPsisInterfaceRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = psisinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->KeyUpdateEvent,
          "KeyUpdateEvent",
          ara::com::UniquePtr<::com::serializer::IDeserializer<PsisKeyUpdate>>(std::make_unique<psisinterface_SD::Deserializer_KeyUpdateEvent>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PsisKeyUpdate>>(::com::InstanceId)>(getS2SEventDeserializer_PsisInterface_KeyUpdateEvent));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for PsisInterface PsisWriteKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyWriteReq>> asc1p_PsisWriteKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyWriteReq>>(std::make_unique<psisinterface_SD::Serializer_PsisWriteKey_key_write_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisWriteKey,
            "PsisWriteKey", 
            std::move(asc1p_PsisWriteKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisWriteKey>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisWriteKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisWriteKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisReadKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyReadReq>> asc1p_PsisReadKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyReadReq>>(std::make_unique<psisinterface_SD::Serializer_PsisReadKey_key_read_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisReadKey,
            "PsisReadKey", 
            std::move(asc1p_PsisReadKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisReadKey>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisReadKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisReadKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisResetKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyResetReq>> asc1p_PsisResetKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyResetReq>>(std::make_unique<psisinterface_SD::Serializer_PsisResetKey_key_reset_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisResetKey,
            "PsisResetKey", 
            std::move(asc1p_PsisResetKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisResetKey>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisResetKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisResetKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisResetModule
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_PsisResetModule(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<psisinterface_SD::Serializer_PsisResetModule_module_name>(settings), std::move(asc0up)));
        factory.createObject(this->PsisResetModule,
            "PsisResetModule", 
            std::move(asc1p_PsisResetModule),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisResetModule>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisResetModule>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisResetModule_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisResetLevel
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisResetType>> asc1p_PsisResetLevel(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisResetType>>(std::make_unique<psisinterface_SD::Serializer_PsisResetLevel_reset_type>(settings), std::move(asc0up)));
        factory.createObject(this->PsisResetLevel,
            "PsisResetLevel", 
            std::move(asc1p_PsisResetLevel),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisResetLevel>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisResetLevel>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisResetLevel_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisProgKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyWriteReq>> asc1p_PsisProgKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyWriteReq>>(std::make_unique<psisinterface_SD::Serializer_PsisProgKey_key_prog_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisProgKey,
            "PsisProgKey", 
            std::move(asc1p_PsisProgKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisProgKey>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisProgKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisProgKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisOpenFile
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileOpenReq>> asc1p_PsisOpenFile(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileOpenReq>>(std::make_unique<psisinterface_SD::Serializer_PsisOpenFile_file_open_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisOpenFile,
            "PsisOpenFile", 
            std::move(asc1p_PsisOpenFile),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisOpenFile>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisOpenFile>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisOpenFile_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisDeleteFile
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisDeleteFile(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisDeleteFile_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisDeleteFile,
            "PsisDeleteFile", 
            std::move(asc1p_PsisDeleteFile),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisDeleteFile>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisDeleteFile>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisDeleteFile_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisResetFile
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisResetFile(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisResetFile_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisResetFile,
            "PsisResetFile", 
            std::move(asc1p_PsisResetFile),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisResetFile>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisResetFile>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisResetFile_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileExists
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisFileExists(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileExists_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileExists,
            "PsisFileExists", 
            std::move(asc1p_PsisFileExists),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileExists>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileExists>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileExists_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisGetFilePosition
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisGetFilePosition(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisGetFilePosition_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisGetFilePosition,
            "PsisGetFilePosition", 
            std::move(asc1p_PsisGetFilePosition),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisGetFilePosition>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisGetFilePosition>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisGetFilePosition_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisGetFileSize
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisGetFileSize(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisGetFileSize_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisGetFileSize,
            "PsisGetFileSize", 
            std::move(asc1p_PsisGetFileSize),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisGetFileSize>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisGetFileSize>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisGetFileSize_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileWriteText
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileWriteTextReq>> asc1p_PsisFileWriteText(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileWriteTextReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileWriteText_file_w_txt_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileWriteText,
            "PsisFileWriteText", 
            std::move(asc1p_PsisFileWriteText),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileWriteText>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileWriteText>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileWriteText_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileReadText
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileReadReq>> asc1p_PsisFileReadText(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileReadReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileReadText_file_read_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileReadText,
            "PsisFileReadText", 
            std::move(asc1p_PsisFileReadText),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileReadText>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileReadText>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileReadText_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileWriteBinary
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileWriteBinaryReq>> asc1p_PsisFileWriteBinary(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileWriteBinaryReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileWriteBinary_file_write_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileWriteBinary,
            "PsisFileWriteBinary", 
            std::move(asc1p_PsisFileWriteBinary),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileWriteBinary>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileWriteBinary>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileWriteBinary_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileReadBinary
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileReadReq>> asc1p_PsisFileReadBinary(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileReadReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileReadBinary_file_read_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileReadBinary,
            "PsisFileReadBinary", 
            std::move(asc1p_PsisFileReadBinary),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileReadBinary>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileReadBinary>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileReadBinary_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileSync
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisFileSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileSync_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileSync,
            "PsisFileSync", 
            std::move(asc1p_PsisFileSync),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileSync>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileSync>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileSync_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = psisinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->KeyUpdateEvent,
          "KeyUpdateEvent",
          ara::com::UniquePtr<::com::serializer::IDeserializer<PsisKeyUpdate>>(std::make_unique<psisinterface_SD::Deserializer_KeyUpdateEvent>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PsisKeyUpdate>>(::com::InstanceId)>(getS2SEventDeserializer_PsisInterface_KeyUpdateEvent));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for PsisInterface PsisWriteKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyWriteReq>> asc1p_PsisWriteKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyWriteReq>>(std::make_unique<psisinterface_SD::Serializer_PsisWriteKey_key_write_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisWriteKey,
            "PsisWriteKey", 
            std::move(asc1p_PsisWriteKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisWriteKey>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisWriteKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisWriteKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisReadKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyReadReq>> asc1p_PsisReadKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyReadReq>>(std::make_unique<psisinterface_SD::Serializer_PsisReadKey_key_read_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisReadKey,
            "PsisReadKey", 
            std::move(asc1p_PsisReadKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisReadKey>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisReadKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisReadKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisResetKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyResetReq>> asc1p_PsisResetKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyResetReq>>(std::make_unique<psisinterface_SD::Serializer_PsisResetKey_key_reset_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisResetKey,
            "PsisResetKey", 
            std::move(asc1p_PsisResetKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisResetKey>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisResetKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisResetKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisResetModule
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_PsisResetModule(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<psisinterface_SD::Serializer_PsisResetModule_module_name>(settings), std::move(asc0up)));
        factory.createObject(this->PsisResetModule,
            "PsisResetModule", 
            std::move(asc1p_PsisResetModule),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisResetModule>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisResetModule>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisResetModule_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisResetLevel
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisResetType>> asc1p_PsisResetLevel(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisResetType>>(std::make_unique<psisinterface_SD::Serializer_PsisResetLevel_reset_type>(settings), std::move(asc0up)));
        factory.createObject(this->PsisResetLevel,
            "PsisResetLevel", 
            std::move(asc1p_PsisResetLevel),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisResetLevel>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisResetLevel>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisResetLevel_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisProgKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyWriteReq>> asc1p_PsisProgKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyWriteReq>>(std::make_unique<psisinterface_SD::Serializer_PsisProgKey_key_prog_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisProgKey,
            "PsisProgKey", 
            std::move(asc1p_PsisProgKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisProgKey>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisProgKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisProgKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisOpenFile
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileOpenReq>> asc1p_PsisOpenFile(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileOpenReq>>(std::make_unique<psisinterface_SD::Serializer_PsisOpenFile_file_open_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisOpenFile,
            "PsisOpenFile", 
            std::move(asc1p_PsisOpenFile),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisOpenFile>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisOpenFile>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisOpenFile_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisDeleteFile
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisDeleteFile(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisDeleteFile_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisDeleteFile,
            "PsisDeleteFile", 
            std::move(asc1p_PsisDeleteFile),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisDeleteFile>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisDeleteFile>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisDeleteFile_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisResetFile
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisResetFile(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisResetFile_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisResetFile,
            "PsisResetFile", 
            std::move(asc1p_PsisResetFile),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisResetFile>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisResetFile>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisResetFile_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileExists
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisFileExists(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileExists_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileExists,
            "PsisFileExists", 
            std::move(asc1p_PsisFileExists),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileExists>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileExists>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileExists_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisGetFilePosition
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisGetFilePosition(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisGetFilePosition_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisGetFilePosition,
            "PsisGetFilePosition", 
            std::move(asc1p_PsisGetFilePosition),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisGetFilePosition>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisGetFilePosition>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisGetFilePosition_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisGetFileSize
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisGetFileSize(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisGetFileSize_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisGetFileSize,
            "PsisGetFileSize", 
            std::move(asc1p_PsisGetFileSize),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisGetFileSize>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisGetFileSize>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisGetFileSize_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileWriteText
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileWriteTextReq>> asc1p_PsisFileWriteText(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileWriteTextReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileWriteText_file_w_txt_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileWriteText,
            "PsisFileWriteText", 
            std::move(asc1p_PsisFileWriteText),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileWriteText>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileWriteText>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileWriteText_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileReadText
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileReadReq>> asc1p_PsisFileReadText(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileReadReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileReadText_file_read_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileReadText,
            "PsisFileReadText", 
            std::move(asc1p_PsisFileReadText),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileReadText>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileReadText>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileReadText_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileWriteBinary
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileWriteBinaryReq>> asc1p_PsisFileWriteBinary(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileWriteBinaryReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileWriteBinary_file_write_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileWriteBinary,
            "PsisFileWriteBinary", 
            std::move(asc1p_PsisFileWriteBinary),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileWriteBinary>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileWriteBinary>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileWriteBinary_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileReadBinary
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileReadReq>> asc1p_PsisFileReadBinary(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileReadReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileReadBinary_file_read_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileReadBinary,
            "PsisFileReadBinary", 
            std::move(asc1p_PsisFileReadBinary),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileReadBinary>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileReadBinary>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileReadBinary_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileSync
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisFileSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileSync_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileSync,
            "PsisFileSync", 
            std::move(asc1p_PsisFileSync),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileSync>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileSync>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileSync_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = psisinterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->KeyUpdateEvent,
          "KeyUpdateEvent",
          ara::com::UniquePtr<::com::serializer::IDeserializer<PsisKeyUpdate>>(std::make_unique<psisinterface_SD::Deserializer_KeyUpdateEvent>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PsisKeyUpdate>>(::com::InstanceId)>(getS2SEventDeserializer_PsisInterface_KeyUpdateEvent));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for PsisInterface PsisWriteKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyWriteReq>> asc1p_PsisWriteKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyWriteReq>>(std::make_unique<psisinterface_SD::Serializer_PsisWriteKey_key_write_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisWriteKey,
            "PsisWriteKey", 
            std::move(asc1p_PsisWriteKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisWriteKey>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisWriteKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisWriteKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisReadKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyReadReq>> asc1p_PsisReadKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyReadReq>>(std::make_unique<psisinterface_SD::Serializer_PsisReadKey_key_read_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisReadKey,
            "PsisReadKey", 
            std::move(asc1p_PsisReadKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisReadKey>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisReadKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisReadKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisResetKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyResetReq>> asc1p_PsisResetKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyResetReq>>(std::make_unique<psisinterface_SD::Serializer_PsisResetKey_key_reset_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisResetKey,
            "PsisResetKey", 
            std::move(asc1p_PsisResetKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisResetKey>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisResetKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisResetKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisResetModule
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_PsisResetModule(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<psisinterface_SD::Serializer_PsisResetModule_module_name>(settings), std::move(asc0up)));
        factory.createObject(this->PsisResetModule,
            "PsisResetModule", 
            std::move(asc1p_PsisResetModule),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisResetModule>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisResetModule>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisResetModule_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisResetLevel
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisResetType>> asc1p_PsisResetLevel(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisResetType>>(std::make_unique<psisinterface_SD::Serializer_PsisResetLevel_reset_type>(settings), std::move(asc0up)));
        factory.createObject(this->PsisResetLevel,
            "PsisResetLevel", 
            std::move(asc1p_PsisResetLevel),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisResetLevel>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisResetLevel>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisResetLevel_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisProgKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyWriteReq>> asc1p_PsisProgKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisKeyWriteReq>>(std::make_unique<psisinterface_SD::Serializer_PsisProgKey_key_prog_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisProgKey,
            "PsisProgKey", 
            std::move(asc1p_PsisProgKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisProgKey>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisProgKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisProgKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisOpenFile
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileOpenReq>> asc1p_PsisOpenFile(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileOpenReq>>(std::make_unique<psisinterface_SD::Serializer_PsisOpenFile_file_open_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisOpenFile,
            "PsisOpenFile", 
            std::move(asc1p_PsisOpenFile),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisOpenFile>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisOpenFile>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisOpenFile_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisDeleteFile
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisDeleteFile(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisDeleteFile_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisDeleteFile,
            "PsisDeleteFile", 
            std::move(asc1p_PsisDeleteFile),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisDeleteFile>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisDeleteFile>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisDeleteFile_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisResetFile
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisResetFile(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisResetFile_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisResetFile,
            "PsisResetFile", 
            std::move(asc1p_PsisResetFile),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisResetFile>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisResetFile>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisResetFile_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileExists
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisFileExists(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileExists_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileExists,
            "PsisFileExists", 
            std::move(asc1p_PsisFileExists),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileExists>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileExists>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileExists_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisGetFilePosition
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisGetFilePosition(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisGetFilePosition_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisGetFilePosition,
            "PsisGetFilePosition", 
            std::move(asc1p_PsisGetFilePosition),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisGetFilePosition>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisGetFilePosition>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisGetFilePosition_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisGetFileSize
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisGetFileSize(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisGetFileSize_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisGetFileSize,
            "PsisGetFileSize", 
            std::move(asc1p_PsisGetFileSize),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisGetFileSize>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisGetFileSize>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisGetFileSize_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileWriteText
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileWriteTextReq>> asc1p_PsisFileWriteText(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileWriteTextReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileWriteText_file_w_txt_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileWriteText,
            "PsisFileWriteText", 
            std::move(asc1p_PsisFileWriteText),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileWriteText>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileWriteText>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileWriteText_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileReadText
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileReadReq>> asc1p_PsisFileReadText(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileReadReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileReadText_file_read_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileReadText,
            "PsisFileReadText", 
            std::move(asc1p_PsisFileReadText),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileReadText>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileReadText>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileReadText_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileWriteBinary
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileWriteBinaryReq>> asc1p_PsisFileWriteBinary(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileWriteBinaryReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileWriteBinary_file_write_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileWriteBinary,
            "PsisFileWriteBinary", 
            std::move(asc1p_PsisFileWriteBinary),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileWriteBinary>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileWriteBinary>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileWriteBinary_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileReadBinary
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileReadReq>> asc1p_PsisFileReadBinary(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileReadReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileReadBinary_file_read_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileReadBinary,
            "PsisFileReadBinary", 
            std::move(asc1p_PsisFileReadBinary),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileReadBinary>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileReadBinary>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileReadBinary_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PsisInterface PsisFileSync
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>> asc1p_PsisFileSync(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Serializer_PsisFileSync_common_req>(settings), std::move(asc0up)));
        factory.createObject(this->PsisFileSync,
            "PsisFileSync", 
            std::move(asc1p_PsisFileSync),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputPsisFileSync>>(std::make_unique<psisinterface_SD::Deserializer_Output_PsisFileSync>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(PsisFileSync_ResolveErrorCode),
            false);
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->KeyUpdateEvent);
    BaseClass::initComponent(this->PsisWriteKey);
    BaseClass::initComponent(this->PsisReadKey);
    BaseClass::initComponent(this->PsisResetKey);
    BaseClass::initComponent(this->PsisResetModule);
    BaseClass::initComponent(this->PsisResetLevel);
    BaseClass::initComponent(this->PsisProgKey);
    BaseClass::initComponent(this->PsisOpenFile);
    BaseClass::initComponent(this->PsisDeleteFile);
    BaseClass::initComponent(this->PsisResetFile);
    BaseClass::initComponent(this->PsisFileExists);
    BaseClass::initComponent(this->PsisGetFilePosition);
    BaseClass::initComponent(this->PsisGetFileSize);
    BaseClass::initComponent(this->PsisFileWriteText);
    BaseClass::initComponent(this->PsisFileReadText);
    BaseClass::initComponent(this->PsisFileWriteBinary);
    BaseClass::initComponent(this->PsisFileReadBinary);
    BaseClass::initComponent(this->PsisFileSync);
}

PsisInterfaceProxy::~PsisInterfaceProxy()
{
    BaseClass::deinitComponent(this->KeyUpdateEvent);
    BaseClass::deinitComponent(this->PsisWriteKey);
    BaseClass::deinitComponent(this->PsisReadKey);
    BaseClass::deinitComponent(this->PsisResetKey);
    BaseClass::deinitComponent(this->PsisResetModule);
    BaseClass::deinitComponent(this->PsisResetLevel);
    BaseClass::deinitComponent(this->PsisProgKey);
    BaseClass::deinitComponent(this->PsisOpenFile);
    BaseClass::deinitComponent(this->PsisDeleteFile);
    BaseClass::deinitComponent(this->PsisResetFile);
    BaseClass::deinitComponent(this->PsisFileExists);
    BaseClass::deinitComponent(this->PsisGetFilePosition);
    BaseClass::deinitComponent(this->PsisGetFileSize);
    BaseClass::deinitComponent(this->PsisFileWriteText);
    BaseClass::deinitComponent(this->PsisFileReadText);
    BaseClass::deinitComponent(this->PsisFileWriteBinary);
    BaseClass::deinitComponent(this->PsisFileReadBinary);
    BaseClass::deinitComponent(this->PsisFileSync);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<PsisInterfaceProxy::HandleType>>
PsisInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetPsisInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<PsisInterfaceProxy::HandleType>>
PsisInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.wave3.psis.PsisInterface");
}

ara::core::Result<ara::com::FindServiceHandle> PsisInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<PsisInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetPsisInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> PsisInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<PsisInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.wave3.psis.PsisInterface");
}

} // namespace proxy
} // namespace psis
} // namespace wave3
} // namespace bosch
} // namespace com
