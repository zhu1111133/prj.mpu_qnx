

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
 * \\file  enh_highbeam_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Enh_HighBeam
 *
 */ 
#ifndef RB_CAMERA_SERVICE_ENH_HIGHBEAM_PROXY_INCLUDED
#define RB_CAMERA_SERVICE_ENH_HIGHBEAM_PROXY_INCLUDED


#include "rb/camera/service/enh_highbeam_common.h"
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
using EventNtf_HighBeamSt = ara::com::ProxyEvent<SwitchSts_E>;

using EventNotifyHighBeamFaults = ara::com::ProxyEvent<LightFaults_E>;

using EventNotifyHMASwSts = ara::com::ProxyEvent<HMASwSts_E>;

} // namespace events

namespace methods
{
using RR_Req = ara::com::ProxyMethod<OutputRR_Req, HighBeamReq_S>;
using Get_HighBeamSts = ara::com::ProxyMethod<Outputget_HighBeamSts>;
using GetHighBeamFaults = ara::com::ProxyMethod<OutputgetHighBeamFaults>;
using GetHMASwSts = ara::com::ProxyMethod<OutputgetHMASwSts>;
using SetHMASwSts = ara::com::ProxyMethod<OutputSetHMASwSts, HMASwSts_E>;
} // namespace methods



class Enh_HighBeamProxy : private ::com::service_deployment::Proxy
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
    explicit Enh_HighBeamProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~Enh_HighBeamProxy() override;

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
        ara::com::FindServiceHandler<Enh_HighBeamProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<Enh_HighBeamProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Events */
    events::EventNtf_HighBeamSt EventNtf_HighBeamSt{};  
    events::EventNotifyHighBeamFaults EventNotifyHighBeamFaults{};  
    events::EventNotifyHMASwSts EventNotifyHMASwSts{};  
    /* Methods */ 
    methods::RR_Req RR_Req{};  
    methods::Get_HighBeamSts get_HighBeamSts{};  
    methods::GetHighBeamFaults getHighBeamFaults{};  
    methods::GetHMASwSts getHMASwSts{};  
    methods::SetHMASwSts SetHMASwSts{};  

};

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb


#endif
