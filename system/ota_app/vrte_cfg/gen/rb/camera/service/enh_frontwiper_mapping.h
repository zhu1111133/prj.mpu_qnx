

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

#ifndef RB_CAMERA_SERVICE_ENH_FRONTWIPER_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ENH_FRONTWIPER_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: Enh_FrontWiper
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetEnh_FrontWiperServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event Enh_FrontWiper_EventConfigs[]
    {
        {"EventNtf_isWiping", 0U, 10240U, 20UL, 10UL },
        {"EventNtf_ParkStatus", 1U, 10240U, 20UL, 10UL },
        {"EventNtf_WiperDisableSts", 2U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method Enh_FrontWiper_MethodConfigs[]
    {
        {"get_isWiping", 0U, 10240U, 10240U, 20U},
        {"get_ParkStatus", 1U, 10240U, 10240U, 20U},
        {"RR_Req", 2U, 10240U, 10240U, 20U},
        {"WiperDisable_Req", 3U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: Enh_FrontWiper
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment Enh_FrontWiper_ServiceIntfCfg
    {
        "rb.camera.service.Enh_FrontWiper",
        Enh_FrontWiper::GetServiceIdentifier(),
        Enh_FrontWiper_EventConfigs,
        Enh_FrontWiper_MethodConfigs,
        nullptr
    };
    return Enh_FrontWiper_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
