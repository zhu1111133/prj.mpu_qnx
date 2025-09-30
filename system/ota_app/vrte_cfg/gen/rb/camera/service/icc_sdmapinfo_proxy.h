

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
 * \\file  icc_sdmapinfo_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ICC_SDmapInfo
 *
 */ 
#ifndef RB_CAMERA_SERVICE_ICC_SDMAPINFO_PROXY_INCLUDED
#define RB_CAMERA_SERVICE_ICC_SDMAPINFO_PROXY_INCLUDED


#include "rb/camera/service/icc_sdmapinfo_common.h"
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
using EventNtfSDmapInfo = ara::com::ProxyEvent<ADAS_strt_SDmapInfo>;

using EventNotifyNOA_SDMapPosInfo = ara::com::ProxyEvent<Struct_NOA_SDMapPosInfo>;

using EventNotifyNOA_SDMapStubInfo = ara::com::ProxyEvent<Struct_NOA_SDMapStubInfo>;

using EventNotifyNOA_SDMapSegmentInfo = ara::com::ProxyEvent<Struct_NOA_SDMapSegmentInfo>;

using EventNotifyNOA_SDMapShortInfo = ara::com::ProxyEvent<Struct_NOA_SDMapShortInfo>;

using EventNotifyNOA_SDMapLongInfo = ara::com::ProxyEvent<Struct_NOA_SDMapLongInfo>;

using EventNotifyNOA_SDMapMetaInfo = ara::com::ProxyEvent<Struct_NOA_SDMapMetaInfo>;

using EventNtfSDmapInfo_international = ara::com::ProxyEvent<ADAS_strt_SDmapInfo_international>;

using EventNtfSDmapLaneInfo = ara::com::ProxyEvent<ICC_strt_SDmapLaneInfo>;

} // namespace events




class ICC_SDmapInfoProxy : private ::com::service_deployment::Proxy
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
    explicit ICC_SDmapInfoProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~ICC_SDmapInfoProxy() override;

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
        ara::com::FindServiceHandler<ICC_SDmapInfoProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<ICC_SDmapInfoProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Events */
    events::EventNtfSDmapInfo EventNtfSDmapInfo{};  
    events::EventNotifyNOA_SDMapPosInfo EventNotifyNOA_SDMapPosInfo{};  
    events::EventNotifyNOA_SDMapStubInfo EventNotifyNOA_SDMapStubInfo{};  
    events::EventNotifyNOA_SDMapSegmentInfo EventNotifyNOA_SDMapSegmentInfo{};  
    events::EventNotifyNOA_SDMapShortInfo EventNotifyNOA_SDMapShortInfo{};  
    events::EventNotifyNOA_SDMapLongInfo EventNotifyNOA_SDMapLongInfo{};  
    events::EventNotifyNOA_SDMapMetaInfo EventNotifyNOA_SDMapMetaInfo{};  
    events::EventNtfSDmapInfo_international EventNtfSDmapInfo_international{};  
    events::EventNtfSDmapLaneInfo EventNtfSDmapLaneInfo{};  

};

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb


#endif
