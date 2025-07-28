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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/pluginmanager/mock_ipluginmanager.hpp
/// @brief     Mock of Plugin Manager Interface of STM
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_IPLUGINMANAGER_HPP_INCLUDED
#define MOCK_IPLUGINMANAGER_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/pluginmanager/ipluginmanager.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{
class Mock_CIPluginManager
{
public:
    typedef std::function<void(std::weak_ptr<CIPlugin>)> callback_t;

    MOCK_METHOD1(load, void(const bosch::vrte::stm::String&));
    MOCK_METHOD1(loadPluginStatic, void(std::shared_ptr<CIPlugin>));
    MOCK_METHOD2(get, std::weak_ptr<CIPlugin>(pluginmanager::EServerPlugin, const bosch::vrte::stm::String&));
    MOCK_METHOD3(get,
                 std::weak_ptr<CIPlugin>(pluginmanager::EServerPlugin,
                                         pluginmanager::EPluginType,
                                         const bosch::vrte::stm::String&));
    MOCK_METHOD2(getAll, Vector<std::weak_ptr<CIPlugin>>(pluginmanager::EServerPlugin, pluginmanager::EPluginType));
    MOCK_METHOD2(unload, bool(pluginmanager::EServerPlugin, const bosch::vrte::stm::String&));
    MOCK_METHOD2(unload, bool(pluginmanager::EServerPlugin, pluginmanager::EPluginType));
    MOCK_METHOD3(registerCallback, void(pluginmanager::EServerPlugin, const bosch::vrte::stm::String&, callback_t));
    MOCK_METHOD2(unregisterCallback, void(pluginmanager::EServerPlugin, const bosch::vrte::stm::String&));
};

Mock_CIPluginManager* g_mockCIPluginManager = nullptr;
CREATE_MOCK_INSTANCE(Mock_CIPluginManager, g_mockCIPluginManager);

class CIPluginManagerMockDelegate : public CIPluginManager
{
public:
    void load(const bosch::vrte::stm::String& f_path)
    {
        g_mockCIPluginManager->load(f_path);
    }

    std::weak_ptr<CIPlugin> get(EServerPlugin f_server, const bosch::vrte::stm::String& f_name)
    {
        return g_mockCIPluginManager->get(f_server, f_name);
    }

    std::weak_ptr<CIPlugin> get(EServerPlugin f_server, EPluginType f_type, const bosch::vrte::stm::String& f_name)
    {
        return g_mockCIPluginManager->get(f_server, f_type, f_name);
    }

    Vector<std::weak_ptr<CIPlugin>> getAll(EServerPlugin f_server, EPluginType f_type)
    {
        return g_mockCIPluginManager->getAll(f_server, f_type);
    }

    void loadPluginStatic(std::shared_ptr<CIPlugin> f_plugin)
    {
        return g_mockCIPluginManager->loadPluginStatic(f_plugin);
    }

    bool unload(EServerPlugin f_server, const bosch::vrte::stm::String& f_name)
    {
        return g_mockCIPluginManager->unload(f_server, f_name);
    }

    bool unload(EServerPlugin f_server, EPluginType f_type)
    {
        return g_mockCIPluginManager->unload(f_server, f_type);
    }

    void registerCallback(EServerPlugin f_server, const bosch::vrte::stm::String& f_name, callback_t f_callback)
    {
        return g_mockCIPluginManager->registerCallback(f_server, f_name, f_callback);
    }
};
}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // MOCK_IPLUGINMANAGER_HPP_INCLUDED
