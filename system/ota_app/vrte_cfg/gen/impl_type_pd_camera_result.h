#ifndef IMPL_TYPE_PD_CAMERA_RESULT_H
#define IMPL_TYPE_PD_CAMERA_RESULT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_pd_camera_result.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using PD_CAMERA_RESULT = enum class PD_CAMERA_RESULT:uint8_t {
                            SUCCESS = 0U, 
                            FAIL = 1U, 
                            IN_PROGESSS = 2U
                          };

#endif

