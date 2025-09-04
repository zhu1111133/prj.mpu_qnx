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
 * \\file   triggerout_ecustatenotifier_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for TriggerOut_EcuStateNotifier
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/sm/triggerout_ecustatenotifier_factory.h"
#include "ara/sm/triggerout_ecustatenotifier_proxy.h"
#include "ara/sm/triggerout_ecustatenotifier_serializer.h"
#include "ara/sm/triggerout_ecustatenotifier_mapping.h"
#include "ara/sm/triggerout_ecustatenotifier_e2econfig.h"
#include "ara/sm/triggerout_ecustatenotifier_s2smapping.h"
#include "ara/sm/triggerout_ecustatenotifier_s2sserializer.h"

namespace ara 
{
namespace sm 
{
namespace proxy
{

TriggerOut_EcuStateNotifierProxy::TriggerOut_EcuStateNotifierProxy(const HandleType& handle): BaseClass::Proxy()
{

    // Create all components
    this->createProxy(handle, TriggerOut_EcuStateNotifierCfg,
        this->EcuModeTriggerOut,
            "EcuModeTriggerOut",
            ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::EcuModeType>>(std::make_unique<triggerout_ecustatenotifier_SD::Deserializer_EcuModeTriggerOut>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(TriggerOut_EcuStateNotifierE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "EcuModeTriggerOut")), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::EcuModeType>>(std::make_unique<triggerout_ecustatenotifier_SD::Deserializer_EcuModeTriggerOut>()), ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::EcuModeType>>(std::make_unique<triggerout_ecustatenotifier_SD::Deserializer_EcuModeTriggerOut>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::EcuModeType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, ara::sm::EcuModeType>>(ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::EcuModeType>>(std::make_unique<triggerout_ecustatenotifier_SD::Serializer_EcuModeTriggerOut>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), TriggerOut_EcuStateNotifierE2EConfig::getMethodProtector, TriggerOut_EcuStateNotifierE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->EcuModeTriggerOut);
}

TriggerOut_EcuStateNotifierProxy::~TriggerOut_EcuStateNotifierProxy()
{
    BaseClass::deinit(this->EcuModeTriggerOut);
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerOut_EcuStateNotifierProxy::HandleType>>
TriggerOut_EcuStateNotifierProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, TriggerOut_EcuStateNotifierCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<TriggerOut_EcuStateNotifierProxy::HandleType>>
TriggerOut_EcuStateNotifierProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    TriggerOut_EcuStateNotifierInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, TriggerOut_EcuStateNotifierCfg);
}

ara::core::Result<ara::com::FindServiceHandle> TriggerOut_EcuStateNotifierProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerOut_EcuStateNotifierProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, TriggerOut_EcuStateNotifierCfg);
}

ara::core::Result<ara::com::FindServiceHandle> TriggerOut_EcuStateNotifierProxy::StartFindService(
    ara::com::FindServiceHandler<TriggerOut_EcuStateNotifierProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    TriggerOut_EcuStateNotifierInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, TriggerOut_EcuStateNotifierCfg);
}

} // namespace proxy
} // namespace sm
} // namespace ara
