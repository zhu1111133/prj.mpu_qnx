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
 * \\file  eincinterface_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for EincInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_EINC_EINCINTERFACE_H_INCLUDED
#define COM_BOSCH_WAVE3_EINC_EINCINTERFACE_H_INCLUDED

#include "ara/com/types.h"
//------------------
#include <cstdint>
#include "impl_type_string.h"
#include "impl_type_incstatus.h"
#include "impl_type_incstatusmastermcuind.h"
#include "impl_type_incstatusslavemcuind.h"
#include "impl_type_cyclicmsgtimeoutind.h"
#include "impl_type_vector_uint8_t.h"
#include "impl_type_incdata.h"




namespace com {
namespace bosch {
namespace wave3 {
namespace einc {

/**
 * Definition of output structures for methods.
 */

  /** MethodSendIncDataAsync is a fire-and-forget method. **/
  /** Output structure for MethodSendIncDataSync. **/
  using OutputMethodSendIncDataSync = struct OutputMethodSendIncDataSync {
      int32_t res;        
  };

} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
