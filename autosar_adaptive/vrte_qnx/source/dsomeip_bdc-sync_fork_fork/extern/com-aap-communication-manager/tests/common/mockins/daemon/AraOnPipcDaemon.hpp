//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_ARA_ON_PIPC_DAEMON_HPP
#define COM_ARA_ON_PIPC_DAEMON_HPP

// required includes
#include "iam/Iam.hpp"
#include "pipc/daemon/ProcEntry.hpp"
#include "pipc/daemon/SdSocket.hpp"

// mocks
#include "mocks/daemon/Mock_AraOnPipcDaemon.hpp"

namespace com
{
namespace daemon
{
inline namespace mockin
{
std::unique_ptr<com::daemon::mock::Mock_AraOnPipcDaemon> Mock_AraOnPipcDaemon_ptr;
class AraOnPipcDaemon
{
public:
    AraOnPipcDaemon(std::shared_ptr<iam::Iam>)
    {
        Mock_AraOnPipcDaemon_ptr->construct();
    }

    void start()
    {
        Mock_AraOnPipcDaemon_ptr->start();
    }
    void stop()
    {
        Mock_AraOnPipcDaemon_ptr->stop();
    }
    void checkRegisterUserRequestGranted(uid_t uid, pipc::session::ProviderId providerId)
    {
        Mock_AraOnPipcDaemon_ptr->checkRegisterUserRequestGranted(uid, providerId);
    }
    void processProcDisconnect(pipc::daemon::ProcEntry disconnectedProc)
    {
        Mock_AraOnPipcDaemon_ptr->processProcDisconnect(disconnectedProc);
    }
};
} // namespace mockin
} // namespace daemon
} // namespace com
#endif // COM_ARA_ON_PIPC_DAEMON_HPP
