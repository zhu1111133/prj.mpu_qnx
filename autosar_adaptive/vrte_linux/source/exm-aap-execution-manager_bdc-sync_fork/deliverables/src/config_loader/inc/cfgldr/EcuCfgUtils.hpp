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
/// @file      EcuCfgUtils.hpp
/// @brief     Definition of ecucfg utils class
/// @copyright Robert Bosch GmbH  2018
/// @author    Arnaud Riess

#ifndef CFGLDR_ECUCFGUTILS_HPP_INCLUDED
#define CFGLDR_ECUCFGUTILS_HPP_INCLUDED

#include "bosch/vrte/ecucfg/EcuCfgClientInclude.h"
#include "bosch/vrte/ecucfg/EcuCfgClientIncludePlus.h"

#include "cfgldr/IConfigLoaderDriver.hpp"
#include "cfgldr/ProcessConfig.hpp"

#include "ldr/LoaderDependency.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/String.hpp"
#include "utils/vector.hpp"

namespace exm
{
namespace cfgldr
{

class EcuCfgUtils : public IConfigLoaderDriver
{
public:
    static constexpr uint32_t ATTR_INT_LIST_MAX_LENGTH = utils::MAX_SUPPLEMENTARY_GROUPS;

    /// @brief Load the configuration
    /// @return StdReturnType
    virtual void LoadConfiguration() override;

    /// @brief Unload the configuration
    /// @return StdReturnType
    virtual void UnLoadConfiguration() override;

    EcuCfgUtils();

    /// @brief prevent copy construction
    /// @private
    EcuCfgUtils(const EcuCfgUtils& other) = delete;

    /// @brief prevent copy assignment
    EcuCfgUtils& operator=(const EcuCfgUtils& other) = delete;

    ~EcuCfgUtils() override;

    /// @brief Get mode declarations of a mode group from the model
    /// @param modeGroupShortname mode group
    /// @param modeDeclarations container of the found mode declarations
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    StdReturnType getModeDeclarationsOfModeGroup(
        const ShortName& modeGroupShortname, ShortNames& modeDeclarations) override;

    /// @brief Get the ar path of a mode group from the model
    /// @param modeGroupShortname mode group
    /// @param modeGroupDeclarationShortname dode group declaration
    /// @param modeDeclarationsArPath retrieved ar path
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Path retrieval error
    StdReturnType getModeDeclarationArPath(const ShortName& modeGroupShortname, const ShortName& modeGroupDeclarationShortname, ShortName& modeDeclarationsArPath) override;

    /// @brief Get shortnames from mode group from the model
    /// @param modeGroupShortnames container in which the shortnames are stored
    StdReturnType getModeGroupShortnames(ShortNames& modeGroupShortnames) override;

    /// @brief Get process config from the model
    /// @param processShortname process shortname
    /// @param processConfig container of the found process config
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    StdReturnType getProcessConfig(const ShortName& processShortname, ProcessConfig& processConfig) override;

    /// @brief Get process shortnames from the model
    /// @param processShortnames container of the found process shortnames
    StdReturnType getProcessShortnames(ShortNames& processShortnames) override;

    /// @brief Get startup config environment variables
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param envVars container of the found environment variables with the format "KEY=value"
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    StdReturnType getStartupConfigEnvVars(
        const char* const processShortname,
        const char* const startupConfigShortname,
        EnvVars& envVars) override;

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

    /// @brief Get startup config execution dependencies
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param deps container of the found dependencies
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    StdReturnType getStartupConfigExecutionDependencies(
        const char* const processShortname,
        const char* const startupConfigShortname,
        Dependencies& deps) override;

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
    StdReturnType getStartupConfigLimits(const ShortName& processShortname, const ShortName& startupConfigShortname, Limits& limits) override;

    /// @brief Get startup config mode dependencies
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param deps container of the found dependencies
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    StdReturnType getStartupConfigModeDependencies(
        const char* const processShortname,
        const char* const startupConfigShortname,
        FGDependencies& deps) override;

    /// @brief Get startup config options
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param options container of the found options
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    StdReturnType getStartupConfigOptions(
        const char* const processShortname,
        const char* const startupConfigShortname,
        Options& options) override;

    /// @brief Get scheduling info for a startup config from shortnames from the model
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param scheduling scheduling information
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType getStartupConfigScheduling(const ShortName& processShortname, const ShortName& startupConfigShortname, Scheduling& scheduling) override;

