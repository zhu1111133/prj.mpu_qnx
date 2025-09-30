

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

#ifndef RB_DIAG_SVI_SOCFIDDATA_MAPPING_HPP_INCLUDED
#define RB_DIAG_SVI_SOCFIDDATA_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace diag {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: Svi_SocFidData
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetSvi_SocFidDataServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event Svi_SocFidData_EventConfigs[]
    {
        {"ReactionIdList_Data", 0U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method Svi_SocFidData_MethodConfigs[]
    {
        {"setEplStatus", 0U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: Svi_SocFidData
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment Svi_SocFidData_ServiceIntfCfg
    {
        "rb.diag.Svi_SocFidData",
        Svi_SocFidData::GetServiceIdentifier(),
        Svi_SocFidData_EventConfigs,
        Svi_SocFidData_MethodConfigs,
        nullptr
    };
    return Svi_SocFidData_ServiceIntfCfg;
}

} // namespace diag
} // namespace rb

#endif
