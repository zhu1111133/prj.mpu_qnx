#ifndef COM_ARA_ON_PIPC_DAEMON_HPP
#define COM_ARA_ON_PIPC_DAEMON_HPP

#include "pipc/daemon/Daemon.hpp"
#include "sd/Config.hpp"
#include "sd/Server.hpp"

namespace com
{
namespace daemon
{
/**
 * @brief COM's daemon for providing ARA & PIPC services.
 *
 * This daemon incorporates all functionalities of the PIPC daemon
 * and extends it with ARA Service Discovery for IPC deployments.
 */
class AraOnPipcDaemon : public pipc::daemon::Daemon
{
    using BaseClass = pipc::daemon::Daemon;

public:
    /** @brief Constructor. */
    AraOnPipcDaemon() : BaseClass(), araSdServer_(sd::SdPortIpc)
    {
        araSdServer_.doRegistration();
    }

    /** @brief Destructor. */
    ~AraOnPipcDaemon()
    {
        araSdServer_.doUnregistration();
        // HINT:
        // Thread sync is only possible with a PIPC SD runtime,
        // which is not available in the daemon.
        // We don't need it here, as the daemon's stop() function is called prior
        // to destruction, which joins all listener threads.
    }

private:
    void processProcDisconnect(pipc::daemon::ProcEntry* disconnectedProc) override
    {
        araSdServer_.onSocketOffline(disconnectedProc->socket);
        BaseClass::processProcDisconnect(disconnectedProc);
    }

    /** @brief The server for ARA Service Discovery. */
    sd::Server araSdServer_;
};

} // namespace daemon
} // namespace com

#endif // COM_ARA_ON_PIPC_DAEMON_HPP
