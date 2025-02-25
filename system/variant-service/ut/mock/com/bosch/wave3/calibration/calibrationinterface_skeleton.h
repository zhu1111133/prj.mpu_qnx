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
#include "ara/core/future.hpp"
#include "calibration_interface.hpp"
// #include "service_deployment/SkeletonWithMethods.hpp"
// #include "ara/com/e2e/types.h"

#include "ara/com/SkeletonEvent.hpp"
// #include "ara/com/SkeletonMethod.hpp"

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
     using ExecuterClassEolCalibResultSet = ara::com::SkeletonMethod<OutputEolCalibResultSet,com::bosch::wave3::calibration::EolCalibResult>;
     using ExecuterClassEolCalibResultGet = ara::com::SkeletonMethod<OutputEolCalibResultGet>;
     using ExecuterClassSensorXxtrinsicSet = ara::com::SkeletonMethod<OutputSensorXxtrinsicSet,com::bosch::wave3::calibration::SensorXxtrinsic>;
     using ExecuterClassSensorXxtrinsicGet = ara::com::SkeletonMethod<OutputSensorXxtrinsicGet>;
     using ExecuterClassOnlineSensorXxtrinsicSet = ara::com::SkeletonMethod<OutputOnlineSensorXxtrinsicSet,com::bosch::wave3::calibration::SensorXxtrinsic>;
     using ExecuterClassOnlineSensorXxtrinsicGet = ara::com::SkeletonMethod<OutputOnlineSensorXxtrinsicGet>;
     using ExecuterClasscalibrationFileSet = ara::com::SkeletonMethod<OutputcalibrationFileSet,string>;
     using ExecuterClasscalibrationFileGet = ara::com::SkeletonMethod<OutputcalibrationFileGet>;
     using ExecuterClassprovisionDataGet = ara::com::SkeletonMethod<OutputprovisionDataGet>;
} // namespace methods




class CalibrationInterfaceSkeleton {
    // using BaseClass = ::com::service_deployment::SkeletonWithMethods;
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

    /** @brief Default error handler with no functionality. */
    // using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    // using BaseClass::ProcessNextMethodCall;

    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    CalibrationInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {

    }

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    CalibrationInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {

    }

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    // CalibrationInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    // {

    // }

    /**
     * @brief Destructor.
     */
    virtual ~CalibrationInterfaceSkeleton() {}

    

    /**
     * @brief Offer the service instance.
     *
     * Method is idempotent - could be called repeatedly.
     */
    ara::core::Result<void> OfferService() {
        return ara::core::Result<void>();
    }

     /**
      * @brief Stop Offering the service instance.
      *
      * Method is idempotent - could be called repeatedly.
      */
    void StopOfferService(){}

    /* Events */
    events::Xxtrinsic xxtrinsic{};
    events::Onlinexxtrinsic onlinexxtrinsic{};

    /**
     * @brief Method functions.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual ara::core::Future<OutputEolCalibResultSet> EolCalibResultSet(const com::bosch::wave3::calibration::EolCalibResult input0) = 0;
      virtual ara::core::Future<OutputEolCalibResultGet> EolCalibResultGet(void) = 0;
      virtual ara::core::Future<OutputSensorXxtrinsicSet> SensorXxtrinsicSet(const com::bosch::wave3::calibration::SensorXxtrinsic input0) = 0;
      virtual ara::core::Future<OutputSensorXxtrinsicGet> SensorXxtrinsicGet(void) = 0;
      virtual ara::core::Future<OutputOnlineSensorXxtrinsicSet> OnlineSensorXxtrinsicSet(const com::bosch::wave3::calibration::SensorXxtrinsic input0) = 0;
      virtual ara::core::Future<OutputOnlineSensorXxtrinsicGet> OnlineSensorXxtrinsicGet(void) = 0;
      virtual ara::core::Future<OutputcalibrationFileSet> calibrationFileSet(const string input0) = 0;
      virtual ara::core::Future<OutputcalibrationFileGet> calibrationFileGet(void) = 0;
      virtual ara::core::Future<OutputprovisionDataGet> provisionDataGet(void) = 0;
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
};

} // namespace skeleton
} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com
#endif
