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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/pluginmanager/mock_idebugplugin.h
/// @brief     mock class of pluginmanager interface for STM unit test usage
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_IDEBUGPLUGIN_H_INCLUDED
#define MOCK_IDEBUGPLUGIN_H_INCLUDED

#include "bosch/vrte/stm/pluginmanager/idebugplugin.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{

/// @brief: Mock implementation of pluginmanager::CIDebugPlugin
class MockCIDebugPlugin
{
public:
    MOCK_METHOD6(run,
                 void(eh::CIEventHandler&            f_eh,
                      cm::CIComponentManager&        f_cm,
                      fgm::CFunctionGroupManager&    f_fgm,
                      nm::CNetworkManager&           f_nm,
                      osm::COperationalStateManager& f_osm,
                      sm::CStartupManager&           f_sm));
    MOCK_CONST_METHOD0(getVersion, uint32_t());
    MOCK_CONST_METHOD0(getName, std::string&());
    MOCK_CONST_METHOD0(getType, EPluginType());
    MOCK_CONST_METHOD0(getServer, EServerPlugin());
};

MockCIDebugPlugin* mockCIDebugPluginPtr = nullptr;

class StubCIDebugPlugin : public CIDebugPlugin
{
public:
    StubCIDebugPlugin() {}
    ~StubCIDebugPlugin(){};

    void run(eh::CIEventHandler&            f_eh,
             cm::CIComponentManager&        f_cm,
             fgm::CFunctionGroupManager&    f_fgm,
             nm::CNetworkManager&           f_nm,
             osm::COperationalStateManager& f_osm,
             sm::CStartupManager&           f_sm)
    {
        return mockCIDebugPluginPtr->run(f_eh, f_cm, f_fgm, f_nm, f_osm, f_sm);
    }

    uint32_t getVersion() const
    {
        return mockCIDebugPluginPtr->getVersion();
    }

    /// @brief Get the name of plugin
    const std::string& getName() const
    {
        return mockCIDebugPluginPtr->getName();
    }

    /// @brief Get the type of plugin
    EPluginType getType() const
    {
        return mockCIDebugPluginPtr->getType();
    }

    /// @brief Get STM's subcomponent that this plugin is for (CM, OSM, FGM, EH)
    EServerPlugin getServer() const
    {
        return mockCIDebugPluginPtr->getServer();
    }
};

CREATE_MOCK_INSTANCE(MockCIDebugPlugin, mockCIDebugPluginPtr);
}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_IDEBUGPLUGIN_H_INCLUDED
