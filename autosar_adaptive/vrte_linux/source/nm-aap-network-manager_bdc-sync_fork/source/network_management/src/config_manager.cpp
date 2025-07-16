//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <config_manager.h>
#include <config_reader.h>

namespace nm
{
/* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Constructor is constexpr specified.", false) */
CConfigManager s_configManager{};
CConfigReader configReader{}; ///< The object used to access CConfigReader's functions.

bool CConfigManager::loadConfigFile(const ara::core::String& f_filePath)
{
    bool isLoaded = true;

    if (configReader.loadConfig(f_filePath,
                                m_machineDesignObject,
                                m_nmInstantiationObject,
                                m_udpNmClusterObject,
                                m_systemObject,
                                m_pncMappingObject)
        != EErrorCode::ok)
    {
        isLoaded = false;
    }

    return isLoaded;
}

CMachineDesignConfig CConfigManager::getMachineDesiginConfig() const
{
    return m_machineDesignObject;
}

ara::core::Vector<CNmInstantiationConfig> CConfigManager::getNmInstantiation() const
{
    return m_nmInstantiationObject;
}

ara::core::Vector<CUdpNmClusterConfig> CConfigManager::getUdpNmCluster() const
{
    return m_udpNmClusterObject;
}

CSystemConfig CConfigManager::getSystemConfig() const
{
    return m_systemObject;
}

ara::core::Vector<CPncMappingConfig> CConfigManager::getPncMapping() const
{
    return m_pncMappingObject;
}

} // namespace nm