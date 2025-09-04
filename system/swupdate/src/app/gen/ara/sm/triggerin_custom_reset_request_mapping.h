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
#include "config/Service.hpp"

namespace ara {
namespace sm {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: TriggerIn_Custom_Reset_Request
 * 
 * *****************************/






 /***************
 * Fields
 * **************/

/** \brief Ipc field configuration */
static ::com::config::ipc::Field TriggerIn_Custom_Reset_Request_FieldConfigs[]
{
    {
        "CustomResetRequest",
        false,
        true,
        false,
        {nullptr, 0, 0, 0, 0},
        {"CustomResetRequest_setter", 16385, true, 10240, 10240},
        {nullptr, 0, false, 0}
    }
}; 

/******************************
 *
 * Service Configuration: TriggerIn_Custom_Reset_Request
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface TriggerIn_Custom_Reset_Request_ServiceIntfCfg
{
    TriggerIn_Custom_Reset_Request::GetServiceIdentifier(),
    nullptr,
    nullptr,
    TriggerIn_Custom_Reset_Request_FieldConfigs
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance TriggerIn_Custom_Reset_Request_ProvidedIpcServiceInstances[]
{
    {
        &TriggerIn_Custom_Reset_Request_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance TriggerIn_Custom_Reset_Request_RequiredIpcServiceInstances[]
{
    {
        &TriggerIn_Custom_Reset_Request_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service TriggerIn_Custom_Reset_RequestCfg
{
    "TriggerIn_Custom_Reset_Request",
    TriggerIn_Custom_Reset_Request_ProvidedIpcServiceInstances,
    TriggerIn_Custom_Reset_Request_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace sm
} // namespace ara

#endif
