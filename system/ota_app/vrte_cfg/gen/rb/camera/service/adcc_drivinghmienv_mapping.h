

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

#ifndef RB_CAMERA_SERVICE_ADCC_DRIVINGHMIENV_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_DRIVINGHMIENV_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: ADCC_DrivingHmiEnv
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetADCC_DrivingHmiEnvServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event ADCC_DrivingHmiEnv_EventConfigs[]
    {
        {"EventNtfDynamicObjectList", 0U, 10240U, 20UL, 10UL },
        {"EventNtfEgoFusionPose", 1U, 10240U, 20UL, 10UL },
        {"EventNtfLaneLineList", 2U, 10240U, 20UL, 10UL },
        {"EventNtfStaticObjectList", 3U, 10240U, 20UL, 10UL }
    };





    /******************************
    *
    * Service Configuration: ADCC_DrivingHmiEnv
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment ADCC_DrivingHmiEnv_ServiceIntfCfg
    {
        "rb.camera.service.ADCC_DrivingHmiEnv",
        ADCC_DrivingHmiEnv::GetServiceIdentifier(),
        ADCC_DrivingHmiEnv_EventConfigs,
        nullptr,
        nullptr
    };
    return ADCC_DrivingHmiEnv_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
