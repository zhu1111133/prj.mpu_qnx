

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

#ifndef DIAG_CLEAR_DTC_SVI_DIAGCLEARDTC_MAPPING_HPP_INCLUDED
#define DIAG_CLEAR_DTC_SVI_DIAGCLEARDTC_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace diag {
namespace clear {
namespace dtc {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: Svi_DiagClearDtc
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetSvi_DiagClearDtcServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method Svi_DiagClearDtc_MethodConfigs[]
    {
        {"DiagClearDtc", 0U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: Svi_DiagClearDtc
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment Svi_DiagClearDtc_ServiceIntfCfg
    {
        "diag.clear.dtc.Svi_DiagClearDtc",
        Svi_DiagClearDtc::GetServiceIdentifier(),
        nullptr,
        Svi_DiagClearDtc_MethodConfigs,
        nullptr
    };
    return Svi_DiagClearDtc_ServiceIntfCfg;
}

} // namespace dtc
} // namespace clear
} // namespace diag

#endif
