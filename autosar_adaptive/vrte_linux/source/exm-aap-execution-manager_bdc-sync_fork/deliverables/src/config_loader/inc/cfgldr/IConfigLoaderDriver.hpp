//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      IConfigLoaderDriver.hpp
/// @brief     Interface for config loader driver
/// @copyright Robert Bosch GmbH  2018
/// @author    Arnaud Riess

#ifndef CFGLDR_ICFGLDRDRV_HPP_INCLUDED
#define CFGLDR_ICFGLDRDRV_HPP_INCLUDED

#include "cfgldr/ProcessConfig.hpp"
#include "ldr/LoaderDependency.hpp"

#include "utils/PrimaryConfig.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/String.hpp"
#include "utils/vector.hpp"
#include "utils/Dependency.hpp"

#include <sched.h>

namespace exm
{
namespace cfgldr
{

constexpr uint32_t MAX(const uint32_t a, const uint32_t b)
{
    return (a > b) ? a : b;
}

/// @brief Scheduling info. We assume that a negative value means "unconfigured".
struct Scheduling
{
    bool    isSetPrio = false;
    Integer prio = -1;
    bool    isSetPolicy = false;
    Integer policy = -1;
};

/// @brief Timeout info. We assume that a negative value means "unconfigured".
struct Timeout
{
    int32_t enterTimeoutMs = -1; ///< enter timeout ms
    int32_t exitTimeoutMs = -1;  ///< exit timeout ms
};

class IConfigLoaderDriver
{
public:
    virtual ~IConfigLoaderDriver() {}

    // rule of five
    IConfigLoaderDriver() = default;
    IConfigLoaderDriver(const IConfigLoaderDriver&) = delete;
    IConfigLoaderDriver(IConfigLoaderDriver&&) = delete;
    IConfigLoaderDriver& operator=(const IConfigLoaderDriver&) = delete;
    IConfigLoaderDriver& operator=(IConfigLoaderDriver&&) = delete;

    static constexpr uint32_t SHORTNAME_MAX_SIZE = MAX(ldr::INSTANCE_NAME_SIZE, utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME);
    static constexpr uint32_t SHORTNAME_LIST_MAX_SIZE = MAX(MAX(utils::PROCESS_MAX, utils::MAX_FUNC_GROUP_STATE_PER_FG), utils::MAX_FUNC_GROUP);
    typedef utils::String<SHORTNAME_MAX_SIZE> ShortName;
    typedef utils::vector<ShortName, SHORTNAME_LIST_MAX_SIZE> ShortNames;

    typedef utils::String<ldr::ARG_ENV_SIZE> EnvVar;
    typedef utils::vector<EnvVar, utils::MAX_ENV_VARIABLES> EnvVars;

    typedef utils::String<ldr::ARG_ENV_SIZE> Option;
    typedef utils::vector<Option, utils::MAX_ARGUMENTS> Options;

    struct FGDependency
    {
        ShortName functionGroup;
        ShortName functionGroupState;
    };

    typedef utils::vector<FGDependency, utils::MAX_PROCESS_PER_FUNC_GROUP_STATE> FGDependencies;

    struct PStartupConfiguration {
        ShortName configurationName;
        ShortNames states;
    };

    typedef utils::vector<PStartupConfiguration, 10> PStartupConfigurations;

    struct Dependency
    {
        ShortName Process;
        ldr::Dependency::Type type;
    };

    typedef utils::vector<IConfigLoaderDriver::Dependency, utils::MAX_PROCESS_DEPENDENCY> Dependencies;

    /// @brief Process limits info. We assume that a negative value means "unconfigured".
    struct Limits
    {
        Longint memory = -1;
        Longint heap = -1;
        Longint stack = -1;
        Longint cpu = -1;
    };

    /// @brief Load the configuration
    /// @return StdReturnType
    virtual void LoadConfiguration() = 0;

    /// @brief Unload the configuration
    /// @return StdReturnType
    virtual void UnLoadConfiguration() = 0;

    /// @brief Get mode declarations of a mode group from the model
    /// @param[in] modeGroupShortname mode group
    /// @param[out] modeDeclarations container of the found mode declarations
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType getModeDeclarationsOfModeGroup(const ShortName& modeGroupShortname, ShortNames& modeDeclarations) = 0;

    /// @brief Get the ar path of a mode group from the model
    /// @param modeGroupShortname mode group
    /// @param modeDeclarationsArPath retrieved ar path
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Path retrieval error
    virtual StdReturnType getModeDeclarationArPath(const ShortName& modeGroupShortname, const ShortName& modeGroupDeclarationShortname, ShortName& modeDeclarationsArPath) =0;

    /// @brief Get shortnames from mode group from the model
    /// @param modeGroupShortnames container in which the shortnames are stored
    virtual StdReturnType getModeGroupShortnames(ShortNames& modeGroupShortnames) = 0;

