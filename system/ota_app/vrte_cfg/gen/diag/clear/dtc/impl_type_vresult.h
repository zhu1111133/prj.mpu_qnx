#ifndef IMPL_TYPE_DIAG_CLEAR_DTC_VRESULT_H
#define IMPL_TYPE_DIAG_CLEAR_DTC_VRESULT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    diag/clear/dtc/impl_type_vresult.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace diag {
    namespace clear {
        namespace dtc {
            using VResult = enum class VResult:uint8_t {
                               E_OK = 0U, 
                               E_NOT_OK = 1U
                             };
        }
    }
}

#endif

