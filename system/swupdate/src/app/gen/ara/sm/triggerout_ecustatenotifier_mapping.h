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
#include "config/Service.hpp"

namespace ara {
namespace sm {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: TriggerOut_EcuStateNotifier
 * 
 * *****************************/






 /***************
 * Fields
 * **************/

/** \brief Ipc field configuration */
static ::com::config::ipc::Field TriggerOut_EcuStateNotifier_FieldConfigs[]
{
    {
        "EcuModeTriggerOut",
        true,
        false,
        true,
        {"EcuModeTriggerOut_getter", 16384, true, 10240, 10240},
        {nullptr, 0, 0, 0, 0},
        {"EcuModeTriggerOut", 16384, true /* true */, 10240 }
    }
}; 

/******************************
 *
 * Service Configuration: TriggerOut_EcuStateNotifier
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface TriggerOut_EcuStateNotifier_ServiceIntfCfg
{
    TriggerOut_EcuStateNotifier::GetServiceIdentifier(),
    nullptr,
    nullptr,
    TriggerOut_EcuStateNotifier_FieldConfigs
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance TriggerOut_EcuStateNotifier_ProvidedIpcServiceInstances[]
{
    {
        &TriggerOut_EcuStateNotifier_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance TriggerOut_EcuStateNotifier_RequiredIpcServiceInstances[]
{
    {
        &TriggerOut_EcuStateNotifier_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service TriggerOut_EcuStateNotifierCfg
{
    "TriggerOut_EcuStateNotifier",
    TriggerOut_EcuStateNotifier_ProvidedIpcServiceInstances,
    TriggerOut_EcuStateNotifier_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace sm
} // namespace ara

#endif
