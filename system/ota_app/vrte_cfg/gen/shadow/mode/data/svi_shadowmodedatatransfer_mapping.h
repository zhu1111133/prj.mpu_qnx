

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

#ifndef SHADOW_MODE_DATA_SVI_SHADOWMODEDATATRANSFER_MAPPING_HPP_INCLUDED
#define SHADOW_MODE_DATA_SVI_SHADOWMODEDATATRANSFER_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace shadow {
namespace mode {
namespace data {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: Svi_ShadowModeDataTransfer
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetSvi_ShadowModeDataTransferServiceIntfCfg()
{
    /***************
    * Events
    * **************/

    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event Svi_ShadowModeDataTransfer_EventConfigs[]
    {
        {"DtcDataTransfer", 0U, 10240U, 20UL, 10UL },
        {"ItcDataTransfer", 1U, 10240U, 20UL, 10UL }
    };


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method Svi_ShadowModeDataTransfer_MethodConfigs[]
    {
        {"checkItcMsgStatus", 0U, 10240U, 32U, 20U}
    };



    /******************************
    *
    * Service Configuration: Svi_ShadowModeDataTransfer
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment Svi_ShadowModeDataTransfer_ServiceIntfCfg
    {
        "shadow.mode.data.Svi_ShadowModeDataTransfer",
        Svi_ShadowModeDataTransfer::GetServiceIdentifier(),
        Svi_ShadowModeDataTransfer_EventConfigs,
        Svi_ShadowModeDataTransfer_MethodConfigs,
        nullptr
    };
    return Svi_ShadowModeDataTransfer_ServiceIntfCfg;
}

} // namespace data
} // namespace mode
} // namespace shadow

#endif
