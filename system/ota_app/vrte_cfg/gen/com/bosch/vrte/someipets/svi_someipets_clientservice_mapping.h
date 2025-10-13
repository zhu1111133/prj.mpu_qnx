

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

#ifndef COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_CLIENTSERVICE_MAPPING_HPP_INCLUDED
#define COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_CLIENTSERVICE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace com {
namespace bosch {
namespace vrte {
namespace someipets {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: Svi_SomeipEts_ClientService
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetSvi_SomeipEts_ClientServiceServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event Svi_SomeipEts_ClientService_EventConfigs[]
    {
        {"TestEventUINT8", 0U, 10240U, 20UL, 10UL },
        {"TestEventUINT8Multicast", 1U, 10240U, 20UL, 10UL },
        {"TestEventUINT8Reliable", 2U, 10240U, 20UL, 10UL }
    };





    /******************************
    *
    * Service Configuration: Svi_SomeipEts_ClientService
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment Svi_SomeipEts_ClientService_ServiceIntfCfg
    {
        "com.bosch.vrte.someipets.Svi_SomeipEts_ClientService",
        Svi_SomeipEts_ClientService::GetServiceIdentifier(),
        Svi_SomeipEts_ClientService_EventConfigs,
        nullptr,
        nullptr
    };
    return Svi_SomeipEts_ClientService_ServiceIntfCfg;
}

} // namespace someipets
} // namespace vrte
} // namespace bosch
} // namespace com

#endif
