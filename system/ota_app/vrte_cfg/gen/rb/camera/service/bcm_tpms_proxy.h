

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
 * \\file  bcm_tpms_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for BCM_TPMS
 *
 */ 
#ifndef RB_CAMERA_SERVICE_BCM_TPMS_PROXY_INCLUDED
#define RB_CAMERA_SERVICE_BCM_TPMS_PROXY_INCLUDED


#include "rb/camera/service/bcm_tpms_common.h"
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
using EventNotifySysErr = ara::com::ProxyEvent<TPMS_SysErr>;

using EventNotifyWarnLampSts = ara::com::ProxyEvent<TPMS_WarnLampSts>;

using EventNotifyFLWarnStuc = ara::com::ProxyEvent<TPMS_Warn_S>;

using EventNotifyFRWarnStuc = ara::com::ProxyEvent<TPMS_Warn_S>;

using EventNotifyRLWarnStuc = ara::com::ProxyEvent<TPMS_Warn_S>;

using EventNotifyRRWarnStuc = ara::com::ProxyEvent<TPMS_Warn_S>;

using EventNotifyFLWarnCANEnum = ara::com::ProxyEvent<TPMS_WarnCAN_E>;

using EventNotifyFRWarnCANEnum = ara::com::ProxyEvent<TPMS_WarnCAN_E>;

using EventNotifyRLWarnCANEnum = ara::com::ProxyEvent<TPMS_WarnCAN_E>;

using EventNotifyRRWarnCANEnum = ara::com::ProxyEvent<TPMS_WarnCAN_E>;

using EventNotifyFLTempCANCelcius = ara::com::ProxyEvent<TPMS_TemVal>;

using EventNotifyFRTempCANCelcius = ara::com::ProxyEvent<TPMS_TemVal>;

using EventNotifyRLTempCANCelcius = ara::com::ProxyEvent<TPMS_TemVal>;

using EventNotifyRRTempCANCelcius = ara::com::ProxyEvent<TPMS_TemVal>;

using EventNotifyFLPresCANKPa = ara::com::ProxyEvent<TPMS_PreVal>;

using EventNotifyFRPresCANKPa = ara::com::ProxyEvent<TPMS_PreVal>;

using EventNotifyRLPresCANKPa = ara::com::ProxyEvent<TPMS_PreVal>;

using EventNotifyRRPresCANKPa = ara::com::ProxyEvent<TPMS_PreVal>;

using EventNotifyTestModeSts = ara::com::ProxyEvent<TPMS_TestModeSts>;

} // namespace events

namespace methods
{
using GetSysErr = ara::com::ProxyMethod<OutputgetSysErr>;
using GetWarnLampSts = ara::com::ProxyMethod<OutputgetWarnLampSts>;
using GetFLWarnStuc = ara::com::ProxyMethod<OutputgetFLWarnStuc>;
using GetFRWarnStuc = ara::com::ProxyMethod<OutputgetFRWarnStuc>;
using GetRLWarnStuc = ara::com::ProxyMethod<OutputgetRLWarnStuc>;
using GetRRWarnStuc = ara::com::ProxyMethod<OutputgetRRWarnStuc>;
using GetFLWarnCANEnum = ara::com::ProxyMethod<OutputgetFLWarnCANEnum>;
using GetFRWarnCANEnum = ara::com::ProxyMethod<OutputgetFRWarnCANEnum>;
using GetRLWarnCANEnum = ara::com::ProxyMethod<OutputgetRLWarnCANEnum>;
using GetRRWarnCANEnum = ara::com::ProxyMethod<OutputgetRRWarnCANEnum>;
using GetFLTempCANCelcius = ara::com::ProxyMethod<OutputgetFLTempCANCelcius>;
using GetFRTempCANCelcius = ara::com::ProxyMethod<OutputgetFRTempCANCelcius>;
using GetRLTempCANCelcius = ara::com::ProxyMethod<OutputgetRLTempCANCelcius>;
using GetRRTempCANCelcius = ara::com::ProxyMethod<OutputgetRRTempCANCelcius>;
using GetFLPresCANKPa = ara::com::ProxyMethod<OutputgetFLPresCANKPa>;
using GetFRPresCANKPa = ara::com::ProxyMethod<OutputgetFRPresCANKPa>;
using GetRLPresCANKPa = ara::com::ProxyMethod<OutputgetRLPresCANKPa>;
using GetRRPresCANKPa = ara::com::ProxyMethod<OutputgetRRPresCANKPa>;
} // namespace methods



