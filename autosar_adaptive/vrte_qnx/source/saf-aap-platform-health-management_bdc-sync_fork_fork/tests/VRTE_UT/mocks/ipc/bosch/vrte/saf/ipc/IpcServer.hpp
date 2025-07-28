//===============================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------
// Copyright (c) 2023-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================
#ifndef MOCK_IPC_SERVER_HPP_INCLUDED
#define MOCK_IPC_SERVER_HPP_INCLUDED

#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ipc
{

enum class EMockIpcPeekResult : std::uint8_t
{
    kOk = 0U,
    kNoDataToRead = 1U,
    kIpcError = 2U
};

template <class Payload, size_t MaxNumberElements>
class IpcServerMock
{
public:
    using EIpcPeekResult = EMockIpcPeekResult;
    MOCK_METHOD(ara::core::StringView, getPath, (), ());
    MOCK_METHOD(bool, hasOverflow, (), ());
    MOCK_METHOD(bool, sendEmplace, (std::uint64_t timestamp, std::uint32_t checkpointId), ());
    MOCK_METHOD(EIpcPeekResult, peek, (std::uint64_t & timestamp, std::uint32_t& checkpointId), ());
    MOCK_METHOD(bool, pop, (), ());
    MOCK_METHOD(bool, init, (const ara::core::String&, mode_t), ());
    MOCK_METHOD(bool, init, (const ara::core::String&), ());

    EIpcPeekResult peek(Payload*& elem)
    {
        temporaryBuffer = Payload();
        const EIpcPeekResult result = peek(temporaryBuffer.timestamp, temporaryBuffer.checkpointId);
        if (result == EIpcPeekResult::kOk)
        {
            elem = &temporaryBuffer;
        }
        return result;
    }

private:
    Payload temporaryBuffer;
};

template <class Payload, size_t MaxNumberElements>
class IpcServer
{
public:
    using PayloadParam = Payload;
    using MaxNumberElementsParam = std::integral_constant<std::size_t, MaxNumberElements>;

    using EIpcPeekResult = EMockIpcPeekResult;

    ara::core::StringView getPath()
    {
        return mock->getPath();
    }
    bool hasOverflow()
    {
        return mock->hasOverflow();
    }
    bool sendEmplace(std::uint64_t timestamp, std::uint32_t checkpointId)
    {
        return mock->sendEmplace(timestamp, checkpointId);
    }
    bool pop()
    {
        return mock->pop();
    }
    bool init(const ara::core::String& ipcName, mode_t f_mode = 384U /*octal: 0600*/)
    {
        return mock->init(ipcName, f_mode);
    }
    bool init(const ara::core::String& ipcName)
    {
        return mock->init(ipcName);
    }

    EIpcPeekResult peek(Payload*& elem)
    {
        return mock->peek(elem);
    }

    static std::unique_ptr<IpcServerMock<Payload, MaxNumberElements>> mock;
};

template <class Payload, size_t MaxNumberElements>
std::unique_ptr<IpcServerMock<Payload, MaxNumberElements>> IpcServer<Payload, MaxNumberElements>::mock{
    std::make_unique<IpcServerMock<Payload, MaxNumberElements>>()};

}  // namespace ipc
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif