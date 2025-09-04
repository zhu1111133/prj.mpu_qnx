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
 * \\file   vehiclestatemanager_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for VehicleStateManager
 *
 */
#include "ara/ucm/pkgmgr/vehiclestatemanager_factory.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_skeleton.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_mapping.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_serializer.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_e2econfig.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_s2smapping.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_s2sserializer.h"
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

VehicleStateManagerSkeleton::VehicleStateManagerSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

VehicleStateManagerSkeleton::VehicleStateManagerSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    VehicleStateManagerInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

VehicleStateManagerSkeleton::VehicleStateManagerSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void VehicleStateManagerSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (VehicleStateManagerCfg.getIpcProvidedServiceInstance() == nullptr)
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
            if (VehicleStateManagerE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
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
    // (de-)serializers and carriers for VehicleStateManager SafetyState
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>> dp_SafetyState_SafetyState(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyState_SafetyState>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>> adc1p_SafetyState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::move(dp_SafetyState_SafetyState), std::move( adc0up)));
    // (de-)serializers and carriers for VehicleStateManager VehicleCheck
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<bool>> dp_VehicleCheck_VehicleCheckResolution(std::make_unique<vehiclestatemanager_SD::Deserializer_VehicleCheck_VehicleCheckResolution>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>> adc1p_VehicleCheck(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::move(dp_VehicleCheck_VehicleCheckResolution), std::move( adc0up)));
    
    auto& instanceIdentifier = instanceIdContainer_.front();
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, VehicleStateManagerCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(VehicleStateManager::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(VehicleStateManagerCfg,
        this->executerInstanceSafetyState,
            "SafetyState",
            methodQueue_,
            std::move(adc1p_SafetyState),
            VehicleStateManagerE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSafetyState>>(std::make_unique<vehiclestatemanager_SD::Serializer_Output_SafetyState>()),
            VehicleStateManagerE2EConfig::getMethodProtector,
        this->executerInstanceVehicleCheck,
            "VehicleCheck",
            methodQueue_,
            std::move(adc1p_VehicleCheck),
            VehicleStateManagerE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputVehicleCheck>>(std::make_unique<vehiclestatemanager_SD::Serializer_Output_VehicleCheck>()),
            VehicleStateManagerE2EConfig::getMethodProtector,
          this->SafetyConditions,
              "SafetyConditions",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>()),
              VehicleStateManagerE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Serializer_SafetyConditions>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclestatemanager_SD::Deserializer_SafetyConditions>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              VehicleStateManagerE2EConfig::getMethodChecker,
              VehicleStateManagerE2EConfig::getMethodProtector,
              methodQueue_ 
    );

    // Register processing functions for methods
    executerInstanceSafetyState.RegisterProcessingFunction(std::bind(&VehicleStateManagerSkeleton::SafetyState, this, std::placeholders::_1  ));
    executerInstanceVehicleCheck.RegisterProcessingFunction(std::bind(&VehicleStateManagerSkeleton::VehicleCheck, this, std::placeholders::_1  ));

    // Initialize all components
    BaseClass::init(this->executerInstanceSafetyState, this->executerInstanceVehicleCheck, this->SafetyConditions);
}

VehicleStateManagerSkeleton::~VehicleStateManagerSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), VehicleStateManagerCfg);

    BaseClass::deinit(this->executerInstanceSafetyState, this->executerInstanceVehicleCheck, this->SafetyConditions);
}

ara::core::Result<void> VehicleStateManagerSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->executerInstanceSafetyState, this->executerInstanceVehicleCheck, this->SafetyConditions);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), VehicleStateManagerCfg);

    return ara::core::Result<void>{};
}

void VehicleStateManagerSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), VehicleStateManagerCfg);

    BaseClass::stopOffer(this->executerInstanceSafetyState, this->executerInstanceVehicleCheck, this->SafetyConditions);
}

} // namespace skeleton
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
