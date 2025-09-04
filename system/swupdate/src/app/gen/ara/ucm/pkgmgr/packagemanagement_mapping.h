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

#ifndef ARA_UCM_PKGMGR_PACKAGEMANAGEMENT_MAPPING_HPP_INCLUDED
#define ARA_UCM_PKGMGR_PACKAGEMANAGEMENT_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

namespace ara {
namespace ucm {
namespace pkgmgr {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: PackageManagement
 * 
 * *****************************/




 /***************
 * Methods
 * **************/

/** \brief Ipc method configuration */
static ::com::config::ipc::Method PackageManagement_MethodConfigs[]
{
    {"GetId", 0, true, 1024, 1024},
    {"Finish", 1, true, 1024, 1024},
    {"Cancel", 2, true, 1024, 1024},
    {"Rollback", 3, true, 1024, 1024},
    {"Activate", 4, true, 1024, 1024},
    {"TransferStart", 5, true, 1024, 1024},
    {"TransferData", 6, true, 209920, 209920},
    {"TransferExit", 7, true, 1024, 1024},
    {"ProcessSwPackage", 8, true, 1024, 1024},
    {"GetSwProcessProgress", 9, true, 1024, 1024},
    {"GetSwClusterChangeInfo", 10, true, 1024, 1024},
    {"DeleteTransfer", 11, true, 1024, 1024},
    {"GetSwClusterInfo", 12, true, 1024, 1024},
    {"GetSwClusterDescription", 13, true, 1024, 1024},
    {"GetSwPackages", 14, true, 1024, 1024},
    {"RevertProcessedSwPackages", 15, true, 1024, 1024},
    {"GetHistory", 16, true, 1024, 1024}
};


 /***************
 * Fields
 * **************/

/** \brief Ipc field configuration */
static ::com::config::ipc::Field PackageManagement_FieldConfigs[]
{
    {
        "CurrentStatus",
        true,
        false,
        true,
        {"CurrentStatus_getter", 16384, true, 10240, 10240},
        {nullptr, 0, 0, 0, 0},
        {"CurrentStatus", 16384, true /* false */, 10240 }
    }
}; 

/******************************
 *
 * Service Configuration: PackageManagement
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface PackageManagement_ServiceIntfCfg
{
    PackageManagement::GetServiceIdentifier(),
    nullptr,
    PackageManagement_MethodConfigs,
    PackageManagement_FieldConfigs
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance PackageManagement_ProvidedIpcServiceInstances[]
{
    {
        &PackageManagement_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance PackageManagement_RequiredIpcServiceInstances[]
{
    {
        &PackageManagement_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service PackageManagementCfg
{
    "PackageManagement",
    PackageManagement_ProvidedIpcServiceInstances,
    PackageManagement_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace pkgmgr
} // namespace ucm
} // namespace ara

#endif
