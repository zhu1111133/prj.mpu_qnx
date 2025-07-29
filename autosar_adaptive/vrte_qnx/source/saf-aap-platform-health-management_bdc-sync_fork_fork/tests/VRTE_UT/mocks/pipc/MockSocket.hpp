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
#ifndef MOCK_SOCKET_INCLUDED_HPP
#define MOCK_SOCKET_INCLUDED_HPP

#include <memory>

#include "gmock/gmock.h"
#include "pipc_sa/pimp/Socket.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ipc
{

template <typename Payload>
class MockSocket
{
public:
    MockSocket() = default;

    MOCK_METHOD(pipc_sa::utils::StringView, getName, (), ());
    MOCK_METHOD(bool, getOverflowFlag, (), ());
    MOCK_METHOD(void, close, (), ());
    MOCK_METHOD(pipc_sa::ReturnCode, trySendEmplace_redirect, (int, int), ());
    MOCK_METHOD(pipc_sa::ReturnCode, tryPeek, (int&, int&), ());
    MOCK_METHOD(pipc_sa::ReturnCode, tryPop, (), ());
    MOCK_METHOD(pipc_sa::ReturnCode, create, (const char*, int), ());
    MOCK_METHOD(pipc_sa::ReturnCode, connect, (const char*), ());

    template <typename T, typename... Args>
    pipc_sa::ReturnCode trySendEmplace(Args&&... args)
    {
        T payload(std::forward<Args>(args)...);
        return trySendEmplace_redirect(payload.a, payload.b);
    }

    pipc_sa::ReturnCode tryPeek(Payload*& elem)
    {
        temporaryBuffer = Payload();
        const auto result = tryPeek(temporaryBuffer.a, temporaryBuffer.b);
        elem = &temporaryBuffer;
        return result;
    }

private:
    Payload temporaryBuffer;
};

}  // namespace ipc
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif