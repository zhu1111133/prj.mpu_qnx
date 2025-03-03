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
 * \\file   logserverinterface_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for logServerInterface
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/logserver/logserverinterface_factory.h"
#include "com/bosch/wave3/logserver/logserverinterface_proxy.h"
#include "com/bosch/wave3/logserver/logserverinterface_serializer.h"
#include "com/bosch/wave3/logserver/logserverinterface_mapping.h"
#include "com/bosch/wave3/logserver/logserverinterface_e2econfig.h"
#include "com/bosch/wave3/logserver/logserverinterface_s2smapping.h"
#include "com/bosch/wave3/logserver/logserverinterface_s2sserializer.h"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace logserver 
{
namespace proxy
{

LogServerInterfaceProxy::LogServerInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;

    // Create all components
    this->createProxy(handle, logServerInterfaceCfg,
        this->clearLog,
            "clearLog", LogServerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputclearLog>>(std::make_unique<logserverinterface_SD::Deserializer_Output_clearLog>()),LogServerInterfaceE2EConfig::getMethodChecker,
        this->getClearLogResult,
            "getClearLogResult", LogServerInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetClearLogResult>>(std::make_unique<logserverinterface_SD::Deserializer_Output_getClearLogResult>()),LogServerInterfaceE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->clearLog, this->getClearLogResult);
}

LogServerInterfaceProxy::~LogServerInterfaceProxy()
{
    BaseClass::deinit(this->clearLog, this->getClearLogResult);
}

ara::core::Result<ara::com::ServiceHandleContainer<LogServerInterfaceProxy::HandleType>>
LogServerInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, logServerInterfaceCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<LogServerInterfaceProxy::HandleType>>
LogServerInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    LogServerInterfaceInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, logServerInterfaceCfg);
}

ara::core::Result<ara::com::FindServiceHandle> LogServerInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<LogServerInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, logServerInterfaceCfg);
}

ara::core::Result<ara::com::FindServiceHandle> LogServerInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<LogServerInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    LogServerInterfaceInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, logServerInterfaceCfg);
}

} // namespace proxy
} // namespace logserver
} // namespace wave3
} // namespace bosch
} // namespace com
