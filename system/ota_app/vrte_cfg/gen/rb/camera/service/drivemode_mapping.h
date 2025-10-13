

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

#ifndef RB_CAMERA_SERVICE_DRIVEMODE_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_DRIVEMODE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: DriveMode
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetDriveModeServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event DriveMode_EventConfigs[]
    {
        {"EventNotifyAirconditionMode", 0U, 10240U, 20UL, 10UL },
        {"EventNotifyBrakePedalFeelMode", 1U, 10240U, 20UL, 10UL },
        {"EventNotifyDriveModeStatus", 2U, 10240U, 20UL, 10UL },
        {"EventNotifyESPMode", 3U, 10240U, 20UL, 10UL },
        {"EventNotifyFailureRemind", 4U, 10240U, 20UL, 10UL },
        {"EventNotifyPropulsionModeStatus", 5U, 10240U, 20UL, 10UL },
        {"EventNotifySetBrakePedalFeelMode", 6U, 10240U, 20UL, 10UL },
        {"EventNotifySteeringModeStatus", 7U, 10240U, 20UL, 10UL },
        {"EventNotifySuspensionDamping", 8U, 10240U, 20UL, 10UL },
        {"EventNotifySuspensionHeight", 9U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method DriveMode_MethodConfigs[]
    {
        {"getAirconditionMode", 0U, 10240U, 10240U, 20U},
        {"getBrakePedalFeelMode", 1U, 10240U, 10240U, 20U},
        {"getDriveModetStatus", 2U, 10240U, 10240U, 20U},
        {"getESPMode", 3U, 10240U, 10240U, 20U},
        {"getFailureRemind", 4U, 10240U, 10240U, 20U},
        {"getPropulsionMode", 5U, 10240U, 10240U, 20U},
        {"getSteeringModeMode", 6U, 10240U, 10240U, 20U},
        {"getSuspensionDamping", 7U, 10240U, 10240U, 20U},
        {"getSuspensionHeight", 8U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: DriveMode
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment DriveMode_ServiceIntfCfg
    {
        "rb.camera.service.DriveMode",
        DriveMode::GetServiceIdentifier(),
        DriveMode_EventConfigs,
        DriveMode_MethodConfigs,
        nullptr
    };
    return DriveMode_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
