//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      IpcClient.cpp
/// @brief     Ipc Client Implementation
/// @copyright Robert Bosch GmbH  2018
/// @author    Christopher Schwager

#include "utils/IpcClient.hpp"
#include "log/Debug.hpp"
#include "utils/FileDesc.hpp"

#include <unistd.h>

#include "utils/c/errno.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/limits.hpp" //wrapper to prevent direct inclusion of libc headers

namespace
{
/// \brief Definition of writeError return code for write() POSIX call.
constexpr ssize_t kWriteError = -1;
}

namespace exm
{
namespace utils
{

IpcClient::IpcClient(const FileDesc fd)
    : fd_write(fd), isSet(true)
{
    // intentionally left empty
}

IpcClient::IpcClient()
    : fd_write(-1), isSet(false) {}

IpcClient::~IpcClient()
{
    // intentionally left empty
}

IpcClient& IpcClient::operator=(const IpcClient& other)
{
    if (this != &other)
    {
        this->fd_write = other.fd_write;
        this->isSet = other.isSet;
    }

    return *this;
}

StdReturnType IpcClient::Write(const uint8_t buffer[], const uint32_t noOfBytesToWrite) const
{
    ssize_t noOfBytesWritten = 0; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                  // level 8 warning( PRQA 4101) will be introduced.

    if (nullptr == buffer)
    {
        log::Log(Severity::ERROR, "UTILS::IpcClient::Write() - buffer is a nullptr");
        return StdReturnType::GENERAL_ERROR;
    }

    if (static_cast<uint32_t>(PIPE_BUF) < noOfBytesToWrite)
    {
        log::Log(Severity::ERROR, 
            "UTILS::IpcClient::Write() - Too many data. Data may be interleaved because %d > "
            "PIPE_BUF",
            noOfBytesToWrite);
        return StdReturnType::GENERAL_ERROR;
    }

    if (!isSet)
    {
        log::Log(Severity::ERROR, "UTILS::IpcClient::Write() - fd_write not set.");
        return StdReturnType::GENERAL_ERROR;
    }
    uint32_t totalNoOfBytesWritten = 0U;

    while (totalNoOfBytesWritten < noOfBytesToWrite)
    {
        noOfBytesWritten = write(
            fd_write, &buffer[totalNoOfBytesWritten], noOfBytesToWrite - totalNoOfBytesWritten);
        if (kWriteError == noOfBytesWritten)
        {
            if (EINTR == errno)
            {
                DEBUG_INFO("UTILS::IpcClient::Write() - Interrupted retry needed");
            }
            else
            {
                log::Log(Severity::ERROR, "UTILS::IpcClient::Write() - Posix Errno: %d", errno);
                break;
            }
        }
        else if (noOfBytesWritten < kWriteError)
        {
            log::Log(Severity::ERROR, "UTILS::IpcClient::Write() - write error: %zd", noOfBytesWritten);
            break;
        }
        else
        {
            totalNoOfBytesWritten += static_cast<uint32_t>(noOfBytesWritten);
        }
    }

    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    if (totalNoOfBytesWritten == noOfBytesToWrite)
    {
        rv = StdReturnType::OK;
    }

    return rv;
}

void IpcClient::setFdWrite(const FileDesc fdWrite)
{
    fd_write = fdWrite;
    isSet = true;
}

} // namespace utils
} // namespace exm
