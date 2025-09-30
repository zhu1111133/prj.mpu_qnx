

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

#ifndef ARA_SM_TRIGGEROUT_ECUSTATENOTIFIER_MAPPING_HPP_INCLUDED
#define ARA_SM_TRIGGEROUT_ECUSTATENOTIFIER_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace ara {
namespace sm {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: TriggerOut_EcuStateNotifier
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetTriggerOut_EcuStateNotifierServiceIntfCfg()
{




    /***************
    * Fields
    * **************/

    /** \brief Implicit field configuration */
    static ::com::config::implicit::Field TriggerOut_EcuStateNotifier_FieldConfigs[]
    {
        {
            "EcuModeTriggerOut",
            true,
            false,
            true,
            {"EcuModeTriggerOut_getter", 16384U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"EcuModeTriggerOut", 16384U, 10240U, 20UL, 10UL}
        }
    };

    /******************************
    *
    * Service Configuration: TriggerOut_EcuStateNotifier
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment TriggerOut_EcuStateNotifier_ServiceIntfCfg
    {
        "ara.sm.TriggerOut_EcuStateNotifier",
        TriggerOut_EcuStateNotifier::GetServiceIdentifier(),
        nullptr,
        nullptr,
        TriggerOut_EcuStateNotifier_FieldConfigs
    };
    return TriggerOut_EcuStateNotifier_ServiceIntfCfg;
}

} // namespace sm
} // namespace ara

#endif
