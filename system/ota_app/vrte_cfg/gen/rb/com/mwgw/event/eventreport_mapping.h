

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

#ifndef RB_COM_MWGW_EVENT_EVENTREPORT_MAPPING_HPP_INCLUDED
#define RB_COM_MWGW_EVENT_EVENTREPORT_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace com {
namespace mwgw {
namespace event {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: eventReport
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetEventReportServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event eventReport_EventConfigs[]
    {
        {"eventdata", 0U, 10240U, 20UL, 10UL }
    };





    /******************************
    *
    * Service Configuration: eventReport
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment eventReport_ServiceIntfCfg
    {
        "rb.com.mwgw.event.eventReport",
        EventReport::GetServiceIdentifier(),
        eventReport_EventConfigs,
        nullptr,
        nullptr
    };
    return eventReport_ServiceIntfCfg;
}

} // namespace event
} // namespace mwgw
} // namespace com
} // namespace rb

#endif
