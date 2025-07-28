

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file  packagemanagement_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for PackageManagement
 *
 */ 
#ifndef ARA_UCM_PACKAGEMANAGEMENT_PROXY_INCLUDED
#define ARA_UCM_PACKAGEMANAGEMENT_PROXY_INCLUDED


#include "ara/ucm/packagemanagement_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyField.hpp"
#include "ara/com/ProxyMethod.hpp"

// DDS VRTE-FS option (-dds) option is false

namespace ara 
{
namespace ucm 
{
namespace proxy
{ 


namespace methods
{
using Activate = ara::com::ProxyMethod<OutputActivate>;
using Cancel = ara::com::ProxyMethod<OutputCancel, ara::ucm::TransferIdType>;
using DeleteTransfer = ara::com::ProxyMethod<OutputDeleteTransfer, ara::ucm::TransferIdType>;
using Finish = ara::com::ProxyMethod<OutputFinish>;
using GetHistory = ara::com::ProxyMethod<OutputGetHistory, uint64_t, uint64_t>;
using GetId = ara::com::ProxyMethod<OutputGetId>;
using GetSwClusterChangeInfo = ara::com::ProxyMethod<OutputGetSwClusterChangeInfo>;
using GetSwClusterDescription = ara::com::ProxyMethod<OutputGetSwClusterDescription>;
using GetSwClusterInfo = ara::com::ProxyMethod<OutputGetSwClusterInfo>;
using GetSwPackages = ara::com::ProxyMethod<OutputGetSwPackages>;
using GetSwProcessProgress = ara::com::ProxyMethod<OutputGetSwProcessProgress, ara::ucm::TransferIdType>;
using ProcessSwPackage = ara::com::ProxyMethod<OutputProcessSwPackage, ara::ucm::TransferIdType>;
using RevertProcessedSwPackages = ara::com::ProxyMethod<OutputRevertProcessedSwPackages>;
using Rollback = ara::com::ProxyMethod<OutputRollback>;
using TransferData = ara::com::ProxyMethod<OutputTransferData, ara::ucm::TransferIdType, ara::ucm::ByteVectorType, uint64_t>;
using TransferExit = ara::com::ProxyMethod<OutputTransferExit, ara::ucm::TransferIdType>;
using TransferStart = ara::com::ProxyMethod<OutputTransferStart, uint64_t>;
} // namespace methods

namespace fields
{
// using CurrentStatus = ara::com::ProxyField<ara::ucm::PackageManagementStatusType, true, false, true>;
using CurrentStatus = ara::com::ProxyField<ara::ucm::PackageManagementStatusType>;
} // namespace fields


class PackageManagementProxy : private ::com::service_deployment::Proxy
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
    explicit PackageManagementProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~PackageManagementProxy() override;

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
        ara::com::FindServiceHandler<PackageManagementProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<PackageManagementProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Methods */ 
    methods::Activate Activate{};  
    methods::Cancel Cancel{};  
    methods::DeleteTransfer DeleteTransfer{};  
    methods::Finish Finish{};  
    methods::GetHistory GetHistory{};  
    methods::GetId GetId{};  
    methods::GetSwClusterChangeInfo GetSwClusterChangeInfo{};  
    methods::GetSwClusterDescription GetSwClusterDescription{};  
    methods::GetSwClusterInfo GetSwClusterInfo{};  
    methods::GetSwPackages GetSwPackages{};  
    methods::GetSwProcessProgress GetSwProcessProgress{};  
    methods::ProcessSwPackage ProcessSwPackage{};  
    methods::RevertProcessedSwPackages RevertProcessedSwPackages{};  
    methods::Rollback Rollback{};  
    methods::TransferData TransferData{};  
    methods::TransferExit TransferExit{};  
    methods::TransferStart TransferStart{};  
    /* Fields */ 
    fields::CurrentStatus CurrentStatus{}; 

};

} // namespace proxy
} // namespace ucm
} // namespace ara


#endif
