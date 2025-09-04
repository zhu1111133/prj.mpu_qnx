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
 * \\file   secmanagerinterface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for SecManagerInterface
 *
 */
#include "com/bosch/wave3/sec_manager/secmanagerinterface_factory.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_skeleton.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_mapping.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_serializer.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_e2econfig.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_s2smapping.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
using Logger = ::com::utils::Logger;

namespace bosch 
{
using Logger = ::com::utils::Logger;

namespace wave3 
{
using Logger = ::com::utils::Logger;

namespace sec_manager 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

SecManagerInterfaceSkeleton::SecManagerInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

SecManagerInterfaceSkeleton::SecManagerInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    SecManagerInterfaceInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

SecManagerInterfaceSkeleton::SecManagerInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void SecManagerInterfaceSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (SecManagerInterfaceCfg.getIpcProvidedServiceInstance() == nullptr)
    {
       Logger::GetInstance().LogError()
            << "Failed to get configuration when initializing skeleton with instance ID "
            << static_cast<uint32_t>(instanceIdContainer_[0])
            << ".";
        ara::com::ComErrorDomain ComErr;
        ComErr.ThrowAsException(ara::com::ComErrc::kNetworkBindingFailure);
    }
    // Check processing mode and check if skeleton has e2e methods
    if (methodQueue_.getMethodMode() == ara::com::MethodCallProcessingMode::kEvent)
    {
        std::string processName = ::pipc::sd::Runtime::GetInstance().getProcessId();
        if (!processName.empty() && processName.front() == '/')
        {
            processName = processName.substr(1U);
        }
        for (auto itr = instanceIdContainer_.begin(); itr != instanceIdContainer_.end(); ++itr)
        {
            if (SecManagerInterfaceE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
            {
                ara::com::ComErrorDomain ComErr;
                ComErr.ThrowAsException(ara::com::ComErrc::kWrongMethodCallProcessingMode);
            }
        }
    }

    // Set the method queue's E2E error handler
    methodQueue_.setE2EErrorHandler([this](auto... params){E2EErrorHandler(params...);});

    // Initialize argument deserializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
    // (de-)serializers and carriers for SecManagerInterface InjectKey
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_InjectKey_key_id(std::make_unique<secmanagerinterface_SD::Deserializer_InjectKey_key_id>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_InjectKey_key_payload(std::make_unique<secmanagerinterface_SD::Deserializer_InjectKey_key_payload>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_InjectKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_InjectKey_key_payload), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>> adc2p_InjectKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>>(std::move(dp_InjectKey_key_id), std::move( adc1p_InjectKey)));
    // (de-)serializers and carriers for SecManagerInterface GetKeyInjectResult
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_GetKeyInjectResult_key_id(std::make_unique<secmanagerinterface_SD::Deserializer_GetKeyInjectResult_key_id>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_GetKeyInjectResult_storage_location(std::make_unique<secmanagerinterface_SD::Deserializer_GetKeyInjectResult_storage_location>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::move(dp_GetKeyInjectResult_storage_location), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint8_t>> adc2p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint8_t>>(std::move(dp_GetKeyInjectResult_key_id), std::move( adc1p_GetKeyInjectResult)));
    // (de-)serializers and carriers for SecManagerInterface GetALLKeyInjectResult
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_GetALLKeyInjectResult_keylist(std::make_unique<secmanagerinterface_SD::Deserializer_GetALLKeyInjectResult_keylist>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetALLKeyInjectResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_GetALLKeyInjectResult_keylist), std::move( adc0up)));
    // (de-)serializers and carriers for SecManagerInterface GetSeed
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint32_t>> dp_GetSeed_seed_len(std::make_unique<secmanagerinterface_SD::Deserializer_GetSeed_seed_len>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_GetSeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::move(dp_GetSeed_seed_len), std::move( adc0up)));
    // (de-)serializers and carriers for SecManagerInterface SecAccVerify
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<secaccverifyrequest>> dp_SecAccVerify_sec_acc_req(std::make_unique<secmanagerinterface_SD::Deserializer_SecAccVerify_sec_acc_req>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, secaccverifyrequest>> adc1p_SecAccVerify(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, secaccverifyrequest>>(std::move(dp_SecAccVerify_sec_acc_req), std::move( adc0up)));
    // (de-)serializers and carriers for SecManagerInterface GetHash
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<gethashrequest>> dp_GetHash_hash_req(std::make_unique<secmanagerinterface_SD::Deserializer_GetHash_hash_req>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, gethashrequest>> adc1p_GetHash(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, gethashrequest>>(std::move(dp_GetHash_hash_req), std::move( adc0up)));
    // (de-)serializers and carriers for SecManagerInterface RsaVerify
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<rsaverifyrequest>> dp_RsaVerify_rsa_ver_req(std::make_unique<secmanagerinterface_SD::Deserializer_RsaVerify_rsa_ver_req>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, rsaverifyrequest>> adc1p_RsaVerify(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, rsaverifyrequest>>(std::move(dp_RsaVerify_rsa_ver_req), std::move( adc0up)));
    // (de-)serializers and carriers for SecManagerInterface SetLifecycle
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_SetLifecycle_set_lifecycle_req(std::make_unique<secmanagerinterface_SD::Deserializer_SetLifecycle_set_lifecycle_req>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_SetLifecycle(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_SetLifecycle_set_lifecycle_req), std::move( adc0up)));
    // (de-)serializers and carriers for SecManagerInterface VerifyRBResponse
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_VerifyRBResponse_rb_response(std::make_unique<secmanagerinterface_SD::Deserializer_VerifyRBResponse_rb_response>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_VerifyRBResponse(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_VerifyRBResponse_rb_response), std::move( adc0up)));
    // (de-)serializers and carriers for SecManagerInterface SetSecureFlag
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_SetSecureFlag_flag(std::make_unique<secmanagerinterface_SD::Deserializer_SetSecureFlag_flag>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_SetSecureFlag(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::move(dp_SetSecureFlag_flag), std::move( adc0up)));
    
    auto& instanceIdentifier = instanceIdContainer_.front();
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, SecManagerInterfaceCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(SecManagerInterface::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(SecManagerInterfaceCfg,
        this->executerInstanceInjectKey,
            "InjectKey",
            methodQueue_,
            std::move(adc2p_InjectKey),
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputInjectKey>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_InjectKey>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetKeyInjectResult,
            "GetKeyInjectResult",
            methodQueue_,
            std::move(adc2p_GetKeyInjectResult),
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetKeyInjectResult>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetALLKeyInjectResult,
            "GetALLKeyInjectResult",
            methodQueue_,
            std::move(adc1p_GetALLKeyInjectResult),
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetALLKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetALLKeyInjectResult>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetSeed,
            "GetSeed",
            methodQueue_,
            std::move(adc1p_GetSeed),
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSeed>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetSeed>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSecAccVerify,
            "SecAccVerify",
            methodQueue_,
            std::move(adc1p_SecAccVerify),
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSecAccVerify>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SecAccVerify>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetHash,
            "GetHash",
            methodQueue_,
            std::move(adc1p_GetHash),
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHash>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetHash>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceRsaVerify,
            "RsaVerify",
            methodQueue_,
            std::move(adc1p_RsaVerify),
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRsaVerify>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_RsaVerify>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetLifecycle,
            "GetLifecycle",
            methodQueue_,
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetLifecycle>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetLifecycle>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetSignatureKeyType,
            "GetSignatureKeyType",
            methodQueue_,
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSignatureKeyType>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetSignatureKeyType>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetLifecycle,
            "SetLifecycle",
            methodQueue_,
            std::move(adc1p_SetLifecycle),
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetLifecycle>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SetLifecycle>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetRBChallenge,
            "GetRBChallenge",
            methodQueue_,
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetRBChallenge>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetRBChallenge>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceVerifyRBResponse,
            "VerifyRBResponse",
            methodQueue_,
            std::move(adc1p_VerifyRBResponse),
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVerifyRBResponse>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_VerifyRBResponse>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetSecureFlag,
            "SetSecureFlag",
            methodQueue_,
            std::move(adc1p_SetSecureFlag),
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_SetSecureFlag>()),
            SecManagerInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetSecureFlag,
            "GetSecureFlag",
            methodQueue_,
            SecManagerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Serializer_Output_GetSecureFlag>()),
            SecManagerInterfaceE2EConfig::getMethodProtector
    );

