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
 * \\file   vehiclepackagemanagement_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for VehiclePackageManagement
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_factory.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_proxy.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_serializer.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_mapping.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_e2econfig.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_s2smapping.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_s2sserializer.h"

namespace ara 
{
namespace ucm 
{
namespace vpkgmgr 
{
namespace proxy
{

VehiclePackageManagementProxy::VehiclePackageManagementProxy(const HandleType& handle): BaseClass::Proxy()
{
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
    // (de-)serializers and carriers for VehiclePackageManagement SwPackageInventory
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionVectorType>> sp_SwPackageInventory_AvailableSoftwarePackages(std::make_unique<vehiclepackagemanagement_SD::Serializer_SwPackageInventory_AvailableSoftwarePackages>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SwNameVersionVectorType>> asc1p_SwPackageInventory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SwNameVersionVectorType>>(std::move(sp_SwPackageInventory_AvailableSoftwarePackages), std::move( asc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement CancelCampaign
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<bool>> sp_CancelCampaign_DisableCampaign(std::make_unique<vehiclepackagemanagement_SD::Serializer_CancelCampaign_DisableCampaign>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, bool>> asc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, bool>>(std::move(sp_CancelCampaign_DisableCampaign), std::move( asc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement TransferStart
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<SwNameType>> sp_TransferStart_SoftwarePackageName(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferStart_SoftwarePackageName>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SwNameType>> asc1p_TransferStart(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SwNameType>>(std::move(sp_TransferStart_SoftwarePackageName), std::move( asc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement TransferVehiclePackage
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint64_t>> sp_TransferVehiclePackage_size(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferVehiclePackage_size>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_TransferVehiclePackage(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::move(sp_TransferVehiclePackage_size), std::move( asc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement TransferData
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<TransferIdType>> sp_TransferData_transfer_id(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferData_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ISerializer<ByteVectorType>> sp_TransferData_data(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferData_data>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint64_t>> sp_TransferData_blockCounter(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferData_blockCounter>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::move(sp_TransferData_blockCounter), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, ByteVectorType, uint64_t>> asc2p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, ByteVectorType, uint64_t>>(std::move(sp_TransferData_data), std::move( asc1p_TransferData)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> asc3p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::move(sp_TransferData_transfer_id), std::move( asc2p_TransferData)));
    // (de-)serializers and carriers for VehiclePackageManagement TransferExit
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<TransferIdType>> sp_TransferExit_transfer_id(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferExit_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_TransferExit(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::move(sp_TransferExit_transfer_id), std::move( asc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement DeleteTransfer
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<TransferIdType>> sp_DeleteTransfer_transfer_id(std::make_unique<vehiclepackagemanagement_SD::Serializer_DeleteTransfer_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::move(sp_DeleteTransfer_transfer_id), std::move( asc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement Cancel
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<TransferIdType>> sp_Cancel_transfer_id(std::make_unique<vehiclepackagemanagement_SD::Serializer_Cancel_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_Cancel(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::move(sp_Cancel_transfer_id), std::move( asc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement GetCampaignHistory
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint64_t>> sp_GetCampaignHistory_timestampGE(std::make_unique<vehiclepackagemanagement_SD::Serializer_GetCampaignHistory_timestampGE>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint64_t>> sp_GetCampaignHistory_timestampLT(std::make_unique<vehiclepackagemanagement_SD::Serializer_GetCampaignHistory_timestampLT>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::move(sp_GetCampaignHistory_timestampLT), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>> asc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>>(std::move(sp_GetCampaignHistory_timestampGE), std::move( asc1p_GetCampaignHistory)));

    // Create all components
    this->createProxy(handle, VehiclePackageManagementCfg,
        this->SwPackageInventory,
            "SwPackageInventory", std::move(asc1p_SwPackageInventory), VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSwPackageInventory>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_SwPackageInventory>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->AllowCampaign,
            "AllowCampaign", VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputAllowCampaign>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_AllowCampaign>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->CancelCampaign,
            "CancelCampaign", std::move(asc1p_CancelCampaign), VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCancelCampaign>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_CancelCampaign>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->GetSwClusterInfo,
            "GetSwClusterInfo", VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterInfo>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_GetSwClusterInfo>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->GetSwPackages,
            "GetSwPackages", VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwPackages>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_GetSwPackages>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->TransferStart,
            "TransferStart", std::move(asc1p_TransferStart), VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferStart>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_TransferStart>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->TransferVehiclePackage,
            "TransferVehiclePackage", std::move(asc1p_TransferVehiclePackage), VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferVehiclePackage>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_TransferVehiclePackage>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->TransferData,
            "TransferData", std::move(asc3p_TransferData), VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferData>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_TransferData>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->TransferExit,
            "TransferExit", std::move(asc1p_TransferExit), VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferExit>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_TransferExit>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->DeleteTransfer,
            "DeleteTransfer", std::move(asc1p_DeleteTransfer), VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDeleteTransfer>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_DeleteTransfer>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->Cancel,
            "Cancel", std::move(asc1p_Cancel), VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCancel>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_Cancel>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->GetCampaignHistory,
            "GetCampaignHistory", std::move(asc2p_GetCampaignHistory), VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetCampaignHistory>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_GetCampaignHistory>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->GetUpgradeResult,
            "GetUpgradeResult", VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetUpgradeResult>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_GetUpgradeResult>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->Activate,
            "Activate", VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputActivate>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_Activate>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->Revert,
            "Revert", VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRevert>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_Revert>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->Rollback,
            "Rollback", VehiclePackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRollback>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Output_Rollback>()),VehiclePackageManagementE2EConfig::getMethodChecker,
        this->SafetyConditions,
            "SafetyConditions",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyConditions>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(VehiclePackageManagementE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "SafetyConditions")), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyConditions>()), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyConditions>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), VehiclePackageManagementE2EConfig::getMethodProtector, VehiclePackageManagementE2EConfig::getMethodChecker,
        this->SafetyState,
            "SafetyState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyState>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(VehiclePackageManagementE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "SafetyState")), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyState>()), ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyState>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), VehiclePackageManagementE2EConfig::getMethodProtector, VehiclePackageManagementE2EConfig::getMethodChecker,
        this->TransferState,
            "TransferState",
            ara::com::UniquePtr<::com::serializer::IDeserializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferState>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(VehiclePackageManagementE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "TransferState")), ara::com::UniquePtr<::com::serializer::IDeserializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferState>()), ara::com::UniquePtr<::com::serializer::IDeserializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferState>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferStateType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferStateType>>(ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), VehiclePackageManagementE2EConfig::getMethodProtector, VehiclePackageManagementE2EConfig::getMethodChecker,
        this->RequestedPackage,
            "RequestedPackage",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_RequestedPackage>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(VehiclePackageManagementE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "RequestedPackage")), ara::com::UniquePtr<::com::serializer::IDeserializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_RequestedPackage>()), ara::com::UniquePtr<::com::serializer::IDeserializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_RequestedPackage>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, SwNameVersionType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, SwNameVersionType>>(ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), VehiclePackageManagementE2EConfig::getMethodProtector, VehiclePackageManagementE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->SwPackageInventory, this->AllowCampaign, this->CancelCampaign, this->GetSwClusterInfo, this->GetSwPackages, this->TransferStart, this->TransferVehiclePackage, this->TransferData, this->TransferExit, this->DeleteTransfer, this->Cancel, this->GetCampaignHistory, this->GetUpgradeResult, this->Activate, this->Revert, this->Rollback, this->SafetyConditions, this->SafetyState, this->TransferState, this->RequestedPackage);
}

VehiclePackageManagementProxy::~VehiclePackageManagementProxy()
{
    BaseClass::deinit(this->SwPackageInventory, this->AllowCampaign, this->CancelCampaign, this->GetSwClusterInfo, this->GetSwPackages, this->TransferStart, this->TransferVehiclePackage, this->TransferData, this->TransferExit, this->DeleteTransfer, this->Cancel, this->GetCampaignHistory, this->GetUpgradeResult, this->Activate, this->Revert, this->Rollback, this->SafetyConditions, this->SafetyState, this->TransferState, this->RequestedPackage);
}

ara::core::Result<ara::com::ServiceHandleContainer<VehiclePackageManagementProxy::HandleType>>
VehiclePackageManagementProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, VehiclePackageManagementCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<VehiclePackageManagementProxy::HandleType>>
VehiclePackageManagementProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    VehiclePackageManagementInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, VehiclePackageManagementCfg);
}

ara::core::Result<ara::com::FindServiceHandle> VehiclePackageManagementProxy::StartFindService(
    ara::com::FindServiceHandler<VehiclePackageManagementProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, VehiclePackageManagementCfg);
}

ara::core::Result<ara::com::FindServiceHandle> VehiclePackageManagementProxy::StartFindService(
    ara::com::FindServiceHandler<VehiclePackageManagementProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    VehiclePackageManagementInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, VehiclePackageManagementCfg);
}

} // namespace proxy
} // namespace vpkgmgr
} // namespace ucm
} // namespace ara
