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
 * \\file   vehicledriverapplication_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for VehicleDriverApplication
 *
 */
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_factory.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_skeleton.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_mapping.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_serializer.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_e2econfig.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_s2smapping.h"
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_s2sserializer.h"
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

namespace vdi 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

VehicleDriverApplicationSkeleton::VehicleDriverApplicationSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

VehicleDriverApplicationSkeleton::VehicleDriverApplicationSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    VehicleDriverApplicationInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

VehicleDriverApplicationSkeleton::VehicleDriverApplicationSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void VehicleDriverApplicationSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (VehicleDriverApplicationCfg.getIpcProvidedServiceInstance() == nullptr)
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
            if (VehicleDriverApplicationE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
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
    // (de-)serializers and carriers for VehicleDriverApplication CancelCampaign
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<bool>> dp_CancelCampaign_DisableCampaign(std::make_unique<vehicledriverapplication_SD::Deserializer_CancelCampaign_DisableCampaign>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>> adc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::move(dp_CancelCampaign_DisableCampaign), std::move( adc0up)));
    // (de-)serializers and carriers for VehicleDriverApplication DriverApproval
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<bool>> dp_DriverApproval_Approval(std::make_unique<vehicledriverapplication_SD::Deserializer_DriverApproval_Approval>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>> dp_DriverApproval_SafetyStates(std::make_unique<vehicledriverapplication_SD::Deserializer_DriverApproval_SafetyStates>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>> adc1p_DriverApproval(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::move(dp_DriverApproval_SafetyStates), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, bool, SafetyStatesVectorType>> adc2p_DriverApproval(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, bool, SafetyStatesVectorType>>(std::move(dp_DriverApproval_Approval), std::move( adc1p_DriverApproval)));
    // (de-)serializers and carriers for VehicleDriverApplication GetCampaignHistory
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint64_t>> dp_GetCampaignHistory_timestampGE(std::make_unique<vehicledriverapplication_SD::Deserializer_GetCampaignHistory_timestampGE>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint64_t>> dp_GetCampaignHistory_timestampLT(std::make_unique<vehicledriverapplication_SD::Deserializer_GetCampaignHistory_timestampLT>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::move(dp_GetCampaignHistory_timestampLT), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>> adc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>>(std::move(dp_GetCampaignHistory_timestampGE), std::move( adc1p_GetCampaignHistory)));
    
    auto& instanceIdentifier = instanceIdContainer_.front();
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, VehicleDriverApplicationCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(VehicleDriverApplication::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(VehicleDriverApplicationCfg,
        this->executerInstanceCancelCampaign,
            "CancelCampaign",
            methodQueue_,
            std::move(adc1p_CancelCampaign),
            VehicleDriverApplicationE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancelCampaign>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_CancelCampaign>()),
            VehicleDriverApplicationE2EConfig::getMethodProtector,
        this->executerInstanceAllowCampaign,
            "AllowCampaign",
            methodQueue_,
            VehicleDriverApplicationE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputAllowCampaign>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_AllowCampaign>()),
            VehicleDriverApplicationE2EConfig::getMethodProtector,
        this->executerInstanceDriverApproval,
            "DriverApproval",
            methodQueue_,
            std::move(adc2p_DriverApproval),
            VehicleDriverApplicationE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDriverApproval>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_DriverApproval>()),
            VehicleDriverApplicationE2EConfig::getMethodProtector,
        this->executerInstanceGetCampaignHistory,
            "GetCampaignHistory",
            methodQueue_,
            std::move(adc2p_GetCampaignHistory),
            VehicleDriverApplicationE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetCampaignHistory>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetCampaignHistory>()),
            VehicleDriverApplicationE2EConfig::getMethodProtector,
        this->executerInstanceGetSwClusterDescription,
            "GetSwClusterDescription",
            methodQueue_,
            VehicleDriverApplicationE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterDescription>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwClusterDescription>()),
            VehicleDriverApplicationE2EConfig::getMethodProtector,
        this->executerInstanceGetSwPackageDescription,
            "GetSwPackageDescription",
            methodQueue_,
            VehicleDriverApplicationE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwPackageDescription>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwPackageDescription>()),
            VehicleDriverApplicationE2EConfig::getMethodProtector,
        this->executerInstanceGetSwProcessProgress,
            "GetSwProcessProgress",
            methodQueue_,
            VehicleDriverApplicationE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwProcessProgress>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwProcessProgress>()),
            VehicleDriverApplicationE2EConfig::getMethodProtector,
        this->executerInstanceGetSwTransferProgress,
            "GetSwTransferProgress",
            methodQueue_,
            VehicleDriverApplicationE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwTransferProgress>>(std::make_unique<vehicledriverapplication_SD::Serializer_Output_GetSwTransferProgress>()),
            VehicleDriverApplicationE2EConfig::getMethodProtector,
          this->ApprovalRequired,
              "ApprovalRequired",
              ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>()),
              VehicleDriverApplicationE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<bool>>(std::make_unique<vehicledriverapplication_SD::Serializer_ApprovalRequired>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(ara::com::UniquePtr<::com::serializer::IDeserializer<bool>>(std::make_unique<vehicledriverapplication_SD::Deserializer_ApprovalRequired>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              VehicleDriverApplicationE2EConfig::getMethodChecker,
              VehicleDriverApplicationE2EConfig::getMethodProtector,
              methodQueue_ ,
          this->CampaignState,
              "CampaignState",
              ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>()),
              VehicleDriverApplicationE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Serializer_CampaignState>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, CampaignStateType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, CampaignStateType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<CampaignStateType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_CampaignState>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              VehicleDriverApplicationE2EConfig::getMethodChecker,
              VehicleDriverApplicationE2EConfig::getMethodProtector,
              methodQueue_ ,
          this->SafetyConditions,
              "SafetyConditions",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>()),
              VehicleDriverApplicationE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyConditions>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyConditions>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              VehicleDriverApplicationE2EConfig::getMethodChecker,
              VehicleDriverApplicationE2EConfig::getMethodProtector,
              methodQueue_ ,
          this->SafetyState,
              "SafetyState",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>()),
              VehicleDriverApplicationE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Serializer_SafetyState>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehicledriverapplication_SD::Deserializer_SafetyState>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              VehicleDriverApplicationE2EConfig::getMethodChecker,
              VehicleDriverApplicationE2EConfig::getMethodProtector,
              methodQueue_ 
    );

    // Register processing functions for methods
    executerInstanceCancelCampaign.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::CancelCampaign, this, std::placeholders::_1  ));
    executerInstanceAllowCampaign.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::AllowCampaign, this ));
    executerInstanceDriverApproval.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::DriverApproval, this, std::placeholders::_1 , std::placeholders::_2  ));
    executerInstanceGetCampaignHistory.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::GetCampaignHistory, this, std::placeholders::_1 , std::placeholders::_2  ));
    executerInstanceGetSwClusterDescription.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::GetSwClusterDescription, this ));
    executerInstanceGetSwPackageDescription.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::GetSwPackageDescription, this ));
    executerInstanceGetSwProcessProgress.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::GetSwProcessProgress, this ));
    executerInstanceGetSwTransferProgress.RegisterProcessingFunction(std::bind(&VehicleDriverApplicationSkeleton::GetSwTransferProgress, this ));

    // Initialize all components
    BaseClass::init(this->executerInstanceCancelCampaign, this->executerInstanceAllowCampaign, this->executerInstanceDriverApproval, this->executerInstanceGetCampaignHistory, this->executerInstanceGetSwClusterDescription, this->executerInstanceGetSwPackageDescription, this->executerInstanceGetSwProcessProgress, this->executerInstanceGetSwTransferProgress, this->ApprovalRequired, this->CampaignState, this->SafetyConditions, this->SafetyState);
}

