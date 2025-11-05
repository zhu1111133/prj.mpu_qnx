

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
#include "config/implicit/Service.hpp"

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


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetVehicleStateManagerServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method VehicleStateManager_MethodConfigs[]
    {
        {"SafetyState", 0U, 10240U, 10240U, 20U},
        {"VehicleCheck", 1U, 10240U, 10240U, 20U}
    };


    /***************
    * Fields
    * **************/

    /** \brief Implicit field configuration */
    static ::com::config::implicit::Field VehicleStateManager_FieldConfigs[]
    {
        {
            "SafetyConditions",
            true,
            false,
            true,
            {"SafetyConditions_getter", 16384U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"SafetyConditions", 16384U, 10240U, 20UL, 10UL}
        }
    };

    /******************************
    *
    * Service Configuration: VehicleStateManager
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment VehicleStateManager_ServiceIntfCfg
    {
        "ara.ucm.pkgmgr.VehicleStateManager",
        VehicleStateManager::GetServiceIdentifier(),
        nullptr,
        VehicleStateManager_MethodConfigs,
        VehicleStateManager_FieldConfigs
    };
    return VehicleStateManager_ServiceIntfCfg;
}

} // namespace pkgmgr
} // namespace ucm
} // namespace ara

#endif
