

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

#ifndef RB_CAMERA_SERVICE_ICC_SDMAPINFO_MAPPING_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ICC_SDMAPINFO_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace camera {
namespace service {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: ICC_SDmapInfo
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetICC_SDmapInfoServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event ICC_SDmapInfo_EventConfigs[]
    {
        {"EventNotifyNOA_SDMapLongInfo", 0U, 10240U, 20UL, 10UL },
        {"EventNotifyNOA_SDMapMetaInfo", 1U, 10240U, 20UL, 10UL },
        {"EventNotifyNOA_SDMapPosInfo", 2U, 10240U, 20UL, 10UL },
        {"EventNotifyNOA_SDMapSegmentInfo", 3U, 10240U, 20UL, 10UL },
        {"EventNotifyNOA_SDMapShortInfo", 4U, 10240U, 20UL, 10UL },
        {"EventNotifyNOA_SDMapStubInfo", 5U, 10240U, 20UL, 10UL },
        {"EventNtfSDmapInfo", 6U, 10240U, 20UL, 10UL },
        {"EventNtfSDmapInfo_international", 7U, 10240U, 20UL, 10UL },
        {"EventNtfSDmapLaneInfo", 8U, 10240U, 20UL, 10UL }
    };





    /******************************
    *
    * Service Configuration: ICC_SDmapInfo
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment ICC_SDmapInfo_ServiceIntfCfg
    {
        "rb.camera.service.ICC_SDmapInfo",
        ICC_SDmapInfo::GetServiceIdentifier(),
        ICC_SDmapInfo_EventConfigs,
        nullptr,
        nullptr
    };
    return ICC_SDmapInfo_ServiceIntfCfg;
}

} // namespace service
} // namespace camera
} // namespace rb

#endif
