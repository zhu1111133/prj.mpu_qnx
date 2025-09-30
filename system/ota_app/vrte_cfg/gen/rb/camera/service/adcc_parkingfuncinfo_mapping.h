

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

#ifndef RB_CAMERA_SERVICE_ADCC_PARKINGFUNCINFO_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_PARKINGFUNCINFO_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: ADCC_ParkingFuncInfo
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetADCC_ParkingFuncInfoServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event ADCC_ParkingFuncInfo_EventConfigs[]
    {
        {"EventNtfAdvanceParkingInfo", 0U, 10240U, 20UL, 10UL },
        {"EventNtfAPARPAInfo", 1U, 10240U, 20UL, 10UL },
        {"EventNtfHPAPathDetail", 2U, 10240U, 20UL, 10UL },
        {"EventNtfHPARepalyPathInfo", 3U, 10240U, 20UL, 10UL },
        {"EventNtfHPATrainigPathInfo", 4U, 10240U, 20UL, 10UL },
        {"EventNtfMAAInfo", 5U, 10240U, 20UL, 10UL },
        {"EventNtfMEBInfo", 6U, 10240U, 20UL, 10UL },
        {"EventNtfMRAInfo", 7U, 10240U, 20UL, 10UL },
        {"EventNtfParkingGenaralInfo", 8U, 10240U, 20UL, 10UL },
        {"EventNtfVPASelfBuildMapDate", 9U, 10240U, 20UL, 10UL }
    };





    /******************************
    *
    * Service Configuration: ADCC_ParkingFuncInfo
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment ADCC_ParkingFuncInfo_ServiceIntfCfg
    {
        "rb.camera.service.ADCC_ParkingFuncInfo",
        ADCC_ParkingFuncInfo::GetServiceIdentifier(),
        ADCC_ParkingFuncInfo_EventConfigs,
        nullptr,
        nullptr
    };
    return ADCC_ParkingFuncInfo_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