    // Register processing functions for methods
    executerInstanceInjectKey.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::InjectKey, this, std::placeholders::_1 , std::placeholders::_2  ));
    executerInstanceGetKeyInjectResult.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetKeyInjectResult, this, std::placeholders::_1 , std::placeholders::_2  ));
    executerInstanceGetALLKeyInjectResult.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetALLKeyInjectResult, this, std::placeholders::_1  ));
    executerInstanceGetSeed.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetSeed, this, std::placeholders::_1  ));
    executerInstanceSecAccVerify.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::SecAccVerify, this, std::placeholders::_1  ));
    executerInstanceGetHash.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetHash, this, std::placeholders::_1  ));
    executerInstanceRsaVerify.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::RsaVerify, this, std::placeholders::_1  ));
    executerInstanceGetLifecycle.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetLifecycle, this ));
    executerInstanceGetSignatureKeyType.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetSignatureKeyType, this ));
    executerInstanceSetLifecycle.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::SetLifecycle, this, std::placeholders::_1  ));
    executerInstanceGetRBChallenge.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetRBChallenge, this ));
    executerInstanceVerifyRBResponse.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::VerifyRBResponse, this, std::placeholders::_1  ));
    executerInstanceSetSecureFlag.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::SetSecureFlag, this, std::placeholders::_1  ));
    executerInstanceGetSecureFlag.RegisterProcessingFunction(std::bind(&SecManagerInterfaceSkeleton::GetSecureFlag, this ));

    // Initialize all components
    BaseClass::init(this->executerInstanceInjectKey, this->executerInstanceGetKeyInjectResult, this->executerInstanceGetALLKeyInjectResult, this->executerInstanceGetSeed, this->executerInstanceSecAccVerify, this->executerInstanceGetHash, this->executerInstanceRsaVerify, this->executerInstanceGetLifecycle, this->executerInstanceGetSignatureKeyType, this->executerInstanceSetLifecycle, this->executerInstanceGetRBChallenge, this->executerInstanceVerifyRBResponse, this->executerInstanceSetSecureFlag, this->executerInstanceGetSecureFlag);
}

