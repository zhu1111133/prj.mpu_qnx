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

#ifndef COM_BOSCH_WAVE3_LOGSERVER_LOGSERVERINTERFACE_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_LOGSERVER_LOGSERVERINTERFACE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace logserver {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: logServerInterface
 * 
 * *****************************/




 /***************
 * Methods
 * **************/

/** \brief Ipc method configuration */
static ::com::config::ipc::Method logServerInterface_MethodConfigs[]
{
    {"clearLog", 0, true, 10240, 10240},
    {"getClearLogResult", 1, true, 10240, 10240}
};



/******************************
 *
 * Service Configuration: logServerInterface
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface logServerInterface_ServiceIntfCfg
{
    LogServerInterface::GetServiceIdentifier(),
    nullptr,
    logServerInterface_MethodConfigs,
    nullptr
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance logServerInterface_ProvidedIpcServiceInstances[]
{
    {
        &logServerInterface_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance logServerInterface_RequiredIpcServiceInstances[]
{
    {
        &logServerInterface_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service logServerInterfaceCfg
{
    "logServerInterface",
    logServerInterface_ProvidedIpcServiceInstances,
    logServerInterface_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace logserver
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
