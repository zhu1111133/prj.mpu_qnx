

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
 * \\file  adcc_parkingfuncinfo_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ADCC_ParkingFuncInfo
 *
 */ 
#ifndef RB_CAMERA_SERVICE_ADCC_PARKINGFUNCINFO_PROXY_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_PARKINGFUNCINFO_PROXY_INCLUDED


#include "rb/camera/service/adcc_parkingfuncinfo_common.h"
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
using EventNtfParkingGenaralInfo = ara::com::ProxyEvent<ADAS_strt_ParkingGenaralInfo>;

using EventNtfAPARPAInfo = ara::com::ProxyEvent<ADAS_strt_APARPAInfo>;

using EventNtfAdvanceParkingInfo = ara::com::ProxyEvent<ADAS_strt_AdvanceParkingInfo>;

using EventNtfHPAPathDetail = ara::com::ProxyEvent<ADAS_arr_HPAPathDetail>;

using EventNtfHPATrainigPathInfo = ara::com::ProxyEvent<ADAS_strt_HPATrainingPathInfo>;

using EventNtfVPASelfBuildMapDate = ara::com::ProxyEvent<ADAS_strt_VPASelfBuildMapDate>;

using EventNtfMRAInfo = ara::com::ProxyEvent<ADAS_strt_MRAInfo>;

using EventNtfMEBInfo = ara::com::ProxyEvent<ADAS_enum_MEBSts>;

using EventNtfMAAInfo = ara::com::ProxyEvent<ADAS_enum_MAASts>;

using EventNtfHPARepalyPathInfo = ara::com::ProxyEvent<ADAS_strt_HPARepalyPathInfo>;

} // namespace events




class ADCC_ParkingFuncInfoProxy : private ::com::service_deployment::Proxy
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
    explicit ADCC_ParkingFuncInfoProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~ADCC_ParkingFuncInfoProxy() override;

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
        ara::com::FindServiceHandler<ADCC_ParkingFuncInfoProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<ADCC_ParkingFuncInfoProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Events */
    events::EventNtfParkingGenaralInfo EventNtfParkingGenaralInfo{};  
    events::EventNtfAPARPAInfo EventNtfAPARPAInfo{};  
    events::EventNtfAdvanceParkingInfo EventNtfAdvanceParkingInfo{};  
    events::EventNtfHPAPathDetail EventNtfHPAPathDetail{};  
    events::EventNtfHPATrainigPathInfo EventNtfHPATrainigPathInfo{};  
    events::EventNtfVPASelfBuildMapDate EventNtfVPASelfBuildMapDate{};  
    events::EventNtfMRAInfo EventNtfMRAInfo{};  
    events::EventNtfMEBInfo EventNtfMEBInfo{};  
    events::EventNtfMAAInfo EventNtfMAAInfo{};  
    events::EventNtfHPARepalyPathInfo EventNtfHPARepalyPathInfo{};  

};

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb


#endif
