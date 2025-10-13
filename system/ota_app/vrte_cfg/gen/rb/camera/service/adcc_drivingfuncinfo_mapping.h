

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

#ifndef RB_CAMERA_SERVICE_ADCC_DRIVINGFUNCINFO_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_DRIVINGFUNCINFO_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: ADCC_DrivingFuncInfo
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetADCC_DrivingFuncInfoServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event ADCC_DrivingFuncInfo_EventConfigs[]
    {
        {"EventNtfACCInfo", 0U, 10240U, 20UL, 10UL },
        {"EventNtfALCInfo", 1U, 10240U, 20UL, 10UL },
        {"EventNtfDAIInfo", 2U, 10240U, 20UL, 10UL },
        {"EventNtfESSInfo", 3U, 10240U, 20UL, 10UL },
        {"EventNtfHNOPfunctionInfo", 4U, 10240U, 20UL, 10UL },
        {"EventNtfHodDmsInfo", 5U, 10240U, 20UL, 10UL },
        {"EventNtfICAInfo", 6U, 10240U, 20UL, 10UL },
        {"EventNtfIntelligentEvasionInfo", 7U, 10240U, 20UL, 10UL },
        {"EventNtfISLIInfo", 8U, 10240U, 20UL, 10UL },
        {"EventNtfLSSInfo", 9U, 10240U, 20UL, 10UL },
        {"EventNtfNRAInfo", 10U, 10240U, 20UL, 10UL },
        {"EventNtfTrafficSign", 11U, 10240U, 20UL, 10UL },
        {"EventNtfUNOPfunctionInfo", 12U, 10240U, 20UL, 10UL }
    };





    /******************************
    *
    * Service Configuration: ADCC_DrivingFuncInfo
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment ADCC_DrivingFuncInfo_ServiceIntfCfg
    {
        "rb.camera.service.ADCC_DrivingFuncInfo",
        ADCC_DrivingFuncInfo::GetServiceIdentifier(),
        ADCC_DrivingFuncInfo_EventConfigs,
        nullptr,
        nullptr
    };
    return ADCC_DrivingFuncInfo_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
