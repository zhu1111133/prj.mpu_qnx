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
 * \\file   triggerout_ecustatenotifier_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for TriggerOut_EcuStateNotifier
 *
 */
#include "ara/sm/triggerout_ecustatenotifier_factory.h"
#include "ara/sm/triggerout_ecustatenotifier_skeleton.h"
#include "ara/sm/triggerout_ecustatenotifier_mapping.h"
#include "ara/sm/triggerout_ecustatenotifier_serializer.h"
#include "ara/sm/triggerout_ecustatenotifier_e2econfig.h"
#include "ara/sm/triggerout_ecustatenotifier_s2smapping.h"
#include "ara/sm/triggerout_ecustatenotifier_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace ara 
{
using Logger = ::com::utils::Logger;

namespace sm 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

TriggerOut_EcuStateNotifierSkeleton::TriggerOut_EcuStateNotifierSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

TriggerOut_EcuStateNotifierSkeleton::TriggerOut_EcuStateNotifierSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    TriggerOut_EcuStateNotifierInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

TriggerOut_EcuStateNotifierSkeleton::TriggerOut_EcuStateNotifierSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void TriggerOut_EcuStateNotifierSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (TriggerOut_EcuStateNotifierCfg.getIpcProvidedServiceInstance() == nullptr)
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
            if (TriggerOut_EcuStateNotifierE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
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
    
    auto& instanceIdentifier = instanceIdContainer_.front();
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, TriggerOut_EcuStateNotifierCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(TriggerOut_EcuStateNotifier::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(TriggerOut_EcuStateNotifierCfg,
          this->EcuModeTriggerOut,
              "EcuModeTriggerOut",
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::EcuModeType>>(std::make_unique<triggerout_ecustatenotifier_SD::Serializer_EcuModeTriggerOut>()),
              TriggerOut_EcuStateNotifierE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::EcuModeType>>(std::make_unique<triggerout_ecustatenotifier_SD::Serializer_EcuModeTriggerOut>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::EcuModeType>>(std::make_unique<triggerout_ecustatenotifier_SD::Serializer_EcuModeTriggerOut>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::EcuModeType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::EcuModeType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::EcuModeType>>(std::make_unique<triggerout_ecustatenotifier_SD::Deserializer_EcuModeTriggerOut>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              TriggerOut_EcuStateNotifierE2EConfig::getMethodChecker,
              TriggerOut_EcuStateNotifierE2EConfig::getMethodProtector,
              methodQueue_ 
    );


    // Initialize all components
    BaseClass::init(this->EcuModeTriggerOut);
}

TriggerOut_EcuStateNotifierSkeleton::~TriggerOut_EcuStateNotifierSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), TriggerOut_EcuStateNotifierCfg);

    BaseClass::deinit(this->EcuModeTriggerOut);
}

ara::core::Result<void> TriggerOut_EcuStateNotifierSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->EcuModeTriggerOut);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), TriggerOut_EcuStateNotifierCfg);

    return ara::core::Result<void>{};
}

void TriggerOut_EcuStateNotifierSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), TriggerOut_EcuStateNotifierCfg);

    BaseClass::stopOffer(this->EcuModeTriggerOut);
}

} // namespace skeleton
} // namespace sm
} // namespace ara
