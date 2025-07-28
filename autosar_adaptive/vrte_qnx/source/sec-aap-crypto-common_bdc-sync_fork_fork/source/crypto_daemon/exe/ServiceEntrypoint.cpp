/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "ServiceEntrypoint.hpp"

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include <csignal>
#include <string>
#include <thread>

#include "AraCoreInitializer.hpp"
#include "CryptoLog.hpp"
#include "FlagParser.hpp"
#include "IpcConnectionHandler.hpp"
#include "ListenerFactory.hpp"
#include "ara/exec/execution_client.h"
#include "certificates/CertificateContainerFactory.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "providers/CryptoProviderRegistryFactory.hpp"

#ifdef USE_UCM
    #include "UcmTriggerReceiver.hpp"
#endif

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
    LOG_INFO << "received signal" << signalNo;

    const char msg{'s'};
    LOG_INFO << "execute stop" << signalNo;
    if (write(exitPipeW, &msg, sizeof(msg)) < 0)
    {
        LOG_ERROR << "write:" << strerror(errno);
    }
}

} // namespace

// clang-format off
// RULECHECKER_comment(4, 1, check_max_cyclomatic_complexity, "Complexity cannot be reduced", true)
// RULECHECKER_comment(3, 1, check_max_instructions, "Cannot reduce the number of instructions", true)
// RULECHECKER_comment(2, 1, check_max_number_of_called_functions, "Cannot reduce the number of called functions", true)
// clang-format on
int ServiceEntrypoint::Run(int argc, char** argv) const
{
    AraCoreInitializer araCoreInitializer;
    if (!araCoreInitializer.Init())
    {
        return 1;
    }

    FlagParser p{};
    if (!p.Parse(argc, argv))
    {
        return 1;
    }

    const std::string keyConfigParser{p.KeyConfigParser().data(), p.KeyConfigParser().size()};
    const std::string configRootPath{p.ConfigRootPath().data(), p.ConfigRootPath().size()};
    const std::string providersLibPath{p.ProvidersLibPath().data(), p.ProvidersLibPath().size()};

    if (configRootPath.empty())
    {
        LOG_INFO << "config root path is empty";
    }
    else
    {
        LOG_INFO << "config root path is" << configRootPath;
    }

    if (!svc::crypto::config::Init(keyConfigParser, configRootPath))
    {
        LOG_FATAL << "config init failed";
        return 1;
    }

    std::array<int, 2> pipes{};
    int rc{mSys.Pipe(pipes.data())};
    if (rc == -1)
    {
        LOG_ERROR << "pipe:" << strerror(errno);
        return 1;
    }

    exitPipeW = pipes[1U];

    int exitPipeR{pipes[0U]};

    static_cast<void>(signal(SIGTERM, HandleSignal));
    static_cast<void>(signal(SIGINT, HandleSignal));

    svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

    /// @brief Design Decision: The Crypto Daemon always expects a valid configuration file. Invalid
    /// configuration is considered
    ///     a security breach and the Daemon is exited.
    ///
    ///     If Config parse fails crypto do not support key-less operations also. (Configuration is
    ///     expected to contain other crypto specific configurations and not just the keyslots)
    if (!svc::crypto::config::GetInstance().parse())
    {
        LOG_FATAL << "config parse failed";
        return 1;
    }

    // print CryptoProvider config information
    {
        // clang-format off
        // Initializing variable "cpNameToIdMappingRes" without using braced-initialization {}.
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive, this follows the rules of variable initialization
        const auto cpNameToIdMappingRes = svc::crypto::config::GetInstance().GetCryptoProviderIdMapping();
        // clang-format on
        if (!cpNameToIdMappingRes)
        {
            LOG_ERROR << "failed to get crypto provider name->id mapping:"
                      << cpNameToIdMappingRes.Error().Message();
        }
        else
        {
            LOG_DEBUG << "crypto provider name to ID mapping:";
            // clang-format off
            // Initializing variable "v" without using braced-initialization {}.
            // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive, this follows the rules of variable initialization
            const auto v = cpNameToIdMappingRes.Value();
            // clang-format on
            for (const auto& it: v)
            {
                LOG_DEBUG << it.first << "->" << it.second;
            }
        }

        // clang-format off
        // Initializing variable "cpIspecToNameMappingRes" without using braced-initialization {}.
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive, this follows the rules of variable initialization
        const auto cpIspecToNameMappingRes = svc::crypto::config::GetInstance().GetCryptoProviderConfigMapping();
        // clang-format on
        if (!cpIspecToNameMappingRes)
        {
            LOG_ERROR << "failed to get crypto provider ispec->name mapping:"
                      << cpIspecToNameMappingRes.Error().Message();
        }
        else
        {
            LOG_DEBUG << "crypto provider instance specifier to name mapping:";
            // clang-format off
            // Initializing variable "v" without using braced-initialization {}.
            // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive, this follows the rules of variable initialization
            const auto v = cpIspecToNameMappingRes.Value();
            // clang-format on
            for (const auto& it: v)
            {
                LOG_DEBUG << it.first << "->" << it.second;
            }
        }
    }

    if (!svc::crypto::certstore::Init(keyConfigParser, configRootPath))
    {
        LOG_FATAL << "cert config init failed";
        return 1;
    }

    if (!svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().Init(
            providersLibPath))
    {
        LOG_FATAL << "CryptoProviderRegistry init failed";
        return 1;
    }

    if (!svc::crypto::certstore::CertificateContainerFactory::GetInstance().init(configRootPath))
    {
        LOG_FATAL << "certstore init failed";
        svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().Deinit();
        return 1;
    }

    // clang-format off
    // Initializing variable "listener" without using braced-initialization {}.
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive, this follows the rules of variable initialization
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive, not unnecessarily allocated on heap. It follows the api of the crypto_ipc - PWI 51870
    auto listener = ipc::Listen();
    // clang-format on
    if (listener)
    {
        listener->Start(IpcConnectionHandler::HandleInit, IpcConnectionHandler::HandleConnection);

#ifdef USE_UCM
        ara::crypto::daemon::UcmTriggerReceiver ucmTrigger;
        std::thread ucmListener;

        // Registering callback with ucm
        ucmListener = std::thread(std::ref(ucmTrigger));
#endif

        ara::exec::ExecutionClient client{};
        // clang-format off
        // Initializing variable "rv" without using braced-initialization {}.
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive, this follows the rules of variable initialization
        auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        // clang-format on
        if (!rv)
        {
            LOG_ERROR << "Error reporting Crypto Svc state to ExM";
        }
        else
        {
            LOG_INFO << "Reported Crypto Svc state running to ExM";
        }

        rc = 0;

        std::array<uint8_t, 16> buf{};
        if (mSys.Read(exitPipeR, buf.data(), buf.size()) < 0)
        {
            LOG_ERROR << "read:" << strerror(errno);
            rc = 1;
        }

        listener->Stop();

#ifdef USE_UCM
        ucmTrigger.Terminate();
        ucmListener.join();
#endif
    }
    else
    {
        LOG_ERROR << "Failed to initialize server";
        rc = 1;
    }

    svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().Deinit();

    static_cast<void>(close(exitPipeR));
    static_cast<void>(close(exitPipeW));

    return rc;
}

} // namespace daemon
} // namespace crypto
} // namespace ara
