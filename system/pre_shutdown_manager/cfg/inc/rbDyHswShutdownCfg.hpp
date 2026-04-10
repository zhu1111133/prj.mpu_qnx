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
/// @file rbDyHswShutdownCfg.hpp
/// ---------------------------------------------------------------------------
/// @brief Private header file for HSW shutdown config library
//=============================================================================
/// List of authors (maybe incomplete due to the right to informational self-
/// determination) It is not allowed to remove authors except the own name.
/// @author ESX
//=============================================================================

#ifndef RBDYHSW_SHUTDOWN_HPP
#define RBDYHSW_SHUTDOWN_HPP
#include <stdint.h>

#define RBDYSHUTDOWN_CFG_MAX_PROCESS 3u
#define RBDYSHUTDOWN_CFG_MAX_UMOUNT_PTS 8u

namespace rbdyhswshutdown
{
    class rbdyhswshutdowncfg
    {
    public:
        static const char* rbDyShutDownCfg_UmountPts_ap[RBDYSHUTDOWN_CFG_MAX_UMOUNT_PTS];
        static const char* rbDyShutDownCfg_ProcessList_ap[RBDYSHUTDOWN_CFG_MAX_PROCESS];

        static const char* rbdyshutdowncfg_getprocesslist(uint8_t index);
        static const char* rbdyshutdowncfg_getumoutnpts(uint8_t index);
    };
}

#endif /* RBDYHSW_SHUTDOWN_HPP */
