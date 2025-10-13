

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

#ifndef HD_MAP_DATA_SVI_HDMAPDATADATATRANSFER_MAPPING_HPP_INCLUDED
#define HD_MAP_DATA_SVI_HDMAPDATADATATRANSFER_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace hd {
namespace map {
namespace data {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: Svi_HdMapDataDataTransfer
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetSvi_HdMapDataDataTransferServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method Svi_HdMapDataDataTransfer_MethodConfigs[]
    {
        {"HdMapAccountErrorData", 0U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: Svi_HdMapDataDataTransfer
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment Svi_HdMapDataDataTransfer_ServiceIntfCfg
    {
        "hd.map.data.Svi_HdMapDataDataTransfer",
        Svi_HdMapDataDataTransfer::GetServiceIdentifier(),
        nullptr,
        Svi_HdMapDataDataTransfer_MethodConfigs,
        nullptr
    };
    return Svi_HdMapDataDataTransfer_ServiceIntfCfg;
}

} // namespace data
} // namespace map
} // namespace hd

#endif
