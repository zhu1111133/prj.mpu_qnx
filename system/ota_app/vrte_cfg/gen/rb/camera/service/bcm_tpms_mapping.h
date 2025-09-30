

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

#ifndef RB_CAMERA_SERVICE_BCM_TPMS_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_BCM_TPMS_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: BCM_TPMS
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetBCM_TPMSServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event BCM_TPMS_EventConfigs[]
    {
        {"EventNotifyFLPresCANKPa", 0U, 10240U, 20UL, 10UL },
        {"EventNotifyFLTempCANCelcius", 1U, 10240U, 20UL, 10UL },
        {"EventNotifyFLWarnCANEnum", 2U, 10240U, 20UL, 10UL },
        {"EventNotifyFLWarnStuc", 3U, 10240U, 20UL, 10UL },
        {"EventNotifyFRPresCANKPa", 4U, 10240U, 20UL, 10UL },
        {"EventNotifyFRTempCANCelcius", 5U, 10240U, 20UL, 10UL },
        {"EventNotifyFRWarnCANEnum", 6U, 10240U, 20UL, 10UL },
        {"EventNotifyFRWarnStuc", 7U, 10240U, 20UL, 10UL },
        {"EventNotifyRLPresCANKPa", 8U, 10240U, 20UL, 10UL },
        {"EventNotifyRLTempCANCelcius", 9U, 10240U, 20UL, 10UL },
        {"EventNotifyRLWarnCANEnum", 10U, 10240U, 20UL, 10UL },
        {"EventNotifyRLWarnStuc", 11U, 10240U, 20UL, 10UL },
        {"EventNotifyRRPresCANKPa", 12U, 10240U, 20UL, 10UL },
        {"EventNotifyRRTempCANCelcius", 13U, 10240U, 20UL, 10UL },
        {"EventNotifyRRWarnCANEnum", 14U, 10240U, 20UL, 10UL },
        {"EventNotifyRRWarnStuc", 15U, 10240U, 20UL, 10UL },
        {"EventNotifySysErr", 16U, 10240U, 20UL, 10UL },
        {"EventNotifyTestModeSts", 17U, 10240U, 20UL, 10UL },
        {"EventNotifyWarnLampSts", 18U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method BCM_TPMS_MethodConfigs[]
    {
        {"getFLPresCANKPa", 0U, 10240U, 10240U, 20U},
        {"getFLTempCANCelcius", 1U, 10240U, 10240U, 20U},
        {"getFLWarnCANEnum", 2U, 10240U, 10240U, 20U},
        {"getFLWarnStuc", 3U, 10240U, 10240U, 20U},
        {"getFRPresCANKPa", 4U, 10240U, 10240U, 20U},
        {"getFRTempCANCelcius", 5U, 10240U, 10240U, 20U},
        {"getFRWarnCANEnum", 6U, 10240U, 10240U, 20U},
        {"getFRWarnStuc", 7U, 10240U, 10240U, 20U},
        {"getRLPresCANKPa", 8U, 10240U, 10240U, 20U},
        {"getRLTempCANCelcius", 9U, 10240U, 10240U, 20U},
        {"getRLWarnCANEnum", 10U, 10240U, 10240U, 20U},
        {"getRLWarnStuc", 11U, 10240U, 10240U, 20U},
        {"getRRPresCANKPa", 12U, 10240U, 10240U, 20U},
        {"getRRTempCANCelcius", 13U, 10240U, 10240U, 20U},
        {"getRRWarnCANEnum", 14U, 10240U, 10240U, 20U},
        {"getRRWarnStuc", 15U, 10240U, 10240U, 20U},
        {"getSysErr", 16U, 10240U, 10240U, 20U},
        {"getWarnLampSts", 17U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: BCM_TPMS
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment BCM_TPMS_ServiceIntfCfg
    {
        "rb.camera.service.BCM_TPMS",
        BCM_TPMS::GetServiceIdentifier(),
        BCM_TPMS_EventConfigs,
        BCM_TPMS_MethodConfigs,
        nullptr
    };
    return BCM_TPMS_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
