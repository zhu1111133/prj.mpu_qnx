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
/// @file      FlatCfgUtils.hpp
/// @brief     Definition of the FlatCfg utils class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis
//====================================================================================

#ifndef CFGLDR_FLATCFGUTILS_HPP_INCLUDED
#define CFGLDR_FLATCFGUTILS_HPP_INCLUDED

#include "cfgldr/IConfigLoaderDriver.hpp"
#include "cfgldr/IFlatBufferParser.hpp"
#include "utils/StdReturnType.hpp"

#include <string>

namespace exm
{
namespace cfgldr
{

class FlatCfgUtils : public IConfigLoaderDriver
{
public:
    /// @brief Constructor
    FlatCfgUtils();

    /// @brief prevent copy construction
    FlatCfgUtils(const FlatCfgUtils& other) = delete;

    /// @brief prevent copy assignment
    FlatCfgUtils& operator=(const FlatCfgUtils& other) = delete;

    /// @brief Destructor
    ~FlatCfgUtils() override;

    // rule of five
    FlatCfgUtils(FlatCfgUtils&& other) = delete;
    FlatCfgUtils& operator=(FlatCfgUtils&& other) = delete;

    /// @brief Load the configuration
    void LoadConfiguration() override;

    /// @brief Unload the configuration
    void UnLoadConfiguration() override;

    /// @brief Get AUTOSAR paths from mode group from the model
    /// @param modeGroupARPaths container in which the AR paths are stored
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  GENERAL_ERROR
    StdReturnType getModeGroupARPaths(FGsArPathList& modeGroupARPaths) override;

    /// @brief Get mode declarations of a mode group from the model
    /// @param[in] modeGroupArPath mode group
    /// @param[out] container container of the found mode declarations
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    StdReturnType getModeDeclarationsOfModeGroup(const AutosarArPath& modeGroupArPath, FGSsArPathList& container) override;

    /// @brief Get the ar path of a mode declaration from the model
    /// @param modeGroupArPath mode group
    /// @param modeGroupDeclarationArPath mode declaration
    /// @param modeDeclarationsArPath retrieved ar path
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Path retrieval error
    StdReturnType getModeDeclarationArPath(
            const AutosarArPath& modeGroupArPath,
            const AutosarArPath& modeGroupDeclarationArPath,
            AutosarArPath& modeDeclarationsArPath) override;

    /// @brief Get process shortnames from the model
    /// @param processShortnames container of the found process shortnames
    StdReturnType getProcessShortnames(ShortNames& processShortnames) override;

    /// @brief Get process config from the model
    /// @param processShortname process shortname
    /// @param processConfig container of the found process config
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    StdReturnType getProcessConfig(const ShortName& processShortname, ProcessConfig& processConfig) override;

    /// @brief Get the Execution Management Daemon Configuration from the model
    /// @param emProcessConfig reference to the Execution Management Daemon Configuration
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  NOT_APPLICABLE Node not found
    StdReturnType getEmProcessConfig(EmProcessConfig& emProcessConfig) override;

    /// @brief Get startup config environment variables
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param envVars container of the found environment variables with the format "KEY=value"
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    StdReturnType
    getStartupConfigEnvVars(const char* const processShortname, const char* const startupConfigShortname, EnvVars& envVars) override;

    /// @brief  Gets the startup config node from C-style strings, wrapper for redundant code
    /// @param  processShortName the name of the process
    /// @param  startupConfigShortname the name of the startup config
    /// @param  startupConfig startup config node
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType getStartupConfigNodeFromStrings(
            const char* const processShortname,
            const char* const startupConfigShortname,
            const EXMFlatBuffer::ProcessStartupConfig*& startupConfig);

    /// @brief Get startup config execution dependencies
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param deps container of the found dependencies
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType getStartupConfigExecutionDependencies(
            const char* const processShortname, const char* const startupConfigShortname, Dependencies& deps) override;

