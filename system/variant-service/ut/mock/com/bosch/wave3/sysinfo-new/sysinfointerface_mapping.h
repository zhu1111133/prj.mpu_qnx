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

#ifndef COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace sysinfo {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: SysInfoInterface
 * 
 * *****************************/


 /***************
 * Events
 * **************/

/** \brief Ipc event configuration */
static ::com::config::ipc::Event SysInfoInterface_EventConfigs[]
{
    {"SysInfoEvent", 0, true /* true */, 10240 }
};


 /***************
 * Methods
 * **************/

/** \brief Ipc method configuration */
static ::com::config::ipc::Method SysInfoInterface_MethodConfigs[]
{
    {"GetSysInfo", 0, true, 10240, 10240},
    {"GetSparePartNumber", 1, true, 10240, 10240},
    {"SetSparePartNumber", 2, true, 10240, 10240},
    {"GetSoftwarePartNumber", 3, true, 10240, 10240},
    {"SetSoftwarePartNumber", 4, true, 10240, 10240},
    {"GetEcuSerialNumber", 5, true, 10240, 10240},
    {"SetEcuSerialNumber", 6, true, 10240, 10240},
    {"GetVinDataIdentifier", 7, true, 10240, 10240},
    {"SetVinDataIdentifier", 8, true, 10240, 10240},
    {"GetProductPartNumber", 9, true, 10240, 10240},
    {"SetProductPartNumber", 10, true, 10240, 10240},
    {"GetProductSerialNumber", 11, true, 10240, 10240},
    {"SetProductSerialNumber", 12, true, 10240, 10240},
    {"GetHardwareNumber", 13, true, 10240, 10240},
    {"SetHardwareNumber", 14, true, 10240, 10240},
    {"GetByDID", 15, true, 10240, 10240},
    {"SetByDID", 16, true, 10240, 10240},
    {"GetUpdateInfo", 17, true, 10240, 10240}
};



/******************************
 *
 * Service Configuration: SysInfoInterface
 * 
 * *****************************/
 /** \brief Configuration Container */
static struct ::com::config::ipc::ServiceInterface SysInfoInterface_ServiceIntfCfg
{
    SysInfoInterface::GetServiceIdentifier(),
    SysInfoInterface_EventConfigs,
    SysInfoInterface_MethodConfigs,
    nullptr
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance SysInfoInterface_ProvidedIpcServiceInstances[]
{
    {
        &SysInfoInterface_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance SysInfoInterface_RequiredIpcServiceInstances[]
{
    {
        &SysInfoInterface_ServiceIntfCfg
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service SysInfoInterfaceCfg
{
    "SysInfoInterface",
    SysInfoInterface_ProvidedIpcServiceInstances,
    SysInfoInterface_RequiredIpcServiceInstances,
    nullptr,
    nullptr
};

} // namespace sysinfo
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
