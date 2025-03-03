//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/ecucfg/nmconfig.cpp
/// @brief     Implementation for storing the STM-NM configuration
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#define STM_LOG_CONTEXT NMS
#include "bosch/vrte/stm/ecucfg/nmconfig.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{

CNMConfig::CNMConfig()
{
    static_cast<void>(LOG_DEBUG());
}

CNMConfig::~CNMConfig()
{
    // destructor
    static_cast<void>(LOG_DEBUG());
    clearStorage();
}

void CNMConfig::init()
{
    LOG_DEBUG() << "initializing internal mappings for STM-NM storage...";

    m_NetworkHandleToFunctionGroupStateMappings = NetworkHandleToFunctionGroupStateMap();
    m_NetworkHandleToInstanceIdMappings         = NetworkHandleToInstanceIdMap();
}

void CNMConfig::addNetworkHandleToFunctionGroupStateMapping(const std::string f_networkhandle,
                                                            const std::string f_functiongroupstate)
{
    LOG_DEBUG() << "adding new map NetworkHandle:" << f_networkhandle
                << " FunctionGroupState: " << f_functiongroupstate;

    m_NetworkHandleToFunctionGroupStateMappings.push_back(std::make_pair(f_networkhandle, f_functiongroupstate));
}

void CNMConfig::addNetworkHandleToInstanceIdMapping(const std::string f_networkhandle, uint32_t f_instanceid)
{

    LOG_DEBUG() << "adding new map NetworkHandle: " << f_networkhandle << " InstanceId: " << f_instanceid;

    static_cast<void>(m_NetworkHandleToInstanceIdMappings.insert({f_networkhandle, f_instanceid}));
}

CNMConfig::NetworkHandleToFunctionGroupStateMap& CNMConfig::getNetworkHandleToFunctionGroupStateMappings()
{
    LOG_DEBUG() << "Returning all mappings NetworkHandleToFunctionGroupState ...";
    return m_NetworkHandleToFunctionGroupStateMappings;
}

CNMConfig::NetworkHandleToInstanceIdMap& CNMConfig::getNetworkHandleToInstanceIdMappings()
{
    LOG_DEBUG() << "Returning all mappings NetworkHandleToInstanceId ...";
    return m_NetworkHandleToInstanceIdMappings;
}

std::string CNMConfig::getNetworkHandleByFunctionGroup(const std::string& f_functiongroup) const
{
    std::string nmHandler("");
    LOG_DEBUG() << "Getting NetworkHandle by given FunctionGroupState: " << f_functiongroup;

    for (auto& item : m_NetworkHandleToFunctionGroupStateMappings)
    {
        if (item.second.find(f_functiongroup) != std::string::npos)
        {
            nmHandler = item.first;
            LOG_DEBUG() << "NetworkHandle found: " << nmHandler;
            break;
        }
    }

    return nmHandler;
}

std::string CNMConfig::getFunctionGroupByNetworkHandle(const std::string& f_networkhandle) const
{
    std::string functionGroup("");
    LOG_DEBUG() << "Getting FunctionGroupState by given NetworkHandle: " << f_networkhandle;

    for (auto& item : m_NetworkHandleToFunctionGroupStateMappings)
    {
        if (item.first.find(f_networkhandle) != std::string::npos)
        {
            functionGroup = item.second;
            LOG_DEBUG() << "FunctionGroup found: " << functionGroup;
            break;
        }
    }

    return functionGroup;
}

std::string CNMConfig::getNetworkHandleByInstanceId(const std::string& f_instanceId) const
{
    LOG_DEBUG() << "Getting NetworkHandle by InstanceId: " << f_instanceId;
    std::string nmHandle("");
    for (auto& item : m_NetworkHandleToInstanceIdMappings)
    {
        uint32_t instanceID;
        if (ToUint32(f_instanceId, instanceID))
        {
            if (item.second == instanceID)
            {
                LOG_DEBUG() << "Found a network handle: " << item.first;
                nmHandle = item.first;
                break;
            }
        }
        else
        {
            LOG_ERROR() << "Could not convert " << quote(f_instanceId) << " to uint32_t";
        }
    }

    return nmHandle;
}

uint32_t CNMConfig::getInstanceIdByNetworkHandle(const std::string& f_networkhandle) const
{
    uint32_t instanceId = -1;
    LOG_DEBUG() << "Getting InstanceId by given NetworkHandle: " << f_networkhandle;
    auto it = m_NetworkHandleToInstanceIdMappings.find(f_networkhandle);
    if (it != m_NetworkHandleToInstanceIdMappings.end())
    {
        instanceId = it->second;
        LOG_DEBUG() << "InstanceId found: " << instanceId;
    }
    return instanceId;
}

std::string CNMConfig::getNetworkStatusFromFunctionGroup(const std::string& f_functiongroup,
                                                         const std::string& f_networkHandle) const
{
    std::string result("kNoCom");
    auto        it =
        std::find(m_NetworkHandleToFunctionGroupStateMappings.begin(),
                  m_NetworkHandleToFunctionGroupStateMappings.end(), std::make_pair(f_networkHandle, f_functiongroup));
    if (it != m_NetworkHandleToFunctionGroupStateMappings.end())
    {
        result = "kFullCom";
    }
    return result;
}

void CNMConfig::clearStorage()
{
    LOG_DEBUG() << "Clearing all mappings ...";

    m_NetworkHandleToFunctionGroupStateMappings.clear();
    m_NetworkHandleToInstanceIdMappings.clear();
}

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch