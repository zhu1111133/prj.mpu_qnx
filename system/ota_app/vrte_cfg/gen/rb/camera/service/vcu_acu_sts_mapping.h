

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

#ifndef RB_CAMERA_SERVICE_VCU_ACU_STS_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_VCU_ACU_STS_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: VCU_ACU_Sts
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetVCU_ACU_StsServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event VCU_ACU_Sts_EventConfigs[]
    {
        {"EventNotifyCrashOutputSts", 0U, 10240U, 20UL, 10UL },
        {"EventNotifyLateralAcceleration", 1U, 10240U, 20UL, 10UL },
        {"EventNotifyLongitudinalAcceleration", 2U, 10240U, 20UL, 10UL },
        {"EventNotifyYawRate", 3U, 10240U, 20UL, 10UL }
    };





    /******************************
    *
    * Service Configuration: VCU_ACU_Sts
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment VCU_ACU_Sts_ServiceIntfCfg
    {
        "rb.camera.service.VCU_ACU_Sts",
        VCU_ACU_Sts::GetServiceIdentifier(),
        VCU_ACU_Sts_EventConfigs,
        nullptr,
        nullptr
    };
    return VCU_ACU_Sts_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
