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

#ifndef MOCK_POSIX
#define MOCK_POSIX

#include <gmock/gmock.h>

#include <memory>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/types.h>
#include <unistd.h>
#include <spawn.h>

namespace mockposix
{

class MockPosix;
extern std::unique_ptr<MockPosix> g_mockPosix;

class MockPosix
{
public:
    MOCK_METHOD(int, accessMock, (const char*, int)){};
    MOCK_METHOD(int, waitidMock, (idtype_t, id_t, siginfo_t*, int)){};
    MOCK_METHOD(pid_t, forkMock, ()){};
    MOCK_METHOD(
            int,
            posixSpawnMock,
            (pid_t*, const char*, const posix_spawn_file_actions_t*, const posix_spawnattr_t*, char* const argv[], char* const envp[])){};
    MOCK_METHOD(int, killMock, (pid_t, int)){};
    MOCK_METHOD(int, chdirMock, (const char*)){};
};
} // namespace mockposix

int access(const char* name, int type);

int waitid(idtype_t idtype, id_t id, siginfo_t* infop, int options);

pid_t fork();

int posix_spawn(pid_t*,
			const char*,
			const posix_spawn_file_actions_t*,
			const posix_spawnattr_t*,
			char *const argv[],
			char *const envp[]);

int kill (pid_t __pid, int __sig);

int chdir(const char* path);

#endif // MOCK_POSIX
