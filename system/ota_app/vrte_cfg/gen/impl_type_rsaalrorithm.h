#ifndef IMPL_TYPE_RSAALRORITHM_H
#define IMPL_TYPE_RSAALRORITHM_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_rsaalrorithm.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using rsaalrorithm = enum class rsaalrorithm:uint8_t {
                        RSA_3072 = 0U, 
                        RSA_4096 = 1U, 
                        RSA_2048 = 2U
                      };

#endif

