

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

#ifndef COM_BOSCH_GNSS_GNSSDIAGINFO_MAPPING_HPP_INCLUDED
#define COM_BOSCH_GNSS_GNSSDIAGINFO_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace com {
namespace bosch {
namespace gnss {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: GnssDiagInfo
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetGnssDiagInfoServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method GnssDiagInfo_MethodConfigs[]
    {
        {"getGnssInfo", 0U, 10240U, 10240U, 20U},
        {"getGnssLBandInfo", 1U, 10240U, 10240U, 20U},
        {"getGnssMEDataInfo", 2U, 10240U, 10240U, 20U},
        {"getImubiasInfo", 3U, 10240U, 10240U, 20U},
        {"getImuCorrectionInfo", 4U, 10240U, 10240U, 20U},
        {"getImuInfo", 5U, 10240U, 10240U, 20U},
        {"getImuRbvCalibInfo", 6U, 10240U, 10240U, 20U},
        {"getINSInfo", 7U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: GnssDiagInfo
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment GnssDiagInfo_ServiceIntfCfg
    {
        "com.bosch.gnss.GnssDiagInfo",
        GnssDiagInfo::GetServiceIdentifier(),
        nullptr,
        GnssDiagInfo_MethodConfigs,
        nullptr
    };
    return GnssDiagInfo_ServiceIntfCfg;
}

} // namespace gnss
} // namespace bosch
} // namespace com

#endif
