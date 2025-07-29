#include "ServiceEntrypoint.hpp"

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include <csignal>
#include <string>
#include <thread>

#include "CryptoLog.hpp"
#include "FlagParser.hpp"
#include "IpcConnectionHandler.hpp"
#include "ListenerFactory.hpp"
#ifdef USE_UCM
    #include "UcmTriggerReceiver.hpp"
#endif
#include "ara/exec/execution_client.h"
#include "certificates/CertificateContainerFactory.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace
{
int exitPipeW;

void HandleSignal(int signalNo)
{
    CLOG_INFO("received signal %d", signalNo);

    const char msg{'s'};
    CLOG_INFO("execute stop %d", signalNo);
    if (write(exitPipeW, &msg, sizeof(msg)) < 0)
    {
        CLOG_ERROR("write: %s", strerror(errno));
    }
}

} // namespace

int ServiceEntrypoint::Run(int argc, char** argv) const
{
    FlagParser p;
    if (!p.Parse(argc, argv))
    {
        return 1;
    }

    const std::string keyConfigParser{p.KeyConfigParser().data(), p.KeyConfigParser().size()};
    const std::string configRootPath{p.ConfigRootPath().data(), p.ConfigRootPath().size()};

    if (configRootPath.empty())
    {
        CLOG_INFO("config root path is empty");
    }
    else
    {
        CLOG_INFO("config root path is '%s'", configRootPath.c_str());
    }

    if (!svc::crypto::config::Init(keyConfigParser, configRootPath))
    {
        CLOG_ERROR("config init failed");
        return 1;
    }

    std::array<int, 2> pipes{};
    int rc = mSys.Pipe(pipes.data());
    if (rc == -1)
    {
        CLOG_ERROR("pipe: %s", strerror(errno));
        return 1;
    }

    exitPipeW = pipes[1U];

    int exitPipeR = pipes[0U];

    static_cast<void>(signal(SIGTERM, HandleSignal));
    static_cast<void>(signal(SIGINT, HandleSignal));

    if (!svc::crypto::keystore::KeyStorageProviderFactory::GetInstance().init())
    {
        CLOG_ERROR("ksp init failed");
        return 1;
    }
    /// @brief Design Decision: The Crypto Daemon always expects a valid configuration file. Invalid
    /// configuration is considered
    ///     a security breach and the Daemon is exited.
    ///
    ///     If Config parse fails crypto do not support key-less operations also. (Configuration is
    ///     expected to contain other crypto specific configurations and not just the keyslots)
    if (!svc::crypto::config::GetInstance().parse())
    {
        CLOG_ERROR("config parse failed");
        return 1;
    }

    const auto cpMapping =
        svc::crypto::config::GetInstance().GetCryptoProviderConfigMapping().Value();
    for (const auto& it: cpMapping)
    {
        CLOG_INFO("%s -> %s", it.first.c_str(), it.second.c_str());
    }

    if (!svc::crypto::certstore::CertificateContainerFactory::GetInstance().init(configRootPath))
    {
        CLOG_ERROR("certstore init failed");
        return 1;
    }

    auto listener = ipc::Listen();
    if (!listener)
    {
        CLOG_ERROR("Failed to initialize server");
        return 1;
    }

    listener->Start(static_cast<std::function<void (class std::unique_ptr<class ara::crypto::ipc::Connection>)>>(IpcConnectionHandler::HandleConnection));

#ifdef USE_UCM
    ara::crypto::daemon::UcmTriggerReceiver ucmTrigger;
    std::thread ucmListener;

    // Registering callback with ucm
    ucmListener = std::thread(std::ref(ucmTrigger));
#endif

    ara::exec::ExecutionClient client;
    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!rv)
    {
        CLOG_ERROR("Error reporting Crypto Svc state to ExM!");
    }
    else
    {
        CLOG_INFO("Reported Crypto Svc state running to ExM");
    }

    rc = 0;

    std::array<uint8_t, 16> buf{};
    if (mSys.Read(exitPipeR, buf.data(), buf.size()) < 0)
    {
        CLOG_ERROR("read: %s", strerror(errno));
        rc = 1;
    }

    listener->Stop();

#ifdef USE_UCM
    ucmTrigger.Terminate();
    ucmListener.join();
#endif

    static_cast<void>(close(exitPipeR));
    static_cast<void>(close(exitPipeW));

    return rc;
}

} // namespace daemon
} // namespace crypto
} // namespace ara
