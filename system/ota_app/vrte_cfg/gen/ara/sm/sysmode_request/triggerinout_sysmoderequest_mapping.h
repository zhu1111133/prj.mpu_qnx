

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

#ifndef ARA_SM_SYSMODE_REQUEST_TRIGGERINOUT_SYSMODEREQUEST_MAPPING_HPP_INCLUDED
#define ARA_SM_SYSMODE_REQUEST_TRIGGERINOUT_SYSMODEREQUEST_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace ara {
namespace sm {
namespace sysmode_request {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: TriggerInOut_SysModeRequest
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetTriggerInOut_SysModeRequestServiceIntfCfg()
{




    /***************
    * Fields
    * **************/

    /** \brief Implicit field configuration */
    static ::com::config::implicit::Field TriggerInOut_SysModeRequest_FieldConfigs[]
    {
        {
            "SysModeRequest",
            false,
            true,
            false,
            {nullptr, 0U, 0U, 0U, 0U},
            {"SysModeRequest_setter", 16385U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0UL, 0UL}
        },
        {
            "SysModeRequestResult",
            true,
            false,
            true,
            {"SysModeRequestResult_getter", 16386U, 10240U, 10240U, 20U},
            {nullptr, 0U, 0U, 0U, 0U},
            {"SysModeRequestResult", 16386U, 10240U, 20UL, 10UL}
        }
    };

    /******************************
    *
    * Service Configuration: TriggerInOut_SysModeRequest
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment TriggerInOut_SysModeRequest_ServiceIntfCfg
    {
        "ara.sm.sysmode_request.TriggerInOut_SysModeRequest",
        TriggerInOut_SysModeRequest::GetServiceIdentifier(),
        nullptr,
        nullptr,
        TriggerInOut_SysModeRequest_FieldConfigs
    };
    return TriggerInOut_SysModeRequest_ServiceIntfCfg;
}

} // namespace sysmode_request
} // namespace sm
} // namespace ara

#endif
