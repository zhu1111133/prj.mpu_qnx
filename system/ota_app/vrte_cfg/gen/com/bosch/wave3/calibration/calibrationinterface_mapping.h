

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

#ifndef COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace calibration {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: CalibrationInterface
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetCalibrationInterfaceServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event CalibrationInterface_EventConfigs[]
    {
        {"onlinexxtrinsic", 0U, 10240U, 20UL, 10UL },
        {"xxtrinsic", 1U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method CalibrationInterface_MethodConfigs[]
    {
        {"calibrationFileGet", 0U, 10240U, 10240U, 20U},
        {"calibrationFileSet", 1U, 10240U, 10240U, 20U},
        {"EolCalibResultGet", 2U, 10240U, 10240U, 20U},
        {"EolCalibResultSet", 3U, 10240U, 10240U, 20U},
        {"IMU_Calibrate_ParameterGet", 4U, 10240U, 10240U, 20U},
        {"IMU_Calibrate_ParameterSet", 5U, 10240U, 10240U, 20U},
        {"OnlineSensorXxtrinsicGet", 6U, 20480U, 20480U, 20U},
        {"OnlineSensorXxtrinsicSet", 7U, 20480U, 20480U, 20U},
        {"provisionDataGet", 8U, 10240U, 10240U, 20U},
        {"SensorXxtrinsicGet", 9U, 20480U, 20480U, 20U},
        {"SensorXxtrinsicSet", 10U, 20480U, 20480U, 20U}
    };



    /******************************
    *
    * Service Configuration: CalibrationInterface
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment CalibrationInterface_ServiceIntfCfg
    {
        "com.bosch.wave3.calibration.CalibrationInterface",
        CalibrationInterface::GetServiceIdentifier(),
        CalibrationInterface_EventConfigs,
        CalibrationInterface_MethodConfigs,
        nullptr
    };
    return CalibrationInterface_ServiceIntfCfg;
}

} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
