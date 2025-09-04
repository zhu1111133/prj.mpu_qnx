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
 * \\file   triggerinout_sysmoderequest_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for TriggerInOut_SysModeRequest
 *
 */
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_factory.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_skeleton.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_mapping.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_serializer.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_e2econfig.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_s2smapping.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace ara 
{
using Logger = ::com::utils::Logger;

namespace sm 
{
using Logger = ::com::utils::Logger;

namespace sysmode_request 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

TriggerInOut_SysModeRequestSkeleton::TriggerInOut_SysModeRequestSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

TriggerInOut_SysModeRequestSkeleton::TriggerInOut_SysModeRequestSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    TriggerInOut_SysModeRequestInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

TriggerInOut_SysModeRequestSkeleton::TriggerInOut_SysModeRequestSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void TriggerInOut_SysModeRequestSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (TriggerInOut_SysModeRequestCfg.getIpcProvidedServiceInstance() == nullptr)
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
            if (TriggerInOut_SysModeRequestE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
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
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, TriggerInOut_SysModeRequestCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(TriggerInOut_SysModeRequest::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(TriggerInOut_SysModeRequestCfg,
          this->SysModeRequest,
              "SysModeRequest",
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>()),
              TriggerInOut_SysModeRequestE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              TriggerInOut_SysModeRequestE2EConfig::getMethodChecker,
              TriggerInOut_SysModeRequestE2EConfig::getMethodProtector,
              methodQueue_ ,
          this->SysModeRequestResult,
              "SysModeRequestResult",
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>()),
              TriggerInOut_SysModeRequestE2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeInfo>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeInfo>>(ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              TriggerInOut_SysModeRequestE2EConfig::getMethodChecker,
              TriggerInOut_SysModeRequestE2EConfig::getMethodProtector,
              methodQueue_ 
    );


    // Initialize all components
    BaseClass::init(this->SysModeRequest, this->SysModeRequestResult);
}

TriggerInOut_SysModeRequestSkeleton::~TriggerInOut_SysModeRequestSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), TriggerInOut_SysModeRequestCfg);

    BaseClass::deinit(this->SysModeRequest, this->SysModeRequestResult);
}

ara::core::Result<void> TriggerInOut_SysModeRequestSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->SysModeRequest, this->SysModeRequestResult);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), TriggerInOut_SysModeRequestCfg);

    return ara::core::Result<void>{};
}

void TriggerInOut_SysModeRequestSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), TriggerInOut_SysModeRequestCfg);

    BaseClass::stopOffer(this->SysModeRequest, this->SysModeRequestResult);
}

} // namespace skeleton
} // namespace sysmode_request
} // namespace sm
} // namespace ara
