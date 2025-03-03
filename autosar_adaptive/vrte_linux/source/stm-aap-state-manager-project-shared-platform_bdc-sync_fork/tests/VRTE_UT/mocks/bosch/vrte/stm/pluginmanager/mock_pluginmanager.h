//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/pluginmanager/mock_pluginmanager.h
/// @brief     mock class of pluginmanager interface for STM unit test usage
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_PLUGINMANAGER_H_INCLUDED
#define MOCK_PLUGINMANAGER_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"
#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{

/// @brief: Mock implementation of pluginmanager::CPluginManager
class MockCPluginManager
{
public:
    MOCK_METHOD1(load, void(const std::string&));
    MOCK_METHOD1(loadPluginStatic, void(std::shared_ptr<CIPlugin>));
    MOCK_METHOD2(get, std::weak_ptr<CIPlugin>(pluginmanager::EServerPlugin, const std::string&));
    MOCK_METHOD3(get,
                 std::weak_ptr<CIPlugin>(pluginmanager::EServerPlugin, pluginmanager::EPluginType, const std::string&));
    MOCK_METHOD2(getAll,
                 std::vector<std::weak_ptr<CIPlugin>>(pluginmanager::EServerPlugin, pluginmanager::EPluginType));
    MOCK_METHOD2(unload, bool(pluginmanager::EServerPlugin, const std::string&));
    MOCK_METHOD2(unload, bool(pluginmanager::EServerPlugin, pluginmanager::EPluginType));
    MOCK_METHOD3(registerCallback,
                 void(pluginmanager::EServerPlugin,
                      const std::string&,
                      bosch::vrte::stm::pluginmanager::CIPluginManager::callback_t));
};

MockCPluginManager* mockCPluginManagerPtr = nullptr;

void CPluginManager::load(const std::string& f_path)
{
    return mockCPluginManagerPtr->load(f_path);
}

std::vector<std::weak_ptr<CIPlugin>> CPluginManager::getAll(EServerPlugin f_server, EPluginType f_type)
{
    return mockCPluginManagerPtr->getAll(f_server, f_type);
}

void CPluginManager::loadPluginStatic(std::shared_ptr<CIPlugin> f_plugin)
{
    return mockCPluginManagerPtr->loadPluginStatic(f_plugin);
}

std::weak_ptr<CIPlugin> CPluginManager::get(EServerPlugin f_server, const std::string& f_name)
{
    return mockCPluginManagerPtr->get(f_server, f_name);
}

std::weak_ptr<CIPlugin> CPluginManager::get(EServerPlugin f_server, EPluginType f_type, const std::string& f_name)
{
    return mockCPluginManagerPtr->get(f_server, f_type, f_name);
}

bool CPluginManager::unload(EServerPlugin f_server, const std::string& f_name)
{
    return mockCPluginManagerPtr->unload(f_server, f_name);
}

bool CPluginManager::unload(EServerPlugin f_server, EPluginType f_type)
{
    return mockCPluginManagerPtr->unload(f_server, f_type);
}

void CPluginManager::registerCallback(EServerPlugin                                                f_server,
                                      const std::string&                                           f_name,
                                      bosch::vrte::stm::pluginmanager::CIPluginManager::callback_t f_callback)
{
    return mockCPluginManagerPtr->registerCallback(f_server, f_name, f_callback);
}

CPluginManager::CPluginManager() {}
CPluginManager::~CPluginManager() = default;

CREATE_MOCK_INSTANCE(MockCPluginManager, mockCPluginManagerPtr);

}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_PLUGINMANAGER_H_INCLUDED
