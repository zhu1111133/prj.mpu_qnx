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
/// @file      tests/VRTE_UT/diagnosticmonitorplugin_UT/diagnosticmonitorplugin_UT.cpp
/// @brief     Unit test for CDiagnosticMonitorPlugin
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CDiagnosticMonitorPlugin class.</ts_dd>

#define private public
#include "external_interfaces/diagnostic_monitor/diagnosticmonitorplugin.hpp"
#undef private

#include "ara/diag/mock_diagmonitor.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_semaphore.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include <gtest/gtest.h>

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern bosch::vrte::stm::pluginmanager::CIPlugin* plugin_init();
}
#endif

using ::testing::_;
using ::testing::Return;

bosch::vrte::stm::Semaphore g_diagnostic_startup_sync_semaphore;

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

class CDiagnosticMonitorPlugin_Test : public StateManagementTest
{
public:
    eh::CIEventHandlerMockDelegate      m_eh;
    ecucfg::CIConfigManagerMockDelegate m_ecucfg;
};

#ifndef STM_USES_STATIC_LINKING
/// <dt>Description</dt><dd>Initialize plugin</dd>
/// <dt>Expected result</dt><dd>Plugin is initialized</dd>
TEST_F(CDiagnosticMonitorPlugin_Test, initPlugin)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

/// <dt>Description</dt><dd>Instantiate external interface</dd>
/// <dt>Expected result</dt><dd>Interface is initiliazed</dd>
TEST_F(CDiagnosticMonitorPlugin_Test, createExternalInterface)
{
    EXPECT_CALL(*bosch::vrte::stm::g_mock_Semaphore, acquire()).Times(1);
    auto                                          pluginHandle = std::make_shared<CDiagnosticMonitorPlugin>();
    persistency::CIPersistencyHandlerMockDelegate persistency;
    bosch::vrte::stm::mock::MockCAraDiagMonitor   aradiagmock;
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    // We do not test the config elements given to the wrapper. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(m_eh, m_ecucfg, persistency);
    pluginHandle.reset();
}

/// <dt>Description</dt><dd>Destroy external interface</dd>
/// <dt>Expected result</dt><dd>Interface is destroyed</dd>
TEST_F(CDiagnosticMonitorPlugin_Test, destroyExternalInterface)
{
    EXPECT_CALL(*bosch::vrte::stm::g_mock_Semaphore, acquire()).Times(1);
    auto                                          pluginHandle = std::make_shared<CDiagnosticMonitorPlugin>();
    persistency::CIPersistencyHandlerMockDelegate persistency;
    bosch::vrte::stm::mock::MockCAraDiagMonitor   aradiagmock;

    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    // We do not test the config elements given to the wrapper. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(m_eh, m_ecucfg, persistency);
    pluginHandle->destroyExternalInterfaces();

    pluginHandle = nullptr;
}

/// <dt>Description</dt><dd>Try to create an already created interface</dd>
/// <dt>Expected result</dt><dd>No throw</dd>
TEST_F(CDiagnosticMonitorPlugin_Test, createExternalInterface_whenInterfaceIsAlreadyCreated_noThrow)
{
    EXPECT_CALL(*bosch::vrte::stm::g_mock_Semaphore, acquire()).Times(1);
    auto                                          pluginHandle = std::make_shared<CDiagnosticMonitorPlugin>();
    persistency::CIPersistencyHandlerMockDelegate persistency;
    bosch::vrte::stm::mock::MockCAraDiagMonitor   aradiagmock;
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    EXPECT_FALSE(pluginHandle->m_impl);
    pluginHandle->createExternalInterfaces(m_eh, m_ecucfg, persistency);
    EXPECT_TRUE(pluginHandle->m_impl);
    // try once more
    EXPECT_NO_THROW(pluginHandle->createExternalInterfaces(m_eh, m_ecucfg, persistency));
    EXPECT_TRUE(pluginHandle->m_impl);
    pluginHandle.reset();
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
