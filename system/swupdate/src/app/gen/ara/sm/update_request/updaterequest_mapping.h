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

#ifndef ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_MAPPING_HPP_INCLUDED
#define ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

namespace ara {
namespace sm {
namespace update_request {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: UpdateRequest
 * 
 * *****************************/




 /***************
 * Methods
 * **************/

/** \brief Ipc method configuration */
static ::com::config::ipc::Method UpdateRequest_MethodConfigs[]
{
    {"ResetMachine", 0, true, 10240, 10240},
    {"StopUpdateSession", 1, true, 10240, 10240},
    {"RequestUpdateSession", 2, true, 10240, 10240},
    {"PrepareUpdate", 3, true, 10240, 10240},
    {"VerifyUpdate", 4, true, 10240, 10240},
    {"PrepareRollback", 5, true, 10240, 10240}
};



/******************************
 *
 * Service Configuration: UpdateRequest
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface UpdateRequest_ServiceIntfCfg
{
    UpdateRequest::GetServiceIdentifier(),
    nullptr,
    UpdateRequest_MethodConfigs,
    nullptr
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance UpdateRequest_ProvidedIpcServiceInstances[]
{
    {
        &UpdateRequest_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance UpdateRequest_RequiredIpcServiceInstances[]
{
    {
        &UpdateRequest_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service UpdateRequestCfg
{
    "UpdateRequest",
    UpdateRequest_ProvidedIpcServiceInstances,
    UpdateRequest_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace update_request
} // namespace sm
} // namespace ara

#endif
