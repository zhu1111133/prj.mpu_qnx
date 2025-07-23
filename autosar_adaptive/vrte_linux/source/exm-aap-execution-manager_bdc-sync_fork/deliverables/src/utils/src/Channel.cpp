//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      Channel.cpp
/// @brief     Definition of FunctionGroupChannel
/// @copyright Robert Bosch GmbH  2018
/// @author    baetz

#include <stdint.h>

#include "log/Debug.hpp"
#include "utils/Channel.hpp"
#include "utils/Try.hpp"

namespace exm
{

Channel::Channel()
    : IChannel(), ipcChannel() {}

Channel::~Channel() {} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

StdReturnType Channel::SendMessage(IChannelMessage* const message)
{
    if (nullptr == message)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    TRY_MSG(message->PrepareMessage(), "Channel::SendMessage: Preparing message failed.");

    TRY_MSG(ipcChannel.Write(message->GetMessage(), message->GetMessageSize()), "Channel::SendMessage: Failed to write message on the ipc channel.");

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
    TRY_MSG(ipcChannel.Read(message->GetHeaderBuffer(), &bytesRead, message->GetHeaderSize()), "Channel::ReadNextMessage: Reading header failed.");
    if (bytesRead != message->GetHeaderSize())
    {
        if (bytesRead != 0U)
        {
            log::Log(Severity::WARN, "Channel::ReadNextMessage: Invalid header size read. Bytes read is: %d", bytesRead);
        }

        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(message->ParseHeader(), "Channel::ReadNextMessage: ParseHeader failed.");

    bytesRead = 0U;
    TRY_MSG(ipcChannel.Read(message->GetPayloadBuffer(), &bytesRead, message->GetPayloadSize()), "Channel::ReadNextMessage: Reading payload failed.");
    if (bytesRead != message->GetPayloadSize())
    {
        log::Log(Severity::WARN, "Channel::ReadNextMessage: Invalid payload size read: read=%ul, expexted=%ul", bytesRead, message->GetPayloadSize());
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType Channel::WaitForNewData(const uint32_t timeInMs)
{
    return ipcChannel.WaitForNewData(timeInMs);
}

} // namespace exm
