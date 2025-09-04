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
#include "config/Service.hpp"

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




 /***************
 * Methods
 * **************/

/** \brief Ipc method configuration */
static ::com::config::ipc::Method VehiclePackageManagement_MethodConfigs[]
{
    {"SwPackageInventory", 0, true, 1024, 1024},
    {"AllowCampaign", 1, true, 1024, 1024},
    {"CancelCampaign", 2, true, 1024, 1024},
    {"GetSwClusterInfo", 3, true, 1024, 1024},
    {"GetSwPackages", 4, true, 1024, 1024},
    {"TransferStart", 5, true, 1024, 1024},
    {"TransferVehiclePackage", 6, true, 1024, 1024},
    {"TransferData", 7, true, 209920, 209920},
    {"TransferExit", 8, true, 1024, 1024},
    {"DeleteTransfer", 9, true, 1024, 1024},
    {"Cancel", 10, true, 1024, 1024},
    {"GetCampaignHistory", 11, true, 1024, 1024},
    {"GetUpgradeResult", 12, true, 1024, 1024},
    {"Activate", 13, true, 1024, 1024},
    {"Revert", 14, true, 1024, 1024},
    {"Rollback", 15, true, 1024, 1024}
};


 /***************
 * Fields
 * **************/

/** \brief Ipc field configuration */
static ::com::config::ipc::Field VehiclePackageManagement_FieldConfigs[]
{
    {
        "SafetyConditions",
        true,
        false,
        true,
        {"SafetyConditions_getter", 16384, true, 10240, 10240},
        {nullptr, 0, 0, 0, 0},
        {"SafetyConditions", 16384, true /* true */, 10240 }
    },
    {
        "SafetyState",
        true,
        false,
        true,
        {"SafetyState_getter", 16386, true, 10240, 10240},
        {nullptr, 0, 0, 0, 0},
        {"SafetyState", 16386, true /* true */, 10240 }
    },
    {
        "TransferState",
        true,
        false,
        true,
        {"TransferState_getter", 16388, true, 10240, 10240},
        {nullptr, 0, 0, 0, 0},
        {"TransferState", 16388, true /* false */, 10240 }
    },
    {
        "RequestedPackage",
        true,
        false,
        true,
        {"RequestedPackage_getter", 16390, true, 10240, 10240},
        {nullptr, 0, 0, 0, 0},
        {"RequestedPackage", 16390, true /* false */, 10240 }
    }
}; 

/******************************
 *
 * Service Configuration: VehiclePackageManagement
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface VehiclePackageManagement_ServiceIntfCfg
{
    VehiclePackageManagement::GetServiceIdentifier(),
    nullptr,
    VehiclePackageManagement_MethodConfigs,
    VehiclePackageManagement_FieldConfigs
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance VehiclePackageManagement_ProvidedIpcServiceInstances[]
{
    {
        &VehiclePackageManagement_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance VehiclePackageManagement_RequiredIpcServiceInstances[]
{
    {
        &VehiclePackageManagement_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service VehiclePackageManagementCfg
{
    "VehiclePackageManagement",
    VehiclePackageManagement_ProvidedIpcServiceInstances,
    VehiclePackageManagement_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace vpkgmgr
} // namespace ucm
} // namespace ara

#endif
