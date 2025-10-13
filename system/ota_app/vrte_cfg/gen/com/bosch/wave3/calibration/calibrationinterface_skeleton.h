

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
 * \\file  calibrationinterface_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for CalibrationInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_SKELETON_H_INCLUDED
#define COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_SKELETON_H_INCLUDED


#include "com/bosch/wave3/calibration/calibrationinterface_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonEvent.hpp"
#include "ara/com/SkeletonMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace calibration 
{
namespace skeleton {

/** 
 * @brief To separate all the events they are encapsulated in a namespace called Events.
 */
namespace events {
     
     using Xxtrinsic = ara::com::SkeletonEvent<com::bosch::wave3::calibration::SensorXxtrinsic>;
     using Onlinexxtrinsic = ara::com::SkeletonEvent<com::bosch::wave3::calibration::SensorXxtrinsic>;
     
} // namespace events

/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassEolCalibResultSet = ara::com::SkeletonMethod<OutputEolCalibResultSet, com::bosch::wave3::calibration::EolCalibResult>;
using ExecuterClassEolCalibResultGet = ara::com::SkeletonMethod<OutputEolCalibResultGet>;
using ExecuterClassSensorXxtrinsicSet = ara::com::SkeletonMethod<OutputSensorXxtrinsicSet, com::bosch::wave3::calibration::SensorXxtrinsic>;
using ExecuterClassSensorXxtrinsicGet = ara::com::SkeletonMethod<OutputSensorXxtrinsicGet>;
using ExecuterClassOnlineSensorXxtrinsicSet = ara::com::SkeletonMethod<OutputOnlineSensorXxtrinsicSet, com::bosch::wave3::calibration::SensorXxtrinsic>;
using ExecuterClassOnlineSensorXxtrinsicGet = ara::com::SkeletonMethod<OutputOnlineSensorXxtrinsicGet>;
using ExecuterClasscalibrationFileSet = ara::com::SkeletonMethod<OutputcalibrationFileSet, string>;
using ExecuterClasscalibrationFileGet = ara::com::SkeletonMethod<OutputcalibrationFileGet>;
using ExecuterClassprovisionDataGet = ara::com::SkeletonMethod<OutputprovisionDataGet>;
using ExecuterClassIMU_Calibrate_ParameterSet = ara::com::SkeletonMethod<OutputIMU_Calibrate_ParameterSet, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>;
using ExecuterClassIMU_Calibrate_ParameterGet = ara::com::SkeletonMethod<OutputIMU_Calibrate_ParameterGet>;
} // namespace methods



class CalibrationInterfaceSkeleton : private ::com::service_deployment::SkeletonWithMethods<11> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<11>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using EolCalibResultSetOutput = OutputEolCalibResultSet;
    using EolCalibResultGetOutput = OutputEolCalibResultGet;
    using SensorXxtrinsicSetOutput = OutputSensorXxtrinsicSet;
    using SensorXxtrinsicGetOutput = OutputSensorXxtrinsicGet;
    using OnlineSensorXxtrinsicSetOutput = OutputOnlineSensorXxtrinsicSet;
    using OnlineSensorXxtrinsicGetOutput = OutputOnlineSensorXxtrinsicGet;
    using calibrationFileSetOutput = OutputcalibrationFileSet;
    using calibrationFileGetOutput = OutputcalibrationFileGet;
    using provisionDataGetOutput = OutputprovisionDataGet;
    using IMU_Calibrate_ParameterSetOutput = OutputIMU_Calibrate_ParameterSet;
    using IMU_Calibrate_ParameterGetOutput = OutputIMU_Calibrate_ParameterGet;
    
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
    
    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceIdentifier
     *
     * @param instanceID Uniquely identifies what service will be created. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00130]}
     */
    CalibrationInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceSpecifier
     *
     * @param instanceSpec Uniquely identifies what service will be created. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00152]}
     */
    CalibrationInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceIdentifierContainer
     *
     * @param instanceIDs The container holds a list of InstanceIdentifier. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00153]}
     */
    CalibrationInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~CalibrationInterfaceSkeleton() override;
            
    /**
     * @brief Offer the service instance.
     *
     * Offers a service to the applications. Method is idempotent - could be called repeatedly.
     *
     * @return A ComErrc::kFieldValueIsNotValid error is returned if the offered service contains a Field, and the field value is not valid.
     * Additionally, the service shall not be offered.
     *
     * @ID{[SWS_CM_00101]}
     */
    ara::core::Result<void> OfferService();
            
     /**
      * @brief Stop Offering the service instance.
      *
      * Stops offering a service to the applications. Method is idempotent - could be called repeatedly.
      *
      * @ID{[SWS_CM_00111]}
      */
    void StopOfferService();
 
    /* Events */
    events::Xxtrinsic xxtrinsic{};
    events::Onlinexxtrinsic onlinexxtrinsic{};

    /**
     * @brief Method functions.
     *
     * A pure virtual method shall be defined inside the specific ServiceSkeleton class for each provided method of the service.
     * The name of this method and its parameters are derived from the signature of the provided service method.
     * The service method input parameters shall become input parameters of the respective method defined inside the ServiceSkeleton class.
     * An Output type combining the possible output parameters shall be provided inside the ServiceSkeleton class.
     *
     * @return The method shall return an ara::core::Future object wrapping the output parameters as result.
     * 
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual ara::core::Future<OutputEolCalibResultSet> EolCalibResultSet(const com::bosch::wave3::calibration::EolCalibResult data) = 0;
      virtual ara::core::Future<OutputEolCalibResultGet> EolCalibResultGet() = 0;
      virtual ara::core::Future<OutputSensorXxtrinsicSet> SensorXxtrinsicSet(const com::bosch::wave3::calibration::SensorXxtrinsic data) = 0;
      virtual ara::core::Future<OutputSensorXxtrinsicGet> SensorXxtrinsicGet() = 0;
      virtual ara::core::Future<OutputOnlineSensorXxtrinsicSet> OnlineSensorXxtrinsicSet(const com::bosch::wave3::calibration::SensorXxtrinsic data) = 0;
      virtual ara::core::Future<OutputOnlineSensorXxtrinsicGet> OnlineSensorXxtrinsicGet() = 0;
      virtual ara::core::Future<OutputcalibrationFileSet> calibrationFileSet(const string data) = 0;
      virtual ara::core::Future<OutputcalibrationFileGet> calibrationFileGet() = 0;
      virtual ara::core::Future<OutputprovisionDataGet> provisionDataGet() = 0;
      virtual ara::core::Future<OutputIMU_Calibrate_ParameterSet> IMU_Calibrate_ParameterSet(const com::bosch::wave3::calibration::IMU_Calibrate_Parameter data) = 0;
      virtual ara::core::Future<OutputIMU_Calibrate_ParameterGet> IMU_Calibrate_ParameterGet() = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassEolCalibResultSet executerInstanceEolCalibResultSet{};
    methods::ExecuterClassEolCalibResultGet executerInstanceEolCalibResultGet{};
    methods::ExecuterClassSensorXxtrinsicSet executerInstanceSensorXxtrinsicSet{};
    methods::ExecuterClassSensorXxtrinsicGet executerInstanceSensorXxtrinsicGet{};
    methods::ExecuterClassOnlineSensorXxtrinsicSet executerInstanceOnlineSensorXxtrinsicSet{};
    methods::ExecuterClassOnlineSensorXxtrinsicGet executerInstanceOnlineSensorXxtrinsicGet{};
    methods::ExecuterClasscalibrationFileSet executerInstancecalibrationFileSet{};
    methods::ExecuterClasscalibrationFileGet executerInstancecalibrationFileGet{};
    methods::ExecuterClassprovisionDataGet executerInstanceprovisionDataGet{};
    methods::ExecuterClassIMU_Calibrate_ParameterSet executerInstanceIMU_Calibrate_ParameterSet{};
    methods::ExecuterClassIMU_Calibrate_ParameterGet executerInstanceIMU_Calibrate_ParameterGet{};
};

} // namespace skeleton
} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com
#endif
