/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#ifndef _EINC_SAFETY_ERR_H_
#define _EINC_SAFETY_ERR_H_ /*PRQA S 5003 ++*/

// #include "NvEpl.h"

namespace wave3 {
namespace einc {

const uint16_t EINC_EPL_REPORT_ID = 0x2202;

const uint32_t EINC_EPL_ERRCODE_INVALID            = 0x20000000;
const uint32_t EINC_EPL_ERRCODE_E2E_COUNTER_ERR    = 0x21000000;
const uint32_t EINC_EPL_ERRCODE_CRC_VERIFY_FAIL    = 0x22000000;
const uint32_t EINC_EPL_ERRCODE_CYCLIC_MSG_TIMEOUT = 0x23000000;
const uint32_t EINC_EPL_ERRCODE_LINK_LOST          = 0x24000000;
const uint32_t EINC_EPL_ERRCODE_TRX_FAIL           = 0x25000000;
const uint32_t EINC_EPL_ERRCODE_SYSYEM_ERR         = 0x26000000;

}
}

#endif
