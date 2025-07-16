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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/pluginmanager/mock_iplugin.hpp
/// @brief     Plugin interface for STM
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_IPLUGIN_HPP_INCLUDED
#define MOCK_IPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/pluginmanager/iplugin.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{
class Mock_CIPlugin
{
public:
    MOCK_CONST_METHOD0(getVersion, uint32_t());
    MOCK_CONST_METHOD0(getName, const char*());
    MOCK_CONST_METHOD0(getType, EPluginType());
    MOCK_CONST_METHOD0(getServer, EServerPlugin());
    MOCK_METHOD0(plugin_init, CIPlugin*());
};

Mock_CIPlugin* g_mockCIPlugin = nullptr;
CREATE_MOCK_INSTANCE(Mock_CIPlugin, g_mockCIPlugin);

class CIPluginMockDelegate : public CIPlugin
{
public:
    uint32_t getVersion() const
    {
        return g_mockCIPlugin->getVersion();
    }

    const char* getName() const
    {
        return g_mockCIPlugin->getName();
    }

    EPluginType getType() const
    {
        return g_mockCIPlugin->getType();
    }

    EServerPlugin getServer() const
    {
        return g_mockCIPlugin->getServer();
    }
};

CIPlugin* Mock_plugin_init()
{
    return g_mockCIPlugin->plugin_init();
}

}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_IPLUGIN_HPP_INCLUDED
