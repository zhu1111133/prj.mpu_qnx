//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/src/bosch/vrte/stm/ecucfg/nmconfig.cpp
/// @brief     Implementation for storing the STM-NM configuration
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================
#define STM_LOG_CONTEXT CFG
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

    m_NetworkHandleToStateMachinesMappings = NetworkHandleToStateMachinesMap();
    m_NetworkHandleToInstanceIdMappings    = NetworkHandleToInstanceIdMap();
}

void CNMConfig::addNetworkHandleToStateMachineMapping(const String& f_networkhandle, const String& f_stateMachineName)
{
    LOG_DEBUG() << "adding new map NetworkHandle:" << f_networkhandle << " state machine: " << f_stateMachineName;

    auto it{m_NetworkHandleToStateMachinesMappings.find(f_networkhandle)};
    if (it == m_NetworkHandleToStateMachinesMappings.end())
    {
        // Key not found, create a new entry
        m_NetworkHandleToStateMachinesMappings[f_networkhandle] = {f_stateMachineName};
    }
    else
    {
        // Key found, add the name to the existing vector
        // Check if the name is not already present to avoid duplicates
        auto& namesVector{it->second};
        if (std::find(namesVector.begin(), namesVector.end(), f_stateMachineName) == namesVector.end())
        {
            namesVector.push_back(f_stateMachineName);
        }
    }
}

void CNMConfig::addNetworkHandleToInstanceIdMapping(const String& f_networkhandle, uint32_t f_instanceid)
{

    LOG_DEBUG() << "adding new map NetworkHandle: " << f_networkhandle << " InstanceId: " << f_instanceid;

    static_cast<void>(m_NetworkHandleToInstanceIdMappings.insert({f_networkhandle, f_instanceid}));
}

CNMConfig::NetworkHandleToInstanceIdMap& CNMConfig::getNetworkHandleToInstanceIdMappings()
{
    LOG_DEBUG() << "Returning all mappings NetworkHandleToInstanceId ...";
    return m_NetworkHandleToInstanceIdMappings;
}

Vector<String> CNMConfig::getStateMachinesByNetworkHandle(const String& f_networkhandle) const
{
    auto it{m_NetworkHandleToStateMachinesMappings.find(f_networkhandle)};
    if (it != m_NetworkHandleToStateMachinesMappings.end())
    {
        return it->second;
    }

    // Network handle not found, return an empty vector
    return {};
}

String CNMConfig::getNetworkHandleByInstanceId(const String& f_instanceId) const
{
    LOG_DEBUG() << "Getting NetworkHandle by InstanceId: " << f_instanceId;
    String nmHandle{};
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

uint32_t CNMConfig::getInstanceIdByNetworkHandle(const String& f_networkhandle) const
{
    uint32_t instanceId{0U};
    LOG_DEBUG() << "Getting InstanceId by given NetworkHandle: " << f_networkhandle;

    auto it{m_NetworkHandleToInstanceIdMappings.find(f_networkhandle)};
    if (it != m_NetworkHandleToInstanceIdMappings.end())
    {
        instanceId = it->second;
        LOG_DEBUG() << "InstanceId found: " << instanceId;
    }
    return instanceId;
}

void CNMConfig::clearStorage()
{
    LOG_DEBUG() << "Clearing all mappings ...";

    m_NetworkHandleToStateMachinesMappings.clear();
    m_NetworkHandleToInstanceIdMappings.clear();
}

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
