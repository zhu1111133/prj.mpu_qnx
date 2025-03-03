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

/// @file      Channel.cpp
/// @brief     Definition of FunctionGroupChannel
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    baetz

#include <cstdint>
#include "ara/core/string.h"
#include "log/Debug.hpp"
#include "utils/Channel.hpp"
#include "utils/Try.hpp"
#include "log/ILog.hpp"

namespace exm
{

Channel::Channel() : IChannel(), ipcChannel() {}

Channel::~Channel() = default; // Not covered: Only the deleting destructor is not covered. We don't use the heap.

StdReturnType Channel::SendMessage(IChannelMessage* const message)
{
    if (nullptr == message)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    TRY_MSG(message->PrepareMessage(), "Channel::SendMessage: Preparing message failed.");

    TRY_MSG(ipcChannel.Write(message->GetMessage(), message->GetMessageSize()),
            "Channel::SendMessage: Failed to write message on the ipc channel.");

    return StdReturnType::OK;
}

StdReturnType Channel::Init(const FileDesc fd_read, const FileDesc fd_write)
{
    // Always use a non-blocking channel here.
    return ipcChannel.Init(fd_read, fd_write, true);
}

StdReturnType Channel::Init(const FileDesc fd_read, const FileDesc fd_write, const bool isBlocking)
{
    return ipcChannel.Init(fd_read, fd_write, !isBlocking);
}

StdReturnType Channel::ReadNextMessage(IChannelMessage* const message)
{
    if (nullptr == message)
    {
        log::Log(Severity::WARN, "Channel::ReadNextMessage() invalid parameter");
        return StdReturnType::INVALID_ARGUMENTS;
    }

    uint32_t bytesRead = 0U;
    TRY_MSG(ipcChannel.Read(message->GetHeaderBuffer(), &bytesRead, message->GetHeaderSize()),
            "Channel::ReadNextMessage: Reading header failed.");
    if (bytesRead != message->GetHeaderSize())
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "Channel::ReadNextMessage: Invalid header size read. Bytes read is: %u", bytesRead));

        log::Log(Severity::WARN, log_message.AsStr());

        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(message->ParseHeader(), "Channel::ReadNextMessage: ParseHeader failed.");

    bytesRead = 0U;
    TRY_MSG(ipcChannel.Read(message->GetPayloadBuffer(), &bytesRead, message->GetPayloadSize()),
            "Channel::ReadNextMessage: Reading payload failed.");
    if (bytesRead != message->GetPayloadSize())
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "Channel::ReadNextMessage: Invalid payload size read: read=%u, expected=%u", bytesRead, message->GetPayloadSize()));

        log::Log(Severity::WARN, log_message.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType Channel::WaitForNewData(const uint32_t timeInMs)
{
    return ipcChannel.WaitForNewData(timeInMs);
}

} // namespace exm
