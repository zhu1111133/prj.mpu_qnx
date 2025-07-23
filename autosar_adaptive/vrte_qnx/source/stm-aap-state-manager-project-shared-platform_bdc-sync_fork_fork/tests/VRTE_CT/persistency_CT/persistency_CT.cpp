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
/// @file      tests/VRTE_CT/persistency_CT/persistency_CT.cpp
/// @brief     Component tests for STM Persistency functionality.
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

// stm_generic
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

// stm_project
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#include "bosch/vrte/stm/processconfig.hpp"

// FSMs
#ifdef CM_ACTIVATED
#include "cm/fsmexamplecomponent/fsmexamplecomponentimpl.hpp"
#include "cm/lookupdefault/lookupdefaultimpl.hpp"
#endif

// Mocks
#include "ara/exec/mock_istateclient.hpp"
#include "ara/per/mock_persistency.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "mockcommonextif.hpp"

#include <ara/core/future.h>
#include <ara/core/promise.h>

using namespace bosch::vrte::stm;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArgReferee;

/// @brief Persistency Test class
class Persistency_Test : public StateManagementTest
{
protected:
    Vector<ecucfg::FunctionGroupInfo> m_fgList = {
        {"MachineFG", "/MachineFG", "Off", {"Off", "On"}, true},
        {"DefaultFG", "/DefaultFG", "Off", {"Off", "On"}, true},
        {"PlatformFG", "/PlatformFG", "Off", {"Off", "On", "Verify", "ErrorState"}, true}};

public:
    Persistency_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        // Mock the state client and recovery action.
        EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult()).WillRepeatedly(Invoke([]() {
            ara::core::Promise<void> p;
            ara::core::Future<void>  future = p.get_future();
            p.set_value();
            return future;
        }));
        EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillRepeatedly(::testing::InvokeWithoutArgs([]() {
            ara::core::Promise<void> p;
            ara::core::Future<void>  future = p.get_future();
            p.set_value();
            return future;
        }));

        EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).WillRepeatedly(Invoke([this]() {
            return m_fgList;
        }));
        EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getDuration(_, _)).Times(AnyNumber());

        m_commonExtIf = std::make_shared<MockCommonExternalInterface>();

        // Update Request Interface Plugin
        m_plugins.loadPluginStatic(m_commonExtIf);

#ifdef CM_ACTIVATED
        // Component FSM Plugins
        m_plugins.loadPluginStatic(std::make_shared<cm::CFsmExampleComponent>());
        m_plugins.loadPluginStatic(std::make_shared<cm::CLookUpDefaultImpl>());
#endif

        const char* envPluginsPath = ::getenv("LOAD_STM_PLUGINS_PATH");
        EXPECT_TRUE(envPluginsPath);
        if (envPluginsPath)
        {
            m_pluginsDir = envPluginsPath;
            m_plugins.load(m_pluginsDir);
        }

        m_eh = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_config, m_eventNames, m_persistency);
        m_commonExtIf->registerAtEH(m_eh, "COMMON_EXT_IF", false);

        m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_config, "FGM");
        m_eh->registerClient(m_fgm.get(), m_fgm->getSubsystemName(), false);

        m_eh->run();
        m_eh->runExternalInterfaces();
        m_fgm->run();
    }

    void TearDown() override
    {
        m_eh->stop();
        m_eh->destroyExternalInterfaces();

        m_fgm.reset();
        m_eh.reset();
        m_commonExtIf.reset();

        StateManagementTest::TearDown();
    }

protected:
    /// Plugin file library dir.
    String m_pluginsDir;

    pluginmanager::CPluginManager                 m_plugins;
    std::shared_ptr<MockCommonExternalInterface>  m_commonExtIf;
    eh::CEventNames                               m_eventNames;
    ecucfg::CIConfigManagerMockDelegate           m_config;
    persistency::CIPersistencyHandlerMockDelegate m_persistency;

    std::shared_ptr<eh::CEventHandlerProject>          m_eh;
    std::shared_ptr<fgm::CFunctionGroupManagerProject> m_fgm;
};

/// Type for a startup test (value for out parameter in readFromFile(), expected fg changes, return value for
/// readFromFile())
typedef std::tuple<std::string, std::vector<std::string>, bool> startup_order_t;

/// @brief : Class to test persistency with multi parameters
class Persistency_Test_Parameterized : public Persistency_Test, public ::testing::WithParamInterface<startup_order_t>
{
public:
};

// Startup order is influenced depending of persisted information will be validated
TEST_P(Persistency_Test_Parameterized, DISABLED_StartUpOrderVerification)  // not applicable without Startup Config
{
    const auto&  params       = GetParam();
    const String event        = String(std::get<0>(params));
    auto         expectedData = std::get<1>(params);
    bool         returnResult = std::get<2>(params);
    const String key          = String(PER_KEY_UPDATE_SESSION);
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, readFromFile(key, _))
        .WillOnce(DoAll(SetArgReferee<1>(event), Return(returnResult)));

    for (auto& it : expectedData)
    {
        m_commonExtIf->setExpectedEvent(EV_EH_SET_FG_STATE, String(it));
    }

    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {}));
}

static const startup_order_t g_values[] = {
    // Case: Persistency returning session active and false in result
    // Result: Event activate function group "PlatformFG"
    {PER_VALUE_UPDATE_SESSION_ACTIVE, {"PlatformFG;On"}, false},
    // Case: Persistency returning session active and true in result
    // Result: Event activate function group "PlatformFG"
    {PER_VALUE_UPDATE_SESSION_ACTIVE, {"PlatformFG;On"}, true},
    // Case: Persistency returning wrong value and false in result
    // Result: Event activate function group "PlatformFG" and "DefaultFG"
    {"wrong", {"PlatformFG;On", "DefaultFG;On"}, true},
    // Case: Persistency returning empty value and false in result
    // Result: Event activate function group "PlatformFG" and "DefaultFG"
    {"", {"PlatformFG;On", "DefaultFG;On"}, false},
    // Case: Persistency returning session inactive and false in result
    // Result: Event activate function group "PlatformFG" and "DefaultFG"
    {PER_VALUE_UPDATE_SESSION_INACTIVE, {"PlatformFG;On", "DefaultFG;On"}, false},
    // Case: Persistency returning session inactive and true in result
    // Result: Event activate function group "PlatformFG" and "DefaultFG"
    {PER_VALUE_UPDATE_SESSION_INACTIVE, {"PlatformFG;On", "DefaultFG;On"}, true}};

INSTANTIATE_TEST_CASE_P(test_parameter, Persistency_Test_Parameterized, ::testing::ValuesIn(g_values));
