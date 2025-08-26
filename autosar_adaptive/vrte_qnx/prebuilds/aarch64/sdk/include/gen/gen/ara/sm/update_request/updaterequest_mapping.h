

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/

#ifndef ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_MAPPING_HPP_INCLUDED
#define ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace ara {
namespace sm {
namespace update_request {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: UpdateRequest
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetUpdateRequestServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method UpdateRequest_MethodConfigs[]
    {
        {"PrepareRollback", 0U, 10240U, 10240U, 20U},
        {"PrepareUpdate", 1U, 10240U, 10240U, 20U},
        {"RequestUpdateSession", 2U, 10240U, 10240U, 20U},
        {"ResetMachine", 3U, 10240U, 10240U, 20U},
        {"StopUpdateSession", 4U, 10240U, 10240U, 20U},
        {"VerifyUpdate", 5U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: UpdateRequest
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment UpdateRequest_ServiceIntfCfg
    {
        "ara.sm.update_request.UpdateRequest",
        UpdateRequest::GetServiceIdentifier(),
        nullptr,
        UpdateRequest_MethodConfigs,
        nullptr
    };
    return UpdateRequest_ServiceIntfCfg;
}

} // namespace update_request
} // namespace sm
} // namespace ara

#endif
