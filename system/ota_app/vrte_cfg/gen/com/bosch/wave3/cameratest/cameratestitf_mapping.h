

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

#ifndef COM_BOSCH_WAVE3_CAMERATEST_CAMERATESTITF_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_CAMERATEST_CAMERATESTITF_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace cameratest {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: CameraTestItf
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetCameraTestItfServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method CameraTestItf_MethodConfigs[]
    {
        {"DumpCameraYuv", 0U, 10240U, 10240U, 20U},
        {"GetFrameLostInfo", 1U, 10240U, 10240U, 20U},
        {"GetFrameRateInfo", 2U, 10240U, 10240U, 20U},
        {"GetSerDesPinstatus", 3U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: CameraTestItf
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment CameraTestItf_ServiceIntfCfg
    {
        "com.bosch.wave3.cameratest.CameraTestItf",
        CameraTestItf::GetServiceIdentifier(),
        nullptr,
        CameraTestItf_MethodConfigs,
        nullptr
    };
    return CameraTestItf_ServiceIntfCfg;
}

} // namespace cameratest
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
