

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

#ifndef RB_CAMERA_SERVICE_TBOX_SYSTEMINFO_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_TBOX_SYSTEMINFO_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: TBOX_SystemInfo
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetTBOX_SystemInfoServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event TBOX_SystemInfo_EventConfigs[]
    {
        {"EventEvent_NetworkStatus", 0U, 10240U, 20UL, 10UL },
        {"EventEvent_SimCardRegistraionSts", 1U, 10240U, 20UL, 10UL },
        {"EventEvent_VehicleDiagStatus", 2U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method TBOX_SystemInfo_MethodConfigs[]
    {
        {"RR_AntState", 0U, 10240U, 10240U, 20U},
        {"RR_BleModuleInfo", 1U, 10240U, 10240U, 20U},
        {"RR_CallNumberList", 2U, 10240U, 10240U, 20U},
        {"RR_CanConfig", 3U, 10240U, 10240U, 20U},
        {"RR_Cellinfo", 4U, 10240U, 10240U, 20U},
        {"RR_CertificateIssuedMark", 5U, 10240U, 10240U, 20U},
        {"RR_CurrenMonthTalkTime", 6U, 10240U, 10240U, 20U},
        {"RR_ECUVersion", 7U, 10240U, 10240U, 20U},
        {"RR_IMEIInfo", 8U, 10240U, 10240U, 20U},
        {"RR_KL15State", 9U, 10240U, 10240U, 20U},
        {"RR_MicState", 10U, 10240U, 10240U, 20U},
        {"RR_SetCallNumber", 11U, 10240U, 10240U, 20U},
        {"RR_SIMCardinfo", 12U, 10240U, 10240U, 20U},
        {"RR_SimCardRegistraionSts", 13U, 10240U, 10240U, 20U},
        {"RR_SPKState", 14U, 10240U, 10240U, 20U},
        {"RR_TBoxVersionInfo", 15U, 10240U, 10240U, 20U},
        {"RR_TSPConnectionState", 16U, 10240U, 10240U, 20U},
        {"RR_VehicleDiag", 17U, 10240U, 10240U, 20U},
        {"RR_VIN", 18U, 10240U, 10240U, 20U},
        {"RR_WorkModel", 19U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: TBOX_SystemInfo
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment TBOX_SystemInfo_ServiceIntfCfg
    {
        "rb.camera.service.TBOX_SystemInfo",
        TBOX_SystemInfo::GetServiceIdentifier(),
        TBOX_SystemInfo_EventConfigs,
        TBOX_SystemInfo_MethodConfigs,
        nullptr
    };
    return TBOX_SystemInfo_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
