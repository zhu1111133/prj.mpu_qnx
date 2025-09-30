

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

#ifndef RB_CAMERA_SERVICE_BCM_RLS_INFO_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_BCM_RLS_INFO_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: BCM_RLS_Info
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetBCM_RLS_InfoServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event BCM_RLS_Info_EventConfigs[]
    {
        {"EventNotifyRLSCtrlReqInfo", 0U, 10240U, 20UL, 10UL },
        {"EventNotifyRLSFltSt", 1U, 10240U, 20UL, 10UL },
        {"EventNotifyRLSInfo", 2U, 10240U, 20UL, 10UL },
        {"EventNotifyRLSSt", 3U, 10240U, 20UL, 10UL }
    };





    /******************************
    *
    * Service Configuration: BCM_RLS_Info
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment BCM_RLS_Info_ServiceIntfCfg
    {
        "rb.camera.service.BCM_RLS_Info",
        BCM_RLS_Info::GetServiceIdentifier(),
        BCM_RLS_Info_EventConfigs,
        nullptr,
        nullptr
    };
    return BCM_RLS_Info_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
