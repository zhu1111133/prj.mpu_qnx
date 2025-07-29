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
///  @file        FileDescriptorServer.cpp
///  @brief       Implementation of the FileDescriptorServer class.
///  @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
///  @author      Arnaud Riess

#include "fds/FileDescriptorServer.hpp"
#include "fds/FileDescriptorServerConfig.hpp"
#include "log/Debug.hpp"
#include "utils/Types.hpp"

#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers

#include <fcntl.h>
#include <unistd.h>

namespace exm
{
namespace fds
{
FileDescriptorServer::~FileDescriptorServer() = default; // Not covered: Only the deleting destructor is not covered. We don't use the heap.

FileDescriptorServer::FileDescriptorServer() : IProcessFd(), IFileDescriptor(), guard(), processContainer()
{
    // Here we don't touch file descriptors 0, 1 and 2 (stin, stdout and stderr).
    // We pass them as we inherited them from the system.
}

bool FileDescriptorServer::isStringValid(const char* str, const uint32_t max_allowed_size)
{
    if (str == nullptr)
    {
        return false;
    }

    const size_t str_len = strnlen(str, static_cast<size_t>(max_allowed_size) + 1U);

    if (str_len == 0U)
    {
        return false;
    }
    else if (str_len > max_allowed_size)
    {
        return false;
    }
    else
    {
        // Do nothing
    }

    return true;
}

StdReturnType FileDescriptorServer::RegisterFdToBeClosed(const AppInstId appIndex, const FileDesc inherited_fd)
{
    StdReturnType ret = StdReturnType::OK;

    if (AppInstId::INVALID == appIndex)
    {
        log::Log(Severity::ERROR, "RegisterFdToBeClosed() - invalid parameter");
        ret = StdReturnType::FATAL_ERROR;
    }
    else
    {
        for (uint32_t i = 0U; i < MAX_PROCESSES; i++)
        {
            // For each Process, we add the new file descriptor in the close action,
            // except for the Process it needs to be passed to.
            // Note: this also applies to Processes that where not already allocated.
            //       When they get allocated, they already have the correct set of close acctions.

            ProcessFdInfo* proc_info = nullptr;

// clang-format off
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION < UT can not cover true state as index is always inbounds and the address of proc_info is never nullptr>
#pragma CTC SKIP
#endif

            if (StdReturnType::OK != processContainer.GetElementWoLimit(i, &proc_info))
            {
                log::Log(Severity::ERROR, "RegisterFdToBeClosed() - failed to get the element");
                ret = StdReturnType::FATAL_ERROR; // Not covered: Index is always inbounds and the address of proc_info is never nullptr.
                continue;
            }

            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif

            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION < UT can not cover true state as proc_info can never be nullptr when GetElementWoLimit returns OK>
#pragma CTC SKIP
#endif

            if (nullptr == proc_info)
            {
                log::Log(Severity::ERROR, "RegisterFdToBeClosed() - returned element is null");
                ret = StdReturnType::FATAL_ERROR; // Not covered: When GetElementWoLimit returns OK, proc_info can never be nullptr.
                continue;                         // Not covered: When GetElementWoLimit returns OK, proc_info can never be nullptr.
            }
            
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on

            if (proc_info->isMatching(appIndex))
            {
                // do nothing
                continue;
            }
            if (StdReturnType::OK != proc_info->add_close_action(inherited_fd))
            {
                log::Log(Severity::ERROR, "RegisterFdToBeClosed() - failed to add close action");
                ret = StdReturnType::FATAL_ERROR;
                continue;
            }
        }
    }

    return ret;
}

void FileDescriptorServer::cleanup(const FileDesc read_end, const FileDesc write_end)
{
    (void)close(read_end);
    (void)close(write_end);
}

/* RULECHECKER_comment(2, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType
FileDescriptorServer::GetNewPublicPipe(utils::Pipe& pipe_, AppInstId appIndex, PipeInheritance inheritance, const char* envVarName)
{
    FileDesc pipefd[FD_array_size]; // PRQA S 2410 # Array needed, as ExM is not allowed to use the
                                    // C++ STL library

    if (pipe(pipefd) != 0)
    {
        log::Log(Severity::ERROR, "GetNewPublicPipe() - pipe() failed!");
        return StdReturnType::FATAL_ERROR;
    }

    const FileDesc read_end = pipefd[0];
    const FileDesc write_end = pipefd[1];
    FileDesc inherited_fd = -1; // PRQA S 2981 # Suggested action (eemoving of the initialisation)
                                // would cause QAC level 8 warning (ID 4101)
    FileDesc other_fd = -1;     // PRQA S 2981 # Suggested action (eemoving of the initialisation) would
                                // cause QAC level 8 warning (ID 4101)

    if (PipeInheritance::WRITE_END == inheritance)
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
        inherited_fd = write_end;
        other_fd = read_end;
    }
    else
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
        inherited_fd = read_end;
        other_fd = write_end;
    }

    if (StdReturnType::OK != SetCloseOnExec(other_fd))
    {
        return StdReturnType::FATAL_ERROR;
    }

    ProcessFdInfo* procFdInfo = nullptr;

    if (processContainer.GetOrCreate(appIndex, &procFdInfo) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "GetNewPublicPipe() - GetOrCreate() failed!");
        cleanup(read_end, write_end);
        return StdReturnType::FATAL_ERROR;
    }
    else if (nullptr == procFdInfo)
    {
        log::Log(Severity::ERROR, "GetNewPublicPipe() - GetOrCreate() failed to allocate a new ProcessFdInfo!");
        cleanup(read_end, write_end);
        return StdReturnType::FATAL_ERROR;
    }
    else if (procFdInfo->addEnvVar(inherited_fd, envVarName) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "GetNewPublicPipe() - addEnvVar() failed!");
        cleanup(read_end, write_end);
        return StdReturnType::FATAL_ERROR;
    }
    else if (RegisterFdToBeClosed(appIndex, inherited_fd) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "GetNewPublicPipe() - RegisterFdToBeClosed() failed!");
        cleanup(read_end, write_end);
        return StdReturnType::FATAL_ERROR;
    }
    else
    {
        // Do nothing
    }

    pipe_.read_fd = read_end;
    pipe_.write_fd = write_end;

    return StdReturnType::OK;
}

StdReturnType FileDescriptorServer::SetProcessEnv(AppInstId const appIndex, const char* const envVarName)
{
    if ((appIndex < AppInstId::FIRST_VALID_ID) || (!isStringValid(envVarName, ENV_VAR_NAME_MAX_SIZE)))
    {
        log::Log(Severity::ERROR, "SetProcessEnv() - wrong parameter passed!");
        return StdReturnType::INVALID_ARGUMENTS;
    }

    ProcessFdInfo* procFdInfo = nullptr;

    if (processContainer.GetOrCreate(appIndex, &procFdInfo) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "SetProcessFd() - GetOrCreate() failed!");

        return StdReturnType::FATAL_ERROR;
    }
    else if (nullptr == procFdInfo)
    {
        log::Log(Severity::ERROR, "SetProcessFd() - GetOrCreate() failed to allocate a new ProcessFdInfo!");

        return StdReturnType::FATAL_ERROR;
    }
    else if (procFdInfo->addEnvVar(static_cast<int>(appIndex), envVarName) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "SetProcessFd() - addEnvVar() failed!");
        return StdReturnType::FATAL_ERROR;
    }
    return StdReturnType::OK;
}

StdReturnType FileDescriptorServer::SetCloseOnExec(const FileDesc fd)
{
    Integer flags = fcntl(fd, F_GETFD);

    if (flags < 0)
    {
        return StdReturnType::FATAL_ERROR;
    }
    /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macros and don't have a unsigned at the API level.", true); */
    flags |= FD_CLOEXEC; // PRQA S 3003 # This bitwise operation is documented and prescribed by the
                         // Posix standard

