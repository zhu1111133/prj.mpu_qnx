//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      IFileDescriptor.hpp
/// @brief     Interface Definition: IFileDescriptor
/// @copyright Robert Bosch GmbH  2018
/// @author

#ifndef _IFILEDESCRIPTOR_HPP_INCLUDED
#define _IFILEDESCRIPTOR_HPP_INCLUDED

#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"
#include "utils/Pipe.hpp"

#include <stdint.h>

namespace exm
{
namespace fds
{

/// @class    IFileDescriptor
/// @brief    Abstract class which defines the File Descriptor Interface
class IFileDescriptor
{
public :
    /// @brief Destructor
    virtual ~IFileDescriptor()
    {
    }; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IFileDescriptor() = default;
    IFileDescriptor(const IFileDescriptor&) = delete;
    IFileDescriptor(IFileDescriptor&&) = delete;
    IFileDescriptor& operator=(const IFileDescriptor&) = delete;
    IFileDescriptor& operator=(IFileDescriptor&&) = delete;

    /// @brief    Representation of READ and WRITE end of pipe
    enum class PipeInheritance :uint8_t
    {
        READ_END = 0,       ///< READ_END of Pipe
        WRITE_END = 1       ///< WRITE_END of Pipe
    };

    /// @brief Get New Pipe - Create pipe and inherits one of its end to a process specified by appIndex
    /// @param[out]  pipe            Pipe descriptor info
    /// @param[in]   appIndex        Index of the Application Instance
    /// @param[in]   inheritance     PipeInheritance Info
    /// @param[in]   envVarName      Environment variable name
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occured
    virtual StdReturnType GetNewPipe(utils::Pipe& pipe, AppInstId appIndex, PipeInheritance inheritance, const char* envVarName) = 0;

    /// @brief Get New Pipe - Create pipe for internal use , will not inherits to any process.
    /// @param[out]  pipe            Pipe descriptor info
    /// @return  StdReturnType
    /// @retval  OK Success, else an error occured
    virtual StdReturnType GetNewPipe(utils::Pipe& pipe) = 0;

};/* class IFileDescriptor */

} /* namespace fds */
} /* namespace exm */

#endif
