//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2026 by Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================
/// ---------------------------------------------------------------------------
/// @file preshutdown_trigger.h
/// ---------------------------------------------------------------------------
/// @brief Private header file for HSW shutdown trigger library
//=============================================================================
/// List of authors (maybe incomplete due to the right to informational self-
/// determination) It is not allowed to remove authors except the own name.
/// @author ENE
//=============================================================================
#ifndef PRESHUTDOWNTRIGGER_H
#define PRESHUTDOWNTRIGGER_H

#include <sys/neutrino.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>

#define PRESHUTDOWN_ATTACH_POINT "SHUTDOWN_SERVER"
#define SHUTDOWN_ERROR "Shutdown trigger failed\n"
#define INFO_MESSAGE_STATUS "Get Status Triggered\n"
#define GET_STATUS_ERROR "Get status failed\n"

/// This enum is to give the status of the shutdown trigger
typedef enum {
    preShutdownTrigger_OK_e, // The shutdown trigger is notified to the HSW Shutdown Mgr successfully
    preShutdownTrigger_IPCFailed_e, // The shutdown trigger failed because the of the IPC Failed to the ShutdownMgr
    preShutdownTrigger_MultipleTriggers_e // The shutdown is already triggered and in progress.
}preShutdownTrigger_ten;

/// This enum is to give a message to the shutdown server
typedef enum {
    preShutdownMessageType_NotStarted_e,
    preShutdownMessageType_GetStatus_e, // To get the status of Shutdown
    preShutdownMessageType_TriggerShutdown_e, //To Trigger Shutdown
    preShutdownMessageType_UpdateStatus_e //To update Status after Shutdown.
}preShutdownMessageType_ten;

/// The enum shall give the current status of the Shutdown status
/// This enum is more of status of the triggered shutdown.
typedef enum {
    preShutdownStatus_Success_e, //Shutdown is triggered and finished successfully
    preShutdownStatus_InProgress_e, // Shutdown is triggered and currently in progress
    preShutdownStatus_Failed_e, //Shutdown is triggered and finished with failure
    preShutdownStatus_NotStarted_e, // No shutdown trigger received yet.
}preShutdownStatus_ten;


/// @brief      : preShutdown_TriggerShutdown
///               The API shall trigger a shutdown to the Shutdown Manager for HSW.
///               Notification to Shutdown Manager shall be via IPC.
/// @param      : NA - No input params
/// @return     : Status of the trigger
///               preShutdownTrigger_OK_e - If trigger is Success else refer the other
///               return values of the preShutdownTrigger_ten enums
preShutdownTrigger_ten preShutdown_TriggerShutdown(void);

/// @brief      : preShutdown_GetStatus
///               This API shall return current status Shutdown Operation
/// @param      : NA - No input params
/// @return     : Status of the Shutdown
///               Refer the preShutdownStatus_ten enum for possible values
preShutdownStatus_ten preShutdown_GetStatus(void);

void Trigger(int message);

#endif
