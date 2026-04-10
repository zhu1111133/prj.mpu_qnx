//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================
/// ---------------------------------------------------------------------------
/// @file rbDyShutdownTrigger.c
/// ---------------------------------------------------------------------------
/// @brief Source code file for HSW Shutdown trigger library
//=============================================================================
/// List of authors (maybe incomplete due to the right to informational self-
/// determination) It is not allowed to remove authors except the own name.
/// @author ESX
//=============================================================================
#include "rbDyShutdownTrigger.h"

rbDyHSWShutdownTrigger_ten rbDyHSWShutdown_TriggerShutdown(void)
{
    rbDyMessageType_ten smsg = rbDyMessageType_TriggerShutdown_e;
    rbDyHSWShutdownTrigger_ten rmsg;
    int coid = name_open(RBDYHSWSHUTDOWN_ATTACH_POINT, 0);
    long rcvid = MsgSend(coid, &smsg, sizeof(smsg), &rmsg, sizeof(rmsg));
    if (rcvid == -1)
    {
        (void)slogf(_SLOGC_CHAR_SER, _SLOG_ERROR,  SHUTDOWN_ERROR);
        rmsg = rbDyHSWShutdownTrigger_IPCFailed_e;
    }
    return rmsg;
}

rbDyHSWShutdownStatus_ten rbDyHSWShutdown_GetStatus(void) {
    rbDyMessageType_ten smsg = rbDyMessageType_GetStatus_e;
    rbDyHSWShutdownStatus_ten rmsg;
    int coid = name_open(RBDYHSWSHUTDOWN_ATTACH_POINT, 0);
    long rcvid = MsgSend(coid, &smsg, sizeof(smsg), &rmsg, sizeof(rmsg));
    if (rcvid == -1)
    {
        (void)slogf(_SLOGC_CHAR_SER, _SLOG_ERROR, GET_STATUS_ERROR);
    }
    (void)slogf(_SLOGC_CHAR_SER, _SLOG_INFO, INFO_MESSAGE_STATUS);
    return rmsg;
}
