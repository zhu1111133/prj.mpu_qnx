// Copyright (C) 2025 Robert Bosch GmbH.
// The reproduction, distribution and utilization of this file as well
// as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant of
// a patent, utility model or design.

//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================
//  P R O J E C T   I N F O R M A T I O N
//-----------------------------------------------------------------------------
//     Projectname:
//  Target systems:
//       Compilers:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name:
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//=============================================================================
/// @file  sender.hpp
/// @brief
/// @copyright
/// @author
/// @swcomponent fv_if/ippcDriver
//=============================================================================
#ifndef SENDER_HPP_INCLUDED
#define SENDER_HPP_INCLUDED

#include <stdint.h>
#include "stddef.h"
typedef enum
{
    mpu_IppcUnkown_e = 0,
    mpu_receive_Ok_e,
    mpu_receive_NOK_e,
    mpu_IppcReceiverAttachSuccessful_e,
    mpu_IppcReceiverAttachFailed_e,
    mpu_receive_chunkzero_e,
    mpu_registryAttachSuccessful_e,
    mpu_registryAttachFailed_e,
}mpu_ReceiveStatus_ten;

typedef enum
{
    mpu_send_IppcUnkown_e = 0,
    mpu_send_Ok_e,
    mpu_send_NOK_e,
    mpu_IppcSenderAttachSuccessful_e,
    mpu_IppcSenderAttachFailed_e,
    mpu_IppcAttachToSenderPortFailed_e,
    mpu_IppcSenderReceiverReadyFailed_e,
    mpu_chunkzero_e,
    mpu_registryAttachSenderSuccessful_e,
    mpu_registryAttachSenderFailed_e,
    mpu_sender_reserve_failed
}mpu_SendStatus_ten;

typedef struct testData_s
{
    uint8_t num1;
    uint16_t num2;
    uint32_t num3;
    uint8_t num4;
    uint16_t num5;
}ippc_testData_st;

static mpu_ReceiveStatus_ten mpu_ReceiveRequest(void);
void *ippctestapp_memcpy(void *dest, const void *src, size_t n);
static mpu_SendStatus_ten mpu_SendRequest(ippc_testData_st *reqBuf,uint32_t reqLen);

#endif  // IPPCDRIVER_RUNNABLE_HPP_INCLUDED