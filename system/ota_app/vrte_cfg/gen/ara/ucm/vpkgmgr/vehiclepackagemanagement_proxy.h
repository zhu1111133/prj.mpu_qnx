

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
 * \\file  vehiclepackagemanagement_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VehiclePackageManagement
 *
 */ 
#ifndef ARA_UCM_VPKGMGR_VEHICLEPACKAGEMANAGEMENT_PROXY_INCLUDED
#define ARA_UCM_VPKGMGR_VEHICLEPACKAGEMANAGEMENT_PROXY_INCLUDED


#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyField.hpp"
#include "ara/com/ProxyMethod.hpp"

namespace ara 
{
namespace ucm 
{
namespace vpkgmgr 
{
namespace proxy
{ 


namespace methods
{
using SwPackageInventory = ara::com::ProxyMethod<OutputSwPackageInventory, SwNameVersionVectorType>;
using AllowCampaign = ara::com::ProxyMethod<OutputAllowCampaign>;
using CancelCampaign = ara::com::ProxyMethod<OutputCancelCampaign, bool>;
using GetSwClusterInfo = ara::com::ProxyMethod<OutputGetSwClusterInfo>;
using GetSwPackages = ara::com::ProxyMethod<OutputGetSwPackages>;
using TransferStart = ara::com::ProxyMethod<OutputTransferStart, SwNameType>;
using TransferVehiclePackage = ara::com::ProxyMethod<OutputTransferVehiclePackage, uint64_t>;
using TransferData = ara::com::ProxyMethod<OutputTransferData, TransferIdType, ByteVectorType, uint64_t>;
using TransferExit = ara::com::ProxyMethod<OutputTransferExit, TransferIdType>;
using DeleteTransfer = ara::com::ProxyMethod<OutputDeleteTransfer, TransferIdType>;
using Cancel = ara::com::ProxyMethod<OutputCancel, TransferIdType>;
using GetCampaignHistory = ara::com::ProxyMethod<OutputGetCampaignHistory, uint64_t, uint64_t>;
using GetUpgradeResult = ara::com::ProxyMethod<OutputGetUpgradeResult>;
using Activate = ara::com::ProxyMethod<OutputActivate>;
using Finish = ara::com::ProxyMethod<OutputFinish>;
using Revert = ara::com::ProxyMethod<OutputRevert>;
using Rollback = ara::com::ProxyMethod<OutputRollback>;
} // namespace methods

namespace fields
{
// using SafetyConditions = ara::com::ProxyField<SafetyConditionsVectorType, true, false, true>;
using SafetyConditions = ara::com::ProxyField<SafetyConditionsVectorType>;
// using SafetyState = ara::com::ProxyField<SafetyStatesVectorType, true, false, true>;
using SafetyState = ara::com::ProxyField<SafetyStatesVectorType>;
// using TransferState = ara::com::ProxyField<TransferStateType, true, false, true>;
using TransferState = ara::com::ProxyField<TransferStateType>;
// using RequestedPackage = ara::com::ProxyField<SwNameVersionType, true, false, true>;
using RequestedPackage = ara::com::ProxyField<SwNameVersionType>;
} // namespace fields


class VehiclePackageManagementProxy : private ::com::service_deployment::Proxy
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
    explicit VehiclePackageManagementProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~VehiclePackageManagementProxy() override;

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
        ara::com::FindServiceHandler<VehiclePackageManagementProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<VehiclePackageManagementProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Methods */ 
    methods::SwPackageInventory SwPackageInventory{};  
    methods::AllowCampaign AllowCampaign{};  
    methods::CancelCampaign CancelCampaign{};  
    methods::GetSwClusterInfo GetSwClusterInfo{};  
    methods::GetSwPackages GetSwPackages{};  
    methods::TransferStart TransferStart{};  
    methods::TransferVehiclePackage TransferVehiclePackage{};  
    methods::TransferData TransferData{};  
    methods::TransferExit TransferExit{};  
    methods::DeleteTransfer DeleteTransfer{};  
    methods::Cancel Cancel{};  
    methods::GetCampaignHistory GetCampaignHistory{};  
    methods::GetUpgradeResult GetUpgradeResult{};  
    methods::Activate Activate{};  
    methods::Finish Finish{};  
    methods::Revert Revert{};  
    methods::Rollback Rollback{};  
    /* Fields */ 
    fields::SafetyConditions SafetyConditions{}; 
    fields::SafetyState SafetyState{}; 
    fields::TransferState TransferState{}; 
    fields::RequestedPackage RequestedPackage{}; 

};

} // namespace proxy
} // namespace vpkgmgr
} // namespace ucm
} // namespace ara


#endif
