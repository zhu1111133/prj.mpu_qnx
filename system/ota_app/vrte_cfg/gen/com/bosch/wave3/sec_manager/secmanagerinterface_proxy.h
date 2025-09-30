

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
 * \\file  secmanagerinterface_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for SecManagerInterface
 *
 */ 
#ifndef COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_PROXY_INCLUDED
#define COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_PROXY_INCLUDED


#include "com/bosch/wave3/sec_manager/secmanagerinterface_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyMethod.hpp"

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


namespace methods
{
using InjectKey = ara::com::ProxyMethod<OutputInjectKey, uint8_t, vector_uint8_t>;
using GetKeyInjectResult = ara::com::ProxyMethod<OutputGetKeyInjectResult, uint8_t, uint8_t>;
using GetALLKeyInjectResult = ara::com::ProxyMethod<OutputGetALLKeyInjectResult, vector_uint8_t>;
using GetSeed = ara::com::ProxyMethod<OutputGetSeed, uint32_t>;
using SecAccVerify = ara::com::ProxyMethod<OutputSecAccVerify, secaccverifyrequest>;
using GetHash = ara::com::ProxyMethod<OutputGetHash, gethashrequest>;
using RsaVerify = ara::com::ProxyMethod<OutputRsaVerify, rsaverifyrequest>;
using GetLifecycle = ara::com::ProxyMethod<OutputGetLifecycle>;
using GetSignatureKeyType = ara::com::ProxyMethod<OutputGetSignatureKeyType>;
using SetLifecycle = ara::com::ProxyMethod<OutputSetLifecycle, vector_uint8_t>;
using GetRBChallenge = ara::com::ProxyMethod<OutputGetRBChallenge>;
using VerifyRBResponse = ara::com::ProxyMethod<OutputVerifyRBResponse, vector_uint8_t>;
using SetSecureFlag = ara::com::ProxyMethod<OutputSetSecureFlag, uint8_t>;
using GetSecureFlag = ara::com::ProxyMethod<OutputGetSecureFlag>;
using InjectOEMKey = ara::com::ProxyMethod<OutputInjectOEMKey, KeyID, vector_uint8_t>;
using InjectSWK1K2 = ara::com::ProxyMethod<OutputInjectSWK1K2, vector_uint8_t, vector_uint8_t>;
using VerifyBFSignature = ara::com::ProxyMethod<OutputVerifyBFSignature, vector_uint8_t, vector_uint8_t, rsaalrorithm>;
using GenerateHash = ara::com::ProxyMethod<OutputGenerateHash, vector_uint8_t, hashalgorithm>;
using GetPublicKeyCheckSum = ara::com::ProxyMethod<OutputGetPublicKeyCheckSum>;
using GetKeyStatus = ara::com::ProxyMethod<OutputGetKeyStatus, KeyID>;
using ResetRPAKey = ara::com::ProxyMethod<OutputResetRPAKey, vector_uint8_t>;
using VerifyOEMResponse = ara::com::ProxyMethod<OutputVerifyOEMResponse, OemSAResponse>;
using GetTC377Lifecycle = ara::com::ProxyMethod<OutputGetTC377Lifecycle>;
using SetJtagPflashPassword = ara::com::ProxyMethod<OutputSetJtagPflashPassword, vector_uint8_t, vector_uint8_t, KeyOpCode>;
using GetJtagPflashProtectionStatus = ara::com::ProxyMethod<OutputGetJtagPflashProtectionStatus>;
using GetHSMStatus = ara::com::ProxyMethod<OutputGetHSMStatus>;
} // namespace methods



class SecManagerInterfaceProxy : private ::com::service_deployment::Proxy
{
    using BaseClass = ::com::service_deployment::Proxy;

public: 
    /**
     * @brief The Proxy's HandleType.
     */
    using HandleType = ::com::ServiceHandle;
    
    /**
     * @brief Construct the proxy with a handle.
     *
     * @param handle The identification of the service the proxy should represent,
     * obtained via (Start-)FindService.
     * 
     * @remark
     * @ID{[SWS_CM_00131]}
     */
    explicit SecManagerInterfaceProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~SecManagerInterfaceProxy() override;

