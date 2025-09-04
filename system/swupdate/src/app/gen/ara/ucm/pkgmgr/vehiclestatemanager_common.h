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
 * \\file  vehiclestatemanager_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VehicleStateManager
 *
 */
#ifndef ARA_UCM_PKGMGR_VEHICLESTATEMANAGER_H_INCLUDED
#define ARA_UCM_PKGMGR_VEHICLESTATEMANAGER_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_applicationerrortype.h"
#include "impl_type_safetyconditionsvectortype.h"
#include "impl_type_safetystatesvectortype.h"




namespace ara {
namespace ucm {
namespace pkgmgr {

/**
 * Definition of output structures for methods.
 */

  /** Output structure for SafetyState. **/
  using OutputSafetyState = struct OutputSafetyState {
      ApplicationErrorType error_code;        
  };
  /** Output structure for VehicleCheck. **/
  using OutputVehicleCheck = struct OutputVehicleCheck {
      ApplicationErrorType error_code;        
  };

class VehicleStateManager
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier = ::com::utils::HashFnv1a64("ara/ucm/pkgmgr/VehicleStateManager");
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