    /// @brief Get process limits info for a startup config from shortnames from the model
    /// @traceid{SWS_EM_02102}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02106}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02107}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02108}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02103}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname node
    /// @param limits process limits
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType
    getStartupConfigLimits(const ShortName& processShortname, const ShortName& startupConfigShortname, Limits& limits) override;

    /// @brief Get startup config mode dependencies
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param deps container of the found dependencies
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType getStartupConfigModeDependencies(
            const char* const processShortname, const char* const startupConfigShortname, FGDependencies& deps) override;

    /// @brief Get startup config options
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param options container of the found options
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    StdReturnType
    getStartupConfigOptions(const char* const processShortname, const char* const startupConfigShortname, Options& options) override;

    /// @brief Get scheduling info for a startup config from shortnames from the model
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param scheduling scheduling information
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType
    getStartupConfigScheduling(const ShortName& processShortname, const ShortName& startupConfigShortname, Scheduling& scheduling) override;

    // @brief Get termination behavior info for a startup config from shortnames from the model
    // @traceid{SWS_EM_01314}@tracestatus{implemented}
    /// @param[in] processShortname process shortname
    /// @param[in] startupConfigShortname startup config shortname
    /// @param[out] processConfig termianation behavior information
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType getStartupConfigTerminationBehavior(
            const ShortName& processShortname, const ShortName& startupConfigShortname, ProcessConfig& processConfig) override;

    /// @brief Get startup config shortnames from the model
    /// @param processShortname process shortname
    /// @param startupConfigShortnames container of the found startup config shortnames
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    StdReturnType getStartupConfigShortnamesOfProcess(const ShortName& processShortname, ShortNames& startupConfigShortnames) override;

    /// @brief Get information on process timeouts
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param timeouts timeout information
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType
    getStartupConfigTimeouts(const ShortName& processShortname, const ShortName& startupConfigShortname, Timeout& timeouts) override;

    /// @brief Get the number of restart attempts for a process
    /// @param processShortname process shortname
    /// @param numberOfRestartAttempts number of restart attempts
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType getNumberOfRestartAttempts(const ShortName& processShortname, uint32_t& numberOfRestartAttempts) override;

    /// @brief Get information on process execution error
    // @traceid{SWS_EM_02543}@tracestatus{implemented}
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param executionError executionError for the process defined by processShortname
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType getStartupConfigExecutionError(
            const ShortName& processShortname, const ShortName& startupConfigShortname, uint32_t& executionError) override;

    /// @brief Check if config loader driver is operational
    /// @retval  true Driver is operational
    /// @retval  false Driver is not operational
    bool isOperational() override;

    /// @brief Parses single arguments out of a single argument string that
    /// contains multiple arguments
    /// @param input input string
    /// @param output output strings
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_ARGUMENTS null argument
    StdReturnType parseAndSplitArguments(const char input[], Options& output) override;

    /// @brief Get the ar path of a process
    /// @param processShortname process shortname
    /// @param processArPath the retrieved ar path
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Path retrieval error
    StdReturnType getProcessArPath(const ShortName& processShortname, AutosarArPath& processArPath) override;

    EnvVars globalEnvironment{};

    /// @brief Performs cleanup actions  which needs to be done before call to dtor.
    /// @return void
    void preCleanup();

private:
    /// @brief Constructor accepting an instance of IFlatBufferParser.  Used for unit testing
    FlatCfgUtils(cfgldr::IFlatBufferParser* flatBufferParser_p);

    /// @brief Asserts the class's state
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType assertion();

    /// @brief Get the environment variables from machine manifest
    /// @traceid{SWS_EM_02247} @tracestatus{implemented}
    /// @param envVars container for the found environment variables
    /// with the format "KEY=value"
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval GENERAL_ERROR Couldn't read machine manifest.
    StdReturnType getGlobalEnvVars(EnvVars& envVars);

