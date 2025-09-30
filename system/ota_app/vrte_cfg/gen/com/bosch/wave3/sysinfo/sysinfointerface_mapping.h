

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
#include "config/implicit/Service.hpp"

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


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetSysInfoInterfaceServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event SysInfoInterface_EventConfigs[]
    {
        {"SysInfoEvent", 0U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method SysInfoInterface_MethodConfigs[]
    {
        {"GetByDID", 0U, 10240U, 10240U, 20U},
        {"GetEcuSerialNumber", 1U, 10240U, 10240U, 20U},
        {"GetHardwareNumber", 2U, 10240U, 10240U, 20U},
        {"GetProductPartNumber", 3U, 10240U, 10240U, 20U},
        {"GetProductSerialNumber", 4U, 10240U, 10240U, 20U},
        {"GetSoftwarePartNumber", 5U, 10240U, 10240U, 20U},
        {"GetSparePartNumber", 6U, 10240U, 10240U, 20U},
        {"GetSysInfo", 7U, 10240U, 10240U, 20U},
        {"GetUpdateInfo", 8U, 10240U, 10240U, 20U},
        {"GetVinDataIdentifier", 9U, 10240U, 10240U, 20U},
        {"SetByDID", 10U, 10240U, 10240U, 20U},
        {"SetEcuSerialNumber", 11U, 10240U, 10240U, 20U},
        {"SetHardwareNumber", 12U, 10240U, 10240U, 20U},
        {"SetProductPartNumber", 13U, 10240U, 10240U, 20U},
        {"SetProductSerialNumber", 14U, 10240U, 10240U, 20U},
        {"SetSoftwarePartNumber", 15U, 10240U, 10240U, 20U},
        {"SetSparePartNumber", 16U, 10240U, 10240U, 20U},
        {"SetVinDataIdentifier", 17U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: SysInfoInterface
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment SysInfoInterface_ServiceIntfCfg
    {
        "com.bosch.wave3.sysinfo.SysInfoInterface",
        SysInfoInterface::GetServiceIdentifier(),
        SysInfoInterface_EventConfigs,
        SysInfoInterface_MethodConfigs,
        nullptr
    };
    return SysInfoInterface_ServiceIntfCfg;
}

} // namespace sysinfo
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
