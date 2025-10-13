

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

#ifndef COM_BOSCH_WAVE3_LOGSERVER_LOGSERVERINTERFACE_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_LOGSERVER_LOGSERVERINTERFACE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace logserver {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: logServerInterface
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetLogServerInterfaceServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method logServerInterface_MethodConfigs[]
    {
        {"clearLog", 0U, 10240U, 10240U, 20U},
        {"gatherLog", 1U, 10240U, 10240U, 20U},
        {"getClearLogResult", 2U, 10240U, 10240U, 20U},
        {"getGatherLogResult", 3U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: logServerInterface
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment logServerInterface_ServiceIntfCfg
    {
        "com.bosch.wave3.logserver.logServerInterface",
        LogServerInterface::GetServiceIdentifier(),
        nullptr,
        logServerInterface_MethodConfigs,
        nullptr
    };
    return logServerInterface_ServiceIntfCfg;
}

} // namespace logserver
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
