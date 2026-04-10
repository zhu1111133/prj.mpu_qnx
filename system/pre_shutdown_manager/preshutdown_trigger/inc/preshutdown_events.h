//============================================================================================================
//  C O P Y R I G H T
//------------------------------------------------------------------------------------------------------------
/// @copyright (C) 2026 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//============================================================================================================
//  F I L E   C O N T E N T S
//------------------------------------------------------------------------------------------------------------
/// @file preshutdown_events.h
///
/// @brief List of Event IDs Configured for preShutdown Based Fault Events
///
//============================================================================================================

#ifndef PRESHUTDOWNEVENTS_H
#define PRESHUTDOWNEVENTS_H

typedef enum
{
    preShutdown_E_SERVER_F_UNAVAILABLE_e = 0,
    preShutdownEventsTotalCount_e // Total count of events kept at last
}preShutdownEventsIDs_ten;

#endif
