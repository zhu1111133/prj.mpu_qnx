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
 * \\file  vehiclepackagemanagement_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VehiclePackageManagement
 *
 */
#ifndef ARA_UCM_VPKGMGR_VEHICLEPACKAGEMANAGEMENT_H_INCLUDED
#define ARA_UCM_VPKGMGR_VEHICLEPACKAGEMANAGEMENT_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>
#include "impl_type_applicationerrortype.h"
#include "impl_type_bytevectortype.h"
#include "impl_type_transferidtype.h"
#include "impl_type_transferstatetype.h"
#include "impl_type_swnametype.h"
#include "impl_type_safetyconditionsvectortype.h"
#include "impl_type_swnameversiontype.h"
#include "impl_type_safetystatesvectortype.h"
#include "impl_type_upgraderesultvectortype.h"
#include "impl_type_swclusterinfovectortype.h"
#include "impl_type_swnameversionvectortype.h"
#include "impl_type_swpackageinfovectortype.h"
#include "impl_type_campaignhistorytype.h"




namespace ara {
namespace ucm {
namespace vpkgmgr {

/**
 * Definition of output structures for methods.
 */

  /** Output structure for SwPackageInventory. **/
  using OutputSwPackageInventory = struct OutputSwPackageInventory {
      SwNameVersionVectorType RequiredSoftwarePackages;        
  };
  /** Output structure for AllowCampaign. **/
  using OutputAllowCampaign = struct OutputAllowCampaign {
      ApplicationErrorType error_code;        
  };
  /** Output structure for CancelCampaign. **/
  using OutputCancelCampaign = struct OutputCancelCampaign {
      ApplicationErrorType error_code;        
  };
  /** Output structure for GetSwClusterInfo. **/
  using OutputGetSwClusterInfo = struct OutputGetSwClusterInfo {
      SwClusterInfoVectorType swcluster_info;        
  };
  /** Output structure for GetSwPackages. **/
  using OutputGetSwPackages = struct OutputGetSwPackages {
      SwPackageInfoVectorType swpackage_info;        
  };
  /** Output structure for TransferStart. **/
  using OutputTransferStart = struct OutputTransferStart {
      TransferIdType transfer_id;        
      uint32_t BlockSize;        
  };
  /** Output structure for TransferVehiclePackage. **/
  using OutputTransferVehiclePackage = struct OutputTransferVehiclePackage {
      TransferIdType transfer_id;        
      uint32_t block_size;        
  };
  /** Output structure for TransferData. **/
  using OutputTransferData = struct OutputTransferData {
      ApplicationErrorType error_code;        
  };
  /** Output structure for TransferExit. **/
  using OutputTransferExit = struct OutputTransferExit {
      ApplicationErrorType error_code;        
  };
  /** Output structure for DeleteTransfer. **/
  using OutputDeleteTransfer = struct OutputDeleteTransfer {
      ApplicationErrorType error_code;        
  };
  /** Output structure for Cancel. **/
  using OutputCancel = struct OutputCancel {
      ApplicationErrorType error_code;        
  };
  /** Output structure for GetCampaignHistory. **/
  using OutputGetCampaignHistory = struct OutputGetCampaignHistory {
      CampaignHistoryType CampaignHistory;        
  };
  /** Output structure for GetUpgradeResult. **/
  using OutputGetUpgradeResult = struct OutputGetUpgradeResult {
      UpgradeResultVectorType result;        
  };
  /** Output structure for Activate. **/
  using OutputActivate = struct OutputActivate {
      ApplicationErrorType error_code;        
  };
  /** Output structure for Revert. **/
  using OutputRevert = struct OutputRevert {
      ApplicationErrorType error_code;        
  };
  /** Output structure for Rollback. **/
  using OutputRollback = struct OutputRollback {
      ApplicationErrorType error_code;        
  };

class VehiclePackageManagement
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier = ::com::utils::HashFnv1a64("ara/ucm/vpkgmgr/VehiclePackageManagement");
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

} // namespace vpkgmgr
} // namespace ucm
} // namespace ara

#endif
