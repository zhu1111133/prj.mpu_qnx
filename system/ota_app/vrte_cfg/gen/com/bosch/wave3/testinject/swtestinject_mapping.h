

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

#ifndef COM_BOSCH_WAVE3_TESTINJECT_SWTESTINJECT_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_TESTINJECT_SWTESTINJECT_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace testinject {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: SWTestInject
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetSWTestInjectServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event SWTestInject_EventConfigs[]
    {
        {"injectEvent", 0U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method SWTestInject_MethodConfigs[]
    {
        {"reportTestExeResult", 0U, 10240U, 32U, 20U}
    };



    /******************************
    *
    * Service Configuration: SWTestInject
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment SWTestInject_ServiceIntfCfg
    {
        "com.bosch.wave3.testinject.SWTestInject",
        SWTestInject::GetServiceIdentifier(),
        SWTestInject_EventConfigs,
        SWTestInject_MethodConfigs,
        nullptr
    };
    return SWTestInject_ServiceIntfCfg;
}

} // namespace testinject
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
