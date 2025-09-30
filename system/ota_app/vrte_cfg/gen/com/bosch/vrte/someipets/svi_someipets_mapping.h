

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

#ifndef COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_MAPPING_HPP_INCLUDED
#define COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_MAPPING_HPP_INCLUDED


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
 * Service Interface: Svi_SomeipEts
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetSvi_SomeipEtsServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event Svi_SomeipEts_EventConfigs[]
    {
        {"TestEventUINT8", 0U, 10240U, 20UL, 10UL },
        {"TestEventUINT8Array", 1U, 10240U, 20UL, 10UL },
        {"TestEventUINT8E2E", 2U, 10240U, 20UL, 10UL },
        {"TestEventUINT8Multicast", 3U, 10240U, 20UL, 10UL },
        {"TestEventUINT8Reliable", 4U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method Svi_SomeipEts_MethodConfigs[]
    {
        {"checkByteOrder", 0U, 10240U, 10240U, 20U},
        {"clientServiceActivate", 1U, 10240U, 32U, 20U},
        {"clientServiceDeactivate", 2U, 10240U, 32U, 20U},
        {"clientServiceGetLastValueOfEventTCP", 3U, 10240U, 10240U, 20U},
        {"clientServiceGetLastValueOfEventUDPMulticast", 4U, 10240U, 10240U, 20U},
        {"clientServiceGetLastValueOfEventUDPUnicast", 5U, 10240U, 10240U, 20U},
        {"clientServiceSubscribeEventGroup", 6U, 10240U, 32U, 20U},
        {"echoBitfields", 7U, 10240U, 10240U, 20U},
        {"echoCommonDataTypes", 8U, 10240U, 10240U, 20U},
        {"echoENUM", 9U, 10240U, 10240U, 20U},
        {"echoFLOAT64", 10U, 10240U, 10240U, 20U},
        {"echoINT64", 11U, 10240U, 10240U, 20U},
        {"echoINT8", 12U, 10240U, 10240U, 20U},
        {"echoStaticUINT8Array", 13U, 10240U, 10240U, 20U},
        {"echoUINT8", 14U, 10240U, 10240U, 20U},
        {"echoUINT8Array", 15U, 10240U, 10240U, 20U},
        {"echoUINT8Array16BitLength", 16U, 10240U, 10240U, 20U},
        {"echoUINT8Array2Dim", 17U, 10240U, 10240U, 20U},
        {"echoUINT8Array8BitLength", 18U, 10240U, 10240U, 20U},
        {"echoUINT8ArrayMinSize", 19U, 10240U, 10240U, 20U},
        {"echoUINT8E2E", 20U, 10240U, 10240U, 20U},
        {"echoUINT8RELIABLE", 21U, 10240U, 10240U, 20U},
        {"echoUNION", 22U, 10240U, 10240U, 20U},
        {"echoUTF16DYNAMIC", 23U, 10240U, 10240U, 20U},
        {"echoUTF16FIXED", 24U, 10240U, 10240U, 20U},
        {"echoUTF8DYNAMIC", 25U, 10240U, 10240U, 20U},
        {"echoUTF8FIXED", 26U, 10240U, 10240U, 20U},
        {"resetInterface", 27U, 10240U, 32U, 20U},
        {"suspendInterface", 28U, 10240U, 32U, 20U},
        {"triggerEventUINT8", 29U, 10240U, 32U, 20U},
        {"triggerEventUINT8Array", 30U, 10240U, 32U, 20U},
        {"triggerEventUINT8E2E", 31U, 10240U, 32U, 20U},
        {"triggerEventUINT8Multicast", 32U, 10240U, 32U, 20U},
        {"triggerEventUINT8Reliable", 33U, 10240U, 32U, 20U}
    };


    /***************
    * Fields
    * **************/

    /** \brief Implicit field configuration */
    static ::com::config::implicit::Field Svi_SomeipEts_FieldConfigs[]
    {
        {
            "InterfaceVersion",
            true,
            false,
            true,
            {"InterfaceVersion_getter", 16384U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"InterfaceVersion", 16384U, 10240U, 20UL, 10UL}
        },
        {
            "TestFieldUINT8",
            true,
            true,
            true,
            {"TestFieldUINT8_getter", 16386U, 10240U, 10240U, 20U},
            {"TestFieldUINT8_setter", 16387U, 10240U, 10240U, 20U},
            {"TestFieldUINT8", 16386U, 10240U, 20UL, 10UL}
        },
        {
            "TestFieldUINT8Array",
            true,
            true,
            true,
            {"TestFieldUINT8Array_getter", 16388U, 10240U, 10240U, 20U},
            {"TestFieldUINT8Array_setter", 16389U, 10240U, 10240U, 20U},
            {"TestFieldUINT8Array", 16388U, 10240U, 20UL, 10UL}
        },
        {
            "TestFieldUINT8Reliable",
            true,
            true,
            true,
            {"TestFieldUINT8Reliable_getter", 16390U, 10240U, 10240U, 20U},
            {"TestFieldUINT8Reliable_setter", 16391U, 10240U, 10240U, 20U},
            {"TestFieldUINT8Reliable", 16390U, 10240U, 20UL, 10UL}
        }
    };

    /******************************
    *
    * Service Configuration: Svi_SomeipEts
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment Svi_SomeipEts_ServiceIntfCfg
    {
        "com.bosch.vrte.someipets.Svi_SomeipEts",
        Svi_SomeipEts::GetServiceIdentifier(),
        Svi_SomeipEts_EventConfigs,
        Svi_SomeipEts_MethodConfigs,
        Svi_SomeipEts_FieldConfigs
    };
    return Svi_SomeipEts_ServiceIntfCfg;
}

} // namespace someipets
} // namespace vrte
} // namespace bosch
} // namespace com

#endif
