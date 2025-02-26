//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PIMP_MOCK_SOCKET_HPP
#define PIPC_PIMP_MOCK_SOCKET_HPP

#include "pipc/Config.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/pimp/ConnectionMode.hpp"
#include "pipc/utils/StringView.hpp"

#include <gmock/gmock.h>
#include <type_traits>
namespace pipc
{
namespace pimp
{
namespace mock
{
using ConnectionMode = pimp::ConnectionMode;

namespace internal
{
template<size_t MaxPayload, size_t N, bool HasNotifier>
class Mock_SocketBase
{
public:
    using SlotStorage = size_t;

    MOCK_METHOD(int, getFd, (), (const));

    MOCK_METHOD(utils::StringView, getName, (), (const));

    static constexpr size_t capacity()
    {
        return N;
    }

    MOCK_METHOD(ConnectionMode, getConnectionMode, (), (const));

    MOCK_METHOD(ReturnCode, create, (const char*, mode_t));
    MOCK_METHOD(ReturnCode, create, (const char*));

    MOCK_METHOD(ReturnCode, connect, (const char*, ConnectionMode));
    MOCK_METHOD(ReturnCode, connect, (const char*));
    MOCK_METHOD(bool, getOverflowFlag, (bool));
    MOCK_METHOD(bool, getOverflowFlag, ());

    template<typename T>
    ReturnCode tryReceive(T& val)
    {
        return tryReceive_(&val);
    }
    MOCK_METHOD(ReturnCode, tryReceive_, (void*));

    template<typename T>
    ReturnCode tryPeek(T*& val)
    {
        return tryPeek_(val);
    }
    MOCK_METHOD(ReturnCode, tryPeek_, (void*));

    MOCK_METHOD(ReturnCode, tryPop, ());

    MOCK_METHOD(ReturnCode, close, ());

    MOCK_METHOD(bool, isHalfFull, (), (const));
};

template<size_t MaxPayload, size_t N, bool HasNotifier = false>
class Mock_Socket : public Mock_SocketBase<MaxPayload, N, false>
{
public:
    template<typename T>
    ReturnCode trySend(const T& val)
    {
        return trySend_(&val);
    }
    MOCK_METHOD(ReturnCode, trySend_, (const void*));

    template<typename T, typename... Args>
    ReturnCode trySendEmplace(Args&&... args)
    {
        T msg{std::forward<Args>(args)...};
        return trySendEmplace_(&msg);
    }
    MOCK_METHOD(ReturnCode, trySendEmplace_, (const void*));
};

template<size_t MaxPayload, size_t N>
class Mock_Socket<MaxPayload, N, true> : public Mock_SocketBase<MaxPayload, N, true>
{
public:
    template<typename T>
    ReturnCode trySend(const T& val)
    {
        return trySend_(&val);
    }
    MOCK_METHOD(ReturnCode, trySend_, (const void*));

    template<typename T, typename... Args>
    ReturnCode trySendEmplace(Args&&... args)
    {
        T msg{std::forward<Args>(args)...};
        return trySendEmplace_(&msg);
    }
    MOCK_METHOD(ReturnCode, trySendEmplace_, (const void*));

    MOCK_METHOD(void, wait, ());
    MOCK_METHOD(void, notifySelf, ());
};

} // namespace internal
} // namespace mock
} // namespace pimp
} // namespace pipc

#endif // PIPC_PIMP_MOCK_SOCKET_HPP
