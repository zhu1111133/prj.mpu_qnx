/************************************************************************
 * FILE         : error_info.h
 * SW-COMPONENT : sec_service
 * DESCRIPTION  : Definition of error number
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

#ifndef TA_SEC_SERVICE_ERROR_INFO_H_
#define TA_SEC_SERVICE_ERROR_INFO_H_

#define TEE_ERR_INVALLID_PUBLIC_KEY 0x00000101
#define TEE_ERR_CONVERT_PUBLIC_KEY_PEM 0x00000102
#define TEE_ERR_SEARCH_HSM_KEY 0x00000103
#define TEE_ERR_CONSTANT_KEY_ERR 0x00000104
#define TEE_ERR_CONVERT_PRIVATE_KEY_PEM 0x00000105
#define TEE_ERR_UNSUPPORTED_OEM_ID 0x00000106

#endif  // TA_SEC_SERVICE_ERROR_INFO_H_
