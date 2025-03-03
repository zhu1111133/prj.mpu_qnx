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

/// @file      ProcessFdInfo.hpp
/// @brief     Class definition of ProcessFdInfo.
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#ifndef _PROCESSFDINFO_HPP_INCLUDED
#define _PROCESSFDINFO_HPP_INCLUDED

#include "utils/AppContainer.hpp"
#include "utils/vector.hpp"

#include "fds/IProcessFd.hpp"
#include "fds/FileDescriptorServerConfig.hpp"
#include "utils/Mutex.hpp"

namespace exm
{
namespace fds
{
/// @brief Contains file descriptor info relative to a given Process
class ProcessFdInfo : public utils::AppContainerElement
{
public:
    /// @brief Destructor
    ~ProcessFdInfo() override;

    /// @brief Constructor
    ProcessFdInfo();

    /// @brief No copy constructor needed.
    ProcessFdInfo(const ProcessFdInfo&) = delete;

    /// @brief No copy assignment operator needed.
    ProcessFdInfo& operator=(const ProcessFdInfo&) = delete;

    // rule of five
    ProcessFdInfo(ProcessFdInfo&&) = delete;
    ProcessFdInfo& operator=(ProcessFdInfo&&) = delete;

    /// @brief Is this object corresponding to an application ID
    /// @param app_id_  Application ID
    /// @return TRUE/FALSE
    bool isMatching(const AppInstId app_id_) override;

    /// @brief Sets this object to an application ID
    /// @param app_id_  Application ID
    void setAppId(const AppInstId app_id_) override;

    /// @brief Adds an environment variable to this process, so that it can inherit a file descriptor
    /// @param[in]  inherited_fd    inherited file descriptor
    /// @param[in]  envVarName      environment variable name
    /// @return     StdReturnType
    StdReturnType addEnvVar(const FileDesc inherited_fd, const char* envVarName);

    /// @brief Returns a filled the env var array (null terminated) to the caller
    /// @param[out] fdList Buffer of char* that the FDS will fill. This contains the envp needed by the user.
    /// @param[in]  fdListMax Max size of the fdList buffer
    /// @return     StdReturnType
    StdReturnType FillEnvp(const char* fdList[], uint32_t fdListMax);

    /// @brief Returns a file action to the caller
    /// @param[out] fa File action for process
    void GetFileAction(CloseFileAction& close_file_action);

    /// @brief Adds a close action for this Process
    /// @param[in] fd_to_close File descriptor to close
    /// @return     StdReturnType
    StdReturnType add_close_action(const FileDesc fd_to_close);

    /// @brief Sets the number_of_env_var value
    /// @param[in] no_of_env_var Number of environment variable
    /// @return     StdReturnType
    StdReturnType set_number_of_env_var(uint32_t no_of_env_var);

private:
    utils::vector<FileDesc, MAX_CLOSE_ACTION_PER_PROCESS> fds_to_close; ///< Vector of file descriptor to close
    uint32_t number_of_env_var;                                         ///< Number of stored env var definition
    AppInstId app_id;                                                   ///< Application id
    char envVarBuffer[MAX_ENV_VAR][ENV_VAR_MAX_SIZE];                   ///< Buffer used for storing the env var definition
    utils::Mutex m_guard;                                               ///< Mutex
};
} /* namespace fds */
} /* namespace exm */

#endif
