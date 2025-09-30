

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
 * \\file   secmanagerinterface_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for SecManagerInterface
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/sec_manager/secmanagerinterface_proxy.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_serializer.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_mapping.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace sec_manager 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetSecManagerInterfaceRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance SecManagerInterface_RequiredImplicitServiceInstances
    {
        &(GetSecManagerInterfaceServiceIntfCfg()),
        0U
    };
    return SecManagerInterface_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode InjectKey_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetKeyInjectResult_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetALLKeyInjectResult_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSeed_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SecAccVerify_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetHash_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RsaVerify_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetLifecycle_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSignatureKeyType_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetLifecycle_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetRBChallenge_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode VerifyRBResponse_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetSecureFlag_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSecureFlag_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode InjectOEMKey_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode InjectSWK1K2_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode VerifyBFSignature_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GenerateHash_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetPublicKeyCheckSum_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetKeyStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode ResetRPAKey_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode VerifyOEMResponse_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetTC377Lifecycle_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode SetJtagPflashPassword_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetJtagPflashProtectionStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetHSMStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
SecManagerInterfaceProxy::SecManagerInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSecManagerInterfaceRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = secmanagerinterface_SD::ipcSettings;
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
        // (de-)serializers and carriers for SecManagerInterface InjectKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_InjectKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectKey_key_payload>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>> asc2p_InjectKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectKey_key_id>(settings), std::move(asc1p_InjectKey)));
        factory.createObject(this->InjectKey,
            "InjectKey", 
            std::move(asc2p_InjectKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputInjectKey>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_InjectKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(InjectKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GetKeyInjectResult
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_GetKeyInjectResult_storage_location>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint8_t>> asc2p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_GetKeyInjectResult_key_id>(settings), std::move(asc1p_GetKeyInjectResult)));
        factory.createObject(this->GetKeyInjectResult,
            "GetKeyInjectResult", 
            std::move(asc2p_GetKeyInjectResult),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetKeyInjectResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetKeyInjectResult_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GetALLKeyInjectResult
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetALLKeyInjectResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_GetALLKeyInjectResult_keylist>(settings), std::move(asc0up)));
        factory.createObject(this->GetALLKeyInjectResult,
            "GetALLKeyInjectResult", 
            std::move(asc1p_GetALLKeyInjectResult),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetALLKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetALLKeyInjectResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetALLKeyInjectResult_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GetSeed
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_GetSeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<secmanagerinterface_SD::Serializer_GetSeed_seed_len>(settings), std::move(asc0up)));
        factory.createObject(this->GetSeed,
            "GetSeed", 
            std::move(asc1p_GetSeed),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSeed>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetSeed>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSeed_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface SecAccVerify
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, secaccverifyrequest>> asc1p_SecAccVerify(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, secaccverifyrequest>>(std::make_unique<secmanagerinterface_SD::Serializer_SecAccVerify_sec_acc_req>(settings), std::move(asc0up)));
        factory.createObject(this->SecAccVerify,
            "SecAccVerify", 
            std::move(asc1p_SecAccVerify),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSecAccVerify>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SecAccVerify>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SecAccVerify_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GetHash
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, gethashrequest>> asc1p_GetHash(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, gethashrequest>>(std::make_unique<secmanagerinterface_SD::Serializer_GetHash_hash_req>(settings), std::move(asc0up)));
        factory.createObject(this->GetHash,
            "GetHash", 
            std::move(asc1p_GetHash),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHash>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetHash>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetHash_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface RsaVerify
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, rsaverifyrequest>> asc1p_RsaVerify(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, rsaverifyrequest>>(std::make_unique<secmanagerinterface_SD::Serializer_RsaVerify_rsa_ver_req>(settings), std::move(asc0up)));
        factory.createObject(this->RsaVerify,
            "RsaVerify", 
            std::move(asc1p_RsaVerify),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRsaVerify>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_RsaVerify>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RsaVerify_ResolveErrorCode),
            false);
        factory.createObject(this->GetLifecycle,
            "GetLifecycle",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetLifecycle>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetLifecycle>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetLifecycle_ResolveErrorCode));
        factory.createObject(this->GetSignatureKeyType,
            "GetSignatureKeyType",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSignatureKeyType>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetSignatureKeyType>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSignatureKeyType_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface SetLifecycle
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_SetLifecycle(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_SetLifecycle_set_lifecycle_req>(settings), std::move(asc0up)));
        factory.createObject(this->SetLifecycle,
            "SetLifecycle", 
            std::move(asc1p_SetLifecycle),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetLifecycle>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SetLifecycle>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetLifecycle_ResolveErrorCode),
            false);
        factory.createObject(this->GetRBChallenge,
            "GetRBChallenge",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetRBChallenge>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetRBChallenge>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetRBChallenge_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface VerifyRBResponse
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_VerifyRBResponse(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyRBResponse_rb_response>(settings), std::move(asc0up)));
        factory.createObject(this->VerifyRBResponse,
            "VerifyRBResponse", 
            std::move(asc1p_VerifyRBResponse),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVerifyRBResponse>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_VerifyRBResponse>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(VerifyRBResponse_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface SetSecureFlag
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_SetSecureFlag(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_SetSecureFlag_flag>(settings), std::move(asc0up)));
        factory.createObject(this->SetSecureFlag,
            "SetSecureFlag", 
            std::move(asc1p_SetSecureFlag),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SetSecureFlag>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetSecureFlag_ResolveErrorCode),
            false);
        factory.createObject(this->GetSecureFlag,
            "GetSecureFlag",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetSecureFlag>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSecureFlag_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface InjectOEMKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_InjectOEMKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectOEMKey_key_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, KeyID, vector_uint8_t>> asc2p_InjectOEMKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, KeyID, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectOEMKey_key_id>(settings), std::move(asc1p_InjectOEMKey)));
        factory.createObject(this->InjectOEMKey,
            "InjectOEMKey", 
            std::move(asc2p_InjectOEMKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputInjectOEMKey>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_InjectOEMKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(InjectOEMKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface InjectSWK1K2
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_InjectSWK1K2(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectSWK1K2_swk2>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>> asc2p_InjectSWK1K2(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectSWK1K2_swk1>(settings), std::move(asc1p_InjectSWK1K2)));
        factory.createObject(this->InjectSWK1K2,
            "InjectSWK1K2", 
            std::move(asc2p_InjectSWK1K2),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputInjectSWK1K2>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_InjectSWK1K2>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(InjectSWK1K2_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface VerifyBFSignature
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, rsaalrorithm>> asc1p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyBFSignature_algo>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, rsaalrorithm>> asc2p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyBFSignature_hash>(settings), std::move(asc1p_VerifyBFSignature)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, vector_uint8_t, vector_uint8_t, rsaalrorithm>> asc3p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, vector_uint8_t, vector_uint8_t, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyBFSignature_signature>(settings), std::move(asc2p_VerifyBFSignature)));
        factory.createObject(this->VerifyBFSignature,
            "VerifyBFSignature", 
            std::move(asc3p_VerifyBFSignature),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVerifyBFSignature>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_VerifyBFSignature>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(VerifyBFSignature_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GenerateHash
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, hashalgorithm>> asc1p_GenerateHash(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, hashalgorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_GenerateHash_algo>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, hashalgorithm>> asc2p_GenerateHash(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, hashalgorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_GenerateHash_data>(settings), std::move(asc1p_GenerateHash)));
        factory.createObject(this->GenerateHash,
            "GenerateHash", 
            std::move(asc2p_GenerateHash),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGenerateHash>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GenerateHash>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GenerateHash_ResolveErrorCode),
            false);
        factory.createObject(this->GetPublicKeyCheckSum,
            "GetPublicKeyCheckSum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPublicKeyCheckSum>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetPublicKeyCheckSum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPublicKeyCheckSum_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface GetKeyStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, KeyID>> asc1p_GetKeyStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, KeyID>>(std::make_unique<secmanagerinterface_SD::Serializer_GetKeyStatus_key_id>(settings), std::move(asc0up)));
        factory.createObject(this->GetKeyStatus,
            "GetKeyStatus", 
            std::move(asc1p_GetKeyStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetKeyStatus>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetKeyStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetKeyStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface ResetRPAKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_ResetRPAKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_ResetRPAKey_rpa_key>(settings), std::move(asc0up)));
        factory.createObject(this->ResetRPAKey,
            "ResetRPAKey", 
            std::move(asc1p_ResetRPAKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputResetRPAKey>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_ResetRPAKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ResetRPAKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface VerifyOEMResponse
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, OemSAResponse>> asc1p_VerifyOEMResponse(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, OemSAResponse>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyOEMResponse_oem_response>(settings), std::move(asc0up)));
        factory.createObject(this->VerifyOEMResponse,
            "VerifyOEMResponse", 
            std::move(asc1p_VerifyOEMResponse),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVerifyOEMResponse>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_VerifyOEMResponse>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(VerifyOEMResponse_ResolveErrorCode),
            false);
        factory.createObject(this->GetTC377Lifecycle,
            "GetTC377Lifecycle",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetTC377Lifecycle>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetTC377Lifecycle>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetTC377Lifecycle_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface SetJtagPflashPassword
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, KeyOpCode>> asc1p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Serializer_SetJtagPflashPassword_op_code>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, KeyOpCode>> asc2p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Serializer_SetJtagPflashPassword_pflash_pwd>(settings), std::move(asc1p_SetJtagPflashPassword)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, vector_uint8_t, vector_uint8_t, KeyOpCode>> asc3p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, vector_uint8_t, vector_uint8_t, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Serializer_SetJtagPflashPassword_jtag_pwd>(settings), std::move(asc2p_SetJtagPflashPassword)));
        factory.createObject(this->SetJtagPflashPassword,
            "SetJtagPflashPassword", 
            std::move(asc3p_SetJtagPflashPassword),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetJtagPflashPassword>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SetJtagPflashPassword>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetJtagPflashPassword_ResolveErrorCode),
            false);
        factory.createObject(this->GetJtagPflashProtectionStatus,
            "GetJtagPflashProtectionStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetJtagPflashProtectionStatus>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetJtagPflashProtectionStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetJtagPflashProtectionStatus_ResolveErrorCode));
        factory.createObject(this->GetHSMStatus,
            "GetHSMStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHSMStatus>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetHSMStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetHSMStatus_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = secmanagerinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for SecManagerInterface InjectKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_InjectKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectKey_key_payload>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>> asc2p_InjectKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectKey_key_id>(settings), std::move(asc1p_InjectKey)));
        factory.createObject(this->InjectKey,
            "InjectKey", 
            std::move(asc2p_InjectKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputInjectKey>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_InjectKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(InjectKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GetKeyInjectResult
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_GetKeyInjectResult_storage_location>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint8_t>> asc2p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_GetKeyInjectResult_key_id>(settings), std::move(asc1p_GetKeyInjectResult)));
        factory.createObject(this->GetKeyInjectResult,
            "GetKeyInjectResult", 
            std::move(asc2p_GetKeyInjectResult),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetKeyInjectResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetKeyInjectResult_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GetALLKeyInjectResult
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetALLKeyInjectResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_GetALLKeyInjectResult_keylist>(settings), std::move(asc0up)));
        factory.createObject(this->GetALLKeyInjectResult,
            "GetALLKeyInjectResult", 
            std::move(asc1p_GetALLKeyInjectResult),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetALLKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetALLKeyInjectResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetALLKeyInjectResult_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GetSeed
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_GetSeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<secmanagerinterface_SD::Serializer_GetSeed_seed_len>(settings), std::move(asc0up)));
        factory.createObject(this->GetSeed,
            "GetSeed", 
            std::move(asc1p_GetSeed),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSeed>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetSeed>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSeed_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface SecAccVerify
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, secaccverifyrequest>> asc1p_SecAccVerify(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, secaccverifyrequest>>(std::make_unique<secmanagerinterface_SD::Serializer_SecAccVerify_sec_acc_req>(settings), std::move(asc0up)));
        factory.createObject(this->SecAccVerify,
            "SecAccVerify", 
            std::move(asc1p_SecAccVerify),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSecAccVerify>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SecAccVerify>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SecAccVerify_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GetHash
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, gethashrequest>> asc1p_GetHash(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, gethashrequest>>(std::make_unique<secmanagerinterface_SD::Serializer_GetHash_hash_req>(settings), std::move(asc0up)));
        factory.createObject(this->GetHash,
            "GetHash", 
            std::move(asc1p_GetHash),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHash>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetHash>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetHash_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface RsaVerify
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, rsaverifyrequest>> asc1p_RsaVerify(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, rsaverifyrequest>>(std::make_unique<secmanagerinterface_SD::Serializer_RsaVerify_rsa_ver_req>(settings), std::move(asc0up)));
        factory.createObject(this->RsaVerify,
            "RsaVerify", 
            std::move(asc1p_RsaVerify),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRsaVerify>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_RsaVerify>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RsaVerify_ResolveErrorCode),
            false);
        factory.createObject(this->GetLifecycle,
            "GetLifecycle",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetLifecycle>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetLifecycle>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetLifecycle_ResolveErrorCode));
        factory.createObject(this->GetSignatureKeyType,
            "GetSignatureKeyType",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSignatureKeyType>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetSignatureKeyType>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSignatureKeyType_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface SetLifecycle
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_SetLifecycle(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_SetLifecycle_set_lifecycle_req>(settings), std::move(asc0up)));
        factory.createObject(this->SetLifecycle,
            "SetLifecycle", 
            std::move(asc1p_SetLifecycle),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetLifecycle>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SetLifecycle>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetLifecycle_ResolveErrorCode),
            false);
        factory.createObject(this->GetRBChallenge,
            "GetRBChallenge",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetRBChallenge>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetRBChallenge>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetRBChallenge_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface VerifyRBResponse
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_VerifyRBResponse(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyRBResponse_rb_response>(settings), std::move(asc0up)));
        factory.createObject(this->VerifyRBResponse,
            "VerifyRBResponse", 
            std::move(asc1p_VerifyRBResponse),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVerifyRBResponse>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_VerifyRBResponse>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(VerifyRBResponse_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface SetSecureFlag
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_SetSecureFlag(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_SetSecureFlag_flag>(settings), std::move(asc0up)));
        factory.createObject(this->SetSecureFlag,
            "SetSecureFlag", 
            std::move(asc1p_SetSecureFlag),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SetSecureFlag>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetSecureFlag_ResolveErrorCode),
            false);
        factory.createObject(this->GetSecureFlag,
            "GetSecureFlag",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetSecureFlag>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSecureFlag_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface InjectOEMKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_InjectOEMKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectOEMKey_key_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, KeyID, vector_uint8_t>> asc2p_InjectOEMKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, KeyID, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectOEMKey_key_id>(settings), std::move(asc1p_InjectOEMKey)));
        factory.createObject(this->InjectOEMKey,
            "InjectOEMKey", 
            std::move(asc2p_InjectOEMKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputInjectOEMKey>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_InjectOEMKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(InjectOEMKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface InjectSWK1K2
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_InjectSWK1K2(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectSWK1K2_swk2>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>> asc2p_InjectSWK1K2(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectSWK1K2_swk1>(settings), std::move(asc1p_InjectSWK1K2)));
        factory.createObject(this->InjectSWK1K2,
            "InjectSWK1K2", 
            std::move(asc2p_InjectSWK1K2),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputInjectSWK1K2>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_InjectSWK1K2>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(InjectSWK1K2_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface VerifyBFSignature
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, rsaalrorithm>> asc1p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyBFSignature_algo>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, rsaalrorithm>> asc2p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyBFSignature_hash>(settings), std::move(asc1p_VerifyBFSignature)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, vector_uint8_t, vector_uint8_t, rsaalrorithm>> asc3p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, vector_uint8_t, vector_uint8_t, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyBFSignature_signature>(settings), std::move(asc2p_VerifyBFSignature)));
        factory.createObject(this->VerifyBFSignature,
            "VerifyBFSignature", 
            std::move(asc3p_VerifyBFSignature),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVerifyBFSignature>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_VerifyBFSignature>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(VerifyBFSignature_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GenerateHash
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, hashalgorithm>> asc1p_GenerateHash(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, hashalgorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_GenerateHash_algo>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, hashalgorithm>> asc2p_GenerateHash(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, hashalgorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_GenerateHash_data>(settings), std::move(asc1p_GenerateHash)));
        factory.createObject(this->GenerateHash,
            "GenerateHash", 
            std::move(asc2p_GenerateHash),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGenerateHash>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GenerateHash>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GenerateHash_ResolveErrorCode),
            false);
        factory.createObject(this->GetPublicKeyCheckSum,
            "GetPublicKeyCheckSum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPublicKeyCheckSum>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetPublicKeyCheckSum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPublicKeyCheckSum_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface GetKeyStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, KeyID>> asc1p_GetKeyStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, KeyID>>(std::make_unique<secmanagerinterface_SD::Serializer_GetKeyStatus_key_id>(settings), std::move(asc0up)));
        factory.createObject(this->GetKeyStatus,
            "GetKeyStatus", 
            std::move(asc1p_GetKeyStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetKeyStatus>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetKeyStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetKeyStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface ResetRPAKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_ResetRPAKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_ResetRPAKey_rpa_key>(settings), std::move(asc0up)));
        factory.createObject(this->ResetRPAKey,
            "ResetRPAKey", 
            std::move(asc1p_ResetRPAKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputResetRPAKey>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_ResetRPAKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ResetRPAKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface VerifyOEMResponse
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, OemSAResponse>> asc1p_VerifyOEMResponse(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, OemSAResponse>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyOEMResponse_oem_response>(settings), std::move(asc0up)));
        factory.createObject(this->VerifyOEMResponse,
            "VerifyOEMResponse", 
            std::move(asc1p_VerifyOEMResponse),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVerifyOEMResponse>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_VerifyOEMResponse>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(VerifyOEMResponse_ResolveErrorCode),
            false);
        factory.createObject(this->GetTC377Lifecycle,
            "GetTC377Lifecycle",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetTC377Lifecycle>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetTC377Lifecycle>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetTC377Lifecycle_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface SetJtagPflashPassword
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, KeyOpCode>> asc1p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Serializer_SetJtagPflashPassword_op_code>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, KeyOpCode>> asc2p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Serializer_SetJtagPflashPassword_pflash_pwd>(settings), std::move(asc1p_SetJtagPflashPassword)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, vector_uint8_t, vector_uint8_t, KeyOpCode>> asc3p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, vector_uint8_t, vector_uint8_t, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Serializer_SetJtagPflashPassword_jtag_pwd>(settings), std::move(asc2p_SetJtagPflashPassword)));
        factory.createObject(this->SetJtagPflashPassword,
            "SetJtagPflashPassword", 
            std::move(asc3p_SetJtagPflashPassword),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetJtagPflashPassword>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SetJtagPflashPassword>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetJtagPflashPassword_ResolveErrorCode),
            false);
        factory.createObject(this->GetJtagPflashProtectionStatus,
            "GetJtagPflashProtectionStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetJtagPflashProtectionStatus>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetJtagPflashProtectionStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetJtagPflashProtectionStatus_ResolveErrorCode));
        factory.createObject(this->GetHSMStatus,
            "GetHSMStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHSMStatus>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetHSMStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetHSMStatus_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = secmanagerinterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for SecManagerInterface InjectKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_InjectKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectKey_key_payload>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>> asc2p_InjectKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectKey_key_id>(settings), std::move(asc1p_InjectKey)));
        factory.createObject(this->InjectKey,
            "InjectKey", 
            std::move(asc2p_InjectKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputInjectKey>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_InjectKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(InjectKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GetKeyInjectResult
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_GetKeyInjectResult_storage_location>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint8_t>> asc2p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_GetKeyInjectResult_key_id>(settings), std::move(asc1p_GetKeyInjectResult)));
        factory.createObject(this->GetKeyInjectResult,
            "GetKeyInjectResult", 
            std::move(asc2p_GetKeyInjectResult),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetKeyInjectResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetKeyInjectResult_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GetALLKeyInjectResult
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetALLKeyInjectResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_GetALLKeyInjectResult_keylist>(settings), std::move(asc0up)));
        factory.createObject(this->GetALLKeyInjectResult,
            "GetALLKeyInjectResult", 
            std::move(asc1p_GetALLKeyInjectResult),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetALLKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetALLKeyInjectResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetALLKeyInjectResult_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GetSeed
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_GetSeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::make_unique<secmanagerinterface_SD::Serializer_GetSeed_seed_len>(settings), std::move(asc0up)));
        factory.createObject(this->GetSeed,
            "GetSeed", 
            std::move(asc1p_GetSeed),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSeed>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetSeed>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSeed_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface SecAccVerify
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, secaccverifyrequest>> asc1p_SecAccVerify(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, secaccverifyrequest>>(std::make_unique<secmanagerinterface_SD::Serializer_SecAccVerify_sec_acc_req>(settings), std::move(asc0up)));
        factory.createObject(this->SecAccVerify,
            "SecAccVerify", 
            std::move(asc1p_SecAccVerify),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSecAccVerify>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SecAccVerify>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SecAccVerify_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GetHash
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, gethashrequest>> asc1p_GetHash(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, gethashrequest>>(std::make_unique<secmanagerinterface_SD::Serializer_GetHash_hash_req>(settings), std::move(asc0up)));
        factory.createObject(this->GetHash,
            "GetHash", 
            std::move(asc1p_GetHash),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHash>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetHash>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetHash_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface RsaVerify
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, rsaverifyrequest>> asc1p_RsaVerify(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, rsaverifyrequest>>(std::make_unique<secmanagerinterface_SD::Serializer_RsaVerify_rsa_ver_req>(settings), std::move(asc0up)));
        factory.createObject(this->RsaVerify,
            "RsaVerify", 
            std::move(asc1p_RsaVerify),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRsaVerify>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_RsaVerify>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RsaVerify_ResolveErrorCode),
            false);
        factory.createObject(this->GetLifecycle,
            "GetLifecycle",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetLifecycle>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetLifecycle>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetLifecycle_ResolveErrorCode));
        factory.createObject(this->GetSignatureKeyType,
            "GetSignatureKeyType",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSignatureKeyType>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetSignatureKeyType>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSignatureKeyType_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface SetLifecycle
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_SetLifecycle(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_SetLifecycle_set_lifecycle_req>(settings), std::move(asc0up)));
        factory.createObject(this->SetLifecycle,
            "SetLifecycle", 
            std::move(asc1p_SetLifecycle),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetLifecycle>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SetLifecycle>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetLifecycle_ResolveErrorCode),
            false);
        factory.createObject(this->GetRBChallenge,
            "GetRBChallenge",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetRBChallenge>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetRBChallenge>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetRBChallenge_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface VerifyRBResponse
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_VerifyRBResponse(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyRBResponse_rb_response>(settings), std::move(asc0up)));
        factory.createObject(this->VerifyRBResponse,
            "VerifyRBResponse", 
            std::move(asc1p_VerifyRBResponse),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVerifyRBResponse>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_VerifyRBResponse>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(VerifyRBResponse_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface SetSecureFlag
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_SetSecureFlag(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_SetSecureFlag_flag>(settings), std::move(asc0up)));
        factory.createObject(this->SetSecureFlag,
            "SetSecureFlag", 
            std::move(asc1p_SetSecureFlag),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SetSecureFlag>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetSecureFlag_ResolveErrorCode),
            false);
        factory.createObject(this->GetSecureFlag,
            "GetSecureFlag",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetSecureFlag>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSecureFlag_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface InjectOEMKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_InjectOEMKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectOEMKey_key_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, KeyID, vector_uint8_t>> asc2p_InjectOEMKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, KeyID, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectOEMKey_key_id>(settings), std::move(asc1p_InjectOEMKey)));
        factory.createObject(this->InjectOEMKey,
            "InjectOEMKey", 
            std::move(asc2p_InjectOEMKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputInjectOEMKey>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_InjectOEMKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(InjectOEMKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface InjectSWK1K2
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_InjectSWK1K2(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectSWK1K2_swk2>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>> asc2p_InjectSWK1K2(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_InjectSWK1K2_swk1>(settings), std::move(asc1p_InjectSWK1K2)));
        factory.createObject(this->InjectSWK1K2,
            "InjectSWK1K2", 
            std::move(asc2p_InjectSWK1K2),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputInjectSWK1K2>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_InjectSWK1K2>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(InjectSWK1K2_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface VerifyBFSignature
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, rsaalrorithm>> asc1p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyBFSignature_algo>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, rsaalrorithm>> asc2p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyBFSignature_hash>(settings), std::move(asc1p_VerifyBFSignature)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, vector_uint8_t, vector_uint8_t, rsaalrorithm>> asc3p_VerifyBFSignature(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, vector_uint8_t, vector_uint8_t, rsaalrorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyBFSignature_signature>(settings), std::move(asc2p_VerifyBFSignature)));
        factory.createObject(this->VerifyBFSignature,
            "VerifyBFSignature", 
            std::move(asc3p_VerifyBFSignature),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVerifyBFSignature>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_VerifyBFSignature>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(VerifyBFSignature_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface GenerateHash
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, hashalgorithm>> asc1p_GenerateHash(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, hashalgorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_GenerateHash_algo>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, hashalgorithm>> asc2p_GenerateHash(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, hashalgorithm>>(std::make_unique<secmanagerinterface_SD::Serializer_GenerateHash_data>(settings), std::move(asc1p_GenerateHash)));
        factory.createObject(this->GenerateHash,
            "GenerateHash", 
            std::move(asc2p_GenerateHash),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGenerateHash>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GenerateHash>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GenerateHash_ResolveErrorCode),
            false);
        factory.createObject(this->GetPublicKeyCheckSum,
            "GetPublicKeyCheckSum",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPublicKeyCheckSum>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetPublicKeyCheckSum>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetPublicKeyCheckSum_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface GetKeyStatus
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, KeyID>> asc1p_GetKeyStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, KeyID>>(std::make_unique<secmanagerinterface_SD::Serializer_GetKeyStatus_key_id>(settings), std::move(asc0up)));
        factory.createObject(this->GetKeyStatus,
            "GetKeyStatus", 
            std::move(asc1p_GetKeyStatus),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetKeyStatus>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetKeyStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetKeyStatus_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface ResetRPAKey
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_ResetRPAKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<secmanagerinterface_SD::Serializer_ResetRPAKey_rpa_key>(settings), std::move(asc0up)));
        factory.createObject(this->ResetRPAKey,
            "ResetRPAKey", 
            std::move(asc1p_ResetRPAKey),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputResetRPAKey>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_ResetRPAKey>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ResetRPAKey_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for SecManagerInterface VerifyOEMResponse
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, OemSAResponse>> asc1p_VerifyOEMResponse(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, OemSAResponse>>(std::make_unique<secmanagerinterface_SD::Serializer_VerifyOEMResponse_oem_response>(settings), std::move(asc0up)));
        factory.createObject(this->VerifyOEMResponse,
            "VerifyOEMResponse", 
            std::move(asc1p_VerifyOEMResponse),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVerifyOEMResponse>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_VerifyOEMResponse>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(VerifyOEMResponse_ResolveErrorCode),
            false);
        factory.createObject(this->GetTC377Lifecycle,
            "GetTC377Lifecycle",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetTC377Lifecycle>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetTC377Lifecycle>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetTC377Lifecycle_ResolveErrorCode));
        // (de-)serializers and carriers for SecManagerInterface SetJtagPflashPassword
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, KeyOpCode>> asc1p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Serializer_SetJtagPflashPassword_op_code>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, KeyOpCode>> asc2p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Serializer_SetJtagPflashPassword_pflash_pwd>(settings), std::move(asc1p_SetJtagPflashPassword)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, vector_uint8_t, vector_uint8_t, KeyOpCode>> asc3p_SetJtagPflashPassword(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, vector_uint8_t, vector_uint8_t, KeyOpCode>>(std::make_unique<secmanagerinterface_SD::Serializer_SetJtagPflashPassword_jtag_pwd>(settings), std::move(asc2p_SetJtagPflashPassword)));
        factory.createObject(this->SetJtagPflashPassword,
            "SetJtagPflashPassword", 
            std::move(asc3p_SetJtagPflashPassword),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetJtagPflashPassword>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SetJtagPflashPassword>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SetJtagPflashPassword_ResolveErrorCode),
            false);
        factory.createObject(this->GetJtagPflashProtectionStatus,
            "GetJtagPflashProtectionStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetJtagPflashProtectionStatus>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetJtagPflashProtectionStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetJtagPflashProtectionStatus_ResolveErrorCode));
        factory.createObject(this->GetHSMStatus,
            "GetHSMStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHSMStatus>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetHSMStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetHSMStatus_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->InjectKey);
    BaseClass::initComponent(this->GetKeyInjectResult);
    BaseClass::initComponent(this->GetALLKeyInjectResult);
    BaseClass::initComponent(this->GetSeed);
    BaseClass::initComponent(this->SecAccVerify);
    BaseClass::initComponent(this->GetHash);
    BaseClass::initComponent(this->RsaVerify);
    BaseClass::initComponent(this->GetLifecycle);
    BaseClass::initComponent(this->GetSignatureKeyType);
    BaseClass::initComponent(this->SetLifecycle);
    BaseClass::initComponent(this->GetRBChallenge);
    BaseClass::initComponent(this->VerifyRBResponse);
    BaseClass::initComponent(this->SetSecureFlag);
    BaseClass::initComponent(this->GetSecureFlag);
    BaseClass::initComponent(this->InjectOEMKey);
    BaseClass::initComponent(this->InjectSWK1K2);
    BaseClass::initComponent(this->VerifyBFSignature);
    BaseClass::initComponent(this->GenerateHash);
    BaseClass::initComponent(this->GetPublicKeyCheckSum);
    BaseClass::initComponent(this->GetKeyStatus);
    BaseClass::initComponent(this->ResetRPAKey);
    BaseClass::initComponent(this->VerifyOEMResponse);
    BaseClass::initComponent(this->GetTC377Lifecycle);
    BaseClass::initComponent(this->SetJtagPflashPassword);
    BaseClass::initComponent(this->GetJtagPflashProtectionStatus);
    BaseClass::initComponent(this->GetHSMStatus);
}

SecManagerInterfaceProxy::~SecManagerInterfaceProxy()
{
    BaseClass::deinitComponent(this->InjectKey);
    BaseClass::deinitComponent(this->GetKeyInjectResult);
    BaseClass::deinitComponent(this->GetALLKeyInjectResult);
    BaseClass::deinitComponent(this->GetSeed);
    BaseClass::deinitComponent(this->SecAccVerify);
    BaseClass::deinitComponent(this->GetHash);
    BaseClass::deinitComponent(this->RsaVerify);
    BaseClass::deinitComponent(this->GetLifecycle);
    BaseClass::deinitComponent(this->GetSignatureKeyType);
    BaseClass::deinitComponent(this->SetLifecycle);
    BaseClass::deinitComponent(this->GetRBChallenge);
    BaseClass::deinitComponent(this->VerifyRBResponse);
    BaseClass::deinitComponent(this->SetSecureFlag);
    BaseClass::deinitComponent(this->GetSecureFlag);
    BaseClass::deinitComponent(this->InjectOEMKey);
    BaseClass::deinitComponent(this->InjectSWK1K2);
    BaseClass::deinitComponent(this->VerifyBFSignature);
    BaseClass::deinitComponent(this->GenerateHash);
    BaseClass::deinitComponent(this->GetPublicKeyCheckSum);
    BaseClass::deinitComponent(this->GetKeyStatus);
    BaseClass::deinitComponent(this->ResetRPAKey);
    BaseClass::deinitComponent(this->VerifyOEMResponse);
    BaseClass::deinitComponent(this->GetTC377Lifecycle);
    BaseClass::deinitComponent(this->SetJtagPflashPassword);
    BaseClass::deinitComponent(this->GetJtagPflashProtectionStatus);
    BaseClass::deinitComponent(this->GetHSMStatus);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<SecManagerInterfaceProxy::HandleType>>
SecManagerInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSecManagerInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<SecManagerInterfaceProxy::HandleType>>
SecManagerInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.wave3.sec_manager.SecManagerInterface");
}

ara::core::Result<ara::com::FindServiceHandle> SecManagerInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<SecManagerInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSecManagerInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> SecManagerInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<SecManagerInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.wave3.sec_manager.SecManagerInterface");
}

} // namespace proxy
} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com
