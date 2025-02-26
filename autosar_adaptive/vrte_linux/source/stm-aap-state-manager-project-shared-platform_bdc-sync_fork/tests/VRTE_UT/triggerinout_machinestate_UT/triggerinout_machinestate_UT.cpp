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
/// @file      tests/VRTE_UT/triggerinout_machinestate_UT/triggerinout_machinestate_UT.cpp
/// @brief     Unit test for CMachineStateFgPlugin
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CMachineStateFgPlugin class.</ts_dd>

#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.h"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"
#include "triggerinout_machinestatefgplugin.hpp"
#include <gtest/gtest.h>

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern bosch::vrte::stm::pluginmanager::CIPlugin* plugin_init();
}
#endif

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
TEST(CMachineStateFgPlugin, initPlugin)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

/// <dt>Description</dt><dd>Instantiate external interface</dd>
/// <dt>Expected result</dt><dd>Interface is initiliazed</dd>
TEST(CMachineStateFgPlugin, createExternalInterface)
{
    auto                                           pluginHandle = std::make_shared<CMachineStateFgPlugin>();
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            ecucfg;
    persistency::testing::CMockIPersistencyHandler persistency;
    EXPECT_CALL(eh, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(eh, intRemoveClientAtEventHandler).Times(1);
    std::vector<ecucfg::FunctionGroupInfo> fgDataList = {
        {"MachineFG", "Startup", {"Off, Restart, RestartOS, Shutdown, ShutdownOS, Startup"}, {}, true}};
    EXPECT_CALL(ecucfg, getFGDataInfoList()).WillOnce(Return(fgDataList));
    // We do not test the config elements given to the wrapper. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    pluginHandle.reset();
}

/// <dt>Description</dt><dd>Destroy external interface</dd>
/// <dt>Expected result</dt><dd>Interface is destroyed</dd>
TEST(CMachineStateFgPlugin, destroyExternalInterface)
{
    auto                                           pluginHandle = std::make_shared<CMachineStateFgPlugin>();
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            ecucfg;
    persistency::testing::CMockIPersistencyHandler persistency;
    EXPECT_CALL(eh, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(eh, intRemoveClientAtEventHandler).Times(1);
    std::vector<ecucfg::FunctionGroupInfo> fgDataList = {
        {"MachineFG", "Startup", {"Off, Restart, RestartOS, Shutdown, ShutdownOS, Startup"}, {}, true}};
    EXPECT_CALL(ecucfg, getFGDataInfoList()).WillOnce(Return(fgDataList));
    // We do not test the config elements given to the wrapper. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    pluginHandle->destroyExternalInterfaces();
    pluginHandle.reset();
}

/// <dt>Description</dt><dd>Instantiate external interface without configuring it in ecucfg</dd>
/// <dt>Expected result</dt><dd>An error trace is observed</dd>
TEST(CMachineStateFgPlugin, createExternalInterface_fgNotConfiguredInEcuCfg_observeErrorTrace)
{
    auto                                           pluginHandle = std::make_shared<CMachineStateFgPlugin>();
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            ecucfg;
    persistency::testing::CMockIPersistencyHandler persistency;
    EXPECT_CALL(eh, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(eh, intRemoveClientAtEventHandler).Times(1);
    std::vector<ecucfg::FunctionGroupInfo> fgDataList = {{"UnknowFG", "Startup", {"Off, Restart"}, {}, true}};
    EXPECT_CALL(ecucfg, getFGDataInfoList()).WillOnce(Return(fgDataList));

    {
        bosch::vrte::stm::testing::CCaptureTraces traces;

        pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);

        EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Not found the information of"));
    }

    pluginHandle.reset();
}

/// <dt>Description</dt><dd>Try to create an already created interface</dd>
/// <dt>Expected result</dt><dd>Request is rejected and situation is logged</dd>
TEST(CMachineStateFgPlugin, createExternalInterface_interfaceIsAlreadyCreated_rejectAndLog)
{
    auto                                           pluginHandle = std::make_shared<CMachineStateFgPlugin>();
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            ecucfg;
    persistency::testing::CMockIPersistencyHandler persistency;
    EXPECT_CALL(eh, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(eh, intRemoveClientAtEventHandler).Times(1);
    std::vector<ecucfg::FunctionGroupInfo> fgDataList = {
        {"MachineFG", "Startup", {"Off, Restart, RestartOS, Shutdown, ShutdownOS, Startup"}, {}, true}};
    EXPECT_CALL(ecucfg, getFGDataInfoList()).WillOnce(Return(fgDataList));
    // We do not test the config elements given to the wrapper. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);

    bosch::vrte::stm::testing::CCaptureTraces traces;

    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Warn, "External interfaces have already been created for"));

    pluginHandle.reset();
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