    // @brief Get termination behavior info for a startup config from shortnames from the model
    // @traceid{SWS_EM_01314}@tracestatus{implemented}
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param processConfigTerminationBhvr termianation behavior information
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType getStartupConfigTerminationBehavior(const ShortName& processShortname, const ShortName& startupConfigShortname, ProcessConfig& processConfigTerminationBhvr) override;

    /// @brief Get startup config shortnames from the model
    /// @param processShortname process shortname
    /// @param startupConfigShortnames container of the found startup config shortnames
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Node not found
    StdReturnType getStartupConfigShortnamesOfProcess(
        const ShortName& processShortname, ShortNames& startupConfigShortnames) override;

    /// @brief Get information on process execution error
    // @traceid{SWS_EM_02543}@tracestatus{implemented}
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param executionError executionError for the process defined by processShortname
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType getStartupConfigExecutionError(const ShortName& processShortname, const ShortName& startupConfigShortname, uint32_t& executionError) override;

    /// @brief Get information on process timeouts
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname
    /// @param timeouts timeout information
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType getStartupConfigTimeouts(const ShortName& processShortname, const ShortName& startupConfigShortname, Timeout& timeouts) override;

    /// @brief Get the number of restart attempts for a process
    /// @param processShortname process shortname
    /// @param numberOfRestartAttempts number of restart attempts 
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType getNumberOfRestartAttempts(const ShortName& processShortname, uint32_t& numberOfRestartAttempts) override;
    
    /// @brief Check if config loader driver is operational
    /// @retval  true Driver is operational
    /// @retval  false Driver is not operational
    bool isOperational() override;

    /// @brief Parses single arguments out of a single argument string that
    /// contains multiple arguments
    /// @param input input string
    /// @param output output strings
    StdReturnType parseAndSplitArguments(const char* input, Options& output) override;

    /// @brief Get the ar path of a process
    /// @param processShortname process shortname
    /// @param processArPath the retrieved ar path
    /// @return StdReturnType
    /// @retval  OK OK
    /// @retval  INVALID_STATE Path retrieval error
    virtual StdReturnType getProcessArPath(const ShortName& processShortname, ShortName& processArPath) override;

private:
    /// @brief Private initialization routine, called by the constructor
    void init();

    /// @brief Asserts the class's state
    /// @return StdReturnType OK on success, other values on failure
    StdReturnType assertion();

    /// @brief Get modegroup from shortname from the model
    /// @param shortname shortname
    /// @return  const ecucfg::IDataNode*
    /// @retval  nullptr Some error occured
    virtual const bosch::vrte::ecucfg::IDataNode* getModeGroupNodeFromShortname(const ShortName& shortname);

    /// @brief  Gets information on process execution client
    /// @param  processNode pointer to IDataNode holding process information
    /// @param  processConfig reference to ProcessConfig
    virtual StdReturnType getProcessConfigExecClientInfo(const bosch::vrte::ecucfg::IDataNode& processNode, ProcessConfig& processConfig);

    /// @brief  Gets information on process execution
    /// @param  processNode pointer to IDataNode holding process information
    /// @param  processConfig reference to ProcessConfig
    virtual StdReturnType getProcessConfigExecInfo(const bosch::vrte::ecucfg::IDataNode& processNode, ProcessConfig& processConfig);

    /// @brief  Gets information on process security
    /// @param  processNode pointer to IDataNode holding process information
    /// @param  processConfig reference to ProcessConfig
    virtual StdReturnType getProcessConfigSecurity(const bosch::vrte::ecucfg::IDataNode& processNode, ProcessConfig& processConfig);

    /// @brief  Gets information on process security groups
    /// @param  processNode pointer to IDataNode holding process information
    /// @param  processConfig reference to ProcessConfig
    virtual StdReturnType getProcessConfigSecurityGroups(const bosch::vrte::ecucfg::IDataNode& processNode, ProcessConfig& processConfig);

    /// @brief Get process from shortname from the model
    /// @param shortname shortname
    /// @return  const ecucfg::IDataNode*
    /// @retval  nullptr Some error occured
    virtual StdReturnType getProcessNodeFromShortname(const ShortName& shortname, const bosch::vrte::ecucfg::IDataNode*& processNode);

