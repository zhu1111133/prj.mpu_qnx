//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      IConfigLoaderDriver.hpp
/// @brief     Interface for config loader driver
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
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

/// @brief Macro for determining the maximum of two unsigned integers
constexpr uint32_t MAX(const uint32_t a, const uint32_t b)
{
    return (a > b) ? a : b;
}

/// @brief Scheduling info. We assume that a negative value means "unconfigured".
struct Scheduling
{
    bool isSetPrio = false;   ///< Flag that determines whether the priority is set
    Integer prio = -1;        ///< Priority
    bool isSetPolicy = false; ///< Flag that determines whether the schduling policy is set
    Integer policy = -1;      ///< Schduling policy
};

/// @brief Timeout info.
struct Timeout
{
    uint32_t enterTimeoutMs = 0; ///< enter timeout ms
    uint32_t exitTimeoutMs = 0;  ///< exit timeout ms
};

/// @brief ExecutionManagement process configuration
struct EmProcessConfig
{
    bool gracefulTermination = false;
    uint32_t maxPollingTime = utils::DEFAULT_POLLING_TIME;
};

/// @brief Interface class for config loader driver
class IConfigLoaderDriver
{
public:
    /// @brief default destructor
    virtual ~IConfigLoaderDriver() = default;

    // rule of five
    IConfigLoaderDriver() = default;
    IConfigLoaderDriver(const IConfigLoaderDriver&) = delete;
    IConfigLoaderDriver(IConfigLoaderDriver&&) = delete;
    IConfigLoaderDriver& operator=(const IConfigLoaderDriver&) = delete;
    IConfigLoaderDriver& operator=(IConfigLoaderDriver&&) = delete;

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
    static constexpr uint32_t SHORTNAME_MAX_SIZE =
            MAX(ldr::INSTANCE_NAME_SIZE, utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME); ///< Maximum size of short name
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
    static constexpr uint32_t ARPATH_MAX_SIZE = 1024U; ///< Maximum size of ar path

    // clang-format off
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
    static constexpr uint32_t SHORTNAME_LIST_MAX_SIZE = MAX(MAX(utils::PROCESS_MAX, utils::MAX_FUNC_GROUP_STATE_PER_FG), utils::MAX_FUNC_GROUP); ///< Maximum length of short name list
    // clang-format on
    using ShortName = utils::String<SHORTNAME_MAX_SIZE>;                  ///< short name
    using ShortNames = utils::vector<ShortName, SHORTNAME_LIST_MAX_SIZE>; ///< short names list

    using EnvVar = utils::String<ldr::ARG_ENV_SIZE>;                 ///< environmental variable
    using EnvVars = utils::vector<EnvVar, utils::MAX_ENV_VARIABLES>; ///< environmental variables list

    using Option = utils::String<ldr::ARG_ENV_SIZE>;             ///< argument
    using Options = utils::vector<Option, utils::MAX_ARGUMENTS + 1U>; ///< arguments list

    using AutosarArPath = utils::String<ARPATH_MAX_SIZE>;                      ///< ar path
    using FGsArPathList = utils::vector<AutosarArPath, utils::MAX_FUNC_GROUP>; ///< ar path list
    using FGSsArPathList= utils::vector<AutosarArPath, utils::MAX_FUNC_GROUP_STATE_PER_FG>; ///< ar path list

    /* RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "wi 45913 - The coding rule mentions a constructor of a class,
     * not mentioning struct.", false); */
    /// @brief Function Group dependency structure
    struct FGDependency
    {
        AutosarArPath functionGroup;      ///< Function Group name
        AutosarArPath functionGroupState; ///< Function Group State name
    };

    using FGDependencies = utils::vector<FGDependency, utils::MAX_PROCESS_DEPENDENCY>;

    /* RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "wi 45913 - The coding rule mentions a constructor of a class,
     * not mentioning struct.", false); */
    /// @brief Startup configuration structure
    struct PStartupConfiguration
    {
        ShortName configurationName;
        utils::vector<FuncGroupStateId, utils::MAX_FUNC_GROUP_STATE_PER_FG> statesId;
    };

    using PStartupConfigurations = utils::vector<PStartupConfiguration, utils::MAX_STARTUPCONFIGURATIONS_PER_PROCESS>; ///< list of PStartupConfiguration objects

    /* RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "wi 45913 - The coding rule mentions a constructor of a class,
     * not mentioning struct.", false); */
    /// @brief Dependancy structure
    struct Dependency
    {
        ShortName Process;          ///< process short name
        ldr::Dependency::Type type; ///< dependancy type
    };

    using Dependencies = utils::vector<IConfigLoaderDriver::Dependency, utils::MAX_PROCESS_DEPENDENCY>; ///< list of Dependency objects

    /// @brief Process limits info. We assume that a negative value means "unconfigured".
    struct Limits
    {
        Longint memory = -1; ///< memory limit
        Longint heap = -1;   ///< heap limit
        Longint stack = -1;  ///< stack limit
        Longint cpu = -1;    ///< cpu limit
    };

