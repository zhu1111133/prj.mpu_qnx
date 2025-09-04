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
 * \\file   vehiclestatemanager_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for VehicleStateManager
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/ucm/pkgmgr/vehiclestatemanager_factory.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_proxy.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_serializer.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_mapping.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_e2econfig.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_s2smapping.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_s2sserializer.h"

namespace ara 
{
namespace ucm 
{
namespace pkgmgr 
{
namespace proxy
{

VehicleStateManagerProxy::VehicleStateManagerProxy(const HandleType& handle): BaseClass::Proxy()
{
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
    // (de-)serializers and carriers for VehicleStateManager SafetyState
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>> sp_SafetyState_SafetyState(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyState_SafetyState>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>> asc1p_SafetyState(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::move(sp_SafetyState_SafetyState), std::move( asc0up)));
    // (de-)serializers and carriers for VehicleStateManager VehicleCheck
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<bool>> sp_VehicleCheck_VehicleCheckResolution(std::make_unique<vehiclestatemanager_SD::Serializer_VehicleCheck_VehicleCheckResolution>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>> asc1p_VehicleCheck(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::move(sp_VehicleCheck_VehicleCheckResolution), std::move( asc0up)));

    // Create all components
    this->createProxy(handle, VehicleStateManagerCfg,
        this->SafetyState,
            "SafetyState", std::move(asc1p_SafetyState), VehicleStateManagerE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSafetyState>>(std::make_unique<vehiclestatemanager_SD::Deserializer_Output_SafetyState>()),VehicleStateManagerE2EConfig::getMethodChecker,
        this->VehicleCheck,
            "VehicleCheck", std::move(asc1p_VehicleCheck), VehicleStateManagerE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputVehicleCheck>>(std::make_unique<vehiclestatemanager_SD::Deserializer_Output_VehicleCheck>()),VehicleStateManagerE2EConfig::getMethodChecker,
        this->SafetyConditions,
            "SafetyConditions",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(VehicleStateManagerE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "SafetyConditions")), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>()), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), VehicleStateManagerE2EConfig::getMethodProtector, VehicleStateManagerE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->SafetyState, this->VehicleCheck, this->SafetyConditions);
}

VehicleStateManagerProxy::~VehicleStateManagerProxy()
{
    BaseClass::deinit(this->SafetyState, this->VehicleCheck, this->SafetyConditions);
}

ara::core::Result<ara::com::ServiceHandleContainer<VehicleStateManagerProxy::HandleType>>
VehicleStateManagerProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, VehicleStateManagerCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<VehicleStateManagerProxy::HandleType>>
VehicleStateManagerProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    VehicleStateManagerInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, VehicleStateManagerCfg);
}

ara::core::Result<ara::com::FindServiceHandle> VehicleStateManagerProxy::StartFindService(
    ara::com::FindServiceHandler<VehicleStateManagerProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, VehicleStateManagerCfg);
}

ara::core::Result<ara::com::FindServiceHandle> VehicleStateManagerProxy::StartFindService(
    ara::com::FindServiceHandler<VehicleStateManagerProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    VehicleStateManagerInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, VehicleStateManagerCfg);
}

} // namespace proxy
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
