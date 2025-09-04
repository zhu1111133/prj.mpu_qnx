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

#ifndef ARA_SM_SYSMODE_REQUEST_TRIGGERINOUT_SYSMODEREQUEST_MAPPING_HPP_INCLUDED
#define ARA_SM_SYSMODE_REQUEST_TRIGGERINOUT_SYSMODEREQUEST_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

namespace ara {
namespace sm {
namespace sysmode_request {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: TriggerInOut_SysModeRequest
 * 
 * *****************************/






 /***************
 * Fields
 * **************/

/** \brief Ipc field configuration */
static ::com::config::ipc::Field TriggerInOut_SysModeRequest_FieldConfigs[]
{
    {
        "SysModeRequest",
        false,
        true,
        false,
        {nullptr, 0, 0, 0, 0},
        {"SysModeRequest_setter", 16385, true, 10240, 10240},
        {nullptr, 0, false, 0}
    },
    {
        "SysModeRequestResult",
        true,
        false,
        true,
        {"SysModeRequestResult_getter", 16386, true, 10240, 10240},
        {nullptr, 0, 0, 0, 0},
        {"SysModeRequestResult", 16386, true /* false */, 10240 }
    }
}; 

/******************************
 *
 * Service Configuration: TriggerInOut_SysModeRequest
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface TriggerInOut_SysModeRequest_ServiceIntfCfg
{
    TriggerInOut_SysModeRequest::GetServiceIdentifier(),
    nullptr,
    nullptr,
    TriggerInOut_SysModeRequest_FieldConfigs
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance TriggerInOut_SysModeRequest_ProvidedIpcServiceInstances[]
{
    {
        &TriggerInOut_SysModeRequest_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance TriggerInOut_SysModeRequest_RequiredIpcServiceInstances[]
{
    {
        &TriggerInOut_SysModeRequest_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service TriggerInOut_SysModeRequestCfg
{
    "TriggerInOut_SysModeRequest",
    TriggerInOut_SysModeRequest_ProvidedIpcServiceInstances,
    TriggerInOut_SysModeRequest_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace sysmode_request
} // namespace sm
} // namespace ara

#endif
