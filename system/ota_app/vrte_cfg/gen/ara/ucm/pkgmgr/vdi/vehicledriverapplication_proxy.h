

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
 * \\file  vehicledriverapplication_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VehicleDriverApplication
 *
 */ 
#ifndef ARA_UCM_PKGMGR_VDI_VEHICLEDRIVERAPPLICATION_PROXY_INCLUDED
#define ARA_UCM_PKGMGR_VDI_VEHICLEDRIVERAPPLICATION_PROXY_INCLUDED


#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyField.hpp"
#include "ara/com/ProxyMethod.hpp"

namespace ara 
{
namespace ucm 
{
namespace pkgmgr 
{
namespace vdi 
{
namespace proxy
{ 


namespace methods
{
using CancelCampaign = ara::com::ProxyMethod<OutputCancelCampaign, bool>;
using AllowCampaign = ara::com::ProxyMethod<OutputAllowCampaign>;
using DriverApproval = ara::com::ProxyMethod<OutputDriverApproval, bool, SafetyStatesVectorType>;
using GetCampaignHistory = ara::com::ProxyMethod<OutputGetCampaignHistory, uint64_t, uint64_t>;
using GetSwClusterDescription = ara::com::ProxyMethod<OutputGetSwClusterDescription>;
using GetSwPackageDescription = ara::com::ProxyMethod<OutputGetSwPackageDescription>;
using GetSwProcessProgress = ara::com::ProxyMethod<OutputGetSwProcessProgress>;
using GetSwTransferProgress = ara::com::ProxyMethod<OutputGetSwTransferProgress>;
} // namespace methods

namespace fields
{
// using ApprovalRequired = ara::com::ProxyField<bool, true, false, true>;
using ApprovalRequired = ara::com::ProxyField<bool>;
// using CampaignState = ara::com::ProxyField<CampaignStateType, true, false, true>;
using CampaignState = ara::com::ProxyField<CampaignStateType>;
// using SafetyConditions = ara::com::ProxyField<SafetyConditionsVectorType, true, false, true>;
using SafetyConditions = ara::com::ProxyField<SafetyConditionsVectorType>;
// using SafetyState = ara::com::ProxyField<SafetyStatesVectorType, true, false, true>;
using SafetyState = ara::com::ProxyField<SafetyStatesVectorType>;
} // namespace fields


class VehicleDriverApplicationProxy : private ::com::service_deployment::Proxy
{
    using BaseClass = ::com::service_deployment::Proxy;

public: 
    /**
     * @brief The Proxy's HandleType.
     */
    using HandleType = ::com::ServiceHandle;
    
    /**
     * @brief Construct the proxy with a handle.
     *
     * @param handle The identification of the service the proxy should represent,
     * obtained via (Start-)FindService.
     * 
     * @remark
     * @ID{[SWS_CM_00131]}
     */
    explicit VehicleDriverApplicationProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~VehicleDriverApplicationProxy() override;

    /**
     * @brief Find the available services.
     *
     * FindService is a "one-shot" synchronous find request, which reports the available services at the time of the request.
     *
     * @param instance Which instance of the service to be requested, wildcards may be given (i.e. ara::com::InstanceIdentifier::Any).
     * Default value is wildcard.
     *
     * @return A Result struct encapsulating a list of matching service instances, in case the find request executed succesfully.
     * In case errors occurs during find request, a result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00122]}
     */
    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::com::InstanceIdentifier instance);

    /**
     * @brief Find the available services.
     *
     * FindService is a "one-shot" synchronous find request, which reports the available services at the time of the request.
     *
     * @param specifier Which instance(s) of the service to be requested.
     *
     * @return A Result struct encapsulating a list of of matching service instances, in case the find request executed succesfully.
     * In case errors occurs during find request, a result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00622]}
     */
    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::core::InstanceSpecifier instance);

    /**
     * @brief Start to find the available services.
     *
     * StartFindService allows the registration of a handler, which gets called anytime the service availability changes.
     *
     * @param handler This handler gets called any time the service availability of the services matching the given
     * instance criteria changes. The middleware will continuously monitor
     * the availability of the services and call the handler on any change.
     *
     * @param instance Which instance of the service to be requested, wildcards may be given (i.e. ara::com::InstanceIdentifier::Any).
     * Default value is wildcard.
     *
     * @return A Result struct encapsulating a handle for this request, which shall be used to stop the availability monitoring 
     * and related firing of the given handler (see StopFindService()).
     * In case errors occur during request, a Result containing an error code will be returned.
     * 
     * @ID{[SWS_CM_00123]}
     */
    static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
        ara::com::FindServiceHandler<VehicleDriverApplicationProxy::HandleType> handler,
        ara::com::InstanceIdentifier instance);
       
    /**
     * @brief Start to find the available services.
     *
     * StartFindService allows the registration of a handler, which gets called anytime the service availability changes.
     *
     * @param handler This handler gets called any time the service availability of the services matching the given
     * instance criteria changes. The middleware will continuously monitor
     * the availability of the services and call the handler on any change.
     *
     * @param specifier Which instance(s) of the service to be requested.
     *
     * @return A Result struct encapsulating a handle for this request, which shall be used to stop the availability monitoring 
     * and related firing of the given handler (see StopFindService()).
     * In case errors occur during request, a Result containing an error code will be returned.
     * 
     * @ID{[SWS_CM_00623]}
     */
    static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
        ara::com::FindServiceHandler<VehicleDriverApplicationProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Methods */ 
    methods::CancelCampaign CancelCampaign{};  
    methods::AllowCampaign AllowCampaign{};  
    methods::DriverApproval DriverApproval{};  
    methods::GetCampaignHistory GetCampaignHistory{};  
    methods::GetSwClusterDescription GetSwClusterDescription{};  
    methods::GetSwPackageDescription GetSwPackageDescription{};  
    methods::GetSwProcessProgress GetSwProcessProgress{};  
    methods::GetSwTransferProgress GetSwTransferProgress{};  
    /* Fields */ 
    fields::ApprovalRequired ApprovalRequired{}; 
    fields::CampaignState CampaignState{}; 
    fields::SafetyConditions SafetyConditions{}; 
    fields::SafetyState SafetyState{}; 

};

} // namespace proxy
} // namespace vdi
} // namespace pkgmgr
} // namespace ucm
} // namespace ara


#endif
