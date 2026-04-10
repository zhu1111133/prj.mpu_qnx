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
/// @file rbDyShutdownTrigger.h
/// ---------------------------------------------------------------------------
/// @brief Private header file for HSW shutdown trigger library
//=============================================================================
/// List of authors (maybe incomplete due to the right to informational self-
/// determination) It is not allowed to remove authors except the own name.
/// @author ESX
//=============================================================================
#ifndef RBDYSHUTDOWNTRIGGER_H
#define RBDYSHUTDOWNTRIGGER_H

#include <sys/neutrino.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>

#define RBDYHSWSHUTDOWN_ATTACH_POINT "SHUTDOWN_SERVER"
#define SHUTDOWN_ERROR "Shutdown trigger failed\n"
#define INFO_MESSAGE_STATUS "Get Status Triggered\n"
#define GET_STATUS_ERROR "Get status failed\n"

/// This enum is to give the status of the shutdown trigger
typedef enum {
    rbDyShutdownTrigger_OK_e, // The shutdown trigger is notified to the HSW Shutdown Mgr successfully
    rbDyHSWShutdownTrigger_IPCFailed_e, // The shutdown trigger failed because the of the IPC Failed to the ShutdownMgr
    rbDyHSWShutdownTrigger_MultipleTriggers_e // The shutdown is already triggered and in progress.
}rbDyHSWShutdownTrigger_ten;

/// This enum is to give a message to the shutdown server
typedef enum {
    rbDyMessageType_NotStarted_e,
    rbDyMessageType_GetStatus_e, // To get the status of Shutdown
    rbDyMessageType_TriggerShutdown_e, //To Trigger Shutdown
    rbDyMessageType_UpdateStatus_e //To update Status after Shutdown.
}rbDyMessageType_ten;

/// The enum shall give the current status of the Shutdown status
/// This enum is more of status of the triggered shutdown.
typedef enum {
    rbDyHSWShutdownStatus_Success_e, //Shutdown is triggered and finished successfully
    rbDyHSWShutdownStatus_InProgress, // Shutdown is triggered and currently in progress
    rbDyHSWShutdownStatus_Failed_e, //Shutdown is triggered and finished with failure
    rbDyHSWShutdownStatus_NotStarted_e, // No shutdown trigger received yet.
}rbDyHSWShutdownStatus_ten;


/// @brief      : rbDyHSWShutdown_TriggerShutdown
///               The API shall trigger a shutdown to the Shutdown Manager for HSW.
///               Notification to Shutdown Manager shall be via IPC.
/// @param      : NA - No input params
/// @return     : Status of the trigger
///               rbDyShutdownTrigger_OK_e - If trigger is Success else refer the other
///               return values of the rbDyHSWShutdownTrigger_ten enums
rbDyHSWShutdownTrigger_ten rbDyHSWShutdown_TriggerShutdown(void);

/// @brief      : rbDyHSWShutdown_GetStatus
///               This API shall return current status Shutdown Operation
/// @param      : NA - No input params
/// @return     : Status of the Shutdown
///               Refer the rbDyHSWShutdownStatus_ten enum for possible values
rbDyHSWShutdownStatus_ten rbDyHSWShutdown_GetStatus(void);

void Trigger(int message);

#endif
