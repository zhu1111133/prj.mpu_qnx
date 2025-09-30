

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

#ifndef ARA_SM_TRIGGEROUT_POWER_STATE_MAPPING_HPP_INCLUDED
#define ARA_SM_TRIGGEROUT_POWER_STATE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace ara {
namespace sm {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: TriggerOut_Power_State
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetTriggerOut_Power_StateServiceIntfCfg()
{




    /***************
    * Fields
    * **************/

    /** \brief Implicit field configuration */
    static ::com::config::implicit::Field TriggerOut_Power_State_FieldConfigs[]
    {
        {
            "Notifier",
            true,
            false,
            true,
            {"Notifier_getter", 16384U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"Notifier", 16384U, 10240U, 20UL, 10UL}
        }
    };

    /******************************
    *
    * Service Configuration: TriggerOut_Power_State
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment TriggerOut_Power_State_ServiceIntfCfg
    {
        "ara.sm.TriggerOut_Power_State",
        TriggerOut_Power_State::GetServiceIdentifier(),
        nullptr,
        nullptr,
        TriggerOut_Power_State_FieldConfigs
    };
    return TriggerOut_Power_State_ServiceIntfCfg;
}

} // namespace sm
} // namespace ara

#endif
