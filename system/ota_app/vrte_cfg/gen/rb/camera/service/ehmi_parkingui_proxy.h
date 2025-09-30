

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
 * \\file  ehmi_parkingui_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for eHMI_ParkingUI
 *
 */ 
#ifndef RB_CAMERA_SERVICE_EHMI_PARKINGUI_PROXY_INCLUDED
#define RB_CAMERA_SERVICE_EHMI_PARKINGUI_PROXY_INCLUDED


#include "rb/camera/service/ehmi_parkingui_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyEvent.hpp"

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
using EventNtfParkingFuncModReq = ara::com::ProxyEvent<ICC_enum_ParkingFuncModReq>;

using EventNtfApaRpaFcnOperating = ara::com::ProxyEvent<ICC_strt_ApaRpaFcnOperating>;

using EventNtfHpaFcnOperating = ara::com::ProxyEvent<ICC_strt_HpaFcnOperating>;

using EventNtfVpaFcnOperating = ara::com::ProxyEvent<ICC_strt_VpaFcnOperating>;

using EventNtfMraFcnOperating = ara::com::ProxyEvent<ICC_enum_MRAOperationId>;

using EventNtfSVSStatus = ara::com::ProxyEvent<ADAS_enum_SVSSts>;

} // namespace events




class EHMI_ParkingUIProxy : private ::com::service_deployment::Proxy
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
    explicit EHMI_ParkingUIProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~EHMI_ParkingUIProxy() override;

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
        ara::com::FindServiceHandler<EHMI_ParkingUIProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<EHMI_ParkingUIProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Events */
    events::EventNtfParkingFuncModReq EventNtfParkingFuncModReq{};  
    events::EventNtfApaRpaFcnOperating EventNtfApaRpaFcnOperating{};  
    events::EventNtfHpaFcnOperating EventNtfHpaFcnOperating{};  
    events::EventNtfVpaFcnOperating EventNtfVpaFcnOperating{};  
    events::EventNtfMraFcnOperating EventNtfMraFcnOperating{};  
    events::EventNtfSVSStatus EventNtfSVSStatus{};  

};

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb


#endif
