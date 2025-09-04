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
 * \\file   packagemanagement_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for PackageManagement
 *
 */
#include "ara/ucm/pkgmgr/packagemanagement_factory.h"
#include "ara/ucm/pkgmgr/packagemanagement_skeleton.h"
#include "ara/ucm/pkgmgr/packagemanagement_mapping.h"
#include "ara/ucm/pkgmgr/packagemanagement_serializer.h"
#include "ara/ucm/pkgmgr/packagemanagement_e2econfig.h"
#include "ara/ucm/pkgmgr/packagemanagement_s2smapping.h"
#include "ara/ucm/pkgmgr/packagemanagement_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace ara 
{
using Logger = ::com::utils::Logger;

namespace ucm 
{
using Logger = ::com::utils::Logger;

namespace pkgmgr 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

PackageManagementSkeleton::PackageManagementSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

PackageManagementSkeleton::PackageManagementSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    PackageManagementInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

PackageManagementSkeleton::PackageManagementSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void PackageManagementSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (PackageManagementCfg.getIpcProvidedServiceInstance() == nullptr)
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
            if (PackageManagementE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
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
    // (de-)serializers and carriers for PackageManagement Cancel
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<TransferIdType>> dp_Cancel_transfer_id(std::make_unique<packagemanagement_SD::Deserializer_Cancel_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_Cancel(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::move(dp_Cancel_transfer_id), std::move( adc0up)));
    // (de-)serializers and carriers for PackageManagement TransferStart
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint64_t>> dp_TransferStart_size(std::make_unique<packagemanagement_SD::Deserializer_TransferStart_size>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferStart(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::move(dp_TransferStart_size), std::move( adc0up)));
    // (de-)serializers and carriers for PackageManagement TransferData
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<TransferIdType>> dp_TransferData_transfer_id(std::make_unique<packagemanagement_SD::Deserializer_TransferData_transfer_id>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<ByteVectorType>> dp_TransferData_transfer_data(std::make_unique<packagemanagement_SD::Deserializer_TransferData_transfer_data>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint64_t>> dp_TransferData_block_counter(std::make_unique<packagemanagement_SD::Deserializer_TransferData_block_counter>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::move(dp_TransferData_block_counter), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>> adc2p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>>(std::move(dp_TransferData_transfer_data), std::move( adc1p_TransferData)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> adc3p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::move(dp_TransferData_transfer_id), std::move( adc2p_TransferData)));
    // (de-)serializers and carriers for PackageManagement TransferExit
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<TransferIdType>> dp_TransferExit_transfer_id(std::make_unique<packagemanagement_SD::Deserializer_TransferExit_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_TransferExit(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::move(dp_TransferExit_transfer_id), std::move( adc0up)));
    // (de-)serializers and carriers for PackageManagement ProcessSwPackage
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<TransferIdType>> dp_ProcessSwPackage_transfer_id(std::make_unique<packagemanagement_SD::Deserializer_ProcessSwPackage_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_ProcessSwPackage(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::move(dp_ProcessSwPackage_transfer_id), std::move( adc0up)));
    // (de-)serializers and carriers for PackageManagement GetSwProcessProgress
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<TransferIdType>> dp_GetSwProcessProgress_transfer_id(std::make_unique<packagemanagement_SD::Deserializer_GetSwProcessProgress_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_GetSwProcessProgress(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::move(dp_GetSwProcessProgress_transfer_id), std::move( adc0up)));
    // (de-)serializers and carriers for PackageManagement DeleteTransfer
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<TransferIdType>> dp_DeleteTransfer_transfer_id(std::make_unique<packagemanagement_SD::Deserializer_DeleteTransfer_transfer_id>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::move(dp_DeleteTransfer_transfer_id), std::move( adc0up)));
    // (de-)serializers and carriers for PackageManagement GetHistory
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint64_t>> dp_GetHistory_timestampGE(std::make_unique<packagemanagement_SD::Deserializer_GetHistory_timestampGE>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint64_t>> dp_GetHistory_timestampLT(std::make_unique<packagemanagement_SD::Deserializer_GetHistory_timestampLT>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_GetHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::move(dp_GetHistory_timestampLT), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>> adc2p_GetHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>>(std::move(dp_GetHistory_timestampGE), std::move( adc1p_GetHistory)));
    
    auto& instanceIdentifier = instanceIdContainer_.front();
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, PackageManagementCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(PackageManagement::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(PackageManagementCfg,
        this->executerInstanceGetId,
            "GetId",
            methodQueue_,
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetId>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetId>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceFinish,
            "Finish",
            methodQueue_,
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFinish>>(std::make_unique<packagemanagement_SD::Serializer_Output_Finish>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceCancel,
            "Cancel",
            methodQueue_,
            std::move(adc1p_Cancel),
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancel>>(std::make_unique<packagemanagement_SD::Serializer_Output_Cancel>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceRollback,
            "Rollback",
            methodQueue_,
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRollback>>(std::make_unique<packagemanagement_SD::Serializer_Output_Rollback>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceActivate,
            "Activate",
            methodQueue_,
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputActivate>>(std::make_unique<packagemanagement_SD::Serializer_Output_Activate>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceTransferStart,
            "TransferStart",
            methodQueue_,
            std::move(adc1p_TransferStart),
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferStart>>(std::make_unique<packagemanagement_SD::Serializer_Output_TransferStart>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceTransferData,
            "TransferData",
            methodQueue_,
            std::move(adc3p_TransferData),
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferData>>(std::make_unique<packagemanagement_SD::Serializer_Output_TransferData>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceTransferExit,
            "TransferExit",
            methodQueue_,
            std::move(adc1p_TransferExit),
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferExit>>(std::make_unique<packagemanagement_SD::Serializer_Output_TransferExit>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceProcessSwPackage,
            "ProcessSwPackage",
            methodQueue_,
            std::move(adc1p_ProcessSwPackage),
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputProcessSwPackage>>(std::make_unique<packagemanagement_SD::Serializer_Output_ProcessSwPackage>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceGetSwProcessProgress,
            "GetSwProcessProgress",
            methodQueue_,
            std::move(adc1p_GetSwProcessProgress),
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwProcessProgress>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwProcessProgress>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceGetSwClusterChangeInfo,
            "GetSwClusterChangeInfo",
            methodQueue_,
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterChangeInfo>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwClusterChangeInfo>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceDeleteTransfer,
            "DeleteTransfer",
            methodQueue_,
            std::move(adc1p_DeleteTransfer),
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteTransfer>>(std::make_unique<packagemanagement_SD::Serializer_Output_DeleteTransfer>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceGetSwClusterInfo,
            "GetSwClusterInfo",
            methodQueue_,
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterInfo>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwClusterInfo>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceGetSwClusterDescription,
            "GetSwClusterDescription",
            methodQueue_,
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterDescription>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwClusterDescription>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceGetSwPackages,
            "GetSwPackages",
            methodQueue_,
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwPackages>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwPackages>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceRevertProcessedSwPackages,
            "RevertProcessedSwPackages",
            methodQueue_,
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRevertProcessedSwPackages>>(std::make_unique<packagemanagement_SD::Serializer_Output_RevertProcessedSwPackages>()),
            PackageManagementE2EConfig::getMethodProtector,
        this->executerInstanceGetHistory,
            "GetHistory",
            methodQueue_,
            std::move(adc2p_GetHistory),
            PackageManagementE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHistory>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetHistory>()),
            PackageManagementE2EConfig::getMethodProtector,
          this->CurrentStatus,
              "CurrentStatus",
              ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>()),
              PackageManagementE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PackageManagerStatusType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PackageManagerStatusType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              PackageManagementE2EConfig::getMethodChecker,
              PackageManagementE2EConfig::getMethodProtector,
              methodQueue_ 
    );

    // Register processing functions for methods
    executerInstanceGetId.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetId, this ));
    executerInstanceFinish.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::Finish, this ));
    executerInstanceCancel.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::Cancel, this, std::placeholders::_1  ));
    executerInstanceRollback.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::Rollback, this ));
    executerInstanceActivate.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::Activate, this ));
    executerInstanceTransferStart.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::TransferStart, this, std::placeholders::_1  ));
    executerInstanceTransferData.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::TransferData, this, std::placeholders::_1 , std::placeholders::_2 , std::placeholders::_3  ));
    executerInstanceTransferExit.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::TransferExit, this, std::placeholders::_1  ));
    executerInstanceProcessSwPackage.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::ProcessSwPackage, this, std::placeholders::_1  ));
    executerInstanceGetSwProcessProgress.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetSwProcessProgress, this, std::placeholders::_1  ));
    executerInstanceGetSwClusterChangeInfo.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetSwClusterChangeInfo, this ));
    executerInstanceDeleteTransfer.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::DeleteTransfer, this, std::placeholders::_1  ));
    executerInstanceGetSwClusterInfo.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetSwClusterInfo, this ));
    executerInstanceGetSwClusterDescription.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetSwClusterDescription, this ));
    executerInstanceGetSwPackages.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetSwPackages, this ));
    executerInstanceRevertProcessedSwPackages.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::RevertProcessedSwPackages, this ));
    executerInstanceGetHistory.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetHistory, this, std::placeholders::_1 , std::placeholders::_2  ));

    // Initialize all components
    BaseClass::init(this->executerInstanceGetId, this->executerInstanceFinish, this->executerInstanceCancel, this->executerInstanceRollback, this->executerInstanceActivate, this->executerInstanceTransferStart, this->executerInstanceTransferData, this->executerInstanceTransferExit, this->executerInstanceProcessSwPackage, this->executerInstanceGetSwProcessProgress, this->executerInstanceGetSwClusterChangeInfo, this->executerInstanceDeleteTransfer, this->executerInstanceGetSwClusterInfo, this->executerInstanceGetSwClusterDescription, this->executerInstanceGetSwPackages, this->executerInstanceRevertProcessedSwPackages, this->executerInstanceGetHistory, this->CurrentStatus);
}

