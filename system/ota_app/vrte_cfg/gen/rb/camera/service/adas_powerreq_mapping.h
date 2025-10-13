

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

#ifndef RB_CAMERA_SERVICE_ADAS_POWERREQ_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ADAS_POWERREQ_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: ADAS_PowerReq
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetADAS_PowerReqServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event ADAS_PowerReq_EventConfigs[]
    {
        {"EventNotifyADAS_HighBeamReq", 0U, 10240U, 20UL, 10UL },
        {"EventNotifyADAS_RearViewReq", 1U, 10240U, 20UL, 10UL },
        {"EventNotifyADAS_TurnLightReq", 2U, 10240U, 20UL, 10UL },
        {"EventNotifyADASRpaPowerOFFReq", 3U, 10240U, 20UL, 10UL },
        {"EventNtfParkingGenaralInfo", 4U, 10240U, 20UL, 10UL }
    };





    /******************************
    *
    * Service Configuration: ADAS_PowerReq
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment ADAS_PowerReq_ServiceIntfCfg
    {
        "rb.camera.service.ADAS_PowerReq",
        ADAS_PowerReq::GetServiceIdentifier(),
        ADAS_PowerReq_EventConfigs,
        nullptr,
        nullptr
    };
    return ADAS_PowerReq_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
