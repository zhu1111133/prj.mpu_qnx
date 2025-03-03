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
/// @file      tests/VRTE_UT/diagnosticmonitorplugin_UT/diagnosticmonitorplugin_UT.cpp
/// @brief     Unit test for CDiagnosticMonitorPlugin
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CDiagnosticMonitorPlugin class.</ts_dd>

#define private public
#include "external_interfaces/diagnostic_monitor/diagnosticmonitorplugin.hpp"
#undef private

#include "ara/diag/mock_diagmonitor.h"
#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.h"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"
#include <gtest/gtest.h>

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern bosch::vrte::stm::pluginmanager::CIPlugin* plugin_init();
}
#endif

using ::testing::_;
using ::testing::Return;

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

#ifndef STM_USES_STATIC_LINKING
/// <dt>Description</dt><dd>Initialize plugin</dd>
/// <dt>Expected result</dt><dd>Plugin is initialized</dd>
TEST(CDiagnosticMonitorPlugin, initPlugin)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

/// <dt>Description</dt><dd>Instantiate external interface</dd>
/// <dt>Expected result</dt><dd>Interface is initiliazed</dd>
TEST(CDiagnosticMonitorPlugin, createExternalInterface)
{
    auto                                           pluginHandle = std::make_shared<CDiagnosticMonitorPlugin>();
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            ecucfg;
    persistency::testing::CMockIPersistencyHandler persistency;
    bosch::vrte::stm::mock::MockCAraDiagMonitor    aradiagmock;
    EXPECT_CALL(eh, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));

    // We do not test the config elements given to the wrapper. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    pluginHandle.reset();
}

/// <dt>Description</dt><dd>Destroy external interface</dd>
/// <dt>Expected result</dt><dd>Interface is destroyed</dd>
TEST(CDiagnosticMonitorPlugin, destroyExternalInterface)
{
    auto                                           pluginHandle = std::make_shared<CDiagnosticMonitorPlugin>();
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            ecucfg;
    persistency::testing::CMockIPersistencyHandler persistency;
    bosch::vrte::stm::mock::MockCAraDiagMonitor    aradiagmock;

    EXPECT_CALL(eh, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));

    // We do not test the config elements given to the wrapper. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    pluginHandle->destroyExternalInterfaces();

    pluginHandle = nullptr;
}

/// <dt>Description</dt><dd>Try to create an already created interface</dd>
/// <dt>Expected result</dt><dd>No throw</dd>
TEST(CDiagnosticMonitorPlugin, createExternalInterface_whenInterfaceIsAlreadyCreated_noThrow)
{
    auto                                           pluginHandle = std::make_shared<CDiagnosticMonitorPlugin>();
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            ecucfg;
    persistency::testing::CMockIPersistencyHandler persistency;
    bosch::vrte::stm::mock::MockCAraDiagMonitor    aradiagmock;
    EXPECT_CALL(eh, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));

    EXPECT_FALSE(pluginHandle->m_impl);
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    EXPECT_TRUE(pluginHandle->m_impl);
    // try once more
    EXPECT_NO_THROW(pluginHandle->createExternalInterfaces(eh, ecucfg, persistency));
    EXPECT_TRUE(pluginHandle->m_impl);
    pluginHandle.reset();
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
