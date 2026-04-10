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
/// @file preshutdown_config.cpp
/// ---------------------------------------------------------------------------
/// @brief Source code file for HSW Shutdown config library
//=============================================================================
/// List of authors (maybe incomplete due to the right to informational self-
/// determination) It is not allowed to remove authors except the own name.
/// @author ENE
//=============================================================================
#include "preshutdown_config.hpp"

namespace preshutdown
{
    const char* preshutdowncfg::preshutdowncfg_UmountPts_ap[PRESHUTDOWN_CFG_MAX_UMOUNT_PTS] = {
    };

    const char* preshutdowncfg::preshutdowncfg_ProcessList_ap[PRESHUTDOWN_CFG_MAX_PROCESS] = {
    };

    const char* preshutdowncfg::preshutdowncfg_getprocesslist(uint8_t index)
    {
        if (index >= PRESHUTDOWN_CFG_MAX_PROCESS)
        {
            return nullptr;
        }
        return preshutdowncfg_ProcessList_ap[index];
    }

    const char* preshutdowncfg::preshutdowncfg_getumountpts(uint8_t index)
    {
        if (index >= PRESHUTDOWN_CFG_MAX_UMOUNT_PTS)
        {
            return nullptr;
        }
        return preshutdowncfg_UmountPts_ap[index];
    }
}
