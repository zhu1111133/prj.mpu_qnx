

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
 * \\file  tbox_systeminfo_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for TBOX_SystemInfo
 *
 */ 
#ifndef RB_CAMERA_SERVICE_TBOX_SYSTEMINFO_PROXY_INCLUDED
#define RB_CAMERA_SERVICE_TBOX_SYSTEMINFO_PROXY_INCLUDED


#include "rb/camera/service/tbox_systeminfo_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyEvent.hpp"
#include "ara/com/ProxyMethod.hpp"

namespace rb 
{
namespace camera 
{
namespace service 
{
namespace proxy
{ 

namespace events
{
using EventEvent_NetworkStatus = ara::com::ProxyEvent<Struct_NetworkStatus>;

using EventEvent_VehicleDiagStatus = ara::com::ProxyEvent<Struct_VehicleDiagStatus>;

using EventEvent_SimCardRegistraionSts = ara::com::ProxyEvent<Enum_SimCardRegistraionStatus>;

} // namespace events

namespace methods
{
using RR_TBoxVersionInfo = ara::com::ProxyMethod<OutputRR_TBoxVersionInfo>;
using RR_BleModuleInfo = ara::com::ProxyMethod<OutputRR_BleModuleInfo>;
using RR_VIN = ara::com::ProxyMethod<OutputRR_VIN>;
using RR_SIMCardinfo = ara::com::ProxyMethod<OutputRR_SIMCardinfo>;
using RR_IMEIInfo = ara::com::ProxyMethod<OutputRR_IMEIInfo>;
using RR_CallNumberList = ara::com::ProxyMethod<OutputRR_CallNumberList>;
using RR_WorkModel = ara::com::ProxyMethod<OutputRR_WorkModel>;
using RR_CertificateIssuedMark = ara::com::ProxyMethod<OutputRR_CertificateIssuedMark>;
using RR_SetCallNumber = ara::com::ProxyMethod<OutputRR_SetCallNumber, Struct_SetCallNumber1>;
using RR_Cellinfo = ara::com::ProxyMethod<OutputRR_Cellinfo>;
using RR_VehicleDiag = ara::com::ProxyMethod<OutputRR_VehicleDiag>;
using RR_CurrenMonthTalkTime = ara::com::ProxyMethod<OutputRR_CurrenMonthTalkTime>;
using RR_TSPConnectionState = ara::com::ProxyMethod<OutputRR_TSPConnectionState>;
using RR_MicState = ara::com::ProxyMethod<OutputRR_MicState>;
using RR_ECUVersion = ara::com::ProxyMethod<OutputRR_ECUVersion>;
using RR_CanConfig = ara::com::ProxyMethod<OutputRR_CanConfig>;
using RR_KL15State = ara::com::ProxyMethod<OutputRR_KL15State>;
using RR_SPKState = ara::com::ProxyMethod<OutputRR_SPKState>;
using RR_AntState = ara::com::ProxyMethod<OutputRR_AntState>;
using RR_SimCardRegistraionSts = ara::com::ProxyMethod<OutputRR_SimCardRegistraionSts>;
} // namespace methods



class TBOX_SystemInfoProxy : private ::com::service_deployment::Proxy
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
    explicit TBOX_SystemInfoProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~TBOX_SystemInfoProxy() override;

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
        ara::com::FindServiceHandler<TBOX_SystemInfoProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<TBOX_SystemInfoProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Events */
    events::EventEvent_NetworkStatus EventEvent_NetworkStatus{};  
    events::EventEvent_VehicleDiagStatus EventEvent_VehicleDiagStatus{};  
    events::EventEvent_SimCardRegistraionSts EventEvent_SimCardRegistraionSts{};  
    /* Methods */ 
    methods::RR_TBoxVersionInfo RR_TBoxVersionInfo{};  
    methods::RR_BleModuleInfo RR_BleModuleInfo{};  
    methods::RR_VIN RR_VIN{};  
    methods::RR_SIMCardinfo RR_SIMCardinfo{};  
    methods::RR_IMEIInfo RR_IMEIInfo{};  
    methods::RR_CallNumberList RR_CallNumberList{};  
    methods::RR_WorkModel RR_WorkModel{};  
    methods::RR_CertificateIssuedMark RR_CertificateIssuedMark{};  
    methods::RR_SetCallNumber RR_SetCallNumber{};  
    methods::RR_Cellinfo RR_Cellinfo{};  
    methods::RR_VehicleDiag RR_VehicleDiag{};  
    methods::RR_CurrenMonthTalkTime RR_CurrenMonthTalkTime{};  
    methods::RR_TSPConnectionState RR_TSPConnectionState{};  
    methods::RR_MicState RR_MicState{};  
    methods::RR_ECUVersion RR_ECUVersion{};  
    methods::RR_CanConfig RR_CanConfig{};  
    methods::RR_KL15State RR_KL15State{};  
    methods::RR_SPKState RR_SPKState{};  
    methods::RR_AntState RR_AntState{};  
    methods::RR_SimCardRegistraionSts RR_SimCardRegistraionSts{};  

};

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb


#endif
