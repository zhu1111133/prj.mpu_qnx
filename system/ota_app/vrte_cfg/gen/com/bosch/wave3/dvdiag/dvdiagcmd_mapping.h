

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

#ifndef COM_BOSCH_WAVE3_DVDIAG_DVDIAGCMD_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_DVDIAG_DVDIAGCMD_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace dvdiag {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: DvDiagCmd
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetDvDiagCmdServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method DvDiagCmd_MethodConfigs[]
    {
        {"CombineAllCamerasToDisplay", 0U, 10240U, 10240U, 20U},
        {"CombineCameraGroupToDisplay", 1U, 10240U, 10240U, 20U},
        {"DeleteCameraYuv", 2U, 10240U, 10240U, 20U},
        {"DumpCameraYuv", 3U, 10240U, 10240U, 20U},
        {"GetLedState", 4U, 10240U, 10240U, 20U},
        {"GetPocStatus", 5U, 10240U, 10240U, 20U},
        {"GnssAccele", 6U, 10240U, 10240U, 20U},
        {"GnssAvailableSatellites", 7U, 10240U, 10240U, 20U},
        {"GnssBand", 8U, 10240U, 10240U, 20U},
        {"GnssGyro", 9U, 10240U, 10240U, 20U},
        {"GnssPositionInfo", 10U, 10240U, 10240U, 20U},
        {"GnssPpsinStatus", 11U, 10240U, 10240U, 20U},
        {"HsmStatus", 12U, 10240U, 10240U, 20U},
        {"PullCameraYuv", 13U, 10240U, 10240U, 20U},
        {"RequestDumpResult", 14U, 10240U, 10240U, 20U},
        {"SetBpuLoad", 15U, 10240U, 10240U, 20U},
        {"SetCameraTestPattern", 16U, 10240U, 10240U, 20U},
        {"SetCpuLoad", 17U, 10240U, 10240U, 20U},
        {"SetDisplayTestPattern", 18U, 10240U, 10240U, 20U},
        {"SetGpuLoad", 19U, 10240U, 10240U, 20U},
        {"SetLedState", 20U, 10240U, 10240U, 20U},
        {"SetVlan69Ip", 21U, 10240U, 10240U, 20U},
        {"ShowCameraOnDisplay", 22U, 10240U, 10240U, 20U},
        {"SlayCamera", 23U, 10240U, 10240U, 20U},
        {"StopBpuLoad", 24U, 10240U, 10240U, 20U},
        {"StopCameraPreview", 25U, 10240U, 10240U, 20U},
        {"StopCpuLoad", 26U, 10240U, 10240U, 20U},
        {"StopGpuLoad", 27U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: DvDiagCmd
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment DvDiagCmd_ServiceIntfCfg
    {
        "com.bosch.wave3.dvdiag.DvDiagCmd",
        DvDiagCmd::GetServiceIdentifier(),
        nullptr,
        DvDiagCmd_MethodConfigs,
        nullptr
    };
    return DvDiagCmd_ServiceIntfCfg;
}

} // namespace dvdiag
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
