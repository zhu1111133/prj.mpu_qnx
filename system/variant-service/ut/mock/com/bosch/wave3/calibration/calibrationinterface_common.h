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
 * \\file  calibrationinterface_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CalibrationInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_H_INCLUDED
#define COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_H_INCLUDED

#include <string.h>
#include "ara/com/types.h"
#include "ara/core/promise.hpp"
#include "ara/runtime.h"
// #include "utils/HashFnv1a.hpp"
// #include "ara/com/exceptions.hpp"
// //------------------
// #include "impl_type_string.h"
#include "com/bosch/wave3/calibration/impl_type_result.h"
#include "com/bosch/wave3/calibration/impl_type_calibrationfilereadres.h"
#include "com/bosch/wave3/calibration/impl_type_eolcalibresult.h"
#include "com/bosch/wave3/calibration/impl_type_provisiondatareadres.h"
#include "com/bosch/wave3/calibration/impl_type_eolcalibresultreadres.h"
#include "com/bosch/wave3/calibration/impl_type_sensorxxtrinsic.h"
#include "com/bosch/wave3/calibration/impl_type_sensorxxtrinsicreadres.h"
#include "com/bosch/wave3/calibration/impl_type_imu_calibrate_parameterreadres.h"




namespace com {
namespace bosch {
namespace wave3 {
namespace calibration {

/**
 * Definition of output structures for methods.
 */

  /** Output structure for EolCalibResultSet. **/
  using OutputEolCalibResultSet = struct OutputEolCalibResultSet {
      com::bosch::wave3::calibration::result ret;
  };
  /** Output structure for EolCalibResultGet. **/
  using OutputEolCalibResultGet = struct OutputEolCalibResultGet {
      com::bosch::wave3::calibration::EolCalibResultReadRes ret;
  };
  /** Output structure for SensorXxtrinsicSet. **/
  using OutputSensorXxtrinsicSet = struct OutputSensorXxtrinsicSet {
      com::bosch::wave3::calibration::result ret;
  };
  /** Output structure for SensorXxtrinsicGet. **/
  using OutputSensorXxtrinsicGet = struct OutputSensorXxtrinsicGet {
      com::bosch::wave3::calibration::SensorXxtrinsicReadRes ret;
  };
  /** Output structure for OnlineSensorXxtrinsicSet. **/
  using OutputOnlineSensorXxtrinsicSet = struct OutputOnlineSensorXxtrinsicSet {
      com::bosch::wave3::calibration::result ret;
  };
  /** Output structure for OnlineSensorXxtrinsicGet. **/
  using OutputOnlineSensorXxtrinsicGet = struct OutputOnlineSensorXxtrinsicGet {
      com::bosch::wave3::calibration::SensorXxtrinsicReadRes ret;
  };
  /** Output structure for calibrationFileSet. **/
  using OutputcalibrationFileSet = struct OutputcalibrationFileSet {
      com::bosch::wave3::calibration::result ret;
  };
  /** Output structure for calibrationFileGet. **/
  using OutputcalibrationFileGet = struct OutputcalibrationFileGet {
      com::bosch::wave3::calibration::CalibrationFileReadRes ret;
  };
  /** Output structure for provisionDataGet. **/
  using OutputprovisionDataGet = struct OutputprovisionDataGet {
      com::bosch::wave3::calibration::provisionDataReadRes ret;
  };

  /** Output structure for IMU_Calibrate_ParameterSet. **/
using OutputIMU_Calibrate_ParameterSet = struct OutputIMU_Calibrate_ParameterSet {
	  com::bosch::wave3::calibration::result ret;
	};
/** Output structure for IMU_Calibrate_ParameterGet. **/
using OutputIMU_Calibrate_ParameterGet = struct OutputIMU_Calibrate_ParameterGet {
	  com::bosch::wave3::calibration::IMU_Calibrate_ParameterReadRes ret;
	};

class CalibrationInterface
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier = 20U;
        return identifier;
    }

    static const ara::com::ServiceIdentifier& GetServiceVersion()
    {
        static const ara::com::ServiceVersion version = "1.1";
        return version;
    }

    static uint8_t GetMajorVersion()
    {
        uint8_t major = 1;
        return major;
    }

    static uint32_t GetMinorVersion()
    {
        uint32_t minor = 1;
        return minor;
    }

    static bool IsSerialized() {return false;}
};

} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