SecManagerInterfaceSkeleton::~SecManagerInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), SecManagerInterfaceCfg);

    BaseClass::deinit(this->executerInstanceInjectKey, this->executerInstanceGetKeyInjectResult, this->executerInstanceGetALLKeyInjectResult, this->executerInstanceGetSeed, this->executerInstanceSecAccVerify, this->executerInstanceGetHash, this->executerInstanceRsaVerify, this->executerInstanceGetLifecycle, this->executerInstanceGetSignatureKeyType, this->executerInstanceSetLifecycle, this->executerInstanceGetRBChallenge, this->executerInstanceVerifyRBResponse, this->executerInstanceSetSecureFlag, this->executerInstanceGetSecureFlag);
}

ara::core::Result<void> SecManagerInterfaceSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->executerInstanceInjectKey, this->executerInstanceGetKeyInjectResult, this->executerInstanceGetALLKeyInjectResult, this->executerInstanceGetSeed, this->executerInstanceSecAccVerify, this->executerInstanceGetHash, this->executerInstanceRsaVerify, this->executerInstanceGetLifecycle, this->executerInstanceGetSignatureKeyType, this->executerInstanceSetLifecycle, this->executerInstanceGetRBChallenge, this->executerInstanceVerifyRBResponse, this->executerInstanceSetSecureFlag, this->executerInstanceGetSecureFlag);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), SecManagerInterfaceCfg);

    return ara::core::Result<void>{};
}

void SecManagerInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), SecManagerInterfaceCfg);

    BaseClass::stopOffer(this->executerInstanceInjectKey, this->executerInstanceGetKeyInjectResult, this->executerInstanceGetALLKeyInjectResult, this->executerInstanceGetSeed, this->executerInstanceSecAccVerify, this->executerInstanceGetHash, this->executerInstanceRsaVerify, this->executerInstanceGetLifecycle, this->executerInstanceGetSignatureKeyType, this->executerInstanceSetLifecycle, this->executerInstanceGetRBChallenge, this->executerInstanceVerifyRBResponse, this->executerInstanceSetSecureFlag, this->executerInstanceGetSecureFlag);
}

} // namespace skeleton
} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com
