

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
#include "config/implicit/Service.hpp"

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


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetVehicleDriverApplicationServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method VehicleDriverApplication_MethodConfigs[]
    {
        {"AllowCampaign", 0U, 10240U, 10240U, 20U},
        {"CancelCampaign", 1U, 10240U, 10240U, 20U},
        {"DriverApproval", 2U, 10240U, 10240U, 20U},
        {"GetCampaignHistory", 3U, 10240U, 10240U, 20U},
        {"GetSwClusterDescription", 4U, 10240U, 10240U, 20U},
        {"GetSwPackageDescription", 5U, 10240U, 10240U, 20U},
        {"GetSwProcessProgress", 6U, 10240U, 10240U, 20U},
        {"GetSwTransferProgress", 7U, 10240U, 10240U, 20U}
    };


    /***************
    * Fields
    * **************/

    /** \brief Implicit field configuration */
    static ::com::config::implicit::Field VehicleDriverApplication_FieldConfigs[]
    {
        {
            "ApprovalRequired",
            true,
            false,
            true,
            {"ApprovalRequired_getter", 16384U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"ApprovalRequired", 16384U, 10240U, 20UL, 10UL}
        },
        {
            "CampaignState",
            true,
            false,
            true,
            {"CampaignState_getter", 16386U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"CampaignState", 16386U, 10240U, 20UL, 10UL}
        },
        {
            "SafetyConditions",
            true,
            false,
            true,
            {"SafetyConditions_getter", 16388U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"SafetyConditions", 16388U, 10240U, 20UL, 10UL}
        },
        {
            "SafetyState",
            true,
            false,
            true,
            {"SafetyState_getter", 16390U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"SafetyState", 16390U, 10240U, 20UL, 10UL}
        }
    };

    /******************************
    *
    * Service Configuration: VehicleDriverApplication
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment VehicleDriverApplication_ServiceIntfCfg
    {
        "ara.ucm.pkgmgr.vdi.VehicleDriverApplication",
        VehicleDriverApplication::GetServiceIdentifier(),
        nullptr,
        VehicleDriverApplication_MethodConfigs,
        VehicleDriverApplication_FieldConfigs
    };
    return VehicleDriverApplication_ServiceIntfCfg;
}

} // namespace vdi
} // namespace pkgmgr
} // namespace ucm
} // namespace ara

#endif