    /// @brief Builds the local environment by appending missing variables
    /// from the global environment.
    /// @traceid{SWS_EM_02248} @tracestatus{implemneted}
    /// @param environ The list of environment variables taken from the
    /// execution manifest.
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval GENERAL_ERROR Something went wrong while building the
    /// environment variable list.
    StdReturnType buildStartupConfigEnvVars(EnvVars& envVars);

    /// @brief  Tries to push a node attribute content to a given EnvVar container
    /// @traceid{SWS_EM_02249} @tracestatus{implemented}
    /// @param  envVarNode pointer to node holding environment variable information
    /// @param  envVars reference to EnvVars container
    /// @return StdReturnType OK on success, other values on failure
    static StdReturnType TryPushEnvVarAttr(const EXMFlatBuffer::EnvironmentVariable& envVarNode, EnvVars& envVars);

    /// @brief Gets information on process execution
    /// @param processNode pointer to node holding process information
    /// @param processConfig reference to ProcessConfig
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    /// @retval  GENERAL_ERROR Attribute not available
    static StdReturnType getProcessConfigExecInfo(const EXMFlatBuffer::Process& processNode, ProcessConfig& processConfig);

    /// @brief Gets information on process execution client
    /// @param processNode pointer to node holding process information
    /// @param processConfig reference to ProcessConfig
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  GENERAL_ERROR Unexpected reporting behavior
    StdReturnType getProcessConfigExecClientInfo(const EXMFlatBuffer::Process& processNode, ProcessConfig& processConfig);

    /// @brief  Gets information on process security
    /// @param  processNode pointer to node holding process information
    /// @param  processConfig reference to ProcessConfig
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  GENERAL_ERROR Unexpected reporting behavior
    StdReturnType getProcessConfigSecurity(const EXMFlatBuffer::Process& processNode, ProcessConfig& processConfig);

    /// @brief  Gets information on process security groups
    /// @param  processNode pointer to node holding process information
    /// @param  processConfig reference to ProcessConfig
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  GENERAL_ERROR Unexpected reporting behavior
    StdReturnType getProcessConfigSecurityGroups(const EXMFlatBuffer::Process& processNode, ProcessConfig& processConfig);

    /// @brief Get startup config node from shortnames from the model
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname node
    /// @param startupConfig startup config node
    /// @return StdReturnType
    /// @retval  StdReturnType OK on success, other values on failure
    StdReturnType getStartupConfigNodeFromShortnames(
            const ShortName& processShortName,
            const ShortName& startupConfigShortname,
            const EXMFlatBuffer::ProcessStartupConfig*& startupConfig);

    /// @brief  Tries to push a node content to a given Dependency container
    /// @param  depNode pointer to Process Execution Dependency information
    /// @param  execDeps reference to Dependencies container
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  GENERAL_ERROR Unexpected reporting behavior
    static StdReturnType TryPushExecDepAttr(const EXMFlatBuffer::ProcessExecutionDependency& depNode, Dependencies& execDeps);

    /// @brief  Tries to push a node content to a given FGDependency container
    /// @param  modeGroup pointer to Mode Group node holding FunctionGroup information
    /// @param  modeDeclaration pointer to Mode Declaration node holding FunctionGroupState information
    /// @param  fgDeps reference to FGDependencies container
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  GENERAL_ERROR Mode Group node or Mode Declaration node is null
    static StdReturnType TryPushFgDepNode(
            const EXMFlatBuffer::ModeGroup* modeGroup, const EXMFlatBuffer::ModeDeclaration* modeDeclaration, FGDependencies& fgDeps);

    /// @brief  Tries to push a string attribute content to a given ShortName container
    /// @param  startupConfigNode pointer to a process startup config node holding process startup information
    /// @param  ShortNames reference to ShortName container
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  GENERAL_ERROR Node attribute is null
    StdReturnType TryPushShortNameAttr(const EXMFlatBuffer::ProcessStartupConfig& startupConfigNode, ShortNames& shortnames);

    std::unique_ptr<cfgldr::IFlatBufferParser> m_pFlatBufferParser;
};

} // namespace cfgldr
} // namespace exm

#endif
