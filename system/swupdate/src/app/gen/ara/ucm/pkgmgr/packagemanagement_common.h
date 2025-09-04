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
/**
 * \\file  packagemanagement_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for PackageManagement
 *
 */
#ifndef ARA_UCM_PKGMGR_PACKAGEMANAGEMENT_H_INCLUDED
#define ARA_UCM_PKGMGR_PACKAGEMANAGEMENT_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>
#include "impl_type_applicationerrorstype.h"
#include "impl_type_bytevectortype.h"
#include "impl_type_packagemanagerstatustype.h"
#include "impl_type_transferidtype.h"
#include "impl_type_ucmidentifiertype.h"
#include "impl_type_swclusterinfovectortype.h"
#include "impl_type_swdescvectortype.h"
#include "impl_type_swpackageinfovectortype.h"
#include "impl_type_gethistoryvectortype.h"




namespace ara {
namespace ucm {
namespace pkgmgr {

/**
 * Definition of output structures for methods.
 */

  /** Output structure for GetId. **/
  using OutputGetId = struct OutputGetId {
      UCMIdentifierType get_id;        
  };
  /** Output structure for Finish. **/
  using OutputFinish = struct OutputFinish {
      ApplicationErrorsType error_code;        
  };
  /** Output structure for Cancel. **/
  using OutputCancel = struct OutputCancel {
      ApplicationErrorsType error_code;        
  };
  /** Output structure for Rollback. **/
  using OutputRollback = struct OutputRollback {
      ApplicationErrorsType error_code;        
  };
  /** Output structure for Activate. **/
  using OutputActivate = struct OutputActivate {
      ApplicationErrorsType error_code;        
  };
  /** Output structure for TransferStart. **/
  using OutputTransferStart = struct OutputTransferStart {
      TransferIdType transfer_id;        
  };
  /** Output structure for TransferData. **/
  using OutputTransferData = struct OutputTransferData {
      ApplicationErrorsType error_code;        
  };
  /** Output structure for TransferExit. **/
  using OutputTransferExit = struct OutputTransferExit {
      ApplicationErrorsType error_code;        
  };
  /** Output structure for ProcessSwPackage. **/
  using OutputProcessSwPackage = struct OutputProcessSwPackage {
      ApplicationErrorsType error_code;        
  };
  /** Output structure for GetSwProcessProgress. **/
  using OutputGetSwProcessProgress = struct OutputGetSwProcessProgress {
      uint8_t progress;        
  };
  /** Output structure for GetSwClusterChangeInfo. **/
  using OutputGetSwClusterChangeInfo = struct OutputGetSwClusterChangeInfo {
      SwClusterInfoVectorType swcluster_info;        
  };
  /** Output structure for DeleteTransfer. **/
  using OutputDeleteTransfer = struct OutputDeleteTransfer {
      ApplicationErrorsType error_code;        
  };
  /** Output structure for GetSwClusterInfo. **/
  using OutputGetSwClusterInfo = struct OutputGetSwClusterInfo {
      SwClusterInfoVectorType swcluster_info;        
  };
  /** Output structure for GetSwClusterDescription. **/
  using OutputGetSwClusterDescription = struct OutputGetSwClusterDescription {
      SwDescVectorType swclusterdesc_info;        
  };
  /** Output structure for GetSwPackages. **/
  using OutputGetSwPackages = struct OutputGetSwPackages {
      SwPackageInfoVectorType swpackage_info;        
  };
  /** Output structure for RevertProcessedSwPackages. **/
  using OutputRevertProcessedSwPackages = struct OutputRevertProcessedSwPackages {
      ApplicationErrorsType error_code;        
  };
  /** Output structure for GetHistory. **/
  using OutputGetHistory = struct OutputGetHistory {
      GetHistoryVectorType history;        
  };

class PackageManagement
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier = ::com::utils::HashFnv1a64("ara/ucm/pkgmgr/PackageManagement");
        return identifier;
    }

    static const ara::com::ServiceIdentifier& GetServiceVersion()
    {
        static const ara::com::ServiceVersion version = "0.0";
        return version;
    }        

    static uint8_t GetMajorVersion()
    {
        uint8_t major = 1;
        return major;
    }

    static uint32_t GetMinorVersion()
    {
        uint32_t minor = 0;
        return minor;
    }

    static bool IsSerialized() {return false;}
};

} // namespace pkgmgr
} // namespace ucm
} // namespace ara

#endif
