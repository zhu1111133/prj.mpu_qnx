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
/// @file preshutdown_config.hpp
/// ---------------------------------------------------------------------------
/// @brief Private header file for HSW shutdown config library
//=============================================================================
/// List of authors (maybe incomplete due to the right to informational self-
/// determination) It is not allowed to remove authors except the own name.
/// @author ENE
//=============================================================================

#ifndef PRESHUTDOWN_CONFIG_HPP
#define PRESHUTDOWN_CONFIG_HPP
#include <stdint.h>

#define PRESHUTDOWN_CFG_MAX_PROCESS 3u
#define PRESHUTDOWN_CFG_MAX_UMOUNT_PTS 8u

namespace preshutdown
{
    class preshutdowncfg
    {
    public:
        static const char* preshutdowncfg_UmountPts_ap[PRESHUTDOWN_CFG_MAX_UMOUNT_PTS];
        static const char* preshutdowncfg_ProcessList_ap[PRESHUTDOWN_CFG_MAX_PROCESS];

        static const char* preshutdowncfg_getprocesslist(uint8_t index);
        static const char* preshutdowncfg_getumountpts(uint8_t index);
    };
}

#endif /* PRESHUTDOWN_CONFIG_HPP */
