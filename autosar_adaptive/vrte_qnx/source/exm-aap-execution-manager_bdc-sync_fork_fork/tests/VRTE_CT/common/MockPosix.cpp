//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      MockPosix.hpp
/// @brief     Mocks for various posix functions (shared lib)
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Cristian Filip
//====================================================================================

#include "MockPosix.hpp"

int access(const char* name, int type)
{
    return mockposix::g_mockPosix->accessMock(name, type);
}

int waitid(idtype_t idtype, id_t id, siginfo_t* infop, int options)
{
    return mockposix::g_mockPosix->waitidMock(idtype, id, infop, options);
}

pid_t fork()
{
    return mockposix::g_mockPosix->forkMock();
}

int posix_spawn(
        pid_t* pid,
        const char* path,
        const posix_spawn_file_actions_t* fa,
        const posix_spawnattr_t* sp,
        char* const argv[],
        char* const envp[])
{
    return mockposix::g_mockPosix->posixSpawnMock(pid, path, fa, sp, argv, envp);
}

int kill (pid_t pid, int sig)
{
    return mockposix::g_mockPosix->killMock(pid, sig);
}

int chdir(const char* path)
{
    return mockposix::g_mockPosix->chdirMock(path);
}
