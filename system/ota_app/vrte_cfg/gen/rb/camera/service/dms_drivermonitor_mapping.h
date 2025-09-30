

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

#ifndef RB_CAMERA_SERVICE_DMS_DRIVERMONITOR_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_DMS_DRIVERMONITOR_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: DMS_DriverMonitor
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetDMS_DriverMonitorServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event DMS_DriverMonitor_EventConfigs[]
    {
        {"EventNotifyDMSEleRearViewMirror", 0U, 10240U, 20UL, 10UL },
        {"EventNotifyDMSMonitorSts", 1U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method DMS_DriverMonitor_MethodConfigs[]
    {
        {"getDMSEleRearViewMirror", 0U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: DMS_DriverMonitor
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment DMS_DriverMonitor_ServiceIntfCfg
    {
        "rb.camera.service.DMS_DriverMonitor",
        DMS_DriverMonitor::GetServiceIdentifier(),
        DMS_DriverMonitor_EventConfigs,
        DMS_DriverMonitor_MethodConfigs,
        nullptr
    };
    return DMS_DriverMonitor_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
