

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
#include "config/implicit/Service.hpp"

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


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetEincInterfaceServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event EincInterface_EventConfigs[]
    {
        {"EventCyclicMsgTimeoutInd", 0U, 10240U, 20UL, 10UL },
        {"EventIncData", 1U, 10240U, 20UL, 10UL },
        {"EventIncStatus", 2U, 10240U, 20UL, 10UL },
        {"EventIncStatusMasterMcuInd", 3U, 10240U, 20UL, 10UL },
        {"EventIncStatusSlaveMcuInd", 4U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method EincInterface_MethodConfigs[]
    {
        {"MethodSendIncDataAsync", 0U, 10240U, 32U, 20U},
        {"MethodSendIncDataSync", 1U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: EincInterface
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment EincInterface_ServiceIntfCfg
    {
        "com.bosch.wave3.einc.EincInterface",
        EincInterface::GetServiceIdentifier(),
        EincInterface_EventConfigs,
        EincInterface_MethodConfigs,
        nullptr
    };
    return EincInterface_ServiceIntfCfg;
}

} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
