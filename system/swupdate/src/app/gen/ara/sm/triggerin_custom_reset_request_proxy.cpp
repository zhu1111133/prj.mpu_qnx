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
 * \\file   triggerin_custom_reset_request_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for TriggerIn_Custom_Reset_Request
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/sm/triggerin_custom_reset_request_factory.h"
#include "ara/sm/triggerin_custom_reset_request_proxy.h"
#include "ara/sm/triggerin_custom_reset_request_serializer.h"
#include "ara/sm/triggerin_custom_reset_request_mapping.h"
#include "ara/sm/triggerin_custom_reset_request_e2econfig.h"
#include "ara/sm/triggerin_custom_reset_request_s2smapping.h"
#include "ara/sm/triggerin_custom_reset_request_s2sserializer.h"

namespace ara 
{
namespace sm 
{
namespace proxy
{

TriggerIn_Custom_Reset_RequestProxy::TriggerIn_Custom_Reset_RequestProxy(const HandleType& handle): BaseClass::Proxy()
{

    // Create all components
    this->createProxy(handle, TriggerIn_Custom_Reset_RequestCfg,
        this->CustomResetRequest,
            "CustomResetRequest",
            ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::CustomResetRequestDataType>>(std::make_unique<triggerin_custom_reset_request_SD::Deserializer_CustomResetRequest>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(TriggerIn_Custom_Reset_RequestE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "CustomResetRequest")), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::CustomResetRequestDataType>>(std::make_unique<triggerin_custom_reset_request_SD::Deserializer_CustomResetRequest>()), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::CustomResetRequestDataType>>(std::make_unique<triggerin_custom_reset_request_SD::Deserializer_CustomResetRequest>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::CustomResetRequestDataType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::CustomResetRequestDataType>>(ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::CustomResetRequestDataType>>(std::make_unique<triggerin_custom_reset_request_SD::Serializer_CustomResetRequest>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), TriggerIn_Custom_Reset_RequestE2EConfig::getMethodProtector, TriggerIn_Custom_Reset_RequestE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->CustomResetRequest);
}

TriggerIn_Custom_Reset_RequestProxy::~TriggerIn_Custom_Reset_RequestProxy()
{
    BaseClass::deinit(this->CustomResetRequest);
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerIn_Custom_Reset_RequestProxy::HandleType>>
TriggerIn_Custom_Reset_RequestProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, TriggerIn_Custom_Reset_RequestCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerIn_Custom_Reset_RequestProxy::HandleType>>
TriggerIn_Custom_Reset_RequestProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    TriggerIn_Custom_Reset_RequestInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, TriggerIn_Custom_Reset_RequestCfg);
}

ara::core::Result<ara::com::FindServiceHandle> TriggerIn_Custom_Reset_RequestProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerIn_Custom_Reset_RequestProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, TriggerIn_Custom_Reset_RequestCfg);
}

ara::core::Result<ara::com::FindServiceHandle> TriggerIn_Custom_Reset_RequestProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerIn_Custom_Reset_RequestProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    TriggerIn_Custom_Reset_RequestInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, TriggerIn_Custom_Reset_RequestCfg);
}

} // namespace proxy
} // namespace sm
} // namespace ara
