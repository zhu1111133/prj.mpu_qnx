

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
#include "config/implicit/Service.hpp"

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


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetEsmInterfaceServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method EsmInterface_MethodConfigs[]
    {
        {"DisableSwitchPortMirror", 0U, 128U, 128U, 20U},
        {"DisableTcpDump", 1U, 128U, 128U, 20U},
        {"EnableSwitchPortMirror", 2U, 128U, 128U, 20U},
        {"EnableTcpdump", 3U, 128U, 128U, 20U},
        {"EthWildcardCmd", 4U, 4096U, 4096U, 20U},
        {"GetEsmSwitchFwVersion", 5U, 128U, 128U, 20U},
        {"GetMgbe0_0WorkState", 6U, 128U, 128U, 20U},
        {"GetPortCurSqiValue", 7U, 128U, 128U, 20U},
        {"GetPortDropPktNum", 8U, 512U, 512U, 20U},
        {"GetPortLineStatus", 9U, 128U, 128U, 20U},
        {"GetPortLinkStatus", 10U, 128U, 128U, 20U},
        {"GetPortMibStatistics", 11U, 4096U, 4096U, 20U},
        {"GetPortMinSqiValue", 12U, 128U, 128U, 20U},
        {"GetPortMode", 13U, 128U, 128U, 20U},
        {"GetPortPolarityStatus", 14U, 128U, 128U, 20U},
        {"GetPortSpeed", 15U, 128U, 128U, 20U},
        {"GetPortTestMode", 16U, 128U, 128U, 20U},
        {"GetSwitchATU", 17U, 2048U, 2048U, 20U},
        {"GetSwitchEfuseStatus", 18U, 128U, 128U, 20U},
        {"GetSwitchFwUpdateState", 19U, 128U, 128U, 20U},
        {"ReadPhyReg", 20U, 128U, 128U, 20U},
        {"ReadPortFramLoseRate", 21U, 128U, 128U, 20U},
        {"ReadSwitchReg", 22U, 128U, 128U, 20U},
        {"SetPortMode", 23U, 128U, 128U, 20U},
        {"SetPortSpeed", 24U, 128U, 128U, 20U},
        {"SetPortTestMode", 25U, 128U, 128U, 20U},
        {"SwitchFwUpdate", 26U, 1024U, 32U, 20U},
        {"WritePhyReg", 27U, 128U, 128U, 20U},
        {"WriteSwitchReg", 28U, 128U, 128U, 20U}
    };



    /******************************
    *
    * Service Configuration: EsmInterface
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment EsmInterface_ServiceIntfCfg
    {
        "com.bosch.wave3.esm.EsmInterface",
        EsmInterface::GetServiceIdentifier(),
        nullptr,
        EsmInterface_MethodConfigs,
        nullptr
    };
    return EsmInterface_ServiceIntfCfg;
}

} // namespace esm
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
