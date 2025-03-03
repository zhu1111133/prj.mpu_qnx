#ifndef IMPL_TYPE_ARA_DIAG_INTERNAL_ACTIVITYSTATUSENUMTYPE_H
#define IMPL_TYPE_ARA_DIAG_INTERNAL_ACTIVITYSTATUSENUMTYPE_H

/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/diag/internal/impl_type_activitystatusenumtype.h
 * \\authors This file was generated with VRTE DataTypes Generator
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {

namespace diag {

namespace internal {

/**********************************************
 * definition of datatypes
 */
using ActivityStatusEnumType = enum class ActivityStatusEnumType:uint8_t
{
   /**********************************************
    * ActivityStatus of uint8//
    */
   kActive   = 0x00U,
   kInactive = 0x01U
};

}

}

}

#endif
