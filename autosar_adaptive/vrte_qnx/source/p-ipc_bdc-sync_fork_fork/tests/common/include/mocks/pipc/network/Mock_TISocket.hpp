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

#ifndef PIPC_NETWORK_MOCK_TISOCKET_HPP
#define PIPC_NETWORK_MOCK_TISOCKET_HPP

#include "pipc/network/NodeId.hpp"
#include "pipc/network/TISocket.hpp"
#include "pipc/pimp/ConnectionMode.hpp"
#include "pipc/utils/StringView.hpp"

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

    MOCK_CONST_METHOD0(getFd, int());

    MOCK_CONST_METHOD0(getName, utils::StringView());

    MOCK_CONST_METHOD0(getNodeId, NodeId());

    MOCK_CONST_METHOD0(getPeerUID, uid_t());

    MOCK_CONST_METHOD0(getConnectionMode, ConnectionMode());

    MOCK_METHOD1(setPeerUID, void(uid_t));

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
    ReturnCode trySendEmplace(Args&&... args)
    {
        T msg{std::forward<Args>(args)...};
        return trySend_(&msg);
    }
    template<typename T>
    ReturnCode tryPeek(T*&)
    {
        return tryPeek_();
    }
    ReturnCode tryPop()
    {
        return tryPop_();
    }
    template<typename T>
    ReturnCode tryReceive(T&)
    {
        return tryReceive_();
    }
    MOCK_METHOD1(trySend_, ReturnCode(const void*));
    MOCK_METHOD0(tryReceive_, ReturnCode());
    MOCK_METHOD0(tryPeek_, ReturnCode());
    MOCK_METHOD0(tryPop_, ReturnCode());

    MOCK_METHOD0(wait, void());

    MOCK_METHOD0(notifySelf, void());

    static constexpr e2e::E2EProtection GetPayloadProtection()
    {
        return Protection;
    };

    MOCK_METHOD0(close, void());

    MOCK_CONST_METHOD0(isHalfFull, bool());

    MOCK_METHOD0(resetTxChannel, void());
    MOCK_METHOD1(setTxDirtyFlag, void(bool));
    MOCK_CONST_METHOD0(isTxDirty, bool());
    MOCK_METHOD0(resetRxChannel, void());
    MOCK_METHOD1(setRxDirtyFlag, void(bool));
    MOCK_CONST_METHOD0(isRxDirty, bool());
};
} // namespace internal
using Mock_TISocket = internal::Mock_TISocket<e2e::E2EProtection::kInverse>;

} // namespace mock
} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_MOCK_TISOCKET_HPP
