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
 * \\file   logserverinterface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for logServerInterface
 *
 */
#include "com/bosch/wave3/logserver/logserverinterface_factory.h"
#include "com/bosch/wave3/logserver/logserverinterface_skeleton.h"
#include "com/bosch/wave3/logserver/logserverinterface_mapping.h"
#include "com/bosch/wave3/logserver/logserverinterface_serializer.h"
#include "com/bosch/wave3/logserver/logserverinterface_e2econfig.h"
#include "com/bosch/wave3/logserver/logserverinterface_s2smapping.h"
#include "com/bosch/wave3/logserver/logserverinterface_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
using Logger = ::com::utils::Logger;

namespace bosch 
{
using Logger = ::com::utils::Logger;

namespace wave3 
{
using Logger = ::com::utils::Logger;

namespace logserver 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

LogServerInterfaceSkeleton::LogServerInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

LogServerInterfaceSkeleton::LogServerInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    LogServerInterfaceInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

LogServerInterfaceSkeleton::LogServerInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void LogServerInterfaceSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (logServerInterfaceCfg.getIpcProvidedServiceInstance() == nullptr)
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
            if (LogServerInterfaceE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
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
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, logServerInterfaceCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(LogServerInterface::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(logServerInterfaceCfg,
        this->executerInstanceclearLog,
            "clearLog",
            methodQueue_,
            LogServerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputclearLog>>(std::make_unique<logserverinterface_SD::Serializer_Output_clearLog>()),
            LogServerInterfaceE2EConfig::getMethodProtector,
        this->executerInstancegetClearLogResult,
            "getClearLogResult",
            methodQueue_,
            LogServerInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputgetClearLogResult>>(std::make_unique<logserverinterface_SD::Serializer_Output_getClearLogResult>()),
            LogServerInterfaceE2EConfig::getMethodProtector
    );

    // Register processing functions for methods
    executerInstanceclearLog.RegisterProcessingFunction(std::bind(&LogServerInterfaceSkeleton::clearLog, this ));
    executerInstancegetClearLogResult.RegisterProcessingFunction(std::bind(&LogServerInterfaceSkeleton::getClearLogResult, this ));

    // Initialize all components
    BaseClass::init(this->executerInstanceclearLog, this->executerInstancegetClearLogResult);
}

LogServerInterfaceSkeleton::~LogServerInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), logServerInterfaceCfg);

    BaseClass::deinit(this->executerInstanceclearLog, this->executerInstancegetClearLogResult);
}

ara::core::Result<void> LogServerInterfaceSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->executerInstanceclearLog, this->executerInstancegetClearLogResult);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), logServerInterfaceCfg);

    return ara::core::Result<void>{};
}

void LogServerInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), logServerInterfaceCfg);

    BaseClass::stopOffer(this->executerInstanceclearLog, this->executerInstancegetClearLogResult);
}

} // namespace skeleton
} // namespace logserver
} // namespace wave3
} // namespace bosch
} // namespace com