    /// @brief Get process config from the model
    /// @param[in] processShortname process shortname
    /// @param[out] processConfig container of the found process config
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType getProcessConfig(const ShortName& processShortname, ProcessConfig& processConfig) = 0;

    /// @brief Get process shortnames from the model
    /// @param processShortnames container of the found process shortnames
    virtual StdReturnType getProcessShortnames(ShortNames& processShortnames) = 0;

    /// @brief Get startup config environment variables
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param envVars container of the found environment variables with the format "KEY=value"
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType getStartupConfigEnvVars(
        const char* processShortname,
        const char* startupConfigShortname,
        EnvVars& envVars) = 0;

    /// @brief Get startup config execution dependencies
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param deps container of the found dependencies
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType getStartupConfigExecutionDependencies(
        const char* processShortname,
        const char* startupConfigShortname,
        Dependencies& deps) = 0;

    /// @brief Get process limits info for a startup config from shortnames from the model
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname node
    /// @param limits process limits
    /// @return StdReturnType OK on success, other values on failure
    virtual StdReturnType getStartupConfigLimits(const ShortName& processShortname, const ShortName& startupConfigShortname, Limits& limits) = 0;

    /// @brief Get startup config mode dependencies
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param deps container of the found dependencies
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType getStartupConfigModeDependencies(
        const char* processShortname,
        const char* startupConfigShortname,
        FGDependencies& deps) = 0;

    /// @brief Get startup config options
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param options container of the found options
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType getStartupConfigOptions(
        const char* processShortname,
        const char* startupConfigShortname,
        Options& options) = 0;

    /// @brief Get scheduling info for a startup config from shortnames from the model
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname node
    /// @param scheduling startup config shortname node
    /// @return StdReturnType OK on success, other values on failure
    virtual StdReturnType getStartupConfigScheduling(const ShortName& processShortname, const ShortName& startupConfigShortname, Scheduling& scheduling) = 0;

    /// @brief Get termination behavior info for a startup config from shortnames from the model
    /// @param[in] processShortname process shortname
    /// @param[in] startupConfigShortname startup config shortname node
    /// @param[out] processConfigTerminationBhvr startup config termination behavior of process
    /// @return StdReturnType OK on success, other values on failure
    virtual StdReturnType getStartupConfigTerminationBehavior(const ShortName& processShortname, const ShortName& startupConfigShortname, ProcessConfig& processConfigTerminationBhvr) = 0;

    /// @brief Get startup config shortnames from the model
    /// @param[in] processShortname process shortname
    /// @param[out] startupConfigShortnames container of the found startup config shortnames
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType getStartupConfigShortnamesOfProcess(
        const ShortName& processShortname, ShortNames& startupConfigShortnames) = 0;

    /// @brief Get information on process timeouts
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param timeouts timeout information
    /// @return StdReturnType OK on success, other values on failuren
    virtual StdReturnType getStartupConfigTimeouts(const ShortName& processShortname, const ShortName& startupConfigShortname, Timeout& timeouts) = 0;

    /// @brief Get the number of restart attempts for a process
    /// @param processShortname process shortname
    /// @param numberOfRestartAttempts number of restart attempts
    /// @return StdReturnType OK on success, other values on failure
    virtual StdReturnType getNumberOfRestartAttempts(const ShortName& processShortname, uint32_t& numberOfRestartAttempts) = 0;

    /// @brief Get information on process executionError
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param executionError Exec error for the process defined by processShortname
    /// @return StdReturnType OK on success, other values on failuren
    virtual StdReturnType getStartupConfigExecutionError(const ShortName& processShortname, const ShortName& startupConfigShortname, uint32_t& executionError) = 0;

    /// @brief Check if config loader driver is operational
    /// @retval  true Driver is operational
    /// @retval  false Driver is not operational
    virtual bool isOperational() = 0;

    /// @brief Parses single arguments out of a single argument string that
    /// contains multiple arguments
    /// @param input input string
    /// @param output output strings
    virtual StdReturnType parseAndSplitArguments(const char* input, Options& output) = 0;

    /// @brief Get the ar path of a process
    /// @param processShortname process shortname
    /// @param processArPath the retrieved ar path
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Path retrieval error
    virtual StdReturnType getProcessArPath(const ShortName& processShortname, ShortName& processArPath) = 0;

};

typedef utils::vector<utils::Dependency<IConfigLoaderDriver::ShortName>, utils::MAX_PROCESS_DEPENDENCY> DependenciesWithShortName;
typedef utils::vector<utils::Dependency<IConfigLoaderDriver::ShortName>, utils::MAX_PROCESS_RESOLVER> ResolversWithShortName;

} /* namespace cfgldr */
} /* namespace exm */
#endif
