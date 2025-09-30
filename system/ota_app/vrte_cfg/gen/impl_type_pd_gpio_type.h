#ifndef IMPL_TYPE_PD_GPIO_TYPE_H
#define IMPL_TYPE_PD_GPIO_TYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_pd_gpio_type.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using PD_GPIO_TYPE = enum class PD_GPIO_TYPE:uint8_t {
                        LOW = 0U, 
                        HIGH = 1U, 
                        UNDEFINED = 2U
                      };

#endif

