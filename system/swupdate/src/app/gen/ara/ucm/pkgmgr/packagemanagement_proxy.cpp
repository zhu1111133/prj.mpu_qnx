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
 * \\file   packagemanagement_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for PackageManagement
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/ucm/pkgmgr/packagemanagement_factory.h"
#include "ara/ucm/pkgmgr/packagemanagement_proxy.h"
#include "ara/ucm/pkgmgr/packagemanagement_serializer.h"
#include "ara/ucm/pkgmgr/packagemanagement_mapping.h"
#include "ara/ucm/pkgmgr/packagemanagement_e2econfig.h"
#include "ara/ucm/pkgmgr/packagemanagement_s2smapping.h"
#include "ara/ucm/pkgmgr/packagemanagement_s2sserializer.h"

namespace ara 
{
namespace ucm 
{
namespace pkgmgr 
{
namespace proxy
{

PackageManagementProxy::PackageManagementProxy(const HandleType& handle): BaseClass::Proxy()
{
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
    // (de-)serializers and carriers for PackageManagement Cancel
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<TransferIdType>> sp_Cancel_transfer_id(std::make_unique<packagemanagement_SD::Serializer_Cancel_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_Cancel(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::move(sp_Cancel_transfer_id), std::move( asc0up)));
    // (de-)serializers and carriers for PackageManagement TransferStart
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint64_t>> sp_TransferStart_size(std::make_unique<packagemanagement_SD::Serializer_TransferStart_size>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_TransferStart(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::move(sp_TransferStart_size), std::move( asc0up)));
    // (de-)serializers and carriers for PackageManagement TransferData
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<TransferIdType>> sp_TransferData_transfer_id(std::make_unique<packagemanagement_SD::Serializer_TransferData_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ISerializer<ByteVectorType>> sp_TransferData_transfer_data(std::make_unique<packagemanagement_SD::Serializer_TransferData_transfer_data>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint64_t>> sp_TransferData_block_counter(std::make_unique<packagemanagement_SD::Serializer_TransferData_block_counter>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::move(sp_TransferData_block_counter), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, ByteVectorType, uint64_t>> asc2p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, ByteVectorType, uint64_t>>(std::move(sp_TransferData_transfer_data), std::move( asc1p_TransferData)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> asc3p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::move(sp_TransferData_transfer_id), std::move( asc2p_TransferData)));
    // (de-)serializers and carriers for PackageManagement TransferExit
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<TransferIdType>> sp_TransferExit_transfer_id(std::make_unique<packagemanagement_SD::Serializer_TransferExit_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_TransferExit(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::move(sp_TransferExit_transfer_id), std::move( asc0up)));
    // (de-)serializers and carriers for PackageManagement ProcessSwPackage
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<TransferIdType>> sp_ProcessSwPackage_transfer_id(std::make_unique<packagemanagement_SD::Serializer_ProcessSwPackage_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_ProcessSwPackage(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::move(sp_ProcessSwPackage_transfer_id), std::move( asc0up)));
    // (de-)serializers and carriers for PackageManagement GetSwProcessProgress
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<TransferIdType>> sp_GetSwProcessProgress_transfer_id(std::make_unique<packagemanagement_SD::Serializer_GetSwProcessProgress_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_GetSwProcessProgress(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::move(sp_GetSwProcessProgress_transfer_id), std::move( asc0up)));
    // (de-)serializers and carriers for PackageManagement DeleteTransfer
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<TransferIdType>> sp_DeleteTransfer_transfer_id(std::make_unique<packagemanagement_SD::Serializer_DeleteTransfer_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::move(sp_DeleteTransfer_transfer_id), std::move( asc0up)));
    // (de-)serializers and carriers for PackageManagement GetHistory
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint64_t>> sp_GetHistory_timestampGE(std::make_unique<packagemanagement_SD::Serializer_GetHistory_timestampGE>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint64_t>> sp_GetHistory_timestampLT(std::make_unique<packagemanagement_SD::Serializer_GetHistory_timestampLT>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_GetHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::move(sp_GetHistory_timestampLT), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>> asc2p_GetHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>>(std::move(sp_GetHistory_timestampGE), std::move( asc1p_GetHistory)));

    // Create all components
    this->createProxy(handle, PackageManagementCfg,
        this->GetId,
            "GetId", PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetId>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetId>()),PackageManagementE2EConfig::getMethodChecker,
        this->Finish,
            "Finish", PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFinish>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Finish>()),PackageManagementE2EConfig::getMethodChecker,
        this->Cancel,
            "Cancel", std::move(asc1p_Cancel), PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCancel>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Cancel>()),PackageManagementE2EConfig::getMethodChecker,
        this->Rollback,
            "Rollback", PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRollback>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Rollback>()),PackageManagementE2EConfig::getMethodChecker,
        this->Activate,
            "Activate", PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputActivate>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Activate>()),PackageManagementE2EConfig::getMethodChecker,
        this->TransferStart,
            "TransferStart", std::move(asc1p_TransferStart), PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferStart>>(std::make_unique<packagemanagement_SD::Deserializer_Output_TransferStart>()),PackageManagementE2EConfig::getMethodChecker,
        this->TransferData,
            "TransferData", std::move(asc3p_TransferData), PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferData>>(std::make_unique<packagemanagement_SD::Deserializer_Output_TransferData>()),PackageManagementE2EConfig::getMethodChecker,
        this->TransferExit,
            "TransferExit", std::move(asc1p_TransferExit), PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferExit>>(std::make_unique<packagemanagement_SD::Deserializer_Output_TransferExit>()),PackageManagementE2EConfig::getMethodChecker,
        this->ProcessSwPackage,
            "ProcessSwPackage", std::move(asc1p_ProcessSwPackage), PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputProcessSwPackage>>(std::make_unique<packagemanagement_SD::Deserializer_Output_ProcessSwPackage>()),PackageManagementE2EConfig::getMethodChecker,
        this->GetSwProcessProgress,
            "GetSwProcessProgress", std::move(asc1p_GetSwProcessProgress), PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwProcessProgress>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwProcessProgress>()),PackageManagementE2EConfig::getMethodChecker,
        this->GetSwClusterChangeInfo,
            "GetSwClusterChangeInfo", PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterChangeInfo>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwClusterChangeInfo>()),PackageManagementE2EConfig::getMethodChecker,
        this->DeleteTransfer,
            "DeleteTransfer", std::move(asc1p_DeleteTransfer), PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDeleteTransfer>>(std::make_unique<packagemanagement_SD::Deserializer_Output_DeleteTransfer>()),PackageManagementE2EConfig::getMethodChecker,
        this->GetSwClusterInfo,
            "GetSwClusterInfo", PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterInfo>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwClusterInfo>()),PackageManagementE2EConfig::getMethodChecker,
        this->GetSwClusterDescription,
            "GetSwClusterDescription", PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterDescription>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwClusterDescription>()),PackageManagementE2EConfig::getMethodChecker,
        this->GetSwPackages,
            "GetSwPackages", PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwPackages>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwPackages>()),PackageManagementE2EConfig::getMethodChecker,
        this->RevertProcessedSwPackages,
            "RevertProcessedSwPackages", PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRevertProcessedSwPackages>>(std::make_unique<packagemanagement_SD::Deserializer_Output_RevertProcessedSwPackages>()),PackageManagementE2EConfig::getMethodChecker,
        this->GetHistory,
            "GetHistory", std::move(asc2p_GetHistory), PackageManagementE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHistory>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetHistory>()),PackageManagementE2EConfig::getMethodChecker,
        this->CurrentStatus,
            "CurrentStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(PackageManagementE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "CurrentStatus")), ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>()), ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PackageManagerStatusType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PackageManagerStatusType>>(ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), PackageManagementE2EConfig::getMethodProtector, PackageManagementE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->GetId, this->Finish, this->Cancel, this->Rollback, this->Activate, this->TransferStart, this->TransferData, this->TransferExit, this->ProcessSwPackage, this->GetSwProcessProgress, this->GetSwClusterChangeInfo, this->DeleteTransfer, this->GetSwClusterInfo, this->GetSwClusterDescription, this->GetSwPackages, this->RevertProcessedSwPackages, this->GetHistory, this->CurrentStatus);
}

PackageManagementProxy::~PackageManagementProxy()
{
    BaseClass::deinit(this->GetId, this->Finish, this->Cancel, this->Rollback, this->Activate, this->TransferStart, this->TransferData, this->TransferExit, this->ProcessSwPackage, this->GetSwProcessProgress, this->GetSwClusterChangeInfo, this->DeleteTransfer, this->GetSwClusterInfo, this->GetSwClusterDescription, this->GetSwPackages, this->RevertProcessedSwPackages, this->GetHistory, this->CurrentStatus);
}

ara::core::Result<ara::com::ServiceHandleContainer<PackageManagementProxy::HandleType>>
PackageManagementProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, PackageManagementCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<PackageManagementProxy::HandleType>>
PackageManagementProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    PackageManagementInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, PackageManagementCfg);
}

ara::core::Result<ara::com::FindServiceHandle> PackageManagementProxy::StartFindService(
    ara::com::FindServiceHandler<PackageManagementProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, PackageManagementCfg);
}

ara::core::Result<ara::com::FindServiceHandle> PackageManagementProxy::StartFindService(
    ara::com::FindServiceHandler<PackageManagementProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    PackageManagementInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, PackageManagementCfg);
}

} // namespace proxy
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