    /// @brief Get startup config node from shortnames from the model
    /// @param processShortname process shortname
    /// @param startupConfigShortname startup config shortname node
    /// @return const ecucfg::IDataNode*
    /// @retval  nullptr Some error occured
    virtual StdReturnType getStartupConfigNodeFromShortnames(const ShortName& processShortname, 
        const ShortName& startupConfigShortname, const bosch::vrte::ecucfg::IDataNode*& startupConfig);

    /// @brief  Gets the startup config node from C-style strings, wrapper for redundant code
    /// @param  processShortName the name of the process
    /// @param  startupConfigShortname the name of the startup config
    StdReturnType getStartupConfigNodeFromStrings(const char* const processShortname, const char* const startupConfigShortname, const bosch::vrte::ecucfg::IDataNode*& startupConfig);

    /// @brief Parses a string containing a list of integer values
    /// @param str input string
    /// @param separator Separator
    /// @param vInt Reference to vector of integer
    StdReturnType StringToInts(const char* str, const char separator, utils::vector<Integer, ATTR_INT_LIST_MAX_LENGTH>& vInt);

    /// @brief Parses a string containing a list of integer values. Additional method in order to match the needed signature in Linux
    /// @param str input string
    /// @param separator Separator
    /// @param vInt Reference to vector of integer
    StdReturnType StringToInts(const char* str, const char separator, utils::vector<unsigned int, ATTR_INT_LIST_MAX_LENGTH>& vInt);

    /// @brief  Tries to push a IDataNodeAttribute content to a given ShortName container
    /// @param  nodeAttr pointer to IDataNodeAttribute
    /// @param  ShortNames reference to ShortName container
    StdReturnType TryPushShortNameAttr(const bosch::vrte::ecucfg::IDataNodeAttribute* nodeAttr, ShortNames& shortnames);

    /// @brief  Tries to push a IDataNodeAttribute content to a given EnvVar container
    /// @traceid{SWS_EM_02249} @tracestatus{implemented}
    /// @param  nodeAttrKey pointer to IDataNodeAttribute holding key
    /// @param  nodeAttrVal pointer to IDataNodeAttribute holding value
    /// @param  envVars reference to EnvVars container
    StdReturnType TryPushEnvVarAttr(const bosch::vrte::ecucfg::IDataNodeAttribute* nodeAttrKey, const bosch::vrte::ecucfg::IDataNodeAttribute* nodeAttrVal, EnvVars& envVars);

    /// @brief  Tries to push a IDataNode content to a given FGDependency container
    /// @param  modeGroup pointer to IDataNode holding FunctionGroup information
    /// @param  modeDeclaration pointer to IDataNode holding FunctionGroupState information
    /// @param  fgDeps reference to FGDependencies container
    StdReturnType TryPushFgDepNode(const bosch::vrte::ecucfg::IDataNode* modeGroup, const bosch::vrte::ecucfg::IDataNode* modeDeclaration, FGDependencies& fgDeps);

    /// @brief  Tries to push a IDataNodeAttribute content to a given Dependency container
    /// @param  depNode pointer to IDataNode holding dependency information
    /// @param  execDeps reference to Dependencies container
    StdReturnType TryPushExecDepAttr(const bosch::vrte::ecucfg::IDataNode* depNode, Dependencies& execDeps);

    /// @brief  Compares given ShortName and attribute value
    /// @param  shortname Reference to ShortName
    /// @param  attr pointer to IDataNodeAttribute holding name information
    /// @retval  true ShortName and attribute value are equal
    /// @retval  false ShortName and attribute value are not equal OR attribute value is invalid
    bool ShortNameEqualsAttrValue(const ShortName& shortname, const bosch::vrte::ecucfg::IDataNodeAttribute* const attr);

    /// @brief  Get the second part "b" of an enum string "a/b" and write it back to the given string
    /// @param  enumString The "a/b" format string of an enum
    /// @retval OK if "b" was extracted successfully, not OK otherwise
    static StdReturnType GetEnumSubString(ShortName& enumString);

    bosch::vrte::ecucfg::IDataNodeModelProxyFactory* modelFactory;
    bosch::vrte::ecucfg::IDataNodeModel* dataModel;
    const bosch::vrte::ecucfg::IDataNode* rootNode;
    EnvVars globalEnvironment;
};

} /* namespace cfgldr */
} /* namespace exm */
#endif
