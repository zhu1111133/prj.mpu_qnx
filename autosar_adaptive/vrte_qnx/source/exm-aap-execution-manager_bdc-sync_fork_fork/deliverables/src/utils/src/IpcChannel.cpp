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

/// @file      IpcChannel.cpp
/// @brief     Ipc Channel Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#include "utils/IpcChannel.hpp"
#include "log/Debug.hpp"
#include "utils/Types.hpp"
#include "ara/core/string.h"
#include <fcntl.h>

namespace exm
{
namespace utils
{

IpcChannel::~IpcChannel() = default; // intentionally left empty

StdReturnType IpcChannel::Write(const uint8_t* const buffer, const uint32_t noOfBytesToWrite) const
{
    return client.Write(buffer, noOfBytesToWrite);
}

StdReturnType IpcChannel::Read(uint8_t* const buffer, uint32_t* const bytesRead, const uint32_t maxNoOfBytesToRead) const
{
    return server.Read(buffer, bytesRead, maxNoOfBytesToRead);
}

IpcChannel::IpcChannel() : client(), server()
{
    // intentionally left empty
}

IpcChannel& IpcChannel::operator=(const IpcChannel& other)
{
    if (this != &other)
    {
        this->client = other.client;
        this->server = other.server;
    }
    return *this;
}

StdReturnType IpcChannel::Init(FileDesc fd_read, FileDesc fd_write, bool setNonBlockingRead)
{
    /// Definition of error code for fcntl POSIX call.
    constexpr Integer fcntlError = -1;

    // Read flags to check if fd exists.
    Integer flags = fcntl(fd_read, F_GETFL);
    if (fcntlError == flags)
    {
        log::Log(Severity::ERROR, "UTILS::IpcChannel::Init() - Error reading flags from fd_read file descriptor.");
        return StdReturnType::GENERAL_ERROR;
    }

    if (setNonBlockingRead)
    {
        /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macros and don't have a unsigned at the API level.", true);
         */
        flags |= O_NONBLOCK; // PRQA S 3003 # This bitwise operation is documented and prescribed by
                             // the Posix standard
        const Integer rv = fcntl(fd_read, F_SETFL, flags);
        if (fcntlError == rv)
        {
            log::Log(Severity::ERROR, "UTILS::IpcChannel::Init() - Error setting flags for fd_read file descriptor.");
            return StdReturnType::GENERAL_ERROR;
        }
    }
    // Check existence of fd_write as well.
    const Integer rv = fcntl(fd_write, F_GETFL);
    if (fcntlError == rv)
    {
        log::Log(Severity::ERROR, "UTILS::IpcChannel::Init() - Error initializing fd_write file descriptor.");
        return StdReturnType::GENERAL_ERROR;
    }
    // FDs are ok.
    client.setFdWrite(fd_write);
    server.SetFdRead(fd_read);

    return StdReturnType::OK;
}

StdReturnType IpcChannel::WaitForNewData(const uint32_t timeInMs)
{
    return server.WaitForNewData(timeInMs);
}

} /* namespace utils */
} /* namespace exm */
