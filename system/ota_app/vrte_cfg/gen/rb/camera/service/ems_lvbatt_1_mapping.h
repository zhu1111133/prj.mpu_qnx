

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

#ifndef RB_CAMERA_SERVICE_EMS_LVBATT_1_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_EMS_LVBATT_1_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: EMS_LVBatt_1
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetEMS_LVBatt_1ServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event EMS_LVBatt_1_EventConfigs[]
    {
        {"EventNotifyAlarm", 0U, 10240U, 20UL, 10UL },
        {"EventNotifySOC", 1U, 10240U, 20UL, 10UL },
        {"EventNotifySOE", 2U, 10240U, 20UL, 10UL },
        {"EventNotifySOH", 3U, 10240U, 20UL, 10UL },
        {"EventNotifyVolt", 4U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method EMS_LVBatt_1_MethodConfigs[]
    {
        {"getAccuStat", 0U, 10240U, 10240U, 20U},
        {"getSOC", 1U, 10240U, 10240U, 20U},
        {"getSOE", 2U, 10240U, 10240U, 20U},
        {"getSOH", 3U, 10240U, 10240U, 20U},
        {"getVolt", 4U, 10240U, 10240U, 20U},
        {"setLowSocThrd", 5U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: EMS_LVBatt_1
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment EMS_LVBatt_1_ServiceIntfCfg
    {
        "rb.camera.service.EMS_LVBatt_1",
        EMS_LVBatt_1::GetServiceIdentifier(),
        EMS_LVBatt_1_EventConfigs,
        EMS_LVBatt_1_MethodConfigs,
        nullptr
    };
    return EMS_LVBatt_1_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
