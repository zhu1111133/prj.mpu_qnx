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
//
/// @file      Socket.hpp
/// @brief     Mock helper for Socket class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Cristian Filip
//====================================================================================

#ifndef PIPC_SA_PIMP_SOCKET_HPP
#define PIPC_SA_PIMP_SOCKET_HPP

#include <memory>
#include "Mock_Socket.hpp"

namespace pipc_sa
{
namespace pimp
{

template<size_t MaxPayload, size_t N, bool HasNotifier>
std::unique_ptr<mock::internal::Mock_Socket<MaxPayload, N, true>> g_mockSocket;

namespace mock
{
namespace internal
{

template <size_t MaxPayload, size_t N, bool HasNotifier = true>
class HelperMock_Socket
{
public:
    template <typename... TArgs>
    HelperMock_Socket(const TArgs&&...)
    {
    }

    ~HelperMock_Socket() {}

    int getFd() const
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->getFd();
    }

    const utils::StringView& getName() const
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->getName();
    }

    ConnectionMode getConnectionMode() const
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->getConnectionMode();
    }

    bool getOverflowFlag(bool reset)
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->getOverflowFlag(reset);
    }

    bool getOverflowFlag()
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->getOverflowFlag();
    }

    ReturnCode create(const char* name, mode_t mode)
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->create(name, mode);
    }

    ReturnCode create(const char* name)
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->create(name);
    }

    ReturnCode connect(const char* name, ConnectionMode connectionMode)
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->connect(name, connectionMode);
    }

    ReturnCode connect(const char* name)
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->connect(name);
    }

    ReturnCode close()
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->close();
    }

    template <typename T>
    ReturnCode tryReceive(T& val)
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->tryReceive_(&val);
    }

    template <typename T>
    ReturnCode tryPeek(T*& val)
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->tryPeek_(val);
    }

    ReturnCode tryPop()
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->tryPop();
    }

    bool isHalfFull() const
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->isHalfFull();
    }

    template <typename T>
    ReturnCode trySend(const T& val)
    {
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->trySend_(&val);
    }

    template <typename T, typename... Args>
    ReturnCode trySendEmplace(Args&&... args)
    {
        T msg{std::forward<Args>(args)...};
        return pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->trySendEmplace_(&msg);
    }

    void wait()
    {
        pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->wait();
        return;
    }

    void notifySelf()
    {
        pipc_sa::pimp::g_mockSocket<MaxPayload, N, HasNotifier>->notifySelf();
        return;
    }
};

} // namespace internal
} // namespace mock

inline namespace mocking
{
template <size_t MaxPayload, size_t N, bool HasNotifier = true>
using Socket = mock::internal::HelperMock_Socket<MaxPayload, N, true>;
} // namespace mocking

} // namespace pimp
} // namespace pipc_sa

#endif // PIPC_SA_PIMP_SOCKET_HPP
