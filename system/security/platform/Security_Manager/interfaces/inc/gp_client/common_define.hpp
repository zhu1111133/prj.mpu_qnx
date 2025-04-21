/************************************************************************
 * FILE         : common_define.h
 * SW-COMPONENT : GP CA
 * DESCRIPTION  : Common definition of GP CA
 * AUTHOR       : hu.zhang5@cn.bosch.com
 *
 * COPYRIGHT    : (c)2024 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#pragma once

#include <tee_client_api.h>

namespace TEE_CLIENT {

constexpr TEEC_UUID KEY_PROV_UUID = {
    0xc1c05f12U,
    0xce10U,
    0x441bU,
    {0x98U, 0xeaU, 0xd1U, 0x23U, 0x24U, 0x37U, 0x74U, 0xc7U}};

// Command Id List
constexpr uint32_t STORE_SEC_DATA = 0x01;
constexpr uint32_t GET_PUBKEY_CHECKSUM = 0x02;
constexpr uint32_t GET_DATA_STATUS = 0x03;
constexpr uint32_t GET_SEC_DATA = 0x0F;

}  // namespace TEE_CLIENT
