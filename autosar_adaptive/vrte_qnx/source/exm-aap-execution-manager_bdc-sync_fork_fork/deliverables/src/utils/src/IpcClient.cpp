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

/// @file      IpcClient.cpp
/// @brief     Ipc Client Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#include "utils/IpcClient.hpp"
#include "log/Debug.hpp"
#include "log/ILog.hpp"
#include "utils/FileDesc.hpp"
#include "ara/core/string.h"
#include <unistd.h>

#include "utils/c/errno.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/limits.hpp" //wrapper to prevent direct inclusion of libc headers

namespace exm
{
namespace utils
{

IpcClient::IpcClient(const FileDesc fd) : fd_write(fd), isSet(true)
{
    // intentionally left empty
}

IpcClient::IpcClient() : fd_write(-1), isSet(false) {}

IpcClient::~IpcClient() = default; // intentionally left empty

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
    // coverity[autosar_cpp14_a0_1_1_violation] Keeping initialisation (as suggested by QAC) else level 8 warning( PRQA 4101) will be introduced.
    ssize_t noOfBytesWritten{0}; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                 // level 8 warning( PRQA 4101) will be introduced.

    if (nullptr == buffer)
    {
        log::Log(Severity::ERROR, "UTILS::IpcClient::Write() - buffer is a nullptr");
        return StdReturnType::GENERAL_ERROR;
    }

    if (static_cast<uint32_t>(PIPE_BUF) < noOfBytesToWrite)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "UTILS::IpcClient::Write() - Too many data. Data may be interleaved because %u > PIPE_BUF", noOfBytesToWrite));

        log::Log(Severity::ERROR, log_message.AsStr());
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
        /// Definition of writeError return code for write() POSIX call.
        constexpr ssize_t kWriteError = -1;

        noOfBytesWritten = write(fd_write, &buffer[totalNoOfBytesWritten], static_cast<uint64_t>(noOfBytesToWrite) - static_cast<uint64_t>(totalNoOfBytesWritten));

        if (kWriteError == noOfBytesWritten)
        {
            if (EINTR == errno)
            {
                DEBUG_INFO("UTILS::IpcClient::Write() - Interrupted retry needed");
            }
            else
            {
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("UTILS::IpcClient::Write() - Posix Errno: %d", errno));

                log::Log(Severity::ERROR, log_message.AsStr());
                break;
            }
        }
        else if (noOfBytesWritten < kWriteError)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("UTILS::IpcClient::Write() - write error: %lu", noOfBytesWritten));

            log::Log(Severity::ERROR, log_message.AsStr());
            break;
        }
        else
        {
            if(noOfBytesWritten > static_cast<ssize_t>(std::numeric_limits<uint32_t>::max()))
            {
                log::Log(Severity::ERROR, "UTILS::IpcClient::Write() -noOfBytesWritten data lost.");
                break;
            }
            else
            {
                totalNoOfBytesWritten += static_cast<uint32_t>(noOfBytesWritten);
            }     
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
