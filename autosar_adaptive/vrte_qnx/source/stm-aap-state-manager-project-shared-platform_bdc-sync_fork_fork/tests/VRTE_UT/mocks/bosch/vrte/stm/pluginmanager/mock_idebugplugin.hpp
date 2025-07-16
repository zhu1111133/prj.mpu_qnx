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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/pluginmanager/mock_idebugplugin.hpp
/// @brief     mock class of pluginmanager interface for STM unit test usage
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_IDEBUGPLUGIN_HPP_INCLUDED
#define MOCK_IDEBUGPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/pluginmanager/idebugplugin.hpp"

#include "bosch/vrte/stm/mock_base.hpp"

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
    MOCK_METHOD4(run,
                 void(eh::CIEventHandler&         f_eh,
                      cm::CIComponentManager&     f_cm,
                      fgm::CFunctionGroupManager& f_fgm,
                      smm::CStateMachineManager&  f_smm));
    MOCK_METHOD3(run,
                 void(eh::CIEventHandler& f_eh, fgm::CFunctionGroupManager& f_fgm, smm::CStateMachineManager& f_smm));
    MOCK_CONST_METHOD0(getVersion, uint32_t());
    MOCK_CONST_METHOD0(getName, const char*());
    MOCK_CONST_METHOD0(getType, EPluginType());
    MOCK_CONST_METHOD0(getServer, EServerPlugin());
};

MockCIDebugPlugin* mockCIDebugPluginPtr = nullptr;
CREATE_MOCK_INSTANCE(MockCIDebugPlugin, mockCIDebugPluginPtr);

class CIDebugPluginMockDelegate : public CIDebugPlugin
{
public:
    CIDebugPluginMockDelegate() {}
    ~CIDebugPluginMockDelegate(){};

    void run(eh::CIEventHandler&         f_eh,
             cm::CIComponentManager&     f_cm,
             fgm::CFunctionGroupManager& f_fgm,
             smm::CStateMachineManager&  f_smm)
    {
        return mockCIDebugPluginPtr->run(f_eh, f_cm, f_fgm, f_smm);
    }

    void run(eh::CIEventHandler& f_eh, fgm::CFunctionGroupManager& f_fgm, smm::CStateMachineManager& f_smm)
    {
        return mockCIDebugPluginPtr->run(f_eh, f_fgm, f_smm);
    }

    uint32_t getVersion() const
    {
        return mockCIDebugPluginPtr->getVersion();
    }

    /// @brief Get the name of plugin
    const char* getName() const
    {
        return mockCIDebugPluginPtr->getName();
    }

    /// @brief Get the type of plugin
    EPluginType getType() const
    {
        return mockCIDebugPluginPtr->getType();
    }

    /// @brief Get STM's subcomponent that this plugin is for (CM, FGM, EH)
    EServerPlugin getServer() const
    {
        return mockCIDebugPluginPtr->getServer();
    }
};

}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_IDEBUGPLUGIN_HPP_INCLUDED
