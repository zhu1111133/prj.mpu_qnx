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

#ifndef PIPC_DAEMON_MOCK_PROCENTRY_HPP
#define PIPC_DAEMON_MOCK_PROCENTRY_HPP

// required includes
#include "pipc/daemon/SdSocket.hpp"

// mocks
#include "mocks/pipc/network/Mock_Listener.hpp"
#include "mocks/pipc/network/Mock_TISocket.hpp"
#include "mocks/pipc/transport/Mock_MsgDispatcher.hpp"
#include "mocks/pipc/utils/Mock_Permission.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace daemon
{
namespace mock
{
struct Mock_ProcEntry
{
    using Permission = utils::mock::Mock_Permission;

    enum class State : uint8_t
    {
        kTerminated = 0,
        kRunning
    };

    const utils::FixedString<PIPC_MAX_PROCID_STRING_LENGTH>& getKey()
    {
        return name;
    }
    void setKey(const utils::StringView key)
    {
        name = key;
    }
    MOCK_METHOD2(setAccessPermission, bool(uid_t uid, bool firstSetting));
    utils::FixedString<PIPC_MAX_PROCID_STRING_LENGTH> name{};
    mutable SdSocket socket{};
    network::mock::Mock_Listener<pipc::transport::mock::Mock_MsgDispatcher, pipc::network::mock::Mock_TISocket> listener;
    uid_t uid;
    int pid;
    State state;
};
} // namespace mock
} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_MOCK_PROCENTRY_HPP
