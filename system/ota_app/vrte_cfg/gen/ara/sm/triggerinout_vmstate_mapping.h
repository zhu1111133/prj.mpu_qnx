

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

#ifndef ARA_SM_TRIGGERINOUT_VMSTATE_MAPPING_HPP_INCLUDED
#define ARA_SM_TRIGGERINOUT_VMSTATE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace ara {
namespace sm {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: TriggerInOut_VmState
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetTriggerInOut_VmStateServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event TriggerInOut_VmState_EventConfigs[]
    {
        {"Ev_NotifyVMStates", 0U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method TriggerInOut_VmState_MethodConfigs[]
    {
        {"getVMState", 0U, 10240U, 10240U, 20U},
        {"registVMClient", 1U, 10240U, 32U, 20U},
        {"reportVMClientState", 2U, 10240U, 32U, 20U}
    };



    /******************************
    *
    * Service Configuration: TriggerInOut_VmState
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment TriggerInOut_VmState_ServiceIntfCfg
    {
        "ara.sm.TriggerInOut_VmState",
        TriggerInOut_VmState::GetServiceIdentifier(),
        TriggerInOut_VmState_EventConfigs,
        TriggerInOut_VmState_MethodConfigs,
        nullptr
    };
    return TriggerInOut_VmState_ServiceIntfCfg;
}

} // namespace sm
} // namespace ara

#endif
