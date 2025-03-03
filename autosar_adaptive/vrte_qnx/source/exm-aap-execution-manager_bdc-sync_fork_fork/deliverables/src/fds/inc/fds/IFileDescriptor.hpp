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

/// @file      IFileDescriptor.hpp
/// @brief     Interface Definition: IFileDescriptor
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef _IFILEDESCRIPTOR_HPP_INCLUDED
#define _IFILEDESCRIPTOR_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "utils/Pipe.hpp"
#include "utils/StdReturnType.hpp"

namespace exm
{
namespace fds
{

/// @class    IFileDescriptor
/// @brief    Abstract class which defines the File Descriptor Interface
class IFileDescriptor
{
public:
    /// @brief Destructor
    virtual ~IFileDescriptor() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IFileDescriptor() = default;
    IFileDescriptor(const IFileDescriptor&) = delete;
    IFileDescriptor(IFileDescriptor&&) = delete;
    IFileDescriptor& operator=(const IFileDescriptor&) = delete;
    IFileDescriptor& operator=(IFileDescriptor&&) = delete;

    /// @brief    Representation of READ and WRITE end of pipe
    enum class PipeInheritance : uint8_t
    {
        READ_END = 0, ///< READ_END of Pipe
        WRITE_END = 1 ///< WRITE_END of Pipe
    };

    /// @brief Get New Pipe - Create pipe and inherits one of its end to a process specified by appIndex
    /// @param[out]  pipe_           Pipe descriptor info
    /// @param[in]   appIndex        Index of the Application Instance
    /// @param[in]   inheritance     PipeInheritance Info
    /// @param[in]   envVarName      Environment variable name
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occured
    virtual StdReturnType GetNewPipe(utils::Pipe& pipe_, AppInstId appIndex, PipeInheritance inheritance, const char* envVarName) = 0;

    /// @brief Get New Pipe - Create pipe for internal use , will not inherits to any process.
    /// @param[out]  pipe_           Pipe descriptor info
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occured
    virtual StdReturnType GetNewPipe(utils::Pipe& pipe_) = 0;

    /// @brief Set an env variable for a process
    /// @param[in]   appIndex        Index of the Application Instance
    /// @param[in]   envVarName      Environment variable name
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occurred
    virtual StdReturnType SetProcessEnv(AppInstId const appIndex, const char* const envVarName) = 0;

}; /* class IFileDescriptor */

} /* namespace fds */
} /* namespace exm */

#endif