class BCM_TPMSProxy : private ::com::service_deployment::Proxy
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
    explicit BCM_TPMSProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~BCM_TPMSProxy() override;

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
        ara::com::FindServiceHandler<BCM_TPMSProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<BCM_TPMSProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Events */
    events::EventNotifySysErr EventNotifySysErr{};  
    events::EventNotifyWarnLampSts EventNotifyWarnLampSts{};  
    events::EventNotifyFLWarnStuc EventNotifyFLWarnStuc{};  
    events::EventNotifyFRWarnStuc EventNotifyFRWarnStuc{};  
    events::EventNotifyRLWarnStuc EventNotifyRLWarnStuc{};  
    events::EventNotifyRRWarnStuc EventNotifyRRWarnStuc{};  
    events::EventNotifyFLWarnCANEnum EventNotifyFLWarnCANEnum{};  
    events::EventNotifyFRWarnCANEnum EventNotifyFRWarnCANEnum{};  
    events::EventNotifyRLWarnCANEnum EventNotifyRLWarnCANEnum{};  
    events::EventNotifyRRWarnCANEnum EventNotifyRRWarnCANEnum{};  
    events::EventNotifyFLTempCANCelcius EventNotifyFLTempCANCelcius{};  
    events::EventNotifyFRTempCANCelcius EventNotifyFRTempCANCelcius{};  
    events::EventNotifyRLTempCANCelcius EventNotifyRLTempCANCelcius{};  
    events::EventNotifyRRTempCANCelcius EventNotifyRRTempCANCelcius{};  
    events::EventNotifyFLPresCANKPa EventNotifyFLPresCANKPa{};  
    events::EventNotifyFRPresCANKPa EventNotifyFRPresCANKPa{};  
    events::EventNotifyRLPresCANKPa EventNotifyRLPresCANKPa{};  
    events::EventNotifyRRPresCANKPa EventNotifyRRPresCANKPa{};  
    events::EventNotifyTestModeSts EventNotifyTestModeSts{};  
    /* Methods */ 
    methods::GetSysErr getSysErr{};  
    methods::GetWarnLampSts getWarnLampSts{};  
    methods::GetFLWarnStuc getFLWarnStuc{};  
    methods::GetFRWarnStuc getFRWarnStuc{};  
    methods::GetRLWarnStuc getRLWarnStuc{};  
    methods::GetRRWarnStuc getRRWarnStuc{};  
    methods::GetFLWarnCANEnum getFLWarnCANEnum{};  
    methods::GetFRWarnCANEnum getFRWarnCANEnum{};  
    methods::GetRLWarnCANEnum getRLWarnCANEnum{};  
    methods::GetRRWarnCANEnum getRRWarnCANEnum{};  
    methods::GetFLTempCANCelcius getFLTempCANCelcius{};  
    methods::GetFRTempCANCelcius getFRTempCANCelcius{};  
    methods::GetRLTempCANCelcius getRLTempCANCelcius{};  
    methods::GetRRTempCANCelcius getRRTempCANCelcius{};  
    methods::GetFLPresCANKPa getFLPresCANKPa{};  
    methods::GetFRPresCANKPa getFRPresCANKPa{};  
    methods::GetRLPresCANKPa getRLPresCANKPa{};  
    methods::GetRRPresCANKPa getRRPresCANKPa{};  

};

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb


#endif
