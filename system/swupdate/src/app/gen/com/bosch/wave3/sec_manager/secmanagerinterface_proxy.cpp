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
#include "com/bosch/wave3/sec_manager/secmanagerinterface_factory.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_proxy.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_serializer.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_mapping.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_e2econfig.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_s2smapping.h"
#include "com/bosch/wave3/sec_manager/secmanagerinterface_s2sserializer.h"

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

SecManagerInterfaceProxy::SecManagerInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
    // (de-)serializers and carriers for SecManagerInterface InjectKey
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_InjectKey_key_id(std::make_unique<secmanagerinterface_SD::Serializer_InjectKey_key_id>());
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_InjectKey_key_payload(std::make_unique<secmanagerinterface_SD::Serializer_InjectKey_key_payload>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_InjectKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_InjectKey_key_payload), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>> asc2p_InjectKey(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, vector_uint8_t>>(std::move(sp_InjectKey_key_id), std::move( asc1p_InjectKey)));
    // (de-)serializers and carriers for SecManagerInterface GetKeyInjectResult
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_GetKeyInjectResult_key_id(std::make_unique<secmanagerinterface_SD::Serializer_GetKeyInjectResult_key_id>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_GetKeyInjectResult_storage_location(std::make_unique<secmanagerinterface_SD::Serializer_GetKeyInjectResult_storage_location>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::move(sp_GetKeyInjectResult_storage_location), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint8_t>> asc2p_GetKeyInjectResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint8_t>>(std::move(sp_GetKeyInjectResult_key_id), std::move( asc1p_GetKeyInjectResult)));
    // (de-)serializers and carriers for SecManagerInterface GetALLKeyInjectResult
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_GetALLKeyInjectResult_keylist(std::make_unique<secmanagerinterface_SD::Serializer_GetALLKeyInjectResult_keylist>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetALLKeyInjectResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_GetALLKeyInjectResult_keylist), std::move( asc0up)));
    // (de-)serializers and carriers for SecManagerInterface GetSeed
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint32_t>> sp_GetSeed_seed_len(std::make_unique<secmanagerinterface_SD::Serializer_GetSeed_seed_len>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_GetSeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::move(sp_GetSeed_seed_len), std::move( asc0up)));
    // (de-)serializers and carriers for SecManagerInterface SecAccVerify
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<secaccverifyrequest>> sp_SecAccVerify_sec_acc_req(std::make_unique<secmanagerinterface_SD::Serializer_SecAccVerify_sec_acc_req>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, secaccverifyrequest>> asc1p_SecAccVerify(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, secaccverifyrequest>>(std::move(sp_SecAccVerify_sec_acc_req), std::move( asc0up)));
    // (de-)serializers and carriers for SecManagerInterface GetHash
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<gethashrequest>> sp_GetHash_hash_req(std::make_unique<secmanagerinterface_SD::Serializer_GetHash_hash_req>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, gethashrequest>> asc1p_GetHash(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, gethashrequest>>(std::move(sp_GetHash_hash_req), std::move( asc0up)));
    // (de-)serializers and carriers for SecManagerInterface RsaVerify
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<rsaverifyrequest>> sp_RsaVerify_rsa_ver_req(std::make_unique<secmanagerinterface_SD::Serializer_RsaVerify_rsa_ver_req>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, rsaverifyrequest>> asc1p_RsaVerify(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, rsaverifyrequest>>(std::move(sp_RsaVerify_rsa_ver_req), std::move( asc0up)));
    // (de-)serializers and carriers for SecManagerInterface SetLifecycle
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_SetLifecycle_set_lifecycle_req(std::make_unique<secmanagerinterface_SD::Serializer_SetLifecycle_set_lifecycle_req>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_SetLifecycle(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_SetLifecycle_set_lifecycle_req), std::move( asc0up)));
    // (de-)serializers and carriers for SecManagerInterface VerifyRBResponse
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_VerifyRBResponse_rb_response(std::make_unique<secmanagerinterface_SD::Serializer_VerifyRBResponse_rb_response>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_VerifyRBResponse(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_VerifyRBResponse_rb_response), std::move( asc0up)));
    // (de-)serializers and carriers for SecManagerInterface SetSecureFlag
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_SetSecureFlag_flag(std::make_unique<secmanagerinterface_SD::Serializer_SetSecureFlag_flag>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_SetSecureFlag(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::move(sp_SetSecureFlag_flag), std::move( asc0up)));

    // Create all components
    this->createProxy(handle, SecManagerInterfaceCfg,
        this->InjectKey,
            "InjectKey", std::move(asc2p_InjectKey), SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputInjectKey>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_InjectKey>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->GetKeyInjectResult,
            "GetKeyInjectResult", std::move(asc2p_GetKeyInjectResult), SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetKeyInjectResult>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->GetALLKeyInjectResult,
            "GetALLKeyInjectResult", std::move(asc1p_GetALLKeyInjectResult), SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetALLKeyInjectResult>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetALLKeyInjectResult>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->GetSeed,
            "GetSeed", std::move(asc1p_GetSeed), SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSeed>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetSeed>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->SecAccVerify,
            "SecAccVerify", std::move(asc1p_SecAccVerify), SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSecAccVerify>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SecAccVerify>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->GetHash,
            "GetHash", std::move(asc1p_GetHash), SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHash>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetHash>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->RsaVerify,
            "RsaVerify", std::move(asc1p_RsaVerify), SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRsaVerify>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_RsaVerify>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->GetLifecycle,
            "GetLifecycle", SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetLifecycle>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetLifecycle>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->GetSignatureKeyType,
            "GetSignatureKeyType", SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSignatureKeyType>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetSignatureKeyType>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->SetLifecycle,
            "SetLifecycle", std::move(asc1p_SetLifecycle), SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetLifecycle>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SetLifecycle>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->GetRBChallenge,
            "GetRBChallenge", SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetRBChallenge>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetRBChallenge>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->VerifyRBResponse,
            "VerifyRBResponse", std::move(asc1p_VerifyRBResponse), SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVerifyRBResponse>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_VerifyRBResponse>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->SetSecureFlag,
            "SetSecureFlag", std::move(asc1p_SetSecureFlag), SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_SetSecureFlag>()),SecManagerInterfaceE2EConfig::getMethodChecker,
        this->GetSecureFlag,
            "GetSecureFlag", SecManagerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSecureFlag>>(std::make_unique<secmanagerinterface_SD::Deserializer_Output_GetSecureFlag>()),SecManagerInterfaceE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->InjectKey, this->GetKeyInjectResult, this->GetALLKeyInjectResult, this->GetSeed, this->SecAccVerify, this->GetHash, this->RsaVerify, this->GetLifecycle, this->GetSignatureKeyType, this->SetLifecycle, this->GetRBChallenge, this->VerifyRBResponse, this->SetSecureFlag, this->GetSecureFlag);
}

SecManagerInterfaceProxy::~SecManagerInterfaceProxy()
{
    BaseClass::deinit(this->InjectKey, this->GetKeyInjectResult, this->GetALLKeyInjectResult, this->GetSeed, this->SecAccVerify, this->GetHash, this->RsaVerify, this->GetLifecycle, this->GetSignatureKeyType, this->SetLifecycle, this->GetRBChallenge, this->VerifyRBResponse, this->SetSecureFlag, this->GetSecureFlag);
}

ara::core::Result<ara::com::ServiceHandleContainer<SecManagerInterfaceProxy::HandleType>>
SecManagerInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, SecManagerInterfaceCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<SecManagerInterfaceProxy::HandleType>>
SecManagerInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    SecManagerInterfaceInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, SecManagerInterfaceCfg);
}

ara::core::Result<ara::com::FindServiceHandle> SecManagerInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<SecManagerInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, SecManagerInterfaceCfg);
}

ara::core::Result<ara::com::FindServiceHandle> SecManagerInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<SecManagerInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    SecManagerInterfaceInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, SecManagerInterfaceCfg);
}

} // namespace proxy
} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com
