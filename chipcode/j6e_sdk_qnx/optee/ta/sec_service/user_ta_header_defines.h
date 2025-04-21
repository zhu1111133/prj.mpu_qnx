/************************************************************************
 * FILE         : user_ta_header_defines.h
 * SW-COMPONENT : sec_service
 * DESCRIPTION  : ta definition
 * AUTHOR       : Hu Zhang <hu.zhang5@cn.bosch.com>
 *
 * COPYRIGHT    : (c)2025 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#ifndef __USER_TA_HEADER_DEFINES_H
#define __USER_TA_HEADER_DEFINES_H

#include <sec_service.h>

#define TA_UUID SEC_SERVICE_UUID

#define TA_FLAGS (TA_FLAG_SINGLE_INSTANCE | TA_FLAG_MULTI_SESSION)

#define TA_STACK_SIZE (16 * 1024)
#define TA_DATA_SIZE (16 * 1024)

#define TA_CURRENT_TA_EXT_PROPERTIES                                           \
    {"gp.ta.description", USER_TA_PROP_TYPE_STRING, "Bosch Security Service"}, \
    {                                                                          \
        "gp.ta.version", USER_TA_PROP_TYPE_U32, &(const uint32_t) { 0x0010 }   \
    }

#endif /*__USER_TA_HEADER_DEFINES_H*/
