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

#ifndef COM_BOSCH_WAVE3_ESM_ESMINTERFACE_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_ESM_ESMINTERFACE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace esm {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: EsmInterface
 * 
 * *****************************/




 /***************
 * Methods
 * **************/

/** \brief Ipc method configuration */
static ::com::config::ipc::Method EsmInterface_MethodConfigs[]
{
    {"GetEsmSwitchFwVersion", 0, true, 128, 128},
    {"GetSwitchEfuseStatus", 1, true, 128, 128},
    {"GetPortLinkStatus", 2, true, 128, 128},
    {"GetPortCurSqiValue", 3, true, 128, 128},
    {"GetPortMinSqiValue", 4, true, 128, 128},
    {"GetPortPolarityStatus", 5, true, 128, 128},
    {"GetPortMode", 6, true, 128, 128},
    {"SetPortMode", 7, true, 128, 128},
    {"GetPortSpeed", 8, true, 128, 128},
    {"SetPortSpeed", 9, true, 128, 128},
    {"GetPortTestMode", 10, true, 128, 128},
    {"SetPortTestMode", 11, true, 128, 128},
    {"GetPortLineStatus", 12, true, 128, 128},
    {"GetPortDropPktNum", 13, true, 512, 512},
    {"EnableTcpdump", 14, true, 128, 128},
    {"DisableTcpDump", 15, true, 128, 128},
    {"EnableSwitchPortMirror", 16, true, 128, 128},
    {"DisableSwitchPortMirror", 17, true, 128, 128},
    {"GetPortMibStatistics", 18, true, 4096, 4096},
    {"GetSwitchATU", 19, true, 2048, 2048},
    {"GetMgbe0_0WorkState", 20, true, 128, 128},
    {"ReadSwitchReg", 21, true, 128, 128},
    {"WriteSwitchReg", 22, true, 128, 128},
    {"ReadPhyReg", 23, true, 128, 128},
    {"WritePhyReg", 24, true, 128, 128},
    {"ReadPortFramLoseRate", 25, true, 128, 128},
    {"EthWildcardCmd", 26, true, 4096, 4096},
    {"SwitchFwUpdate", 27, true, 1024, 1024},
    {"GetSwitchFwUpdateState", 28, true, 128, 128}
};



/******************************
 *
 * Service Configuration: EsmInterface
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface EsmInterface_ServiceIntfCfg
{
    EsmInterface::GetServiceIdentifier(),
    nullptr,
    EsmInterface_MethodConfigs,
    nullptr
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance EsmInterface_ProvidedIpcServiceInstances[]
{
    {
        &EsmInterface_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance EsmInterface_RequiredIpcServiceInstances[]
{
    {
        &EsmInterface_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service EsmInterfaceCfg
{
    "EsmInterface",
    EsmInterface_ProvidedIpcServiceInstances,
    EsmInterface_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace esm
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
