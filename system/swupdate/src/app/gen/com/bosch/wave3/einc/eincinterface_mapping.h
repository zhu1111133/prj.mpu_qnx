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

#ifndef COM_BOSCH_WAVE3_EINC_EINCINTERFACE_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_EINC_EINCINTERFACE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace einc {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: EincInterface
 * 
 * *****************************/


 /***************
 * Events
 * **************/

/** \brief Ipc event configuration */
static ::com::config::ipc::Event EincInterface_EventConfigs[]
{
    {"EventIncData", 0, true /* true */, 10240 },
    {"EventIncStatus", 1, true /* false */, 10240 },
    {"EventIncStatusMasterMcuInd", 2, true /* false */, 10240 },
    {"EventIncStatusSlaveMcuInd", 3, true /* false */, 10240 },
    {"EventCyclicMsgTimeoutInd", 4, true /* false */, 10240 }
};


 /***************
 * Methods
 * **************/

/** \brief Ipc method configuration */
static ::com::config::ipc::Method EincInterface_MethodConfigs[]
{
    {"MethodSendIncDataAsync", 0, true, 10240, 10240},
    {"MethodSendIncDataSync", 1, true, 10240, 10240}
};



/******************************
 *
 * Service Configuration: EincInterface
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface EincInterface_ServiceIntfCfg
{
    EincInterface::GetServiceIdentifier(),
    EincInterface_EventConfigs,
    EincInterface_MethodConfigs,
    nullptr
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance EincInterface_ProvidedIpcServiceInstances[]
{
    {
        &EincInterface_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance EincInterface_RequiredIpcServiceInstances[]
{
    {
        &EincInterface_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service EincInterfaceCfg
{
    "EincInterface",
    EincInterface_ProvidedIpcServiceInstances,
    EincInterface_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
