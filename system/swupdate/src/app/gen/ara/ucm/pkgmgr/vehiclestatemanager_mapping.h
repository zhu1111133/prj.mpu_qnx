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

#ifndef ARA_UCM_PKGMGR_VEHICLESTATEMANAGER_MAPPING_HPP_INCLUDED
#define ARA_UCM_PKGMGR_VEHICLESTATEMANAGER_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

namespace ara {
namespace ucm {
namespace pkgmgr {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: VehicleStateManager
 * 
 * *****************************/




 /***************
 * Methods
 * **************/

/** \brief Ipc method configuration */
static ::com::config::ipc::Method VehicleStateManager_MethodConfigs[]
{
    {"SafetyState", 0, true, 10240, 10240},
    {"VehicleCheck", 1, true, 10240, 10240}
};


 /***************
 * Fields
 * **************/

/** \brief Ipc field configuration */
static ::com::config::ipc::Field VehicleStateManager_FieldConfigs[]
{
    {
        "SafetyConditions",
        true,
        false,
        true,
        {"SafetyConditions_getter", 16384, true, 10240, 10240},
        {nullptr, 0, 0, 0, 0},
        {"SafetyConditions", 16384, true /* true */, 10240 }
    }
}; 

/******************************
 *
 * Service Configuration: VehicleStateManager
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface VehicleStateManager_ServiceIntfCfg
{
    VehicleStateManager::GetServiceIdentifier(),
    nullptr,
    VehicleStateManager_MethodConfigs,
    VehicleStateManager_FieldConfigs
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance VehicleStateManager_ProvidedIpcServiceInstances[]
{
    {
        &VehicleStateManager_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance VehicleStateManager_RequiredIpcServiceInstances[]
{
    {
        &VehicleStateManager_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service VehicleStateManagerCfg
{
    "VehicleStateManager",
    VehicleStateManager_ProvidedIpcServiceInstances,
    VehicleStateManager_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace pkgmgr
} // namespace ucm
} // namespace ara

#endif
