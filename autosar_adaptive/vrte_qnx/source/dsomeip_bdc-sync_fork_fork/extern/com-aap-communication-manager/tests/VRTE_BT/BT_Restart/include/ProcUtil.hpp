//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BT_RESTART_PROC_UTIL_HPP
#define BT_RESTART_PROC_UTIL_HPP

#include <iostream>
#include <libgen.h>
#include <spawn.h>
#include <unistd.h>

extern char** environ;

/** @brief Starts a process.*/
static void SpawnProcess(const char* exePath, const char* processName)
{
    const char* const dummyArg = "x";
    const char* const argv[]   = {processName, dummyArg, nullptr};
    pid_t childPid;
    auto spawnRv = posix_spawn(&childPid, exePath, nullptr, nullptr, const_cast<char* const*>(argv), environ);
    if (spawnRv != 0)
    {
        std::cerr << "posix_spawn() failed:" << errno << std::endl;
    }
}

#endif