    /**
     * @brief Find the available services.
     *
     * FindService is a "one-shot" synchronous find request, which reports the available services at the time of the request.
     *
     * @param instance Which instance of the service to be requested, wildcards may be given (i.e. ara::com::InstanceIdentifier::Any).
     * Default value is wildcard.
     *
     * @return A Result struct encapsulating a list of matching service instances, in case the find request executed succesfully.
     * In case errors occurs during find request, a result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00122]}
     */
    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::com::InstanceIdentifier instance);

    /**
     * @brief Find the available services.
     *
     * FindService is a "one-shot" synchronous find request, which reports the available services at the time of the request.
     *
     * @param specifier Which instance(s) of the service to be requested.
     *
     * @return A Result struct encapsulating a list of of matching service instances, in case the find request executed succesfully.
     * In case errors occurs during find request, a result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00622]}
     */
    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::core::InstanceSpecifier instance);

    /**
     * @brief Start to find the available services.
     *
     * StartFindService allows the registration of a handler, which gets called anytime the service availability changes.
     *
     * @param handler This handler gets called any time the service availability of the services matching the given
     * instance criteria changes. The middleware will continuously monitor
     * the availability of the services and call the handler on any change.
     *
     * @param instance Which instance of the service to be requested, wildcards may be given (i.e. ara::com::InstanceIdentifier::Any).
     * Default value is wildcard.
     *
     * @return A Result struct encapsulating a handle for this request, which shall be used to stop the availability monitoring 
     * and related firing of the given handler (see StopFindService()).
     * In case errors occur during request, a Result containing an error code will be returned.
     * 
     * @ID{[SWS_CM_00123]}
     */
    static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
        ara::com::FindServiceHandler<SecManagerInterfaceProxy::HandleType> handler,
        ara::com::InstanceIdentifier instance);
       
    /**
     * @brief Start to find the available services.
     *
     * StartFindService allows the registration of a handler, which gets called anytime the service availability changes.
     *
     * @param handler This handler gets called any time the service availability of the services matching the given
     * instance criteria changes. The middleware will continuously monitor
     * the availability of the services and call the handler on any change.
     *
     * @param specifier Which instance(s) of the service to be requested.
     *
     * @return A Result struct encapsulating a handle for this request, which shall be used to stop the availability monitoring 
     * and related firing of the given handler (see StopFindService()).
     * In case errors occur during request, a Result containing an error code will be returned.
     * 
     * @ID{[SWS_CM_00623]}
     */
    static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
        ara::com::FindServiceHandler<SecManagerInterfaceProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Methods */ 
    methods::InjectKey InjectKey{};  
    methods::GetKeyInjectResult GetKeyInjectResult{};  
    methods::GetALLKeyInjectResult GetALLKeyInjectResult{};  
    methods::GetSeed GetSeed{};  
    methods::SecAccVerify SecAccVerify{};  
    methods::GetHash GetHash{};  
    methods::RsaVerify RsaVerify{};  
    methods::GetLifecycle GetLifecycle{};  
    methods::GetSignatureKeyType GetSignatureKeyType{};  
    methods::SetLifecycle SetLifecycle{};  
    methods::GetRBChallenge GetRBChallenge{};  
    methods::VerifyRBResponse VerifyRBResponse{};  
    methods::SetSecureFlag SetSecureFlag{};  
    methods::GetSecureFlag GetSecureFlag{};  
    methods::InjectOEMKey InjectOEMKey{};  
    methods::InjectSWK1K2 InjectSWK1K2{};  
    methods::VerifyBFSignature VerifyBFSignature{};  
    methods::GenerateHash GenerateHash{};  
    methods::GetPublicKeyCheckSum GetPublicKeyCheckSum{};  
    methods::GetKeyStatus GetKeyStatus{};  
    methods::ResetRPAKey ResetRPAKey{};  
    methods::VerifyOEMResponse VerifyOEMResponse{};  
    methods::GetTC377Lifecycle GetTC377Lifecycle{};  
    methods::SetJtagPflashPassword SetJtagPflashPassword{};  
    methods::GetJtagPflashProtectionStatus GetJtagPflashProtectionStatus{};  
    methods::GetHSMStatus GetHSMStatus{};  

};

} // namespace proxy
} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com


#endif
