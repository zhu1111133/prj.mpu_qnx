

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
 * \\file  sysinfointerface_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for SysInfoInterface
 *
 */ 
#ifndef COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_PROXY_INCLUDED
#define COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_PROXY_INCLUDED


#include "com/bosch/wave3/sysinfo/sysinfointerface_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyEvent.hpp"
#include "ara/com/ProxyMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace sysinfo 
{
namespace proxy
{ 

namespace events
{
using SysInfoEvent = ara::com::ProxyEvent<SysInfo>;

} // namespace events

namespace methods
{
using GetSysInfo = ara::com::ProxyMethod<OutputGetSysInfo>;
using GetSparePartNumber = ara::com::ProxyMethod<OutputGetSparePartNumber>;
using SetSparePartNumber = ara::com::ProxyMethod<OutputSetSparePartNumber, string>;
using GetSoftwarePartNumber = ara::com::ProxyMethod<OutputGetSoftwarePartNumber>;
using SetSoftwarePartNumber = ara::com::ProxyMethod<OutputSetSoftwarePartNumber, string>;
using GetEcuSerialNumber = ara::com::ProxyMethod<OutputGetEcuSerialNumber>;
using SetEcuSerialNumber = ara::com::ProxyMethod<OutputSetEcuSerialNumber, string>;
using GetVinDataIdentifier = ara::com::ProxyMethod<OutputGetVinDataIdentifier>;
using SetVinDataIdentifier = ara::com::ProxyMethod<OutputSetVinDataIdentifier, string>;
using GetProductPartNumber = ara::com::ProxyMethod<OutputGetProductPartNumber>;
using SetProductPartNumber = ara::com::ProxyMethod<OutputSetProductPartNumber, string>;
using GetProductSerialNumber = ara::com::ProxyMethod<OutputGetProductSerialNumber>;
using SetProductSerialNumber = ara::com::ProxyMethod<OutputSetProductSerialNumber, string>;
using GetHardwareNumber = ara::com::ProxyMethod<OutputGetHardwareNumber>;
using SetHardwareNumber = ara::com::ProxyMethod<OutputSetHardwareNumber, string>;
using GetByDID = ara::com::ProxyMethod<OutputGetByDID, string>;
using SetByDID = ara::com::ProxyMethod<OutputSetByDID, string, UNION_Type>;
using GetUpdateInfo = ara::com::ProxyMethod<OutputGetUpdateInfo>;
} // namespace methods



class SysInfoInterfaceProxy : private ::com::service_deployment::Proxy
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
    explicit SysInfoInterfaceProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~SysInfoInterfaceProxy() override;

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
        ara::com::FindServiceHandler<SysInfoInterfaceProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<SysInfoInterfaceProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Events */
    events::SysInfoEvent SysInfoEvent{};  
    /* Methods */ 
    methods::GetSysInfo GetSysInfo{};  
    methods::GetSparePartNumber GetSparePartNumber{};  
    methods::SetSparePartNumber SetSparePartNumber{};  
    methods::GetSoftwarePartNumber GetSoftwarePartNumber{};  
    methods::SetSoftwarePartNumber SetSoftwarePartNumber{};  
    methods::GetEcuSerialNumber GetEcuSerialNumber{};  
    methods::SetEcuSerialNumber SetEcuSerialNumber{};  
    methods::GetVinDataIdentifier GetVinDataIdentifier{};  
    methods::SetVinDataIdentifier SetVinDataIdentifier{};  
    methods::GetProductPartNumber GetProductPartNumber{};  
    methods::SetProductPartNumber SetProductPartNumber{};  
    methods::GetProductSerialNumber GetProductSerialNumber{};  
    methods::SetProductSerialNumber SetProductSerialNumber{};  
    methods::GetHardwareNumber GetHardwareNumber{};  
    methods::SetHardwareNumber SetHardwareNumber{};  
    methods::GetByDID GetByDID{};  
    methods::SetByDID SetByDID{};  
    methods::GetUpdateInfo GetUpdateInfo{};  

};

} // namespace proxy
} // namespace sysinfo
} // namespace wave3
} // namespace bosch
} // namespace com


#endif