PackageManagementSkeleton::~PackageManagementSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), PackageManagementCfg);

    BaseClass::deinit(this->executerInstanceGetId, this->executerInstanceFinish, this->executerInstanceCancel, this->executerInstanceRollback, this->executerInstanceActivate, this->executerInstanceTransferStart, this->executerInstanceTransferData, this->executerInstanceTransferExit, this->executerInstanceProcessSwPackage, this->executerInstanceGetSwProcessProgress, this->executerInstanceGetSwClusterChangeInfo, this->executerInstanceDeleteTransfer, this->executerInstanceGetSwClusterInfo, this->executerInstanceGetSwClusterDescription, this->executerInstanceGetSwPackages, this->executerInstanceRevertProcessedSwPackages, this->executerInstanceGetHistory, this->CurrentStatus);
}

ara::core::Result<void> PackageManagementSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->executerInstanceGetId, this->executerInstanceFinish, this->executerInstanceCancel, this->executerInstanceRollback, this->executerInstanceActivate, this->executerInstanceTransferStart, this->executerInstanceTransferData, this->executerInstanceTransferExit, this->executerInstanceProcessSwPackage, this->executerInstanceGetSwProcessProgress, this->executerInstanceGetSwClusterChangeInfo, this->executerInstanceDeleteTransfer, this->executerInstanceGetSwClusterInfo, this->executerInstanceGetSwClusterDescription, this->executerInstanceGetSwPackages, this->executerInstanceRevertProcessedSwPackages, this->executerInstanceGetHistory, this->CurrentStatus);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), PackageManagementCfg);

    return ara::core::Result<void>{};
}

void PackageManagementSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), PackageManagementCfg);

    BaseClass::stopOffer(this->executerInstanceGetId, this->executerInstanceFinish, this->executerInstanceCancel, this->executerInstanceRollback, this->executerInstanceActivate, this->executerInstanceTransferStart, this->executerInstanceTransferData, this->executerInstanceTransferExit, this->executerInstanceProcessSwPackage, this->executerInstanceGetSwProcessProgress, this->executerInstanceGetSwClusterChangeInfo, this->executerInstanceDeleteTransfer, this->executerInstanceGetSwClusterInfo, this->executerInstanceGetSwClusterDescription, this->executerInstanceGetSwPackages, this->executerInstanceRevertProcessedSwPackages, this->executerInstanceGetHistory, this->CurrentStatus);
}

} // namespace skeleton
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
