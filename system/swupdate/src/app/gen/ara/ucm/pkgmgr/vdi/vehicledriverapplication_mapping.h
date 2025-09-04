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

#ifndef ARA_UCM_PKGMGR_VDI_VEHICLEDRIVERAPPLICATION_MAPPING_HPP_INCLUDED
#define ARA_UCM_PKGMGR_VDI_VEHICLEDRIVERAPPLICATION_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

namespace ara {
namespace ucm {
namespace pkgmgr {
namespace vdi {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: VehicleDriverApplication
 * 
 * *****************************/




 /***************
 * Methods
 * **************/

/** \brief Ipc method configuration */
static ::com::config::ipc::Method VehicleDriverApplication_MethodConfigs[]
{
    {"CancelCampaign", 0, true, 10240, 10240},
    {"AllowCampaign", 1, true, 10240, 10240},
    {"DriverApproval", 2, true, 10240, 10240},
    {"GetCampaignHistory", 3, true, 10240, 10240},
    {"GetSwClusterDescription", 4, true, 10240, 10240},
    {"GetSwPackageDescription", 5, true, 10240, 10240},
    {"GetSwProcessProgress", 6, true, 10240, 10240},
    {"GetSwTransferProgress", 7, true, 10240, 10240}
};


 /***************
 * Fields
 * **************/

/** \brief Ipc field configuration */
static ::com::config::ipc::Field VehicleDriverApplication_FieldConfigs[]
{
    {
        "ApprovalRequired",
        true,
        false,
        true,
        {"ApprovalRequired_getter", 16384, true, 10240, 10240},
        {nullptr, 0, 0, 0, 0},
        {"ApprovalRequired", 16384, true /* false */, 10240 }
    },
    {
        "CampaignState",
        true,
        false,
        true,
        {"CampaignState_getter", 16386, true, 10240, 10240},
        {nullptr, 0, 0, 0, 0},
        {"CampaignState", 16386, true /* false */, 10240 }
    },
    {
        "SafetyConditions",
        true,
        false,
        true,
        {"SafetyConditions_getter", 16388, true, 10240, 10240},
        {nullptr, 0, 0, 0, 0},
        {"SafetyConditions", 16388, true /* true */, 10240 }
    },
    {
        "SafetyState",
        true,
        false,
        true,
        {"SafetyState_getter", 16390, true, 10240, 10240},
        {nullptr, 0, 0, 0, 0},
        {"SafetyState", 16390, true /* true */, 10240 }
    }
}; 

/******************************
 *
 * Service Configuration: VehicleDriverApplication
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface VehicleDriverApplication_ServiceIntfCfg
{
    VehicleDriverApplication::GetServiceIdentifier(),
    nullptr,
    VehicleDriverApplication_MethodConfigs,
    VehicleDriverApplication_FieldConfigs
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance VehicleDriverApplication_ProvidedIpcServiceInstances[]
{
    {
        &VehicleDriverApplication_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance VehicleDriverApplication_RequiredIpcServiceInstances[]
{
    {
        &VehicleDriverApplication_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service VehicleDriverApplicationCfg
{
    "VehicleDriverApplication",
    VehicleDriverApplication_ProvidedIpcServiceInstances,
    VehicleDriverApplication_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace vdi
} // namespace pkgmgr
} // namespace ucm
} // namespace ara

#endif
