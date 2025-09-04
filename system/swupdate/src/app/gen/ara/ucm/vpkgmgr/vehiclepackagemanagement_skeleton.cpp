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
 * \\file   vehiclepackagemanagement_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for VehiclePackageManagement
 *
 */
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_factory.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_skeleton.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_mapping.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_serializer.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_e2econfig.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_s2smapping.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace ara 
{
using Logger = ::com::utils::Logger;

namespace ucm 
{
using Logger = ::com::utils::Logger;

namespace vpkgmgr 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

VehiclePackageManagementSkeleton::VehiclePackageManagementSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

VehiclePackageManagementSkeleton::VehiclePackageManagementSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    VehiclePackageManagementInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

VehiclePackageManagementSkeleton::VehiclePackageManagementSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void VehiclePackageManagementSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (VehiclePackageManagementCfg.getIpcProvidedServiceInstance() == nullptr)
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
            if (VehiclePackageManagementE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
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
    // (de-)serializers and carriers for VehiclePackageManagement SwPackageInventory
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<SwNameVersionVectorType>> dp_SwPackageInventory_AvailableSoftwarePackages(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SwPackageInventory_AvailableSoftwarePackages>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionVectorType>> adc1p_SwPackageInventory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionVectorType>>(std::move(dp_SwPackageInventory_AvailableSoftwarePackages), std::move( adc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement CancelCampaign
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<bool>> dp_CancelCampaign_DisableCampaign(std::make_unique<vehiclepackagemanagement_SD::Deserializer_CancelCampaign_DisableCampaign>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>> adc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::move(dp_CancelCampaign_DisableCampaign), std::move( adc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement TransferStart
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<SwNameType>> dp_TransferStart_SoftwarePackageName(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferStart_SoftwarePackageName>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SwNameType>> adc1p_TransferStart(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SwNameType>>(std::move(dp_TransferStart_SoftwarePackageName), std::move( adc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement TransferVehiclePackage
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint64_t>> dp_TransferVehiclePackage_size(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferVehiclePackage_size>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferVehiclePackage(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::move(dp_TransferVehiclePackage_size), std::move( adc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement TransferData
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<TransferIdType>> dp_TransferData_transfer_id(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferData_transfer_id>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<ByteVectorType>> dp_TransferData_data(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferData_data>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint64_t>> dp_TransferData_blockCounter(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferData_blockCounter>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::move(dp_TransferData_blockCounter), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>> adc2p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>>(std::move(dp_TransferData_data), std::move( adc1p_TransferData)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> adc3p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::move(dp_TransferData_transfer_id), std::move( adc2p_TransferData)));
    // (de-)serializers and carriers for VehiclePackageManagement TransferExit
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<TransferIdType>> dp_TransferExit_transfer_id(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferExit_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_TransferExit(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::move(dp_TransferExit_transfer_id), std::move( adc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement DeleteTransfer
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<TransferIdType>> dp_DeleteTransfer_transfer_id(std::make_unique<vehiclepackagemanagement_SD::Deserializer_DeleteTransfer_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::move(dp_DeleteTransfer_transfer_id), std::move( adc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement Cancel
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<TransferIdType>> dp_Cancel_transfer_id(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Cancel_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_Cancel(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::move(dp_Cancel_transfer_id), std::move( adc0up)));
    // (de-)serializers and carriers for VehiclePackageManagement GetCampaignHistory
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint64_t>> dp_GetCampaignHistory_timestampGE(std::make_unique<vehiclepackagemanagement_SD::Deserializer_GetCampaignHistory_timestampGE>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint64_t>> dp_GetCampaignHistory_timestampLT(std::make_unique<vehiclepackagemanagement_SD::Deserializer_GetCampaignHistory_timestampLT>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::move(dp_GetCampaignHistory_timestampLT), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>> adc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>>(std::move(dp_GetCampaignHistory_timestampGE), std::move( adc1p_GetCampaignHistory)));
    
    auto& instanceIdentifier = instanceIdContainer_.front();
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, VehiclePackageManagementCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(VehiclePackageManagement::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(VehiclePackageManagementCfg,
        this->executerInstanceSwPackageInventory,
            "SwPackageInventory",
            methodQueue_,
            std::move(adc1p_SwPackageInventory),
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSwPackageInventory>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_SwPackageInventory>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceAllowCampaign,
            "AllowCampaign",
            methodQueue_,
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputAllowCampaign>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_AllowCampaign>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceCancelCampaign,
            "CancelCampaign",
            methodQueue_,
            std::move(adc1p_CancelCampaign),
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancelCampaign>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_CancelCampaign>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceGetSwClusterInfo,
            "GetSwClusterInfo",
            methodQueue_,
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterInfo>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetSwClusterInfo>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceGetSwPackages,
            "GetSwPackages",
            methodQueue_,
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwPackages>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetSwPackages>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceTransferStart,
            "TransferStart",
            methodQueue_,
            std::move(adc1p_TransferStart),
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferStart>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferStart>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceTransferVehiclePackage,
            "TransferVehiclePackage",
            methodQueue_,
            std::move(adc1p_TransferVehiclePackage),
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferVehiclePackage>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferVehiclePackage>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceTransferData,
            "TransferData",
            methodQueue_,
            std::move(adc3p_TransferData),
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferData>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferData>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceTransferExit,
            "TransferExit",
            methodQueue_,
            std::move(adc1p_TransferExit),
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferExit>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferExit>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceDeleteTransfer,
            "DeleteTransfer",
            methodQueue_,
            std::move(adc1p_DeleteTransfer),
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteTransfer>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_DeleteTransfer>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceCancel,
            "Cancel",
            methodQueue_,
            std::move(adc1p_Cancel),
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancel>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Cancel>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceGetCampaignHistory,
            "GetCampaignHistory",
            methodQueue_,
            std::move(adc2p_GetCampaignHistory),
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetCampaignHistory>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetCampaignHistory>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceGetUpgradeResult,
            "GetUpgradeResult",
            methodQueue_,
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetUpgradeResult>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetUpgradeResult>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceActivate,
            "Activate",
            methodQueue_,
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputActivate>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Activate>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceRevert,
            "Revert",
            methodQueue_,
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRevert>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Revert>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceRollback,
            "Rollback",
            methodQueue_,
            VehiclePackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRollback>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Rollback>()),
            VehiclePackageManagementE2EConfig::getMethodProtector,
          this->SafetyConditions,
              "SafetyConditions",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>()),
              VehiclePackageManagementE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyConditions>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              VehiclePackageManagementE2EConfig::getMethodChecker,
              VehiclePackageManagementE2EConfig::getMethodProtector,
              methodQueue_ ,
          this->SafetyState,
              "SafetyState",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>()),
              VehiclePackageManagementE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyState>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              VehiclePackageManagementE2EConfig::getMethodChecker,
              VehiclePackageManagementE2EConfig::getMethodProtector,
              methodQueue_ ,
          this->TransferState,
              "TransferState",
              ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>()),
              VehiclePackageManagementE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferStateType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferStateType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferState>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              VehiclePackageManagementE2EConfig::getMethodChecker,
              VehiclePackageManagementE2EConfig::getMethodProtector,
              methodQueue_ ,
          this->RequestedPackage,
              "RequestedPackage",
              ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>()),
              VehiclePackageManagementE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_RequestedPackage>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              VehiclePackageManagementE2EConfig::getMethodChecker,
              VehiclePackageManagementE2EConfig::getMethodProtector,
              methodQueue_ 
    );

    // Register processing functions for methods
    executerInstanceSwPackageInventory.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::SwPackageInventory, this, std::placeholders::_1  ));
    executerInstanceAllowCampaign.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::AllowCampaign, this ));
    executerInstanceCancelCampaign.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::CancelCampaign, this, std::placeholders::_1  ));
    executerInstanceGetSwClusterInfo.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::GetSwClusterInfo, this ));
    executerInstanceGetSwPackages.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::GetSwPackages, this ));
    executerInstanceTransferStart.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::TransferStart, this, std::placeholders::_1  ));
    executerInstanceTransferVehiclePackage.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::TransferVehiclePackage, this, std::placeholders::_1  ));
    executerInstanceTransferData.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::TransferData, this, std::placeholders::_1 , std::placeholders::_2 , std::placeholders::_3  ));
    executerInstanceTransferExit.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::TransferExit, this, std::placeholders::_1  ));
    executerInstanceDeleteTransfer.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::DeleteTransfer, this, std::placeholders::_1  ));
    executerInstanceCancel.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::Cancel, this, std::placeholders::_1  ));
    executerInstanceGetCampaignHistory.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::GetCampaignHistory, this, std::placeholders::_1 , std::placeholders::_2  ));
    executerInstanceGetUpgradeResult.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::GetUpgradeResult, this ));
    executerInstanceActivate.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::Activate, this ));
    executerInstanceRevert.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::Revert, this ));
    executerInstanceRollback.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::Rollback, this ));

    // Initialize all components
    BaseClass::init(this->executerInstanceSwPackageInventory, this->executerInstanceAllowCampaign, this->executerInstanceCancelCampaign, this->executerInstanceGetSwClusterInfo, this->executerInstanceGetSwPackages, this->executerInstanceTransferStart, this->executerInstanceTransferVehiclePackage, this->executerInstanceTransferData, this->executerInstanceTransferExit, this->executerInstanceDeleteTransfer, this->executerInstanceCancel, this->executerInstanceGetCampaignHistory, this->executerInstanceGetUpgradeResult, this->executerInstanceActivate, this->executerInstanceRevert, this->executerInstanceRollback, this->SafetyConditions, this->SafetyState, this->TransferState, this->RequestedPackage);
}

