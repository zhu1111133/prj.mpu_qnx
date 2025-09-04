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
 * \\file   vehicledriverapplication_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for VehicleDriverApplication
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_factory.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_proxy.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_serializer.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_mapping.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_e2econfig.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_s2smapping.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_s2sserializer.h"

namespace ara 
{
namespace ucm 
{
namespace pkgmgr 
{
namespace vdi 
{
namespace proxy
{

VehicleDriverApplicationProxy::VehicleDriverApplicationProxy(const HandleType& handle): BaseClass::Proxy()
{
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
    // (de-)serializers and carriers for VehicleDriverApplication CancelCampaign
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<bool>> sp_CancelCampaign_DisableCampaign(std::make_unique<vehicledriverapplication_SD::Serializer_CancelCampaign_DisableCampaign>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>> asc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::move(sp_CancelCampaign_DisableCampaign), std::move( asc0up)));
    // (de-)serializers and carriers for VehicleDriverApplication DriverApproval
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<bool>> sp_DriverApproval_Approval(std::make_unique<vehicledriverapplication_SD::Serializer_DriverApproval_Approval>());
    ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>> sp_DriverApproval_SafetyStates(std::make_unique<vehicledriverapplication_SD::Serializer_DriverApproval_SafetyStates>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>> asc1p_DriverApproval(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::move(sp_DriverApproval_SafetyStates), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, bool, SafetyStatesVectorType>> asc2p_DriverApproval(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, bool, SafetyStatesVectorType>>(std::move(sp_DriverApproval_Approval), std::move( asc1p_DriverApproval)));
    // (de-)serializers and carriers for VehicleDriverApplication GetCampaignHistory
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint64_t>> sp_GetCampaignHistory_timestampGE(std::make_unique<vehicledriverapplication_SD::Serializer_GetCampaignHistory_timestampGE>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint64_t>> sp_GetCampaignHistory_timestampLT(std::make_unique<vehicledriverapplication_SD::Serializer_GetCampaignHistory_timestampLT>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::move(sp_GetCampaignHistory_timestampLT), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>> asc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>>(std::move(sp_GetCampaignHistory_timestampGE), std::move( asc1p_GetCampaignHistory)));

    // Create all components
    this->createProxy(handle, VehicleDriverApplicationCfg,
        this->CancelCampaign,
            "CancelCampaign", std::move(asc1p_CancelCampaign), VehicleDriverApplicationE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCancelCampaign>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_CancelCampaign>()),VehicleDriverApplicationE2EConfig::getMethodChecker,
        this->AllowCampaign,
            "AllowCampaign", VehicleDriverApplicationE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputAllowCampaign>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_AllowCampaign>()),VehicleDriverApplicationE2EConfig::getMethodChecker,
        this->DriverApproval,
            "DriverApproval", std::move(asc2p_DriverApproval), VehicleDriverApplicationE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDriverApproval>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_DriverApproval>()),VehicleDriverApplicationE2EConfig::getMethodChecker,
        this->GetCampaignHistory,
            "GetCampaignHistory", std::move(asc2p_GetCampaignHistory), VehicleDriverApplicationE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetCampaignHistory>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetCampaignHistory>()),VehicleDriverApplicationE2EConfig::getMethodChecker,
        this->GetSwClusterDescription,
            "GetSwClusterDescription", VehicleDriverApplicationE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterDescription>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwClusterDescription>()),VehicleDriverApplicationE2EConfig::getMethodChecker,
        this->GetSwPackageDescription,
            "GetSwPackageDescription", VehicleDriverApplicationE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwPackageDescription>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwPackageDescription>()),VehicleDriverApplicationE2EConfig::getMethodChecker,
        this->GetSwProcessProgress,
            "GetSwProcessProgress", VehicleDriverApplicationE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwProcessProgress>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwProcessProgress>()),VehicleDriverApplicationE2EConfig::getMethodChecker,
        this->GetSwTransferProgress,
            "GetSwTransferProgress", VehicleDriverApplicationE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwTransferProgress>>(std::make_unique<vehicledriverapplication_SD::Deserializer_Output_GetSwTransferProgress>()),VehicleDriverApplicationE2EConfig::getMethodChecker,
        this->ApprovalRequired,
            "ApprovalRequired",
            ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(VehicleDriverApplicationE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "ApprovalRequired")), ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>()), ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), VehicleDriverApplicationE2EConfig::getMethodProtector, VehicleDriverApplicationE2EConfig::getMethodChecker,
        this->CampaignState,
            "CampaignState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(VehicleDriverApplicationE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "CampaignState")), ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>()), ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, CampaignStateType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, CampaignStateType>>(ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), VehicleDriverApplicationE2EConfig::getMethodProtector, VehicleDriverApplicationE2EConfig::getMethodChecker,
        this->SafetyConditions,
            "SafetyConditions",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(VehicleDriverApplicationE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "SafetyConditions")), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>()), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), VehicleDriverApplicationE2EConfig::getMethodProtector, VehicleDriverApplicationE2EConfig::getMethodChecker,
        this->SafetyState,
            "SafetyState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(VehicleDriverApplicationE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "SafetyState")), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>()), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), VehicleDriverApplicationE2EConfig::getMethodProtector, VehicleDriverApplicationE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->CancelCampaign, this->AllowCampaign, this->DriverApproval, this->GetCampaignHistory, this->GetSwClusterDescription, this->GetSwPackageDescription, this->GetSwProcessProgress, this->GetSwTransferProgress, this->ApprovalRequired, this->CampaignState, this->SafetyConditions, this->SafetyState);
}

VehicleDriverApplicationProxy::~VehicleDriverApplicationProxy()
{
    BaseClass::deinit(this->CancelCampaign, this->AllowCampaign, this->DriverApproval, this->GetCampaignHistory, this->GetSwClusterDescription, this->GetSwPackageDescription, this->GetSwProcessProgress, this->GetSwTransferProgress, this->ApprovalRequired, this->CampaignState, this->SafetyConditions, this->SafetyState);
}

ara::core::Result<ara::com::ServiceHandleContainer<VehicleDriverApplicationProxy::HandleType>>
VehicleDriverApplicationProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, VehicleDriverApplicationCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<VehicleDriverApplicationProxy::HandleType>>
VehicleDriverApplicationProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    VehicleDriverApplicationInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, VehicleDriverApplicationCfg);
}

ara::core::Result<ara::com::FindServiceHandle> VehicleDriverApplicationProxy::StartFindService(
    ara::com::FindServiceHandler<VehicleDriverApplicationProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, VehicleDriverApplicationCfg);
}

ara::core::Result<ara::com::FindServiceHandle> VehicleDriverApplicationProxy::StartFindService(
    ara::com::FindServiceHandler<VehicleDriverApplicationProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    VehicleDriverApplicationInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, VehicleDriverApplicationCfg);
}

} // namespace proxy
} // namespace vdi
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
