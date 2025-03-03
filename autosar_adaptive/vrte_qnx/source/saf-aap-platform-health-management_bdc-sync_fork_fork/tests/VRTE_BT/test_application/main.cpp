//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
#include <sys/wait.h>
#include <unistd.h>

#include <atomic>
#include <csignal>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <memory>
#include <thread>

#include "ara/core/initialization.h"
#include "ara/core/optional.h"
#include "ara/core/vector.h"
#include "ara/phm/supervised_entity.h"
#include "config.hpp"

using ara::phm::SupervisedEntity;

/// @brief CLI configuration options for the test_application process
/// Configuration-dependent settings are set to match the generated configuration.
struct Config
{
    // should probably be left with their default value to match the generated configuration
    std::uint32_t numCheckpoints{config::kConfiguredCheckpoints};
    std::uint32_t numSupervisedEntities{config::kConfiguredSupervisedEntities};
    std::uint32_t numProcesses{config::kConfiguredProcesses};

    // may be freely chosen at runtime
    std::uint32_t delayInMs{500};
    std::uint32_t failAfterSeconds{UINT32_MAX};
    std::string softwareClusterName{};
    bool verbose{false};
};

ara::core::Optional<Config> parseOptions(int argc, char* const* argv) noexcept
{
    Config config{};
    char c;
    while ((c = static_cast<char>(getopt(argc, argv, "d:c:n:s:p:f:hv"))) != -1)
    {
        switch (c)
        {
            case 'd':
                std::cout << "Delay between reporting all checkpoints is: " << optarg << "ms" << std::endl;
                config.delayInMs = std::stoi(optarg);
                break;

            case 'c':
                std::cout << "Number of different checkpoint ids: " << optarg << std::endl;
                config.numCheckpoints = std::stoi(optarg);
                break;

            case 'n':
                std::cout << "Software cluster name: " << optarg << std::endl;
                config.softwareClusterName = optarg;
                break;

            case 's':
                std::cout << "Number of different supervised entities: " << optarg << std::endl;
                config.numSupervisedEntities = std::stoi(optarg);
                break;

            case 'v':
                std::cout << "Verbose output activated" << std::endl;
                config.verbose = true;
                break;

            case 'p':
                std::cout << "Number of processes: " << optarg << std::endl;
                config.numProcesses = std::stoi(optarg);
                break;

            case 'f':
                std::cout << "Fail supervisions after: " << optarg << " seconds" << std::endl;
                config.failAfterSeconds = std::stoi(optarg);
                break;

            case 'h':
                std::cout << "Usage: \n\
                            -d <delay after reporting all checkpoints in ms> \n\
                            -c <number of different checkpoints> \n\
                            -p <number of processes to report checkpoints> \n\
                            -s <number of Supervised Entites per process \n\
                            -f <delay ms after which to start erroneous checkpoint reporting\n\
                            -v (activates verbose output)";
                return ara::core::nullopt;

            default:
                break;
        }
    }
    return config;
}

/// @brief The configuration for each child process
/// @details Configuration is used to keep track of indices that are needed for the instance specifier creation
struct ChildConfig : public Config
{
    ChildConfig(const Config& config) : Config(config)
    {
    }

    // Below indices are used to build the correct instance specifiers for each process
    std::uint32_t supervisedEntityStartIndex{0};
    std::uint32_t checkpointStartIndex{0};
    std::uint32_t processIndex{0};

    // Fail supervisions at this point in time
    std::chrono::time_point<std::chrono::steady_clock> failureTime;
};

enum class Checkpoints : std::uint32_t
{
    kOne = 0
};

std::string getProcessName(const std::uint32_t processId)
{
    return "phmtestproc" + std::to_string(processId);
}

using SupervisedEntityEntry = std::pair<std::string, std::unique_ptr<SupervisedEntity<Checkpoints>>>;

/// @brief Creates all SupervisedEntity instances
/// @param[in] config The process specific indices to build the instance specifier
/// @return List of SupervisedEntities
ara::core::Vector<SupervisedEntityEntry> createSupervisedEntities(const ChildConfig& config)
{
    ara::core::Vector<std::pair<std::string, std::unique_ptr<SupervisedEntity<Checkpoints>>>> entities;
    entities.reserve(config.numSupervisedEntities);
    for (unsigned i = 0; i < config.numSupervisedEntities; i++)
    {
        std::string specifier = getProcessName(config.processIndex) + "_" + config.softwareClusterName +
                                "/RootSwc/Prototype" + std::to_string(config.supervisedEntityStartIndex + i);
        ara::core::StringView instanceSpecifierView(specifier);
        ara::core::InstanceSpecifier instanceSpecifier =
            ara::core::InstanceSpecifier::Create(instanceSpecifierView).Value();
        auto entity = std::make_unique<SupervisedEntity<Checkpoints>>(instanceSpecifier);
        if (config.verbose)
        {
            std::cout << "Created SupervisedEntity with instanceSpecifier " << specifier << std::endl;
        }
        entities.push_back({specifier, std::move(entity)});
    }
    return entities;
}

