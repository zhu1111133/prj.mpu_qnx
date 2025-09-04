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

#ifndef DIAG_CLEAR_DTC_SVI_DIAGCLEARDTC_MAPPING_HPP_INCLUDED
#define DIAG_CLEAR_DTC_SVI_DIAGCLEARDTC_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

namespace diag {
namespace clear {
namespace dtc {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: Svi_DiagClearDtc
 * 
 * *****************************/




 /***************
 * Methods
 * **************/

/** \brief Ipc method configuration */
static ::com::config::ipc::Method Svi_DiagClearDtc_MethodConfigs[]
{
    {"DiagClearDtc", 0, true, 10240, 10240}
};



/******************************
 *
 * Service Configuration: Svi_DiagClearDtc
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface Svi_DiagClearDtc_ServiceIntfCfg
{
    Svi_DiagClearDtc::GetServiceIdentifier(),
    nullptr,
    Svi_DiagClearDtc_MethodConfigs,
    nullptr
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance Svi_DiagClearDtc_ProvidedIpcServiceInstances[]
{
    {
        &Svi_DiagClearDtc_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance Svi_DiagClearDtc_RequiredIpcServiceInstances[]
{
    {
        &Svi_DiagClearDtc_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service Svi_DiagClearDtcCfg
{
    "Svi_DiagClearDtc",
    Svi_DiagClearDtc_ProvidedIpcServiceInstances,
    Svi_DiagClearDtc_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace dtc
} // namespace clear
} // namespace diag

#endif
