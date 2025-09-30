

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

#ifndef RB_ARADIAGGW_CALIBRATION_MAPPING_HPP_INCLUDED
#define RB_ARADIAGGW_CALIBRATION_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace rb {
namespace aradiaggw {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: Calibration
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetCalibrationServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method Calibration_MethodConfigs[]
    {
        {"calibration", 0U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: Calibration
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment Calibration_ServiceIntfCfg
    {
        "rb.aradiaggw.Calibration",
        Calibration::GetServiceIdentifier(),
        nullptr,
        Calibration_MethodConfigs,
        nullptr
    };
    return Calibration_ServiceIntfCfg;
}

} // namespace aradiaggw
} // namespace rb

#endif
