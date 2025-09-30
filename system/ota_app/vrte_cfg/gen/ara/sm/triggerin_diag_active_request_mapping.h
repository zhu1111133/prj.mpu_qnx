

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

#ifndef ARA_SM_TRIGGERIN_DIAG_ACTIVE_REQUEST_MAPPING_HPP_INCLUDED
#define ARA_SM_TRIGGERIN_DIAG_ACTIVE_REQUEST_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace ara {
namespace sm {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: TriggerIn_Diag_Active_Request
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetTriggerIn_Diag_Active_RequestServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method TriggerIn_Diag_Active_Request_MethodConfigs[]
    {
        {"DiagActiveRequest", 0U, 10240U, 32U, 20U}
    };



    /******************************
    *
    * Service Configuration: TriggerIn_Diag_Active_Request
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment TriggerIn_Diag_Active_Request_ServiceIntfCfg
    {
        "ara.sm.TriggerIn_Diag_Active_Request",
        TriggerIn_Diag_Active_Request::GetServiceIdentifier(),
        nullptr,
        TriggerIn_Diag_Active_Request_MethodConfigs,
        nullptr
    };
    return TriggerIn_Diag_Active_Request_ServiceIntfCfg;
}

} // namespace sm
} // namespace ara

#endif
