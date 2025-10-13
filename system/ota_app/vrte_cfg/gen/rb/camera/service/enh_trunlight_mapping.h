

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

#ifndef RB_CAMERA_SERVICE_ENH_TRUNLIGHT_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ENH_TRUNLIGHT_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: Enh_TrunLight
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetEnh_TrunLightServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event Enh_TrunLight_EventConfigs[]
    {
        {"EventNotifyCPDClosedWarning", 0U, 10240U, 20UL, 10UL },
        {"EventNotifyCPDEnableStatus", 1U, 10240U, 20UL, 10UL },
        {"EventNotifyLHTurnLiDrvSts", 2U, 10240U, 20UL, 10UL },
        {"EventNotifyRHTurnLiDrvSts", 3U, 10240U, 20UL, 10UL },
        {"EventNotifytFlowLampEnableStatus", 4U, 10240U, 20UL, 10UL },
        {"EventNotifyTrunLightFaults", 5U, 10240U, 20UL, 10UL },
        {"EventNtf_DirectionIndLeft", 6U, 10240U, 20UL, 10UL },
        {"EventNtf_DirectionIndRight", 7U, 10240U, 20UL, 10UL },
        {"EventNtf_LHTrunLightSts", 8U, 10240U, 20UL, 10UL },
        {"EventNtf_RHTrunLightSts", 9U, 10240U, 20UL, 10UL },
        {"EventNtf_TrunLightSrc", 10U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method Enh_TrunLight_MethodConfigs[]
    {
        {"get_DirectionIndLeft", 0U, 10240U, 10240U, 20U},
        {"get_DirectionIndRight", 1U, 10240U, 10240U, 20U},
        {"get_LHTrunLightSts", 2U, 10240U, 10240U, 20U},
        {"get_RHTrunLightSts", 3U, 10240U, 10240U, 20U},
        {"get_TrunLightSrc", 4U, 10240U, 10240U, 20U},
        {"getCPDEnableStatus", 5U, 10240U, 10240U, 20U},
        {"getFlowLampEnableStatus", 6U, 10240U, 10240U, 20U},
        {"getLHTurnLiDrvSts", 7U, 10240U, 10240U, 20U},
        {"getRHTurnLiDrvSts", 8U, 10240U, 10240U, 20U},
        {"getTrunLightFaults", 9U, 10240U, 10240U, 20U},
        {"RR_Req", 10U, 10240U, 10240U, 20U},
        {"setFlowLampEnable", 11U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: Enh_TrunLight
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment Enh_TrunLight_ServiceIntfCfg
    {
        "rb.camera.service.Enh_TrunLight",
        Enh_TrunLight::GetServiceIdentifier(),
        Enh_TrunLight_EventConfigs,
        Enh_TrunLight_MethodConfigs,
        nullptr
    };
    return Enh_TrunLight_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
