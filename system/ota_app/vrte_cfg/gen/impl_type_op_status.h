#ifndef IMPL_TYPE_OP_STATUS_H
#define IMPL_TYPE_OP_STATUS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_op_status.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using op_status = enum class op_status:uint8_t {
                     SUCCESS = 0U, 
                     GENERAL_ERR = 1U, 
                     REWRITE_ERR = 2U
                   };

#endif

