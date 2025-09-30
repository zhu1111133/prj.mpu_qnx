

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

#ifndef ARA_SM_TRIGGEROUT_APPMSTATE_MAPPING_HPP_INCLUDED
#define ARA_SM_TRIGGEROUT_APPMSTATE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace ara {
namespace sm {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: TriggerOut_AppMState
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetTriggerOut_AppMStateServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event TriggerOut_AppMState_EventConfigs[]
    {
        {"Ev_NotifyAppMState", 0U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method TriggerOut_AppMState_MethodConfigs[]
    {
        {"getAppMState", 0U, 10240U, 10240U, 20U},
        {"reportClientState", 1U, 10240U, 32U, 20U}
    };



    /******************************
    *
    * Service Configuration: TriggerOut_AppMState
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment TriggerOut_AppMState_ServiceIntfCfg
    {
        "ara.sm.TriggerOut_AppMState",
        TriggerOut_AppMState::GetServiceIdentifier(),
        TriggerOut_AppMState_EventConfigs,
        TriggerOut_AppMState_MethodConfigs,
        nullptr
    };
    return TriggerOut_AppMState_ServiceIntfCfg;
}

} // namespace sm
} // namespace ara

#endif
