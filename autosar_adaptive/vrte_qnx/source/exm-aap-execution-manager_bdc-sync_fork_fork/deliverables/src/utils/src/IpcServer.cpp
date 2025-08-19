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

/// @file      IpcServer.cpp
/// @brief     Ipc Server Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#include "utils/IpcServer.hpp"
#include "log/Debug.hpp"
#include "log/ILog.hpp"
#include <sys/poll.h>
#include <unistd.h>
#include "ara/core/string.h"
#include "utils/c/errno.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/limits.hpp" //wrapper to prevent direct inclusion of libc headers

namespace exm
{
namespace utils
{

IpcServer::IpcServer() : fd_read(-1), isSet(false) {}

IpcServer::IpcServer(FileDesc fd) : fd_read(fd), isSet(true)
{
    // intentionally left empty
}

IpcServer::~IpcServer() = default; // intentionally left empty

IpcServer& IpcServer::operator=(const IpcServer& other)
{
    if (this != &other)
    {
        this->fd_read = other.fd_read;
        this->isSet = other.isSet;
    }

    return *this;
}

StdReturnType IpcServer::Read(uint8_t buffer[], uint32_t* const bytesRead, const uint32_t maxNoOfBytesToRead) const
{
    if (nullptr == buffer)
    {
        log::Log(Severity::ERROR, "UTILS::IpcServer::Read() - buffer is a nullptr");
        return StdReturnType::GENERAL_ERROR;
    }

    if (nullptr == bytesRead)
    {
        log::Log(Severity::ERROR, "UTILS::IpcServer::Read() - bytesRead is a nullptr");
        return StdReturnType::GENERAL_ERROR;
    }

    if (!isSet)
    {
        log::Log(Severity::ERROR, "UTILS::IpcServer::Read() - fd_read not set");
        return StdReturnType::GENERAL_ERROR;
    }

    *bytesRead = 0U;
    bool quitLoop = false;
    StdReturnType rv = StdReturnType::OK; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                          // level 8 warning( PRQA 4101) will be introduced.
    ssize_t noOfBytesRead = 0;            // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                          // level 8 warning( PRQA 4101) will be introduced.

    do
    {
        noOfBytesRead = read(fd_read, &buffer[*bytesRead], static_cast<uint64_t>(maxNoOfBytesToRead) - static_cast<uint64_t>(*bytesRead));

        if (ReadError == noOfBytesRead)
        {
            if (EINTR == errno)
            {
                DEBUG_INFO("UTILS::IpcServer::Read() - Interrupted retry needed");
                // Do not quit, repeat read call.
            }
            else if ((EAGAIN == errno) || (EWOULDBLOCK == errno)) // Not covered: The 4th branch is
                                                                  // both conditions being true,
                                                                  // which is impossible.
            {
                // As we expect the read to be nonblocking, EAGAIN is no error.
                quitLoop = true;
            }
            else
            {
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("UTILS::IpcServer::Read() - Posix Errno: %d", errno));

                log::Log(Severity::ERROR, log_message.AsStr());
                rv = StdReturnType::GENERAL_ERROR;
                quitLoop = true;
            }
        }
        else if (noOfBytesRead == 0)
        {
            // POSIX: "If no process has the pipe open for writing, read() shall return 0 to
            // indicate end-of-file." This is not an error.
            quitLoop = true;
        }
        else
        {
            if(noOfBytesRead > static_cast<ssize_t>(std::numeric_limits<uint32_t>::max()))
            {
                log::Log(Severity::ERROR, "UTILS::IpcClient::Read() - noOfBytesRead data lost.");
                rv = StdReturnType::GENERAL_ERROR;
                quitLoop = true;
            }
            else
            {
                *bytesRead += static_cast<uint32_t>(noOfBytesRead);
            }
            
        }
    } while ((!quitLoop) && (*bytesRead < maxNoOfBytesToRead));

    return rv;
}

StdReturnType IpcServer::WaitForNewData(const uint32_t timeInMs)
{

    struct pollfd serverPollFd;

    // poll shall check for incoming data
    /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macro and don't have a unsigned at the API level.", true); */
    serverPollFd.events = POLLIN;
    // set file descriptor for polling
    serverPollFd.fd = fd_read;
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    if (!isSet)
    {
        log::Log(Severity::ERROR, "UTILS::IpcClient::WaitForNewData() - fd_read not set.");
        return rv;
    }

    bool abortPolling = false;

    while (false == abortPolling)
    {
        Integer pollRv = 0;
        pollRv = poll(&serverPollFd, 1U, static_cast<Integer>(timeInMs));

        if (pollError == pollRv)
        {
            if ((EINTR == errno) || (EAGAIN == errno))
            {
                // we have to restart polling
            }
            else
            {
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("UTILS::IpcClient::WaitForNewData() - Posix Errno: %d", errno));

                log::Log(Severity::ERROR, log_message.AsStr());
                abortPolling = true;
            }
        }
        else if (pollTimeout == pollRv)
        {
            abortPolling = true;
            rv = StdReturnType::TIMEOUT;
        }
        else
        {
            // data is available, but check if error occurred.
            /* RULECHECKER_comment(1, 1, check_bitop_type, "These are standard library macros and don't have a unsigned at the API level.", true); */
            if ((serverPollFd.revents
                 & (POLLERR | POLLHUP | POLLNVAL)) // PRQA S 3003 # This bitwise operation is documented and prescribed by the
                != 0)                              // Posix standard
            {
                // Some error occured reading the FD.
                // At this point rv is still StdReturnType::GENERAL_ERROR,
                // and the abortPolling will be set to true once this if_statement is performed.
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "UTILS::IpcClient::WaitForNewData() - Error reading FD. poll revents flags: %d", serverPollFd.revents));

                log::Log(Severity::ERROR, log_message.AsStr());
            }
            else
            {
                rv = StdReturnType::OK;
            }
            abortPolling = true;
        }
    }

    return rv;
}

void IpcServer::SetFdRead(const FileDesc fdRead)
{
    fd_read = fdRead;
    isSet = true;
}

} // namespace utils
} // namespace exm
