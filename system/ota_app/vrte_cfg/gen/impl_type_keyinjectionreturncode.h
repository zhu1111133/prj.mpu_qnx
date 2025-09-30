#ifndef IMPL_TYPE_KEYINJECTIONRETURNCODE_H
#define IMPL_TYPE_KEYINJECTIONRETURNCODE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_keyinjectionreturncode.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using KeyInjectionReturnCode = enum class KeyInjectionReturnCode:uint8_t {
                                  SUCCESS = 0U, 
                                  EFUSE_INJECTION_FAIL = 1U, 
                                  INVALID_PAYLOAD_FORMAT = 2U, 
                                  INVALID_STORAGE_LOCATION = 3U, 
                                  KEY_NOT_EXISTS = 4U, 
                                  KEY_ID_NOT_SUPPORT = 5U, 
                                  MEMORY_ALLOC_FAILED = 6U, 
                                  KEY_STORE_RPMB_FAILED = 7U, 
                                  CRC_CHECK_FAILED = 8U, 
                                  EINC_ERROR = 9U, 
                                  GNENRAL_ERROR = 10U
                                };

#endif

