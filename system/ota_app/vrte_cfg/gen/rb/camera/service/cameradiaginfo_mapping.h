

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

#ifndef RB_CAMERA_SERVICE_CAMERADIAGINFO_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_CAMERADIAGINFO_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: CameraDiagInfo
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetCameraDiagInfoServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method CameraDiagInfo_MethodConfigs[]
    {
        {"cameraDiagInfo", 0U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: CameraDiagInfo
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment CameraDiagInfo_ServiceIntfCfg
    {
        "rb.camera.service.CameraDiagInfo",
        CameraDiagInfo::GetServiceIdentifier(),
        nullptr,
        CameraDiagInfo_MethodConfigs,
        nullptr
    };
    return CameraDiagInfo_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
