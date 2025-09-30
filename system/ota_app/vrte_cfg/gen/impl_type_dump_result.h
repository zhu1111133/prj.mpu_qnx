#ifndef IMPL_TYPE_DUMP_RESULT_H
#define IMPL_TYPE_DUMP_RESULT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_dump_result.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using DUMP_RESULT = enum class DUMP_RESULT:uint8_t {
                       FINISH = 0U, 
                       ON_PROGRESS = 1U, 
                       FAIL = 2U
                     };

#endif

