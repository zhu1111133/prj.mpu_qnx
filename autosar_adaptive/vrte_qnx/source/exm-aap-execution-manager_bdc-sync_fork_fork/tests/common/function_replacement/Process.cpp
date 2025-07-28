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
/// @file      Process.cpp
/// @brief     Declaration/Definition of Process
/// @author    David Sperber
//====================================================================================

#include "Process.hpp"
#include "FunctionReplacement.hpp"
#include <unistd.h>
#include <spawn.h>
#include <errno.h>

namespace exm
{

namespace testing
{

extern "C"
{

    FunctionReplacement posix_spawnattr_getxflags_data;
    int posix_spawnattr_getxflags(const posix_spawnattr_t* attrp, uint32_t* flags_p)
    {
        if (auto fn = posix_spawnattr_getxflags_data.GetFn<decltype(posix_spawnattr_getxflags)>("posix_spawnattr_getxflags"))
        {
            return fn(attrp, flags_p);
        }
        return EINVAL;
    }

    FunctionReplacement posix_spawnattr_setxflags_data;
    int posix_spawnattr_setxflags(posix_spawnattr_t* attrp, uint32_t flags)
    {
        if (auto fn = posix_spawnattr_setxflags_data.GetFn<decltype(posix_spawnattr_setxflags)>("posix_spawnattr_setxflags"))
        {
            return fn(attrp, flags);
        }
        return EINVAL;
    }

    FunctionReplacement posix_spawnattr_setrunmask_data;
    int posix_spawnattr_setrunmask(posix_spawnattr_t* attrp, uint32_t runmask)
    {
        if (auto fn = posix_spawnattr_setrunmask_data.GetFn<decltype(posix_spawnattr_setrunmask)>("posix_spawnattr_setrunmask"))
        {
            return fn(attrp, runmask);
        }
        return EINVAL;
    }

    FunctionReplacement posix_spawnattr_setcred_data;
    int posix_spawnattr_setcred(posix_spawnattr_t* attrp, uid_t uid, gid_t gid)
    {
        if (auto fn = posix_spawnattr_setcred_data.GetFn<decltype(posix_spawnattr_setcred)>("posix_spawnattr_setcred"))
        {
            return fn(attrp, uid, gid);
        }
        return EINVAL;
    }

    FunctionReplacement posix_spawnattr_settypeid_data;
    int posix_spawnattr_settypeid(posix_spawnattr_t* attrp, uint32_t type_id)
    {
        if (auto fn = posix_spawnattr_settypeid_data.GetFn<decltype(posix_spawnattr_settypeid)>("posix_spawnattr_settypeid"))
        {
            return fn(attrp, type_id);
        }
        return EINVAL;
    }

    FunctionReplacement posix_spawnattr_init_data;
    int posix_spawnattr_init(posix_spawnattr_t* attr)
    {
        if (auto fn = posix_spawnattr_init_data.GetFn<decltype(posix_spawnattr_init)>("posix_spawnattr_init"))
        {
            return fn(attr);
        }
        return EINVAL;
    }

    FunctionReplacement posix_spawnattr_setschedparam_data;
    int posix_spawnattr_setschedparam(posix_spawnattr_t* attr, const struct sched_param* schedparam)
    {
        if (auto fn = posix_spawnattr_setschedparam_data.GetFn<decltype(posix_spawnattr_setschedparam)>("posix_spawnattr_setschedparam"))
        {
            return fn(attr, schedparam);
        }
        return EINVAL;
    }

    FunctionReplacement posix_spawnattr_setschedpolicy_data;
    int posix_spawnattr_setschedpolicy(posix_spawnattr_t* attr, int schedpolicy)
    {
        if (auto fn = posix_spawnattr_setschedpolicy_data.GetFn<decltype(posix_spawnattr_setschedpolicy)>("posix_spawnattr_setschedpolicy"))
        {
            return fn(attr, schedpolicy);
        }
        return EINVAL;
    }

    FunctionReplacement posix_spawnattr_setpgroup_data;
    int posix_spawnattr_setpgroup(posix_spawnattr_t* attr, pid_t pgroup)
    {
        if (auto fn = posix_spawnattr_setpgroup_data.GetFn<decltype(posix_spawnattr_setpgroup)>("posix_spawnattr_setpgroup"))
        {
            return fn(attr, pgroup);
        }
        return EINVAL;
    }

    FunctionReplacement posix_spawnattr_getflags_data;
    int posix_spawnattr_getflags(const posix_spawnattr_t* attr, short int* flags)
    {
        if (auto fn = posix_spawnattr_getflags_data.GetFn<decltype(posix_spawnattr_getflags)>("posix_spawnattr_getflags"))
        {
            return fn(attr, flags);
        }
        return EINVAL;
    }

    FunctionReplacement posix_spawnattr_setflags_data;
    int posix_spawnattr_setflags(posix_spawnattr_t* attr, short int flags)
    {
        if (auto fn = posix_spawnattr_setflags_data.GetFn<decltype(posix_spawnattr_setflags)>("posix_spawnattr_setflags"))
        {
            return fn(attr, flags);
        }
        return EINVAL;
    }

    FunctionReplacement posix_spawn_file_actions_destroy_data;
    int posix_spawn_file_actions_destroy(posix_spawn_file_actions_t* file_actions)
    {
        if (auto fn = posix_spawn_file_actions_destroy_data.GetFn<decltype(posix_spawn_file_actions_destroy)>(
                    "posix_spawn_file_actions_destroy"))
        {
            return fn(file_actions);
        }
        return EACCES;
    }

    FunctionReplacement posix_spawn_file_actions_init_data;
    int posix_spawn_file_actions_init(posix_spawn_file_actions_t* file_actions)
    {
        if (auto fn = posix_spawn_file_actions_init_data.GetFn<decltype(posix_spawn_file_actions_init)>("posix_spawn_file_actions_init"))
        {
            return fn(file_actions);
        }
        return EACCES;
    }

    FunctionReplacement posix_spawn_file_actions_addclose_data;
    int posix_spawn_file_actions_addclose(posix_spawn_file_actions_t* file_actions, int fd)
    {
        if (auto fn = posix_spawn_file_actions_addclose_data.GetFn<decltype(posix_spawn_file_actions_addclose)>(
                    "posix_spawn_file_actions_addclose"))
        {
            return fn(file_actions, fd);
        }
        return EACCES;
    }

    FunctionReplacement posix_spawn_data;
    int posix_spawn(
            pid_t* pid,
            const char* path,
            const posix_spawn_file_actions_t* file_actions,
            const posix_spawnattr_t* attrp,
            char* const argv[],
            char* const envp[])
    {
        if (auto fn = posix_spawn_data.GetFn<decltype(posix_spawn)>("posix_spawn"))
        {
            return fn(pid, path, file_actions, attrp, argv, envp);
        }
        return ENOSYS;
    }

    FunctionReplacement chdir_data;
    int chdir(const char* path)
    {
        if (auto fn = chdir_data.GetFn<decltype(chdir)>("chdir"))
        {
            return fn(path);
        }
        return EACCES;
    }

    FunctionReplacement getcwd_data;
    char* getcwd(char* buffer, size_t size)
    {
        if (auto fn = getcwd_data.GetFn<decltype(getcwd)>("getcwd"))
        {
            return fn(buffer, size);
        }
        return nullptr;
    }
}

void FailPosixSpawnattrGetxflagsIn(int callCount)
{
    posix_spawnattr_getxflags_data.FailsIn(callCount);
}
void FailPosixSpawnattrSetxflagsIn(int callCount)
{
    posix_spawnattr_setxflags_data.FailsIn(callCount);
}
void FailPosixSpawnattrSetrunmaskIn(int callCount)
{
    posix_spawnattr_setrunmask_data.FailsIn(callCount);
}
void FailPosixSpawnattrSetcredIn(int callCount)
{
    posix_spawnattr_setcred_data.FailsIn(callCount);
}
void FailPosixSpawnattrSettypeidIn(int callCount)
{
    posix_spawnattr_settypeid_data.FailsIn(callCount);
}
void FailPosixSpawnattrInitIn(int callCount)
{
    posix_spawnattr_init_data.FailsIn(callCount);
}
void FailPosixSpawnattrSetschedparamIn(int callCount)
{
    posix_spawnattr_setschedparam_data.FailsIn(callCount);
}
void FailPosixSpawnattrSetschedpolicyIn(int callCount)
{
    posix_spawnattr_setschedpolicy_data.FailsIn(callCount);
}
void FailPosixSpawnattrSetpgroupIn(int callCount)
{
    posix_spawnattr_setpgroup_data.FailsIn(callCount);
}
void FailPosixSpawnattrGetflagsIn(int callCount)
{
    posix_spawnattr_getflags_data.FailsIn(callCount);
}
void FailPosixSpawnattrSetflagsIn(int callCount)
{
    posix_spawnattr_setflags_data.FailsIn(callCount);
}
void FailPosixSpawnFileActionsDestroyIn(int callCount)
{
    posix_spawn_file_actions_destroy_data.FailsIn(callCount);
}
void FailPosixSpawnFileActionsInitIn(int callCount)
{
    posix_spawn_file_actions_init_data.FailsIn(callCount);
}
void FailPosixSpawnFileActionsAddCloseIn(int callCount)
{
    posix_spawn_file_actions_addclose_data.FailsIn(callCount);
}
void FailPosixSpawnIn(int callCount)
{
    posix_spawn_data.FailsIn(callCount);
}
void FailChdirIn(int callCount)
{
    chdir_data.FailsIn(callCount);
}
void FailGetcwdIn(int callCount)
{
    getcwd_data.FailsIn(callCount);
}

} // namespace testing

} // namespace exm
