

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

#ifndef ARA_UCM_VPKGMGR_VEHICLEPACKAGEMANAGEMENT_MAPPING_HPP_INCLUDED
#define ARA_UCM_VPKGMGR_VEHICLEPACKAGEMANAGEMENT_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace ara {
namespace ucm {
namespace vpkgmgr {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: VehiclePackageManagement
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetVehiclePackageManagementServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method VehiclePackageManagement_MethodConfigs[]
    {
        {"Activate", 0U, 1024U, 1024U, 20U},
        {"AllowCampaign", 1U, 1024U, 1024U, 20U},
        {"Cancel", 2U, 1024U, 1024U, 20U},
        {"CancelCampaign", 3U, 1024U, 1024U, 20U},
        {"DeleteTransfer", 4U, 1024U, 1024U, 20U},
        {"Finish", 5U, 1024U, 1024U, 20U},
        {"GetCampaignHistory", 6U, 1024U, 1024U, 20U},
        {"GetSwClusterInfo", 7U, 1024U, 1024U, 20U},
        {"GetSwPackages", 8U, 1024U, 1024U, 20U},
        {"GetUpgradeResult", 9U, 1024U, 1024U, 20U},
        {"Revert", 10U, 1024U, 1024U, 20U},
        {"Rollback", 11U, 1024U, 1024U, 20U},
        {"SwPackageInventory", 12U, 1024U, 1024U, 20U},
        {"TransferData", 13U, 209920U, 209920U, 20U},
        {"TransferExit", 14U, 1024U, 1024U, 20U},
        {"TransferStart", 15U, 1024U, 1024U, 20U},
        {"TransferVehiclePackage", 16U, 1024U, 1024U, 20U}
    };


    /***************
    * Fields
    * **************/

    /** \brief Implicit field configuration */
    static ::com::config::implicit::Field VehiclePackageManagement_FieldConfigs[]
    {
        {
            "RequestedPackage",
            true,
            false,
            true,
            {"RequestedPackage_getter", 16384U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"RequestedPackage", 16384U, 10240U, 20UL, 10UL}
        },
        {
            "SafetyConditions",
            true,
            false,
            true,
            {"SafetyConditions_getter", 16386U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"SafetyConditions", 16386U, 10240U, 20UL, 10UL}
        },
        {
            "SafetyState",
            true,
            false,
            true,
            {"SafetyState_getter", 16388U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"SafetyState", 16388U, 10240U, 20UL, 10UL}
        },
        {
            "TransferState",
            true,
            false,
            true,
            {"TransferState_getter", 16390U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"TransferState", 16390U, 10240U, 20UL, 10UL}
        }
    };

    /******************************
    *
    * Service Configuration: VehiclePackageManagement
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment VehiclePackageManagement_ServiceIntfCfg
    {
        "ara.ucm.vpkgmgr.VehiclePackageManagement",
        VehiclePackageManagement::GetServiceIdentifier(),
        nullptr,
        VehiclePackageManagement_MethodConfigs,
        VehiclePackageManagement_FieldConfigs
    };
    return VehiclePackageManagement_ServiceIntfCfg;
}

} // namespace vpkgmgr
} // namespace ucm
} // namespace ara

#endif
