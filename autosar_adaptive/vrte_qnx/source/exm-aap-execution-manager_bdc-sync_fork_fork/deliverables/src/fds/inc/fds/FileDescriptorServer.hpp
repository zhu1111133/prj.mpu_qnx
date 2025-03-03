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

/// @file      FileDescriptorServer.hpp
/// @brief     Class definition of FileDescriptorServer.
/// @author    Arnaud Riess

#ifndef _FILEDESCRIPTORSERVER_HPP_INCLUDED
#define _FILEDESCRIPTORSERVER_HPP_INCLUDED

// provided interfaces
#include "fds/IFileDescriptor.hpp"
#include "fds/IProcessFd.hpp"
#include "rep/ICriticalError.hpp"

#include "utils/AppContainer.hpp"
#include "utils/Mutex.hpp"

#include "fds/FileDescriptorServerConfig.hpp"
#include "fds/ProcessFdInfo.hpp"

namespace exm
{
namespace fds
{
/// @brief Provides file descriptors to the exm component and manage their inheritance property
 /* RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "WI 48449 - The class from which it is inherited is not recognized as an interface class.", false) */
class FileDescriptorServer : public IProcessFd, public IFileDescriptor
{
public:
    /// @brief Destructor
    ~FileDescriptorServer() override;

    /// @brief Constructor
    FileDescriptorServer();

    /// @brief No copy constructor needed.
    FileDescriptorServer(const FileDescriptorServer&) = delete;

    /// @brief No copy assignment operator needed.
    FileDescriptorServer& operator=(const FileDescriptorServer&) = delete;

    // rule of five
    FileDescriptorServer(FileDescriptorServer&&) = delete;
    FileDescriptorServer& operator=(FileDescriptorServer&&) = delete;

    /// @brief Get New Pipe - Create pipe and inherits one of its end to a process specified by appIndex
    /// @param[out]  pipe_            Pipe descriptor info
    /// @param[in]   appIndex        Index of the Application Instance
    /// @param[in]   inheritance     PipeInheritance Info
    /// @param[in]   envVarName      Environment variable name
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occurred
    StdReturnType
    GetNewPipe(utils::Pipe& pipe_, AppInstId const appIndex, PipeInheritance const inheritance, const char* const envVarName) override;

    /// @brief Get New Pipe - Create pipe for internal use , will not inherits to any process.
    /// @param[out]  pipe_            Pipe descriptor info
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occurred
    StdReturnType GetNewPipe(utils::Pipe& pipe_) override;

    /// @brief Locks the FDS
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occurred
    StdReturnType LockServer() override;

    /// @brief Releases the FDS
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occurred
    StdReturnType ReleaseServer() override;

    /// @brief  Get the FDS lock variable
    /// @return FDS lock variable
    utils::IMutex& getServerGuard() override;

    /// @brief Get the file descriptor information for a Process
    /// @param[in]  appId Process for which we need the file descriptor info.
    /// @param[out] envVarList Buffer of char* that the FDS will fill. This contains the envp needed by the user.
    /// @param[in]  envVarListMax Max size of the fdList buffer
    /// @param[out] close_file_action Where to store the file actions
    /// @warning Must be called under the server lock
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occurred
    StdReturnType
    GetProcessFd(AppInstId const appId, const char** const envVarList, uint32_t const envVarListMax, CloseFileAction& close_file_action)
            override;

    /// @brief Get the env variables for a process
    /// @param[in]   appIndex        Index of the Application Instance
    /// @param[out]  envVarList      List of the enviroment variables of a process
    /// @param[in]   envVarListMax   Max size of the envVarList buffer
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occurred
    StdReturnType GetProcessEnv(AppInstId const appIndex, const char** const envVarList, uint32_t const envVarListMax) override;

    /// @brief Set an env variable for a process
    /// @param[in]   appIndex        Index of the Application Instance
    /// @param[in]   envVarName      Environment variable name
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occurred
    StdReturnType SetProcessEnv(AppInstId const appIndex, const char* const envVarName) override;

private:
    utils::Mutex guard;                                                 ///< Guard for this ApplicationInstance.
    utils::AppContainer<ProcessFdInfo, MAX_PROCESSES> processContainer; ///< Container of ApplicationInstance objects
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
    static constexpr uint8_t FD_array_size = 2U;

    /// @brief Register the file descriptors to be closed
    ///
    /// For each Process, we add the new file descriptor in the close action,
    /// except for the Process it needs to be passed to.
    /// Note: this also applies to Processes that where not already allocated.
    /// When they get allocated, they already have the correct set of close actions.
    ///
    /// @param[in]  appIndex Process Id for which we insert the file descriptor close action
    /// @param[in]  inherited_fd File descriptor that needs to be inherited by appIndex
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occurred
    StdReturnType RegisterFdToBeClosed(const AppInstId appIndex, const FileDesc inherited_fd);

    /// @brief Checks if string is valid
    /// @param[out] str              reference to String
    /// @param[in] max_allowed_size Maximum allowed size of string
    /// @return  bool
    static bool isStringValid(const char* str, uint32_t max_allowed_size);

    /// @brief Get New Pipe - Create pipe and inherits one of its end to a process specified by appIndex
    /// @param[out]  pipe_            Pipe descriptor info
    /// @param[in]   appIndex        Index of the Application Instance
    /// @param[in]   inheritance     PipeInheritance Info
    /// @param[in]   envVarName      Environment variable name
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occurred
    StdReturnType GetNewPublicPipe(utils::Pipe& pipe_, AppInstId appIndex, PipeInheritance inheritance, const char* envVarName);

    /// @brief Get New Pipe - Create pipe for internal use , will not inherits to any process.
    /// @param[out]  pipe_            Pipe descriptor info
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occurred
    static StdReturnType GetNewPrivatePipe(utils::Pipe& pipe_);

    /// @brief Set the close on exec flag to a given file descriptor
    /// @param[in]  fd File descriptor
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occurred
    static StdReturnType SetCloseOnExec(const FileDesc fd);

    static void cleanup(const FileDesc read_end, const FileDesc write_end);
};
} /* namespace fds */
} /* namespace exm */

#endif
