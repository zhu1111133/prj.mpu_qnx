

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

#ifndef COM_BOSCH_WAVE3_PDCAMERA_PDCAMERAITF_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_PDCAMERA_PDCAMERAITF_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace pdcamera {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: PdCameraItf
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetPdCameraItfServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method PdCameraItf_MethodConfigs[]
    {
        {"DeleteCameraYuv", 0U, 10240U, 10240U, 20U},
        {"DumpCameraYuv", 1U, 10240U, 10240U, 20U},
        {"QueryDumpResult", 2U, 10240U, 10240U, 20U},
        {"QueryGPIOStatus", 3U, 10240U, 10240U, 20U},
        {"QueryPocStatus", 4U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: PdCameraItf
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment PdCameraItf_ServiceIntfCfg
    {
        "com.bosch.wave3.pdcamera.PdCameraItf",
        PdCameraItf::GetServiceIdentifier(),
        nullptr,
        PdCameraItf_MethodConfigs,
        nullptr
    };
    return PdCameraItf_ServiceIntfCfg;
}

} // namespace pdcamera
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
