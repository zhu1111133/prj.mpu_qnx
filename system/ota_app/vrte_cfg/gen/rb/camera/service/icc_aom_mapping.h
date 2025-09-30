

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

#ifndef RB_CAMERA_SERVICE_ICC_AOM_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ICC_AOM_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: ICC_Aom
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetICC_AomServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event ICC_Aom_EventConfigs[]
    {
        {"EventNotifyADCC_Command", 0U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method ICC_Aom_MethodConfigs[]
    {
        {"GetRenderDBInfo", 0U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: ICC_Aom
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment ICC_Aom_ServiceIntfCfg
    {
        "rb.camera.service.ICC_Aom",
        ICC_Aom::GetServiceIdentifier(),
        ICC_Aom_EventConfigs,
        ICC_Aom_MethodConfigs,
        nullptr
    };
    return ICC_Aom_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
