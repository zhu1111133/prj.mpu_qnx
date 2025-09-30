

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

#ifndef RB_CAMERA_SERVICE_ADCC_SENSORINFO_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_SENSORINFO_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: ADCC_SensorInfo
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetADCC_SensorInfoServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event ADCC_SensorInfo_EventConfigs[]
    {
        {"EventNtfSensorSt", 0U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method ADCC_SensorInfo_MethodConfigs[]
    {
        {"getAvmCamIntrinsics", 0U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: ADCC_SensorInfo
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment ADCC_SensorInfo_ServiceIntfCfg
    {
        "rb.camera.service.ADCC_SensorInfo",
        ADCC_SensorInfo::GetServiceIdentifier(),
        ADCC_SensorInfo_EventConfigs,
        ADCC_SensorInfo_MethodConfigs,
        nullptr
    };
    return ADCC_SensorInfo_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
