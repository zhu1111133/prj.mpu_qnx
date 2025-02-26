//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/ecucfg/mock_nmconfig.hpp
/// @brief     Mock for class "CNMConfig"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_NMCONFIG_HPP_INCLUDED
#define MOCK_NMCONFIG_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/nmconfig.hpp"
#include "bosch/vrte/stm/mock_base.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{
class Mock_CNMConfig
{
public:
    typedef Vector<std::pair<String, String>> NetworkHandleToStateMachineMap;
    typedef Map<String, uint32_t>             NetworkHandleToInstanceIdMap;

    MOCK_METHOD0(init, void());
    MOCK_METHOD2(addNetworkHandleToStateMachineMapping, void(const String&, const String&));
    MOCK_METHOD2(addNetworkHandleToInstanceIdMapping, void(const String&, uint32_t));
    MOCK_METHOD0(getNetworkHandleToInstanceIdMappings, NetworkHandleToInstanceIdMap&());
    MOCK_CONST_METHOD1(getNetworkHandleByInstanceId, String(const String&));
    MOCK_CONST_METHOD1(getStateMachinesByNetworkHandle, Vector<String>(const String&));
    MOCK_CONST_METHOD1(getInstanceIdByNetworkHandle, uint32_t(const String&));
    MOCK_METHOD0(clearStorage, void());
};

Mock_CNMConfig* g_mockCNMConfig = nullptr;
CREATE_MOCK_INSTANCE(Mock_CNMConfig, g_mockCNMConfig);

CNMConfig::CNMConfig() {}

CNMConfig::~CNMConfig() {}
void CNMConfig::init()
{
    g_mockCNMConfig->init();
}
void CNMConfig::addNetworkHandleToStateMachineMapping(const String& f_networkhandle, const String& f_stateMachineName)
{
    g_mockCNMConfig->addNetworkHandleToStateMachineMapping(f_networkhandle, f_stateMachineName);
}

void CNMConfig::addNetworkHandleToInstanceIdMapping(const String& f_networkhandle, uint32_t f_instanceid)
{
    g_mockCNMConfig->addNetworkHandleToInstanceIdMapping(f_networkhandle, f_instanceid);
}

CNMConfig::NetworkHandleToInstanceIdMap& CNMConfig::getNetworkHandleToInstanceIdMappings()
{
    return g_mockCNMConfig->getNetworkHandleToInstanceIdMappings();
}

Vector<String> CNMConfig::getStateMachinesByNetworkHandle(const String& f_networkhandle) const
{
    return g_mockCNMConfig->getStateMachinesByNetworkHandle(f_networkhandle);
}

bosch::vrte::stm::String CNMConfig::getNetworkHandleByInstanceId(const bosch::vrte::stm::String& f_instanceId) const
{
    return g_mockCNMConfig->getNetworkHandleByInstanceId(f_instanceId);
}

uint32_t CNMConfig::getInstanceIdByNetworkHandle(const bosch::vrte::stm::String& f_networkhandle) const
{
    return g_mockCNMConfig->getInstanceIdByNetworkHandle(f_networkhandle);
}

void CNMConfig::clearStorage()
{
    g_mockCNMConfig->clearStorage();
}

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // MOCK_NMCONFIG_HPP_INCLUDED
