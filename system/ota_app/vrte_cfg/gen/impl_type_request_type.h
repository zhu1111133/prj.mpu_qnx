#ifndef IMPL_TYPE_REQUEST_TYPE_H
#define IMPL_TYPE_REQUEST_TYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_request_type.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using Request_Type = enum class Request_Type:uint8_t {
                        CAMERA_LINK_STATUS = 0U, 
                        CAMERA_FIRMWARE, 
                        READ_CAMERA_REG, 
                        WRITE_CAMERA_REG, 
                        UNKNOWN_ACTION = 255U
                      };

#endif

