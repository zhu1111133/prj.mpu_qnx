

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
 * \\file  enh_trunlight_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Enh_TrunLight
 *
 */ 
#ifndef RB_CAMERA_SERVICE_ENH_TRUNLIGHT_PROXY_INCLUDED
#define RB_CAMERA_SERVICE_ENH_TRUNLIGHT_PROXY_INCLUDED


#include "rb/camera/service/enh_trunlight_common.h"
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
using EventNtf_LHTrunLightSts = ara::com::ProxyEvent<SwitchSts_E>;

using EventNtf_RHTrunLightSts = ara::com::ProxyEvent<SwitchSts_E>;

using EventNtf_DirectionIndLeft = ara::com::ProxyEvent<SwitchSts_E>;

using EventNtf_DirectionIndRight = ara::com::ProxyEvent<SwitchSts_E>;

using EventNotifytFlowLampEnableStatus = ara::com::ProxyEvent<FlowLampEnableStatus>;

using EventNtf_TrunLightSrc = ara::com::ProxyEvent<TrunSrc_E>;

using EventNotifyTrunLightFaults = ara::com::ProxyEvent<LightFaults_E>;

using EventNotifyLHTurnLiDrvSts = ara::com::ProxyEvent<SwitchSts_E>;

using EventNotifyRHTurnLiDrvSts = ara::com::ProxyEvent<SwitchSts_E>;

using EventNotifyCPDClosedWarning = ara::com::ProxyEvent<CPDClosedWarning>;

using EventNotifyCPDEnableStatus = ara::com::ProxyEvent<CPDEnableStatus>;

} // namespace events

namespace methods
{
using RR_Req = ara::com::ProxyMethod<OutputRR_Req, TurnLightReq_S>;
using Get_LHTrunLightSts = ara::com::ProxyMethod<Outputget_LHTrunLightSts>;
using Get_RHTrunLightSts = ara::com::ProxyMethod<Outputget_RHTrunLightSts>;
using Get_DirectionIndLeft = ara::com::ProxyMethod<Outputget_DirectionIndLeft>;
using Get_DirectionIndRight = ara::com::ProxyMethod<Outputget_DirectionIndRight>;
using SetFlowLampEnable = ara::com::ProxyMethod<OutputsetFlowLampEnable, FlowLampEnableStatus>;
using GetFlowLampEnableStatus = ara::com::ProxyMethod<OutputgetFlowLampEnableStatus>;
using Get_TrunLightSrc = ara::com::ProxyMethod<Outputget_TrunLightSrc>;
using GetTrunLightFaults = ara::com::ProxyMethod<OutputgetTrunLightFaults>;
using GetLHTurnLiDrvSts = ara::com::ProxyMethod<OutputgetLHTurnLiDrvSts>;
using GetRHTurnLiDrvSts = ara::com::ProxyMethod<OutputgetRHTurnLiDrvSts>;
using GetCPDEnableStatus = ara::com::ProxyMethod<OutputgetCPDEnableStatus>;
} // namespace methods



class Enh_TrunLightProxy : private ::com::service_deployment::Proxy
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
    explicit Enh_TrunLightProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~Enh_TrunLightProxy() override;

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
        ara::com::FindServiceHandler<Enh_TrunLightProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<Enh_TrunLightProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Events */
    events::EventNtf_LHTrunLightSts EventNtf_LHTrunLightSts{};  
    events::EventNtf_RHTrunLightSts EventNtf_RHTrunLightSts{};  
    events::EventNtf_DirectionIndLeft EventNtf_DirectionIndLeft{};  
    events::EventNtf_DirectionIndRight EventNtf_DirectionIndRight{};  
    events::EventNotifytFlowLampEnableStatus EventNotifytFlowLampEnableStatus{};  
    events::EventNtf_TrunLightSrc EventNtf_TrunLightSrc{};  
    events::EventNotifyTrunLightFaults EventNotifyTrunLightFaults{};  
    events::EventNotifyLHTurnLiDrvSts EventNotifyLHTurnLiDrvSts{};  
    events::EventNotifyRHTurnLiDrvSts EventNotifyRHTurnLiDrvSts{};  
    events::EventNotifyCPDClosedWarning EventNotifyCPDClosedWarning{};  
    events::EventNotifyCPDEnableStatus EventNotifyCPDEnableStatus{};  
    /* Methods */ 
    methods::RR_Req RR_Req{};  
    methods::Get_LHTrunLightSts get_LHTrunLightSts{};  
    methods::Get_RHTrunLightSts get_RHTrunLightSts{};  
    methods::Get_DirectionIndLeft get_DirectionIndLeft{};  
    methods::Get_DirectionIndRight get_DirectionIndRight{};  
    methods::SetFlowLampEnable setFlowLampEnable{};  
    methods::GetFlowLampEnableStatus getFlowLampEnableStatus{};  
    methods::Get_TrunLightSrc get_TrunLightSrc{};  
    methods::GetTrunLightFaults getTrunLightFaults{};  
    methods::GetLHTurnLiDrvSts getLHTurnLiDrvSts{};  
    methods::GetRHTurnLiDrvSts getRHTurnLiDrvSts{};  
    methods::GetCPDEnableStatus getCPDEnableStatus{};  

};

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb


#endif
