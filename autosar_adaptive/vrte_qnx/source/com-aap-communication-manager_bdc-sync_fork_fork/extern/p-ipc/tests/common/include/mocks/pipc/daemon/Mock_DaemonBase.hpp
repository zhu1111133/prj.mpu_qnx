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

#ifndef PIPC_DAEMON_MOCK_DAEMONBASE_HPP
#define PIPC_DAEMON_MOCK_DAEMONBASE_HPP

#include "mockins/pipc/network/Socket.hpp"
#include "pipc/daemon/ProcEntry.hpp"
#include "pipc/sd/ClientMsg.hpp"

#include <gmock/gmock.h>
#include <memory>

namespace pipc
{
namespace daemon
{
namespace mock
{
class Mock_DaemonBase_Base
{
    virtual void processProcDisconnect(pipc::daemon::ProcEntry& disconnectedProc)                     = 0;
    virtual bool checkRegisterProviderRequestGranted(uid_t uid, pipc::session::ProviderId providerId) = 0;
    virtual bool checkRegisterUserRequestGranted(uid_t uid, pipc::session::ProviderId providerId)     = 0;
};

class Mock_DaemonBase : public Mock_DaemonBase_Base
{
public:
    Mock_DaemonBase()
    {
    }

    MOCK_METHOD0(start, void());
    MOCK_METHOD0(stop, void());
    MOCK_METHOD1(processProcDisconnect, void(pipc::daemon::ProcEntry& disconnectedProc));
    MOCK_METHOD2(checkRegisterProviderRequestGranted, bool(uid_t uid, pipc::session::ProviderId providerId));
    MOCK_METHOD2(checkRegisterUserRequestGranted, bool(uid_t uid, pipc::session::ProviderId providerId));
};
} // namespace mock
} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_MOCK_DAEMONBASE_HPP
