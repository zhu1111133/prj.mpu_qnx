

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

#ifndef DIAG_FILE_TRANSFER_SVI_DIAGFILETRANSFER_MAPPING_HPP_INCLUDED
#define DIAG_FILE_TRANSFER_SVI_DIAGFILETRANSFER_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace diag {
namespace file {
namespace transfer {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: Svi_DiagFileTransfer
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetSvi_DiagFileTransferServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method Svi_DiagFileTransfer_MethodConfigs[]
    {
        {"FileTransferData", 0U, 209716U, 209716U, 20U},
        {"FileTransferDelete", 1U, 10240U, 10240U, 20U},
        {"FileTransferExit", 2U, 10240U, 10240U, 20U},
        {"FileTransferUpload", 3U, 10240U, 10240U, 20U}
    };



    /******************************
    *
    * Service Configuration: Svi_DiagFileTransfer
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment Svi_DiagFileTransfer_ServiceIntfCfg
    {
        "diag.file.transfer.Svi_DiagFileTransfer",
        Svi_DiagFileTransfer::GetServiceIdentifier(),
        nullptr,
        Svi_DiagFileTransfer_MethodConfigs,
        nullptr
    };
    return Svi_DiagFileTransfer_ServiceIntfCfg;
}

} // namespace transfer
} // namespace file
} // namespace diag

#endif
