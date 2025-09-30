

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

#ifndef ARA_SM_TRIGGERIN_CUSTOM_RESET_REQUEST_MAPPING_HPP_INCLUDED
#define ARA_SM_TRIGGERIN_CUSTOM_RESET_REQUEST_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace ara {
namespace sm {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: TriggerIn_Custom_Reset_Request
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetTriggerIn_Custom_Reset_RequestServiceIntfCfg()
{




    /***************
    * Fields
    * **************/

    /** \brief Implicit field configuration */
    static ::com::config::implicit::Field TriggerIn_Custom_Reset_Request_FieldConfigs[]
    {
        {
            "CustomResetRequest",
            false,
            true,
            false,
            {nullptr, 0U, 0U, 0U, 0U},
            {"CustomResetRequest_setter", 16385U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0UL, 0UL}
        }
    };

    /******************************
    *
    * Service Configuration: TriggerIn_Custom_Reset_Request
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment TriggerIn_Custom_Reset_Request_ServiceIntfCfg
    {
        "ara.sm.TriggerIn_Custom_Reset_Request",
        TriggerIn_Custom_Reset_Request::GetServiceIdentifier(),
        nullptr,
        nullptr,
        TriggerIn_Custom_Reset_Request_FieldConfigs
    };
    return TriggerIn_Custom_Reset_Request_ServiceIntfCfg;
}

} // namespace sm
} // namespace ara

#endif
