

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

#ifndef COM_BOSCH_WAVE3_PSIS_PSISINTERFACE_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_PSIS_PSISINTERFACE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace psis {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: PsisInterface
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetPsisInterfaceServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event PsisInterface_EventConfigs[]
    {
        {"KeyUpdateEvent", 0U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method PsisInterface_MethodConfigs[]
    {
        {"PsisDeleteFile", 0U, 10240U, 10240U, 20U},
        {"PsisFileExists", 1U, 10240U, 10240U, 20U},
        {"PsisFileReadBinary", 2U, 10240U, 10240U, 20U},
        {"PsisFileReadText", 3U, 10240U, 10240U, 20U},
        {"PsisFileSync", 4U, 10240U, 10240U, 20U},
        {"PsisFileWriteBinary", 5U, 10240U, 10240U, 20U},
        {"PsisFileWriteText", 6U, 10240U, 10240U, 20U},
        {"PsisGetFilePosition", 7U, 10240U, 10240U, 20U},
        {"PsisGetFileSize", 8U, 10240U, 10240U, 20U},
        {"PsisOpenFile", 9U, 10240U, 10240U, 20U},
        {"PsisProgKey", 10U, 10240U, 10240U, 20U},
        {"PsisReadKey", 11U, 10240U, 10240U, 20U},
        {"PsisResetFile", 12U, 10240U, 10240U, 20U},
        {"PsisResetKey", 13U, 10240U, 10240U, 20U},
        {"PsisResetLevel", 14U, 10240U, 10240U, 20U},
        {"PsisResetModule", 15U, 10240U, 10240U, 20U},
        {"PsisWriteKey", 16U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: PsisInterface
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment PsisInterface_ServiceIntfCfg
    {
        "com.bosch.wave3.psis.PsisInterface",
        PsisInterface::GetServiceIdentifier(),
        PsisInterface_EventConfigs,
        PsisInterface_MethodConfigs,
        nullptr
    };
    return PsisInterface_ServiceIntfCfg;
}

} // namespace psis
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
