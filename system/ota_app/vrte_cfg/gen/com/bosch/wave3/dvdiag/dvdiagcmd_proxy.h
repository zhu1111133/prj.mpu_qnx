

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
 * \\file  dvdiagcmd_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for DvDiagCmd
 *
 */ 
#ifndef COM_BOSCH_WAVE3_DVDIAG_DVDIAGCMD_PROXY_INCLUDED
#define COM_BOSCH_WAVE3_DVDIAG_DVDIAGCMD_PROXY_INCLUDED


#include "com/bosch/wave3/dvdiag/dvdiagcmd_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace dvdiag 
{
namespace proxy
{ 


namespace methods
{
using SetLedState = ara::com::ProxyMethod<OutputSetLedState, LED_ID, STATE_OF_LED>;
using GetLedState = ara::com::ProxyMethod<OutputGetLedState, LED_ID>;
using SlayCamera = ara::com::ProxyMethod<OutputSlayCamera>;
using SetCameraTestPattern = ara::com::ProxyMethod<OutputSetCameraTestPattern, CAMERA_ID, TP_STATE>;
using ShowCameraOnDisplay = ara::com::ProxyMethod<OutputShowCameraOnDisplay, CAMERA_ID, DISPLAY_ID>;
using DumpCameraYuv = ara::com::ProxyMethod<OutputDumpCameraYuv, CAMERA_ID>;
using PullCameraYuv = ara::com::ProxyMethod<OutputPullCameraYuv, string, string, string, string, uint32_t>;
using DeleteCameraYuv = ara::com::ProxyMethod<OutputDeleteCameraYuv>;
using CombineAllCamerasToDisplay = ara::com::ProxyMethod<OutputCombineAllCamerasToDisplay, DISPLAY_ID>;
using CombineCameraGroupToDisplay = ara::com::ProxyMethod<OutputCombineCameraGroupToDisplay, CAMERA_GROUP_ID, DISPLAY_ID>;
using StopCameraPreview = ara::com::ProxyMethod<OutputStopCameraPreview>;
using RequestDumpResult = ara::com::ProxyMethod<OutputRequestDumpResult, CAMERA_ID>;
using SetDisplayTestPattern = ara::com::ProxyMethod<OutputSetDisplayTestPattern, DISPLAY_ID, COLOR, TP_STATE>;
using GnssPpsinStatus = ara::com::ProxyMethod<OutputGnssPpsinStatus>;
using GnssAvailableSatellites = ara::com::ProxyMethod<OutputGnssAvailableSatellites>;
using GnssBand = ara::com::ProxyMethod<OutputGnssBand>;
using GnssPositionInfo = ara::com::ProxyMethod<OutputGnssPositionInfo>;
using GnssGyro = ara::com::ProxyMethod<OutputGnssGyro>;
using GnssAccele = ara::com::ProxyMethod<OutputGnssAccele>;
using HsmStatus = ara::com::ProxyMethod<OutputHsmStatus>;
using SetVlan69Ip = ara::com::ProxyMethod<OutputSetVlan69Ip, string>;
using GetPocStatus = ara::com::ProxyMethod<OutputGetPocStatus>;
using SetCpuLoad = ara::com::ProxyMethod<OutputSetCpuLoad, LoadVector>;
using StopCpuLoad = ara::com::ProxyMethod<OutputStopCpuLoad>;
using SetGpuLoad = ara::com::ProxyMethod<OutputSetGpuLoad, LOAD_LEVEL>;
using StopGpuLoad = ara::com::ProxyMethod<OutputStopGpuLoad>;
using SetBpuLoad = ara::com::ProxyMethod<OutputSetBpuLoad, uint8_t>;
using StopBpuLoad = ara::com::ProxyMethod<OutputStopBpuLoad>;
} // namespace methods



class DvDiagCmdProxy : private ::com::service_deployment::Proxy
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
    explicit DvDiagCmdProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~DvDiagCmdProxy() override;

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
        ara::com::FindServiceHandler<DvDiagCmdProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<DvDiagCmdProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Methods */ 
    methods::SetLedState SetLedState{};  
    methods::GetLedState GetLedState{};  
    methods::SlayCamera SlayCamera{};  
    methods::SetCameraTestPattern SetCameraTestPattern{};  
    methods::ShowCameraOnDisplay ShowCameraOnDisplay{};  
    methods::DumpCameraYuv DumpCameraYuv{};  
    methods::PullCameraYuv PullCameraYuv{};  
    methods::DeleteCameraYuv DeleteCameraYuv{};  
    methods::CombineAllCamerasToDisplay CombineAllCamerasToDisplay{};  
    methods::CombineCameraGroupToDisplay CombineCameraGroupToDisplay{};  
    methods::StopCameraPreview StopCameraPreview{};  
    methods::RequestDumpResult RequestDumpResult{};  
    methods::SetDisplayTestPattern SetDisplayTestPattern{};  
    methods::GnssPpsinStatus GnssPpsinStatus{};  
    methods::GnssAvailableSatellites GnssAvailableSatellites{};  
    methods::GnssBand GnssBand{};  
    methods::GnssPositionInfo GnssPositionInfo{};  
    methods::GnssGyro GnssGyro{};  
    methods::GnssAccele GnssAccele{};  
    methods::HsmStatus HsmStatus{};  
    methods::SetVlan69Ip SetVlan69Ip{};  
    methods::GetPocStatus GetPocStatus{};  
    methods::SetCpuLoad SetCpuLoad{};  
    methods::StopCpuLoad StopCpuLoad{};  
    methods::SetGpuLoad SetGpuLoad{};  
    methods::StopGpuLoad StopGpuLoad{};  
    methods::SetBpuLoad SetBpuLoad{};  
    methods::StopBpuLoad StopBpuLoad{};  

};

} // namespace proxy
} // namespace dvdiag
} // namespace wave3
} // namespace bosch
} // namespace com


#endif
