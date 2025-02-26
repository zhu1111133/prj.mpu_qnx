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
/// @file      ConfigLoader.cpp
/// @brief     Definition of ConfigLoader
/// @copyright Robert Bosch GmbH  2018
/// @author    Christopher Serr

#ifndef CONFIGLOADER_HPP_INCLUDED
#define CONFIGLOADER_HPP_INCLUDED

#include "cfgldr/IConfigLoaderDriver.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "cfgldr/IFunctionDependencies.hpp"
#include "ProcessDataBaseProvider.hpp"

namespace exm
{
namespace cfgldr
{
/// @brief Class to configure a Manifest Front End.
///
/// This class can be used to configure a Manifest Front End provided by
/// communicating with an EcuCfg plugin over a channel. The ConfigLoader sends
/// queries for all the elements to be configured and receives the configuration
/// which the Manifest Front End is then configured with.

class ConfigLoader
{
public:
    /// @brief Constructor
    /// @param mfe The Manifest Front End to configure.
    ConfigLoader(cfgldr::IFunctionDependencies& mfe_, cfgldr::IConfigLoaderDriver& cfgDrv, pdbp::IProcessDataBaseProvider& provider_);

    /// @brief Destructor
    ~ConfigLoader();

    /// @brief No copy constructor needed.
    ConfigLoader(const ConfigLoader&) = delete;

    /// @brief No copy assignment operator needed.
    ConfigLoader& operator=(const ConfigLoader&) = delete;

    // rule of five
    ConfigLoader(ConfigLoader&&) = delete;
    ConfigLoader& operator=(ConfigLoader&&) = delete;

    /// @brief Starts configuring the Manifest Front End.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType Configure();

private:
    /// @brief Configure all the function groups.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureFuncGroups();

    /// @brief Configure a specific function group.
    ///
    /// @traceid{SWS_EM_01000}@tracestatus{implemented}
    /// @uptrace{RS_EM_00100}
    /// @traceid{SWS_EM_01032}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @traceid{SWS_EM_01107}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @param fgName The name of the function group to configure.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureFuncGroup(const IConfigLoaderDriver::ShortName& fgName);

    /// @brief Configure a specific function group state of a function group.
    /// @param funcGroupId The id of the function group that the function group state is in.
    /// @param fgStateName The name of the function group state to configure.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureFuncGroupState(FuncGroupId funcGroupId, const IConfigLoaderDriver::ShortName& fgStateName);

    /// @brief Configure all the processes.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureProcesses();

    /// @brief Creates a process without fully configuring it yet.
    /// @note This is done so all the processes can depend on each other when
    /// they get configured later.
    /// @param[in] pName The name of the process to create.
    /// @param[out] needsToBeConfigured Whether the process even needs to be
    /// configured. A process that was already created does not need to be
    /// configured again.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType CreateProcess(const IConfigLoaderDriver::ShortName& pName, bool& needsToBeConfigured);

    /// @brief Configures the generic part of an already created process.
    /// @param instance Pointer to process instance.
    /// @param pConfig Reference to process config.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    static StdReturnType ConfigureProcess(ldr::InstanceIf& instance, ProcessConfig& pConfig);

    /// @brief Configures the process functionClusterAffiliation of an already created process.
    // @traceid{SWS_EM_02297}@tracestatus{implemented}
    /// @param instance The process to configure the role of.
    /// @param pConfig Reference to process config.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    static StdReturnType ConfigureProcessFCAffiliation(ldr::InstanceIf& instance, const ProcessConfig& pConfig);

    /// @brief Configures the startup of an already created process.

    /// @traceid{SWS_EM_01033}@tracestatus{implemented}
    /// @uptrace{RS_EM_00009, RS_EM_00101}
    /// @param pName The name of the process to configure.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureProcessStartup(const IConfigLoaderDriver::ShortName& pName);

    /// @brief Configures the startup of a process.
    /// @param instance The process to configure the startup of.
    /// @param pName The name of the process.
    /// @param sName The name of the startup configuration.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureProcessStartup(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName);

    /// @brief Configures the environment variables of a process.
    /// @param instance The process to configure the environment variables of.
    /// @param pName The name of the process.
    /// @param sName The name of the startup configuration.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureProcessEnvVars(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName);

    /// @brief Configures the command line arguments of a process.
    /// @param instance The process to configure the command line arguments of.
    /// @param pName The name of the process.
    /// @param sName The name of the startup configuration.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureProcessArguments(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName);

    /// @brief Configures the dependencies of a process.
    /// @param instance The process to configure the dependencies of.
    /// @param pName The name of the process.
    /// @param sName The name of the startup configuration.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureProcessDependencies(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName);

    /// @brief Configures the function group states of a process.
    /// @param instance The process to configure the function group states of.
    /// @param pName The name of the process.
    /// @param sName The name of the startup configuration.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureProcessStates(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName);

    /// @brief Configures the scheduling of a process.
    /// @param instance The process to configure the scheduling of.
    /// @param pName The name of the process.
    /// @param sName The name of the startup configuration.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureProcessScheduling(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName);

    /// @brief Configures the process limits.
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
    /// @param instance The process to configure the limits of.
    /// @param pName The name of the process.
    /// @param sName The name of the startup configuration.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureProcessLimits(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName);

    /// @brief Configures the process timeouts.
    /// @param instance The process to configure the timeouts of.
    /// @param pName The name of the process.
    /// @param sName The name of the startup configuration.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureProcessTimeouts(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName);

    /// @brief Checks to see if state name is in the configuration
    /// @param funcGroupStateName The function group state
    /// @param funcGroup The function group
    /// @param found Variable changed if state is found or not
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType IsStateNameInConfigurationFuncGroup(IConfigLoaderDriver::ShortName& funcGroupStateName, IConfigLoaderDriver::ShortName& funcGroup, bool* found);

    /// @brief Removed function group states that are no longer in the configuration files
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType RemoveSurplusStates();

    /// @brief Configures the process execution error.
    /// @param instance The process to configure the timeouts of.
    /// @param pName The name of the process.
    /// @param sName The name of the startup configuration.
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ConfigureProcessExecutionError(ldr::InstanceIf& instance, const IConfigLoaderDriver::ShortName& pName, const IConfigLoaderDriver::ShortName& sName);

    IFunctionDependencies& loader;
    cfgldr::IConfigLoaderDriver& cfgDriver;
    pdbp::IProcessDataBaseProvider& provider;

}; /* class ConfigLoader*/
} /* namespace cfgldr */
} /* namespace exm */
#endif
