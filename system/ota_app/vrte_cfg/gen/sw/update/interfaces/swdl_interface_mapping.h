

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

#ifndef SW_UPDATE_INTERFACES_SWDL_INTERFACE_MAPPING_HPP_INCLUDED
#define SW_UPDATE_INTERFACES_SWDL_INTERFACE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace sw {
namespace update {
namespace interfaces {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: Swdl_Interface
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetSwdl_InterfaceServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method Swdl_Interface_MethodConfigs[]
    {
        {"FileTransferDelete", 0U, 10240U, 10240U, 20U},
        {"FileTransferUpload", 1U, 10240U, 10240U, 20U},
        {"ReadDataById", 2U, 10240U, 10240U, 20U},
        {"RoutineControl", 3U, 10240U, 10240U, 20U},
        {"TransferData", 4U, 209716U, 209716U, 20U},
        {"TransferDataRequest", 5U, 10240U, 10240U, 20U},
        {"TransferExit", 6U, 10240U, 10240U, 20U},
        {"WriteDataById", 7U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: Swdl_Interface
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment Swdl_Interface_ServiceIntfCfg
    {
        "sw.update.Interfaces.Swdl_Interface",
        Swdl_Interface::GetServiceIdentifier(),
        nullptr,
        Swdl_Interface_MethodConfigs,
        nullptr
    };
    return Swdl_Interface_ServiceIntfCfg;
}

} // namespace interfaces
} // namespace update
} // namespace sw

#endif