/// @brief Setup environment for child Process
/// Sets the ECUCFG_ENV_VAR_ROOTFOLDER environment variable to point to the subfolder for this child process.
/// The subfolder has the path ${ECUCFG_ENV_VAR_ROOTFOLDER}/<processName>
bool setupEnvironment(const ChildConfig& config)
{
    static const std::string rootFolderEnv = "ECUCFG_ENV_VAR_ROOTFOLDER";
    char* rootFolder = std::getenv(rootFolderEnv.c_str());
    if (rootFolder == NULL)
    {
        std::cout << "Error getting environment variable " << rootFolderEnv << std::endl;
        return false;
    }
    const std::string childFolder = std::string(rootFolder) + "/" + getProcessName(config.processIndex);
    const int ret = setenv(rootFolderEnv.c_str(), childFolder.c_str(), 1 /*overwrite = true*/);
    if (ret != 0)
    {
        std::cout << "Error setting environment variable " << rootFolderEnv << "=" << childFolder << std::endl;
        return false;
    }
    if (config.verbose)
    {
        std::cout << "Process: " << config.processIndex << " " << rootFolderEnv << "="
                  << std::getenv(rootFolderEnv.c_str()) << std::endl;
    }
    return true;
}

bool init(const ChildConfig& config)
{
    if (!setupEnvironment(config))
    {
        return false;
    }

    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return false;
    }
    return true;
}

bool deinit()
{
    ara::core::Result<void> rt = ara::core::Deinitialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return false;
    }
    return true;
}

std::atomic<bool> exitRequested{false};
void signalHandler(int)
{
    exitRequested = true;
}

void failAllSupervisions(const ChildConfig& config, const ara::core::Vector<SupervisedEntityEntry>& entities)
{
    std::cout << "Failing all supervision now" << std::endl;
    for (auto& kv : entities)
    {
        auto& instanceSpecifier = kv.first;
        auto& supervisedEntity = kv.second;

        // Reporting every second checkpoint will fail any configured deadline and logical supervisions
        // Reporting the checkpoints several times should fail alive supervision
        constexpr unsigned kMaxRuns = 10;
        for (unsigned i = 0; i < kMaxRuns; i++)
        {
            for (unsigned i = 0; i < config.numCheckpoints; i += 2)
            {
                if (config.verbose)
                {
                    std::cout << instanceSpecifier << " reporting Checkpoint " << i << std::endl;
                }
                supervisedEntity->ReportCheckpoint(static_cast<Checkpoints>(i));
            }
        }
    }

    return;
}

/// @brief Report checkpoints cyclically for all supervised entities
/// @param[in] config Process configuration
void stress(const ChildConfig& config)
{
    auto entities = createSupervisedEntities(config);

    while (!exitRequested)
    {
        // Report wrong checkpoints to fail all supervisions
        if (std::chrono::steady_clock::now() >= config.failureTime)
        {
            failAllSupervisions(config, entities);
            return;
        }

        // Regular reporting cycle, should satisfy all supervisions
        for (auto& kv : entities)
        {
            auto& instanceSpecifier = kv.first;
            auto& supervisedEntity = kv.second;
            for (unsigned i = 0; i < config.numCheckpoints; i++)
            {
                if (config.verbose)
                {
                    std::cout << instanceSpecifier << " reporting Checkpoint " << i << std::endl;
                }
                supervisedEntity->ReportCheckpoint(static_cast<Checkpoints>(i));
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(config.delayInMs));
    }
}

int main(int argc, char** argv)
{
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);

    const auto config = parseOptions(argc, argv);
    if (!config)
    {
        return EXIT_FAILURE;
    }

    const auto failureTime = std::chrono::steady_clock::now() + std::chrono::seconds(config->failAfterSeconds);

    for (unsigned int i = 0; i < config->numProcesses; i++)
    {
        ChildConfig child(*config);
        child.processIndex = i;
        child.checkpointStartIndex = 0;
        child.supervisedEntityStartIndex = i * child.numSupervisedEntities;
        child.failureTime = failureTime;

        if (fork() == 0)
        {
            // child process execution starts here
            std::cout << "Process " << getpid() << " starts reporting "
                      << child.numCheckpoints * child.numSupervisedEntities << " checkpoints every " << child.delayInMs
                      << "ms across " << child.numSupervisedEntities << " SupervisedEntities" << std::endl;

            if (!init(child))
            {
                exit(EXIT_FAILURE);
            }

            stress(child);

            std::cout << "Process " << getpid() << " stopping" << std::endl;
            if (!deinit())
            {
                exit(EXIT_FAILURE);
            }
            exit(EXIT_SUCCESS);
        }
    }

    // wait for all children to terminate
    while (wait(NULL) > 0)
        ;
    return EXIT_SUCCESS;
}