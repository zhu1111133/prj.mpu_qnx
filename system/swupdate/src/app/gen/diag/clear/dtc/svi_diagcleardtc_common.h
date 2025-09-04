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
 * \\file  svi_diagcleardtc_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Svi_DiagClearDtc
 *
 */
#ifndef DIAG_CLEAR_DTC_SVI_DIAGCLEARDTC_H_INCLUDED
#define DIAG_CLEAR_DTC_SVI_DIAGCLEARDTC_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
#include "ara/com/exceptions.hpp"
//------------------
#include "diag/clear/dtc/impl_type_vresult.h"




namespace diag {
namespace clear {
namespace dtc {

/**
 * Definition of output structures for methods.
 */

  /** Output structure for DiagClearDtc. **/
  using OutputDiagClearDtc = struct OutputDiagClearDtc {
      diag::clear::dtc::VResult ret;        
  };

class Svi_DiagClearDtc
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier = ::com::utils::HashFnv1a64("diag/clear/dtc/Svi_DiagClearDtc");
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

} // namespace dtc
} // namespace clear
} // namespace diag

#endif
