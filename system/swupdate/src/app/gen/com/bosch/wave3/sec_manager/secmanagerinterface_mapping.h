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

#ifndef COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace sec_manager {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: SecManagerInterface
 * 
 * *****************************/




 /***************
 * Methods
 * **************/

/** \brief Ipc method configuration */
static ::com::config::ipc::Method SecManagerInterface_MethodConfigs[]
{
    {"InjectKey", 0, true, 1024, 1024},
    {"GetKeyInjectResult", 1, true, 100, 100},
    {"GetALLKeyInjectResult", 2, true, 128, 128},
    {"GetSeed", 3, true, 1024, 1024},
    {"SecAccVerify", 4, true, 2048, 2048},
    {"GetHash", 5, true, 4096, 4096},
    {"RsaVerify", 6, true, 2048, 2048},
    {"GetLifecycle", 7, true, 120, 120},
    {"GetSignatureKeyType", 8, true, 120, 120},
    {"SetLifecycle", 9, true, 120, 120},
    {"GetRBChallenge", 10, true, 200, 200},
    {"VerifyRBResponse", 11, true, 1024, 1024},
    {"SetSecureFlag", 12, true, 100, 100},
    {"GetSecureFlag", 13, true, 100, 100}
};



/******************************
 *
 * Service Configuration: SecManagerInterface
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface SecManagerInterface_ServiceIntfCfg
{
    SecManagerInterface::GetServiceIdentifier(),
    nullptr,
    SecManagerInterface_MethodConfigs,
    nullptr
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance SecManagerInterface_ProvidedIpcServiceInstances[]
{
    {
        &SecManagerInterface_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance SecManagerInterface_RequiredIpcServiceInstances[]
{
    {
        &SecManagerInterface_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service SecManagerInterfaceCfg
{
    "SecManagerInterface",
    SecManagerInterface_ProvidedIpcServiceInstances,
    SecManagerInterface_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
