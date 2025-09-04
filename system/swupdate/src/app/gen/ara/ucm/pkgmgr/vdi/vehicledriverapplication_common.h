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
 * \\file  vehicledriverapplication_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VehicleDriverApplication
 *
 */
#ifndef ARA_UCM_PKGMGR_VDI_VEHICLEDRIVERAPPLICATION_H_INCLUDED
#define ARA_UCM_PKGMGR_VDI_VEHICLEDRIVERAPPLICATION_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>
#include "impl_type_applicationerrortype.h"
#include "impl_type_campaignstatetype.h"
#include "impl_type_safetyconditionsvectortype.h"
#include "impl_type_safetystatesvectortype.h"
#include "impl_type_swdescvectortype.h"
#include "impl_type_campaignhistorytype.h"




namespace ara {
namespace ucm {
namespace pkgmgr {
namespace vdi {

/**
 * Definition of output structures for methods.
 */

  /** Output structure for CancelCampaign. **/
  using OutputCancelCampaign = struct OutputCancelCampaign {
      ApplicationErrorType error_code;        
  };
  /** Output structure for AllowCampaign. **/
  using OutputAllowCampaign = struct OutputAllowCampaign {
      ApplicationErrorType error_code;        
  };
  /** Output structure for DriverApproval. **/
  using OutputDriverApproval = struct OutputDriverApproval {
      ApplicationErrorType error_code;        
  };
  /** Output structure for GetCampaignHistory. **/
  using OutputGetCampaignHistory = struct OutputGetCampaignHistory {
      CampaignHistoryType history;        
  };
  /** Output structure for GetSwClusterDescription. **/
  using OutputGetSwClusterDescription = struct OutputGetSwClusterDescription {
      SwDescVectorType SoftwareClusterDescriptions;        
  };
  /** Output structure for GetSwPackageDescription. **/
  using OutputGetSwPackageDescription = struct OutputGetSwPackageDescription {
      SwDescVectorType Packages;        
  };
  /** Output structure for GetSwProcessProgress. **/
  using OutputGetSwProcessProgress = struct OutputGetSwProcessProgress {
      uint8_t progress;        
  };
  /** Output structure for GetSwTransferProgress. **/
  using OutputGetSwTransferProgress = struct OutputGetSwTransferProgress {
      uint8_t progress;        
  };

class VehicleDriverApplication
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier = ::com::utils::HashFnv1a64("ara/ucm/pkgmgr/vdi/VehicleDriverApplication");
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

} // namespace vdi
} // namespace pkgmgr
} // namespace ucm
} // namespace ara

#endif
