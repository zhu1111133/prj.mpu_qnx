//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef CONFIG_MANAGER_H_INCLUDED
#define CONFIG_MANAGER_H_INCLUDED

#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>

namespace nm
{
//=================================================================================================
/// CConfigManager class for getting config parameter values
///
/// CConfigManager attempts to load the .json config with the help of CConfigReader class. If the
/// config file is valid, CConfigManager starts the load_* functions of CConfigReader.
/// Getter functions are provided for each config parameter and are accessed in CNmMachineCfg class.
//-------------------------------------------------------------------------------------------------
class CConfigManager
{
public:
    constexpr CConfigManager() = default;
    ~CConfigManager()          = default;

    // rule of five
    CConfigManager(const CConfigManager&)            = delete;
    CConfigManager(CConfigManager&&)                 = delete;
    CConfigManager& operator=(const CConfigManager&) = delete;
    CConfigManager& operator=(CConfigManager&&)      = delete;

    //=============================================================================================
    /// Calls CConfigReader::loadConfigFile()
    ///
    /// \param[in] f_filePath Config file path.
    /// \return True if the config file is loaded, otherwise False.
    //---------------------------------------------------------------------------------------------
    bool loadConfigFile(const ara::core::String& f_filePath);

    //=============================================================================================
    /// Returns the value of CMachineDesignConfig
    ///
    /// \return CMachineDesignConfig struct
    ///
    /// This function returns the CMachineDesignConfig struct of m_machineDesignObject after the
    /// config file is successfully loaded.
    //---------------------------------------------------------------------------------------------
    CMachineDesignConfig getMachineDesiginConfig() const;

    //=============================================================================================
    /// Returns the value of CNmInstantiationConfig
    ///
    /// \return CNmInstantiationConfig struct vector
    ///
    /// This function returns the CNmInstantiationConfig struct vector of m_nmInstantiationObject after the
    /// config file is successfully loaded.
    //---------------------------------------------------------------------------------------------
    ara::core::Vector<CNmInstantiationConfig> getNmInstantiation() const;

    //=============================================================================================
    /// Returns the value of CUdpNmClusterConfig
    ///
    /// \return CUdpNmClusterConfig struct vector
    ///
    /// This function returns the CUdpNmClusterConfig struct vector of m_udpNmClusterObject after the
    /// config file is successfully loaded.
    //---------------------------------------------------------------------------------------------
    ara::core::Vector<CUdpNmClusterConfig> getUdpNmCluster() const;

    //=============================================================================================
    /// Returns the value of CSystemConfig
    ///
    /// \return CSystemConfig struct
    ///
    /// This function returns the CSystemConfig struct of m_systemObject after the
    /// config file is successfully loaded.
    //---------------------------------------------------------------------------------------------
    CSystemConfig getSystemConfig() const;

    //=============================================================================================
    /// Returns the value of CPncMappingConfig
    ///
    /// \return CPncMappingConfig struct vector
    ///
    /// This function returns the CPncMappingConfig struct vector of m_pncMappingObject after the
    /// config file is successfully loaded.
    //---------------------------------------------------------------------------------------------
    ara::core::Vector<CPncMappingConfig> getPncMapping() const;

private:
    /// A CMachineDesignConfig struct containing the config parameters of MachineDesign.
    struct CMachineDesignConfig m_machineDesignObject
    {
    };
    /// A CNmInstantiationConfig struct vector containing the config parameters of NmInstantiation.
    ara::core::Vector<CNmInstantiationConfig> m_nmInstantiationObject{};
    /// A CUdpNmClusterConfig struct vector containing the config parameters of UdpNmCluster.
    ara::core::Vector<CUdpNmClusterConfig> m_udpNmClusterObject{};
    /// A CSystemConfig struct containing the config parameters of System.
    struct CSystemConfig m_systemObject
    {
    };
    /// A CPncMappingConfig struct vector containing the config parameters of PncMapping.
    ara::core::Vector<CPncMappingConfig> m_pncMappingObject{};
};

extern CConfigManager s_configManager;
} // namespace nm
#endif