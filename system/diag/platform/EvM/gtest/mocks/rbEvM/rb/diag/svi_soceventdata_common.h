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
 * \\file  svi_soceventdata_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for Svi_SocEventData
 *
 */
#ifndef RB_DIAG_SVI_SOCEVENTDATA_H_INCLUDED
#define RB_DIAG_SVI_SOCEVENTDATA_H_INCLUDED

#include "ara/com/types.h"
// #include "ara/runtime.h"
// #include "utils/HashFnv1a.hpp"
// #include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>
// #include "impl_type_eventid_type.h"
// #include "impl_type_eventstatus_type.h"
#include "impl_type_vector_eventlistitem.h"




namespace rb {
namespace diag {

/**
 * Definition of output structures for methods.
 */

  /** Output structure for setEventStatus. **/
  using OutputsetEventStatus = struct OutputsetEventStatus {
      uint8_t err_code;
  };
  /** Output structure for setEventStatusVector. **/
  using OutputsetEventStatusVector = struct OutputsetEventStatusVector {
      uint8_t err_code;
  };
class Svi_SocEventData
{
// public:
//     static uint64_t GetServiceIdentifier()
//     {
//         uint64_t identifier = ::com::utils::HashFnv1a64("rb/diag/Svi_SocEventData");
//         return identifier;
//     }

//     static const ara::com::ServiceIdentifier& GetServiceVersion()
//     {
//         static const ara::com::ServiceVersion version = "0.0";
//         return version;
//     }

//     static uint8_t GetMajorVersion()
//     {
//         uint8_t major = 1;
//         return major;
//     }

//     static uint32_t GetMinorVersion()
//     {
//         uint32_t minor = 0;
//         return minor;
//     }

//     static bool IsSerialized() {return false;}
};

} // namespace diag
} // namespace rb

#endif