    /// @brief Load the configuration
    /// @return StdReturnType
    virtual void LoadConfiguration() = 0;

    /// @brief Unload the configuration
    /// @return StdReturnType
    virtual void UnLoadConfiguration() = 0;

    /// @brief Get mode declarations of a mode group from the model
    /// @param[in] modeGroupArPath mode group
    /// @param[out] container container of the found mode declarations
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType getModeDeclarationsOfModeGroup(const AutosarArPath& modeGroupArPath, FGSsArPathList& container) = 0;

    /// @brief Get the ar path of a mode declaration from the model
    /// @param modeGroupShortname mode group
    /// @param modeDeclarationsArPath retrieved ar path
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Path retrieval error
    virtual StdReturnType getModeDeclarationArPath(
            const AutosarArPath& modeGroupArPath, const AutosarArPath& modeGroupDeclarationArPath, AutosarArPath& modeDeclarationsArPath) = 0;

    /// @brief Get AUTOSAR paths from mode group from the model
    /// @param modeGroupARPaths container in which the AR paths are stored
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  GENERAL_ERROR
    virtual StdReturnType getModeGroupARPaths(FGsArPathList& modeGroupARPaths) = 0;

    /// @brief Get process config from the model
    /// @param[in] processShortname process shortname
    /// @param[out] processConfig container of the found process config
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType getProcessConfig(const ShortName& processShortname, ProcessConfig& processConfig) = 0;

    /// @brief Get the Execution Management Daemon Configuration from the model
    /// @param emProcessConfig reference to the Execution Management Daemon Configuration
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  NOT_APPLICABLE Node not found
    virtual StdReturnType getEmProcessConfig(EmProcessConfig& emProcessConfig) = 0;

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
    virtual StdReturnType getStartupConfigEnvVars(const char* processShortname, const char* startupConfigShortname, EnvVars& envVars) = 0;

    /// @brief Get startup config execution dependencies
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param deps container of the found dependencies
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType
    getStartupConfigExecutionDependencies(const char* processShortname, const char* startupConfigShortname, Dependencies& deps) = 0;

    /// @brief Get process limits info for a startup config from shortnames from the model
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname node
    /// @param limits process limits
    /// @return StdReturnType OK on success, other values on failure
    virtual StdReturnType
    getStartupConfigLimits(const ShortName& processShortname, const ShortName& startupConfigShortname, Limits& limits) = 0;

    /// @brief Get startup config mode dependencies
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param deps container of the found dependencies
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType
    getStartupConfigModeDependencies(const char* processShortname, const char* startupConfigShortname, FGDependencies& deps) = 0;

    /// @brief Get startup config options
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param options container of the found options
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType getStartupConfigOptions(const char* processShortname, const char* startupConfigShortname, Options& options) = 0;

    /// @brief Get scheduling info for a startup config from shortnames from the model
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname node
    /// @param scheduling startup config shortname node
    /// @return StdReturnType OK on success, other values on failure
    virtual StdReturnType
    getStartupConfigScheduling(const ShortName& processShortname, const ShortName& startupConfigShortname, Scheduling& scheduling) = 0;

    /// @brief Get termination behavior info for a startup config from shortnames from the model
    /// @param[in] processShortname process shortname
    /// @param[in] startupConfigShortname startup config shortname node
    /// @param[out] processConfig startup config termination behavior of process
    /// @return StdReturnType OK on success, other values on failure
    virtual StdReturnType getStartupConfigTerminationBehavior(
            const ShortName& processShortname, const ShortName& startupConfigShortname, ProcessConfig& processConfig) = 0;

    /// @brief Get startup config shortnames from the model
    /// @param[in] processShortname process shortname
    /// @param[out] startupConfigShortnames container of the found startup config shortnames
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    virtual StdReturnType getStartupConfigShortnamesOfProcess(const ShortName& processShortname, ShortNames& startupConfigShortnames) = 0;

    /// @brief Get information on process timeouts
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param timeouts timeout information
    /// @return StdReturnType OK on success, other values on failuren
    virtual StdReturnType
    getStartupConfigTimeouts(const ShortName& processShortname, const ShortName& startupConfigShortname, Timeout& timeouts) = 0;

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
    virtual StdReturnType getStartupConfigExecutionError(
            const ShortName& processShortname, const ShortName& startupConfigShortname, uint32_t& executionError) = 0;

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
    virtual StdReturnType getProcessArPath(const ShortName& processShortname, AutosarArPath& processArPath) = 0;
};

using DependenciesWithShortName =
        utils::vector<utils::Dependency<IConfigLoaderDriver::ShortName>, utils::MAX_PROCESS_DEPENDENCY>; ///< list dependencies with short
                                                                                                         ///< names
using ResolversWithShortName =
        utils::vector<utils::Dependency<IConfigLoaderDriver::ShortName>, utils::MAX_PROCESS_RESOLVER>; ///< list of resolvers with short
                                                                                                       ///< names

} /* namespace cfgldr */
} /* namespace exm */
#endif
