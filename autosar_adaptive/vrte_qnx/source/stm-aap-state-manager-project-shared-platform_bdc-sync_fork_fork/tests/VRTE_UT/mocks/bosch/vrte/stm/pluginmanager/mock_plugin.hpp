//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/pluginmanager/mock_plugin.hpp
/// @brief     mock class of CPlugin
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_PLUGIN_HPP_INCLUDED
#define MOCK_PLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/fgm/functiongroupmanager.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/pluginmanager/idebugplugin.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"
#include "bosch/vrte/stm/smm/statemachinemanager.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{

class MockCPlugin
{
public:
    MOCK_CONST_METHOD0(getVersion, uint32_t());
    MOCK_CONST_METHOD0(getName, const char*());

    MOCK_CONST_METHOD0(getType, EPluginType());
    MOCK_CONST_METHOD0(getServer, EServerPlugin());
    MOCK_CONST_METHOD3(createExternalInterfaces,
                       void(bosch::vrte::stm::eh::CIEventHandler&,
                            bosch::vrte::stm::ecucfg::CIConfigManager&,
                            bosch::vrte::stm::persistency::CIPersistencyHandler&));
    MOCK_CONST_METHOD0(destroyExternalInterfaces, void());
    MOCK_METHOD4(run,
                 void(bosch::vrte::stm::eh::CIEventHandler&,
                      bosch::vrte::stm::cm::CIComponentManager&,
                      bosch::vrte::stm::fgm::CFunctionGroupManager&,
                      bosch::vrte::stm::smm::CStateMachineManager&));
    MOCK_METHOD3(run,
                 void(bosch::vrte::stm::eh::CIEventHandler&,
                      bosch::vrte::stm::fgm::CFunctionGroupManager&,
                      bosch::vrte::stm::smm::CStateMachineManager&));
};

MockCPlugin* mockCPluginPtr = nullptr;

CPlugin::CPlugin(uint32_t /*f_version*/, const char* /*f_name*/, EPluginType /*f_type*/, EServerPlugin /*f_server*/) {}

uint32_t CPlugin::getVersion() const
{
    return mockCPluginPtr->getVersion();
}

const char* CPlugin::getName() const
{
    return mockCPluginPtr->getName();
}

EPluginType CPlugin::getType() const
{
    return mockCPluginPtr->getType();
}

EServerPlugin CPlugin::getServer() const
{
    return mockCPluginPtr->getServer();
}

CREATE_MOCK_INSTANCE(MockCPlugin, mockCPluginPtr);

template <class B> class PluginTemplate : public B
{
public:
    uint32_t getVersion() const override
    {
        return mockCPluginPtr->getVersion();
    }
    const char* getName() const override
    {
        return mockCPluginPtr->getName();
    }
    bosch::vrte::stm::pluginmanager::EPluginType getType() const override
    {
        return mockCPluginPtr->getType();
    }
    bosch::vrte::stm::pluginmanager::EServerPlugin getServer() const override
    {
        return mockCPluginPtr->getServer();
    }
};

class TestPlugin : public PluginTemplate<bosch::vrte::stm::pluginmanager::CIPlugin>
{
};

class TestPluginExternalInterfaceBase
    : public PluginTemplate<bosch::vrte::stm::pluginmanager::CIPluginExternalInterfaceBase>
{
public:
    void destroyExternalInterfaces() override
    {
        mockCPluginPtr->destroyExternalInterfaces();
    }
    void createExternalInterfaces(bosch::vrte::stm::eh::CIEventHandler&                eh,
                                  bosch::vrte::stm::ecucfg::CIConfigManager&           config,
                                  bosch::vrte::stm::persistency::CIPersistencyHandler& ph) override
    {
        mockCPluginPtr->createExternalInterfaces(eh, config, ph);
    }
};

class TestDebugPlugin : public PluginTemplate<bosch::vrte::stm::pluginmanager::CIDebugPlugin>
{
public:
    void run(bosch::vrte::stm::eh::CIEventHandler&         eh,
             bosch::vrte::stm::cm::CIComponentManager&     cm,
             bosch::vrte::stm::fgm::CFunctionGroupManager& fgm,
             bosch::vrte::stm::smm::CStateMachineManager&  smm)
    {
        mockCPluginPtr->run(eh, cm, fgm, smm);
    }

    void run(bosch::vrte::stm::eh::CIEventHandler&         eh,
             bosch::vrte::stm::fgm::CFunctionGroupManager& fgm,
             bosch::vrte::stm::smm::CStateMachineManager&  smm)
    {
        mockCPluginPtr->run(eh, fgm, smm);
    }
};

}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_PLUGIN_HPP_INCLUDED
