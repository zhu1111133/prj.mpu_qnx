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
 * \\file   svi_diagcleardtc_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for Svi_DiagClearDtc
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "diag/clear/dtc/svi_diagcleardtc_factory.h"
#include "diag/clear/dtc/svi_diagcleardtc_proxy.h"
#include "diag/clear/dtc/svi_diagcleardtc_serializer.h"
#include "diag/clear/dtc/svi_diagcleardtc_mapping.h"
#include "diag/clear/dtc/svi_diagcleardtc_e2econfig.h"
#include "diag/clear/dtc/svi_diagcleardtc_s2smapping.h"
#include "diag/clear/dtc/svi_diagcleardtc_s2sserializer.h"

namespace diag 
{
namespace clear 
{
namespace dtc 
{
namespace proxy
{

Svi_DiagClearDtcProxy::Svi_DiagClearDtcProxy(const HandleType& handle): BaseClass::Proxy()
{
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;

    // Create all components
    this->createProxy(handle, Svi_DiagClearDtcCfg,
        this->DiagClearDtc,
            "DiagClearDtc", Svi_DiagClearDtcE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDiagClearDtc>>(std::make_unique<svi_diagcleardtc_SD::Deserializer_Output_DiagClearDtc>()),Svi_DiagClearDtcE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->DiagClearDtc);
}

Svi_DiagClearDtcProxy::~Svi_DiagClearDtcProxy()
{
    BaseClass::deinit(this->DiagClearDtc);
}

ara::core::Result<ara::com::ServiceHandleContainer<Svi_DiagClearDtcProxy::HandleType>>
Svi_DiagClearDtcProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, Svi_DiagClearDtcCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<Svi_DiagClearDtcProxy::HandleType>>
Svi_DiagClearDtcProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    Svi_DiagClearDtcInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, Svi_DiagClearDtcCfg);
}

ara::core::Result<ara::com::FindServiceHandle> Svi_DiagClearDtcProxy::StartFindService(
    ara::com::FindServiceHandler<Svi_DiagClearDtcProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, Svi_DiagClearDtcCfg);
}

ara::core::Result<ara::com::FindServiceHandle> Svi_DiagClearDtcProxy::StartFindService(
    ara::com::FindServiceHandler<Svi_DiagClearDtcProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    Svi_DiagClearDtcInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, Svi_DiagClearDtcCfg);
}

} // namespace proxy
} // namespace dtc
} // namespace clear
} // namespace diag
