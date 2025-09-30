#ifndef IMPL_TYPE_ARA_SM_FASTSLEEPTYPE_H
#define IMPL_TYPE_ARA_SM_FASTSLEEPTYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_fastsleeptype.h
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
    namespace sm {
        using FastSleepType = enum class FastSleepType:uint8_t {
                                 kFastSleepInit = 0U, 
                                 /**********************************************
                                  * FastSleep Init
                                  */
                                 kFastSleepEntry = 1U, 
                                 /**********************************************
                                  * enter FastSleep
                                  */
                                 kFastSleepExit = 2U, 
                                 /**********************************************
                                  * exit FastSleep
                                  */
                                 kFastSleepReserved = 0xFFU
                               };
    }
}

#endif

