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
 * \\file   triggerin_custom_reset_request_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for TriggerIn_Custom_Reset_Request
 *
 */
#include "ara/sm/triggerin_custom_reset_request_factory.h"
#include "ara/sm/triggerin_custom_reset_request_skeleton.h"
#include "ara/sm/triggerin_custom_reset_request_mapping.h"
#include "ara/sm/triggerin_custom_reset_request_serializer.h"
#include "ara/sm/triggerin_custom_reset_request_e2econfig.h"
#include "ara/sm/triggerin_custom_reset_request_s2smapping.h"
#include "ara/sm/triggerin_custom_reset_request_s2sserializer.h"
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

TriggerIn_Custom_Reset_RequestSkeleton::TriggerIn_Custom_Reset_RequestSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

TriggerIn_Custom_Reset_RequestSkeleton::TriggerIn_Custom_Reset_RequestSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    TriggerIn_Custom_Reset_RequestInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

TriggerIn_Custom_Reset_RequestSkeleton::TriggerIn_Custom_Reset_RequestSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void TriggerIn_Custom_Reset_RequestSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (TriggerIn_Custom_Reset_RequestCfg.getIpcProvidedServiceInstance() == nullptr)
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
            if (TriggerIn_Custom_Reset_RequestE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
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
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, TriggerIn_Custom_Reset_RequestCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(TriggerIn_Custom_Reset_Request::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(TriggerIn_Custom_Reset_RequestCfg,
          this->CustomResetRequest,
              "CustomResetRequest",
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::CustomResetRequestDataType>>(std::make_unique<triggerin_custom_reset_request_SD::Serializer_CustomResetRequest>()),
              TriggerIn_Custom_Reset_RequestE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::CustomResetRequestDataType>>(std::make_unique<triggerin_custom_reset_request_SD::Serializer_CustomResetRequest>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::CustomResetRequestDataType>>(std::make_unique<triggerin_custom_reset_request_SD::Serializer_CustomResetRequest>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::CustomResetRequestDataType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::CustomResetRequestDataType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::CustomResetRequestDataType>>(std::make_unique<triggerin_custom_reset_request_SD::Deserializer_CustomResetRequest>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              TriggerIn_Custom_Reset_RequestE2EConfig::getMethodChecker,
              TriggerIn_Custom_Reset_RequestE2EConfig::getMethodProtector,
              methodQueue_ 
    );


    // Initialize all components
    BaseClass::init(this->CustomResetRequest);
}

TriggerIn_Custom_Reset_RequestSkeleton::~TriggerIn_Custom_Reset_RequestSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), TriggerIn_Custom_Reset_RequestCfg);

    BaseClass::deinit(this->CustomResetRequest);
}

ara::core::Result<void> TriggerIn_Custom_Reset_RequestSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->CustomResetRequest);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), TriggerIn_Custom_Reset_RequestCfg);

    return ara::core::Result<void>{};
}

void TriggerIn_Custom_Reset_RequestSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), TriggerIn_Custom_Reset_RequestCfg);

    BaseClass::stopOffer(this->CustomResetRequest);
}

} // namespace skeleton
} // namespace sm
} // namespace ara
