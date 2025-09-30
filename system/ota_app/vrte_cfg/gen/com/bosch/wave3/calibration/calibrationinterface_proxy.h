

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
 * \\file  calibrationinterface_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for CalibrationInterface
 *
 */ 
#ifndef COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_PROXY_INCLUDED
#define COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_PROXY_INCLUDED


#include "com/bosch/wave3/calibration/calibrationinterface_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyEvent.hpp"
#include "ara/com/ProxyMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace calibration 
{
namespace proxy
{ 

namespace events
{
using Xxtrinsic = ara::com::ProxyEvent<com::bosch::wave3::calibration::SensorXxtrinsic>;

using Onlinexxtrinsic = ara::com::ProxyEvent<com::bosch::wave3::calibration::SensorXxtrinsic>;

} // namespace events

namespace methods
{
using EolCalibResultSet = ara::com::ProxyMethod<OutputEolCalibResultSet, com::bosch::wave3::calibration::EolCalibResult>;
using EolCalibResultGet = ara::com::ProxyMethod<OutputEolCalibResultGet>;
using SensorXxtrinsicSet = ara::com::ProxyMethod<OutputSensorXxtrinsicSet, com::bosch::wave3::calibration::SensorXxtrinsic>;
using SensorXxtrinsicGet = ara::com::ProxyMethod<OutputSensorXxtrinsicGet>;
using OnlineSensorXxtrinsicSet = ara::com::ProxyMethod<OutputOnlineSensorXxtrinsicSet, com::bosch::wave3::calibration::SensorXxtrinsic>;
using OnlineSensorXxtrinsicGet = ara::com::ProxyMethod<OutputOnlineSensorXxtrinsicGet>;
using CalibrationFileSet = ara::com::ProxyMethod<OutputcalibrationFileSet, string>;
using CalibrationFileGet = ara::com::ProxyMethod<OutputcalibrationFileGet>;
using ProvisionDataGet = ara::com::ProxyMethod<OutputprovisionDataGet>;
using IMU_Calibrate_ParameterSet = ara::com::ProxyMethod<OutputIMU_Calibrate_ParameterSet, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>;
using IMU_Calibrate_ParameterGet = ara::com::ProxyMethod<OutputIMU_Calibrate_ParameterGet>;
} // namespace methods



class CalibrationInterfaceProxy : private ::com::service_deployment::Proxy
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
    explicit CalibrationInterfaceProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~CalibrationInterfaceProxy() override;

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
        ara::com::FindServiceHandler<CalibrationInterfaceProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<CalibrationInterfaceProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Events */
    events::Xxtrinsic xxtrinsic{};  
    events::Onlinexxtrinsic onlinexxtrinsic{};  
    /* Methods */ 
    methods::EolCalibResultSet EolCalibResultSet{};  
    methods::EolCalibResultGet EolCalibResultGet{};  
    methods::SensorXxtrinsicSet SensorXxtrinsicSet{};  
    methods::SensorXxtrinsicGet SensorXxtrinsicGet{};  
    methods::OnlineSensorXxtrinsicSet OnlineSensorXxtrinsicSet{};  
    methods::OnlineSensorXxtrinsicGet OnlineSensorXxtrinsicGet{};  
    methods::CalibrationFileSet calibrationFileSet{};  
    methods::CalibrationFileGet calibrationFileGet{};  
    methods::ProvisionDataGet provisionDataGet{};  
    methods::IMU_Calibrate_ParameterSet IMU_Calibrate_ParameterSet{};  
    methods::IMU_Calibrate_ParameterGet IMU_Calibrate_ParameterGet{};  

};

} // namespace proxy
} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com


#endif