VehiclePackageManagementSkeleton::~VehiclePackageManagementSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), VehiclePackageManagementCfg);

    BaseClass::deinit(this->executerInstanceSwPackageInventory, this->executerInstanceAllowCampaign, this->executerInstanceCancelCampaign, this->executerInstanceGetSwClusterInfo, this->executerInstanceGetSwPackages, this->executerInstanceTransferStart, this->executerInstanceTransferVehiclePackage, this->executerInstanceTransferData, this->executerInstanceTransferExit, this->executerInstanceDeleteTransfer, this->executerInstanceCancel, this->executerInstanceGetCampaignHistory, this->executerInstanceGetUpgradeResult, this->executerInstanceActivate, this->executerInstanceRevert, this->executerInstanceRollback, this->SafetyConditions, this->SafetyState, this->TransferState, this->RequestedPackage);
}

ara::core::Result<void> VehiclePackageManagementSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->executerInstanceSwPackageInventory, this->executerInstanceAllowCampaign, this->executerInstanceCancelCampaign, this->executerInstanceGetSwClusterInfo, this->executerInstanceGetSwPackages, this->executerInstanceTransferStart, this->executerInstanceTransferVehiclePackage, this->executerInstanceTransferData, this->executerInstanceTransferExit, this->executerInstanceDeleteTransfer, this->executerInstanceCancel, this->executerInstanceGetCampaignHistory, this->executerInstanceGetUpgradeResult, this->executerInstanceActivate, this->executerInstanceRevert, this->executerInstanceRollback, this->SafetyConditions, this->SafetyState, this->TransferState, this->RequestedPackage);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), VehiclePackageManagementCfg);

    return ara::core::Result<void>{};
}

void VehiclePackageManagementSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), VehiclePackageManagementCfg);

    BaseClass::stopOffer(this->executerInstanceSwPackageInventory, this->executerInstanceAllowCampaign, this->executerInstanceCancelCampaign, this->executerInstanceGetSwClusterInfo, this->executerInstanceGetSwPackages, this->executerInstanceTransferStart, this->executerInstanceTransferVehiclePackage, this->executerInstanceTransferData, this->executerInstanceTransferExit, this->executerInstanceDeleteTransfer, this->executerInstanceCancel, this->executerInstanceGetCampaignHistory, this->executerInstanceGetUpgradeResult, this->executerInstanceActivate, this->executerInstanceRevert, this->executerInstanceRollback, this->SafetyConditions, this->SafetyState, this->TransferState, this->RequestedPackage);
}

} // namespace skeleton
} // namespace vpkgmgr
} // namespace ucm
} // namespace ara
