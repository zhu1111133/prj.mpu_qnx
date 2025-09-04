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
 * \\file   svi_diagcleardtc_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for Svi_DiagClearDtc
 *
 */
#include "diag/clear/dtc/svi_diagcleardtc_factory.h"
#include "diag/clear/dtc/svi_diagcleardtc_skeleton.h"
#include "diag/clear/dtc/svi_diagcleardtc_mapping.h"
#include "diag/clear/dtc/svi_diagcleardtc_serializer.h"
#include "diag/clear/dtc/svi_diagcleardtc_e2econfig.h"
#include "diag/clear/dtc/svi_diagcleardtc_s2smapping.h"
#include "diag/clear/dtc/svi_diagcleardtc_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace diag 
{
using Logger = ::com::utils::Logger;

namespace clear 
{
using Logger = ::com::utils::Logger;

namespace dtc 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

Svi_DiagClearDtcSkeleton::Svi_DiagClearDtcSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

Svi_DiagClearDtcSkeleton::Svi_DiagClearDtcSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    Svi_DiagClearDtcInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

Svi_DiagClearDtcSkeleton::Svi_DiagClearDtcSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void Svi_DiagClearDtcSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (Svi_DiagClearDtcCfg.getIpcProvidedServiceInstance() == nullptr)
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
            if (Svi_DiagClearDtcE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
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
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, Svi_DiagClearDtcCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(Svi_DiagClearDtc::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(Svi_DiagClearDtcCfg,
        this->executerInstanceDiagClearDtc,
            "DiagClearDtc",
            methodQueue_,
            Svi_DiagClearDtcE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDiagClearDtc>>(std::make_unique<svi_diagcleardtc_SD::Serializer_Output_DiagClearDtc>()),
            Svi_DiagClearDtcE2EConfig::getMethodProtector
    );

    // Register processing functions for methods
    executerInstanceDiagClearDtc.RegisterProcessingFunction(std::bind(&Svi_DiagClearDtcSkeleton::DiagClearDtc, this ));

    // Initialize all components
    BaseClass::init(this->executerInstanceDiagClearDtc);
}

Svi_DiagClearDtcSkeleton::~Svi_DiagClearDtcSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), Svi_DiagClearDtcCfg);

    BaseClass::deinit(this->executerInstanceDiagClearDtc);
}

ara::core::Result<void> Svi_DiagClearDtcSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->executerInstanceDiagClearDtc);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), Svi_DiagClearDtcCfg);

    return ara::core::Result<void>{};
}

void Svi_DiagClearDtcSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), Svi_DiagClearDtcCfg);

    BaseClass::stopOffer(this->executerInstanceDiagClearDtc);
}

} // namespace skeleton
} // namespace dtc
} // namespace clear
} // namespace diag
