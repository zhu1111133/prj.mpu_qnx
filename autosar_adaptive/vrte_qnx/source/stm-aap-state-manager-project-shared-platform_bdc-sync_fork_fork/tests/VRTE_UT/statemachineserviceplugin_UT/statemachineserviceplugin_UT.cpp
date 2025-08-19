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
/// @file      tests/VRTE_UT/statemachineserviceplugin_UT/statemachineserviceplugin_UT.cpp
/// @brief     Unit test for StateMachineServicePlugin
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the StateMachineServicePlugin class.</ts_dd>

#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "extras/plugins/external_interfaces/state_machine_service/mock_state_machine_service_impl.hpp"

#define private public
#include "state_machine_service_plugin.cpp"
#undef private

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern bosch::vrte::stm::pluginmanager::CIPlugin* plugin_init();
}
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
namespace test
{

///     
/// @defgroup StateMachineServicePlugin_Test StateMachineServicePlugin unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: StateMachineServicePluginTest
///     :id: TS_UNIT_StateMachineServicePluginTest
///     :tags: test_interface 
///
///     Tests initialization and instantiation of StateMachineService plugin interface
///
///     .. doxygengroup:: StateMachineServicePlugin_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim

class StateMachineServicePluginTest : public StateManagementTest
{
protected:
    eh::CIEventHandlerMockDelegate                eh;
    ecucfg::CConfigManagerProject                 ecucfg;
    persistency::CIPersistencyHandlerMockDelegate persistency;
};

#ifndef STM_USES_STATIC_LINKING

/// @addtogroup StateMachineServicePlugin_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: initPlugin**
/// 
/// Description: 
///       Initialize plugin
/// Expected Result:
///       Plugin is initialized
///
/// @endverbatim
TEST_F(StateMachineServicePluginTest, initPlugin)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

/// @addtogroup StateMachineServicePlugin_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: createAndDestroyExternalInterface**
/// 
/// Description: 
///       Instantiate external interface
/// Expected Result: 
///       Interface is initialized
///
/// @endverbatim
TEST_F(StateMachineServicePluginTest, createAndDestroyExternalInterface)
{
    auto pluginHandle = std::make_shared<StateMachineServicePlugin>();
    ASSERT_EQ(pluginHandle->m_impl.get(), nullptr);
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    ASSERT_NE(pluginHandle->m_impl.get(), nullptr);
    pluginHandle->createExternalInterfaces(eh, ecucfg,
                                           persistency);  // Second call to get in the else statement of the method
    ASSERT_NE(pluginHandle->m_impl.get(), nullptr);
    pluginHandle->destroyExternalInterfaces();
    ASSERT_EQ(pluginHandle->m_impl.get(), nullptr);
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