VehicleDriverApplicationSkeleton::~VehicleDriverApplicationSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), VehicleDriverApplicationCfg);

    BaseClass::deinit(this->executerInstanceCancelCampaign, this->executerInstanceAllowCampaign, this->executerInstanceDriverApproval, this->executerInstanceGetCampaignHistory, this->executerInstanceGetSwClusterDescription, this->executerInstanceGetSwPackageDescription, this->executerInstanceGetSwProcessProgress, this->executerInstanceGetSwTransferProgress, this->ApprovalRequired, this->CampaignState, this->SafetyConditions, this->SafetyState);
}

ara::core::Result<void> VehicleDriverApplicationSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->executerInstanceCancelCampaign, this->executerInstanceAllowCampaign, this->executerInstanceDriverApproval, this->executerInstanceGetCampaignHistory, this->executerInstanceGetSwClusterDescription, this->executerInstanceGetSwPackageDescription, this->executerInstanceGetSwProcessProgress, this->executerInstanceGetSwTransferProgress, this->ApprovalRequired, this->CampaignState, this->SafetyConditions, this->SafetyState);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), VehicleDriverApplicationCfg);

    return ara::core::Result<void>{};
}

void VehicleDriverApplicationSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), VehicleDriverApplicationCfg);

    BaseClass::stopOffer(this->executerInstanceCancelCampaign, this->executerInstanceAllowCampaign, this->executerInstanceDriverApproval, this->executerInstanceGetCampaignHistory, this->executerInstanceGetSwClusterDescription, this->executerInstanceGetSwPackageDescription, this->executerInstanceGetSwProcessProgress, this->executerInstanceGetSwTransferProgress, this->ApprovalRequired, this->CampaignState, this->SafetyConditions, this->SafetyState);
}

} // namespace skeleton
} // namespace vdi
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
