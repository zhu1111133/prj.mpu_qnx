/************************************************************************
 * FILE         : sec_service.h
 * SW-COMPONENT : sec_service
 * DESCRIPTION  : Common definition of security service
 * AUTHOR       : hu.zhang5@cn.bosch.com
 *
 * COPYRIGHT    : (c)2025 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#ifndef TA_SEC_SERVICE_SEC_SERVICE_H_
#define TA_SEC_SERVICE_SEC_SERVICE_H_

#include <inttypes.h>
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

#define SEC_SERVICE_UUID                                                       \
    {                                                                          \
        0xc1c05f12, 0xce10, 0x441b, {                                          \
            0x98, 0xea, 0xd1, 0x23, 0x24, 0x37, 0x74, 0xc7                     \
        }                                                                      \
    }

/**
 * @def STORE_SEC_DATA
 * inout    params[0].value a:storage_type, b:key_index
 * inout    params[1].value a: rewrite flag b: unused
 * in       params[3].memref key data
 * inout    params[0] (value) a: return value
 */
#define STORE_SEC_DATA 0x01

/**
 * @def GET_PUBKEY_CHECKSUM
 * inout    params[0].value a:storage_type, b:key_index
 * out      params[3].memref key data
 */
#define GET_PUBKEY_CHECKSUM 0x02

/**
 * @def TA_SECSTOR_CMD_CLOSE
 * inout    params[0].value a:storage_type, b:key_index
 * inout    params[0] (value) a: key status
 */
#define GET_DATA_STATUS 0x03

/**
 * @def GET_SEC_DATA
 * inout    params[0].value a:storage_type, b:key_index
 * out      params[3].memref key data
 */
#define GET_SEC_DATA 0x0F

#endif  // TA_SEC_SERVICE_SEC_SERVICE_H_