    if (fcntl(fd, F_SETFD, flags) < 0)
    {
        return StdReturnType::FATAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType FileDescriptorServer::GetNewPrivatePipe(utils::Pipe& pipe_)
{
    FileDesc pipefd[FD_array_size]; // PRQA S 2410 # Array needed, as ExM is not allowed to use the
                                    // C++ STL library

    if (pipe(pipefd) != 0)
    {
        log::Log(Severity::ERROR, "GetNewPrivatePipe(): pipe() failed");
        return StdReturnType::FATAL_ERROR;
    }

    const FileDesc read_end = pipefd[0];
    const FileDesc write_end = pipefd[1];

    if (SetCloseOnExec(read_end) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "GetNewPrivatePipe(): SetCloseOnExec() failed");
        cleanup(read_end, write_end);
        return StdReturnType::FATAL_ERROR;
    }
    else if (SetCloseOnExec(write_end) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "GetNewPrivatePipe(): SetCloseOnExec() failed");
        cleanup(read_end, write_end);
        return StdReturnType::FATAL_ERROR;
    }
    else
    {
        // Do nothing
    }

    pipe_.read_fd = read_end;
    pipe_.write_fd = write_end;

    return StdReturnType::OK;
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FileDescriptorServer::GetNewPipe(
        utils::Pipe& pipe_, AppInstId const appIndex, PipeInheritance const inheritance, const char* const envVarName)
{
    StdReturnType ret = StdReturnType::OK;

    if ((appIndex < AppInstId::FIRST_VALID_ID) || (!isStringValid(envVarName, ENV_VAR_NAME_MAX_SIZE)))
    {
        log::Log(Severity::ERROR, "GetNewPipe() - wrong parameter passed!");
        ret = StdReturnType::INVALID_ARGUMENTS;
    }
    else if (guard.Lock() != StdReturnType::OK)
    {
        ret = StdReturnType::FATAL_ERROR;
    }
    else
    {
        if (GetNewPublicPipe(pipe_, appIndex, inheritance, envVarName) != StdReturnType::OK)
        {
            ret = StdReturnType::FATAL_ERROR;
        }

        if (guard.Unlock() != StdReturnType::OK)
        {
            ret = StdReturnType::FATAL_ERROR;
        }
    }

    return ret;
}

StdReturnType FileDescriptorServer::GetNewPipe(utils::Pipe& pipe_)
{
    StdReturnType ret = StdReturnType::OK;

    if (guard.Lock() != StdReturnType::OK)
    {
        ret = StdReturnType::FATAL_ERROR;
    }
    else
    {
        if (GetNewPrivatePipe(pipe_) != StdReturnType::OK)
        {
            log::Log(Severity::ERROR, "GetNewPipe(): GetNewPrivatePipe failed");
            ret = StdReturnType::FATAL_ERROR;
        }

        if (guard.Unlock() != StdReturnType::OK)
        {
            ret = StdReturnType::FATAL_ERROR;
        }
    }

    return ret;
}

StdReturnType FileDescriptorServer::LockServer(void)
{
    StdReturnType ret = StdReturnType::OK;

    if (guard.Lock() != StdReturnType::OK)
    {
        ret = StdReturnType::FATAL_ERROR;
    }

    return ret;
}

StdReturnType FileDescriptorServer::ReleaseServer(void)
{
    StdReturnType ret = StdReturnType::OK;

    if (guard.Unlock() != StdReturnType::OK)
    {
        ret = StdReturnType::FATAL_ERROR;
    }

    return ret;
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FileDescriptorServer::GetProcessFd(
        AppInstId const appId, const char** const envVarList, uint32_t const envVarListMax, CloseFileAction& close_file_action)
{
    // Check if mutex was locked.
    const StdReturnType ret = guard.TryLock();
    if (StdReturnType::OK == ret)
    {
        // Locking should not work, user shall call LockServer first.
        if (guard.Unlock() != StdReturnType::OK)
        {
            return StdReturnType::FATAL_ERROR;
        }
        log::Log(Severity::WARN, "GetProcessFd(): Called without calling LockServer first.");
        return StdReturnType::INVALID_STATE;
    }
    else if (ret != StdReturnType::INVALID_STATE)
    {
        return StdReturnType::FATAL_ERROR;
    }

    if ((appId < AppInstId::FIRST_VALID_ID) || (nullptr == envVarList))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    ProcessFdInfo* procFdInfo = nullptr;

    if (processContainer.GetOrCreate(appId, &procFdInfo) != StdReturnType::OK)
    {
        return StdReturnType::FATAL_ERROR;
    }
    if (nullptr == procFdInfo)
    {
        return StdReturnType::FATAL_ERROR;
    }
    if (procFdInfo->FillEnvp(envVarList, envVarListMax) != StdReturnType::OK)
    {
        return StdReturnType::FATAL_ERROR;
    }
    procFdInfo->GetFileAction(close_file_action);

    return StdReturnType::OK;
}

utils::IMutex& FileDescriptorServer::getServerGuard()
{
    return guard;
}

StdReturnType FileDescriptorServer::GetProcessEnv(AppInstId const appId, const char** const envVarList, uint32_t const envVarListMax)
{
    // Check if mutex was locked.
    const StdReturnType ret = guard.TryLock();
    if (StdReturnType::OK == ret)
    {
        // Locking should not work, user shall call LockServer first.
        if (guard.Unlock() != StdReturnType::OK)
        {
            return StdReturnType::FATAL_ERROR;
        }
        log::Log(Severity::WARN, "GetProcessEnv(): Called without calling LockServer first.");
        return StdReturnType::INVALID_STATE;
    }
    else if (ret != StdReturnType::INVALID_STATE)
    {
        return StdReturnType::FATAL_ERROR;
    }

    if ((appId < AppInstId::FIRST_VALID_ID) || (nullptr == envVarList))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    ProcessFdInfo* procFdInfo = nullptr;

    if (processContainer.GetOrCreate(appId, &procFdInfo) != StdReturnType::OK)
    {
        return StdReturnType::FATAL_ERROR;
    }
    if (nullptr == procFdInfo)
    {
        return StdReturnType::FATAL_ERROR;
    }
    if (procFdInfo->FillEnvp(envVarList, envVarListMax) != StdReturnType::OK)
    {
        return StdReturnType::FATAL_ERROR;
    }

    return StdReturnType::OK;
}

} // namespace fds
} /* namespace exm */
