/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_NETWORK_MOCK_TISOCKET_HPP
#define PIPC_NETWORK_MOCK_TISOCKET_HPP

#include "pipc/network/NodeId.hpp"
#include "pipc/network/TISocket.hpp"
#include "pipc/pimp/ConnectionMode.hpp"
#include "pipc/utils/String.hpp"

#include <array>
#include <gmock/gmock.h>

namespace pipc
{
namespace network
{
using ConnectionMode = pimp::ConnectionMode;

namespace mock
{
namespace internal
{
template<e2e::E2EProtection Protection>
class Mock_TISocket
{
public:
    using SlotStorage = size_t;

    /** @brief We adhere to the TISocket interface. */
    inline operator TISocket<Mock_TISocket>&()
    {
        return *reinterpret_cast<TISocket<Mock_TISocket>*>(this);
    }

    /**
     * @brief We adhere to the TISocket interface.
     *
     * Variant for supporting nice mocks.
     *
     * @todo
     * Can this lead to problems?
     */
    inline operator TISocket<testing::NiceMock<Mock_TISocket>>&()
    {
        return *reinterpret_cast<TISocket<testing::NiceMock<Mock_TISocket>>*>(this);
    }

    MOCK_METHOD0(getFd, int());

    MOCK_CONST_METHOD0(getName, utils::String());

    MOCK_CONST_METHOD0(getNodeId, NodeId());

    MOCK_CONST_METHOD0(getConnectionMode, ConnectionMode());

    MOCK_METHOD1(create, ReturnCode(const char*));

    MOCK_METHOD2(create, ReturnCode(const char*, mode_t));

    MOCK_METHOD3(create, ReturnCode(const char*, mode_t, NodeId));

    MOCK_METHOD3(connect, ReturnCode(const char*, ConnectionMode, NodeId));

    ReturnCode connect(const char* name)
    {
        return connect(name, ConnectionMode::kStraight);
    }
    ReturnCode connect(const char* name, ConnectionMode connectionMode)
    {
        return connect(name, connectionMode, 0U);
    }

    template<typename T>
    ReturnCode trySend(const T& msg)
    {
        return trySend_(&msg);
    }
    template<typename T, typename... Args>
    ReturnCode send_emplace(Args&&... args)
    {
        T msg{std::forward<Args>(args)...};
        return trySend_(&msg);
    }
    MOCK_METHOD1(trySend_, ReturnCode(const void*));

    template<typename T>
    ReturnCode send_no_notify(const T&)
    {
        return send_no_notify_();
    }
    template<typename T, typename... Args>
    ReturnCode send_emplace_no_notify(Args&&...)
    {
        return send_no_notify_();
    }
    MOCK_METHOD0(send_no_notify_, ReturnCode());

    template<typename T>
    ReturnCode tryReceive(T&)
    {
        return tryReceive_();
    }
    MOCK_METHOD0(tryReceive_, ReturnCode());

    template<typename T>
    ReturnCode try_peek(T*&)
    {
        return try_peek_();
    }
    MOCK_METHOD0(try_peek_, ReturnCode());

    MOCK_METHOD0(try_pop, ReturnCode());

    MOCK_METHOD0(wait, void());

    MOCK_METHOD0(notifySelf, void());

    static constexpr e2e::E2EProtection GetPayloadProtection()
    {
        return Protection;
    };

    MOCK_METHOD0(close, void());
};
} // namespace internal
using Mock_TISocket = internal::Mock_TISocket<e2e::E2EProtection::kInverse>;

} // namespace mock
} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_MOCK_TISOCKET_HPP
