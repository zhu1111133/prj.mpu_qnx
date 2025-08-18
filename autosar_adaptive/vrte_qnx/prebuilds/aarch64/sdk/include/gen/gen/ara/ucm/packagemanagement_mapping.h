

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/

#ifndef ARA_UCM_PACKAGEMANAGEMENT_MAPPING_HPP_INCLUDED
#define ARA_UCM_PACKAGEMANAGEMENT_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace ara {
namespace ucm {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: PackageManagement
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetPackageManagementServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method PackageManagement_MethodConfigs[]
    {
        {"Activate", 0U, 10240U, 32U, 20U},
        {"Cancel", 1U, 10240U, 32U, 20U},
        {"DeleteTransfer", 2U, 10240U, 32U, 20U},
        {"Finish", 3U, 10240U, 32U, 20U},
        {"GetHistory", 4U, 10240U, 10240U, 20U},
        {"GetId", 5U, 10240U, 10240U, 20U},
        {"GetSwClusterChangeInfo", 6U, 10240U, 10240U, 20U},
        {"GetSwClusterDescription", 7U, 10240U, 10240U, 20U},
        {"GetSwClusterInfo", 8U, 10240U, 10240U, 20U},
        {"GetSwPackages", 9U, 10240U, 10240U, 20U},
        {"GetSwProcessProgress", 10U, 10240U, 10240U, 20U},
        {"ProcessSwPackage", 11U, 10240U, 32U, 20U},
        {"RevertProcessedSwPackages", 12U, 10240U, 32U, 20U},
        {"Rollback", 13U, 10240U, 32U, 20U},
        {"TransferData", 14U, 2200000U, 32U, 20U},
        {"TransferExit", 15U, 10240U, 32U, 20U},
        {"TransferStart", 16U, 10240U, 10240U, 20U}
    };


    /***************
    * Fields
    * **************/

    /** \brief Implicit field configuration */
    static ::com::config::implicit::Field PackageManagement_FieldConfigs[]
    {
        {
            "CurrentStatus",
            true,
            false,
            true,
            {"CurrentStatus_getter", 16384U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"CurrentStatus", 16384U, 10240U, 20UL, 10UL}
        }
    };

    /******************************
    *
    * Service Configuration: PackageManagement
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment PackageManagement_ServiceIntfCfg
    {
        "ara.ucm.PackageManagement",
        PackageManagement::GetServiceIdentifier(),
        nullptr,
        PackageManagement_MethodConfigs,
        PackageManagement_FieldConfigs
    };
    return PackageManagement_ServiceIntfCfg;
}

} // namespace ucm
} // namespace ara

#endif
