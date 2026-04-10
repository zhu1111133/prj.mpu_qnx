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
/// @file rbDyHswShutdownCfg.cpp
/// ---------------------------------------------------------------------------
/// @brief Source code file for HSW Shutdown config library
//=============================================================================
/// List of authors (maybe incomplete due to the right to informational self-
/// determination) It is not allowed to remove authors except the own name.
/// @author ESX
//=============================================================================
#include "rbDyHswShutdownCfg.hpp"

namespace rbdyhswshutdown
{
    const char* rbdyhswshutdowncfg::rbDyShutDownCfg_UmountPts_ap[RBDYSHUTDOWN_CFG_MAX_UMOUNT_PTS] = {
        "/fs/dfc",
        "/fs/m3",
        "/fs/nn",
        "/debugfs",
        "/fs/dps",
        "/tmp",
        "/ti_fs",
        "/dev/emmc0.qnx6.rootfs /"
    };

    const char* rbdyhswshutdowncfg::rbDyShutDownCfg_ProcessList_ap[RBDYSHUTDOWN_CFG_MAX_PROCESS] = {
        "rvp-svc",
        "adasvisuservice",
        "shmemallocator"
    };

    const char* rbdyhswshutdowncfg::rbdyshutdowncfg_getprocesslist(uint8_t index)
    {
        if (index >= RBDYSHUTDOWN_CFG_MAX_PROCESS)
        {
            return nullptr;
        }
        return rbDyShutDownCfg_ProcessList_ap[index];
    }

    const char* rbdyhswshutdowncfg::rbdyshutdowncfg_getumoutnpts(uint8_t index)
    {
        if (index >= RBDYSHUTDOWN_CFG_MAX_UMOUNT_PTS)
        {
            return nullptr;
        }
        return rbDyShutDownCfg_UmountPts_ap[index];
    }
}
