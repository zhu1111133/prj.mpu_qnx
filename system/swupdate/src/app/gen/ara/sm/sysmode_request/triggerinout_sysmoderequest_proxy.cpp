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
 * \\file   triggerinout_sysmoderequest_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for TriggerInOut_SysModeRequest
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_factory.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_proxy.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_serializer.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_mapping.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_e2econfig.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_s2smapping.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_s2sserializer.h"

namespace ara 
{
namespace sm 
{
namespace sysmode_request 
{
namespace proxy
{

TriggerInOut_SysModeRequestProxy::TriggerInOut_SysModeRequestProxy(const HandleType& handle): BaseClass::Proxy()
{

    // Create all components
    this->createProxy(handle, TriggerInOut_SysModeRequestCfg,
        this->SysModeRequest,
            "SysModeRequest",
            ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(TriggerInOut_SysModeRequestE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "SysModeRequest")), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>()), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeType>>(ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), TriggerInOut_SysModeRequestE2EConfig::getMethodProtector, TriggerInOut_SysModeRequestE2EConfig::getMethodChecker,
        this->SysModeRequestResult,
            "SysModeRequestResult",
            ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(TriggerInOut_SysModeRequestE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "SysModeRequestResult")), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>()), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeInfo>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::SysModeInfo>>(ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), TriggerInOut_SysModeRequestE2EConfig::getMethodProtector, TriggerInOut_SysModeRequestE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->SysModeRequest, this->SysModeRequestResult);
}

TriggerInOut_SysModeRequestProxy::~TriggerInOut_SysModeRequestProxy()
{
    BaseClass::deinit(this->SysModeRequest, this->SysModeRequestResult);
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerInOut_SysModeRequestProxy::HandleType>>
TriggerInOut_SysModeRequestProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, TriggerInOut_SysModeRequestCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerInOut_SysModeRequestProxy::HandleType>>
TriggerInOut_SysModeRequestProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    TriggerInOut_SysModeRequestInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, TriggerInOut_SysModeRequestCfg);
}

ara::core::Result<ara::com::FindServiceHandle> TriggerInOut_SysModeRequestProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerInOut_SysModeRequestProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, TriggerInOut_SysModeRequestCfg);
}

ara::core::Result<ara::com::FindServiceHandle> TriggerInOut_SysModeRequestProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerInOut_SysModeRequestProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    TriggerInOut_SysModeRequestInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, TriggerInOut_SysModeRequestCfg);
}

} // namespace proxy
} // namespace sysmode_request
} // namespace sm
} // namespace ara
