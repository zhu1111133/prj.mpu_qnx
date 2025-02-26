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
/// @file      tests/VRTE_CT/configmanager_CT/configmanager_CT.cpp
/// @brief     Component tests for STM Persistency functionality.
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

// stm_generic
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

// stm_project

#ifdef CM_ACTIVATED
#include "bosch/vrte/stm/cm/componentmanagerpluginversion.hpp"
#include "bosch/vrte/stm/cm/componentmanagerproject.hpp"
#include "cm/fsmexamplecomponent/fsmexamplecomponentimpl.hpp"
#include "cm/lookupdefault/lookupdefaultimpl.hpp"
#endif

#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#define protected public
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#undef protected
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"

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
class ConfigManager_Test : public StateManagementTest
{
protected:
    Vector<ecucfg::FunctionGroupInfo> m_fgList = {
        {"DefaultFG", "/DefaultFG", "Off", {"Off", "On"}, true},
        {"PlatformFG", "/PlatformFG", "Off", {"Off", "On", "Verify", "ErrorState"}, true}};

public:
    ConfigManager_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        // Mock the state client and recovery action.
        ara::exec::mockStateClient = new ara::exec::MockIStateClient();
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
        EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr,
                    getDuration(String(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME), _))
            .WillRepeatedly(Return(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_DEFAULT_VALUE));
        EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr,
                    getDuration(String(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME), _))
            .WillRepeatedly(Return(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_DEFAULT_VALUE));
        EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getDuration(String(ecucfg::AFTERRUN_TIMER_PARAMETER_NAME), _))
            .WillRepeatedly(Return(ecucfg::AFTERRUN_TIMEOUT_DEFAULT_VALUE));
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

        m_commonExtIf = std::make_shared<MockCommonExternalInterface>();
        m_plugins.loadPluginStatic(m_commonExtIf);

        EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getDuration(String(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME), _))
            .WillRepeatedly(Return(ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE));

#ifdef CM_ACTIVATED
        EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr,
                    getStmConfigParameter(_, String(ecucfg::CM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME), _, _))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<0>("1234"), Return(true)));
#endif

        m_eh = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_config, m_eventNames, m_persistency);
        m_commonExtIf->registerAtEH(m_eh, "COMMON_EXT_IF", false);
#ifdef CM_ACTIVATED
        m_cm = std::make_shared<cm::CComponentManagerProject>(*m_eh, m_plugins, m_config, "CM");
#endif
        m_eh->run();
        m_eh->runExternalInterfaces();
#ifdef CM_ACTIVATED
        m_cm->run();
#endif
    }

    void TearDown() override
    {
        m_eh->stop();
        m_eh->destroyExternalInterfaces();
        m_fgm.reset();
#ifdef CM_ACTIVATED
        m_cm.reset();
#endif
        m_eh.reset();
        m_commonExtIf.reset();

        if (ara::exec::mockStateClient)
        {
            delete ara::exec::mockStateClient;
            ara::exec::mockStateClient = nullptr;
        }

        StateManagementTest::TearDown();
    }

protected:
    /// Plugin file library dir.
    String m_pluginsDir;

    pluginmanager::CPluginManager                      m_plugins;
    std::shared_ptr<MockCommonExternalInterface>       m_commonExtIf;
    eh::CEventNames                                    m_eventNames;
    ecucfg::CIConfigManagerMockDelegate                m_config;
    persistency::CIPersistencyHandlerMockDelegate      m_persistency;
    std::shared_ptr<eh::CEventHandlerProject>          m_eh;
    std::shared_ptr<fgm::CFunctionGroupManagerProject> m_fgm;
#ifdef CM_ACTIVATED
    std::shared_ptr<cm::CComponentManagerProject> m_cm;
#endif
};

// Case: There is no function group configured.
// Result: List function group is empty
TEST_F(ConfigManager_Test, FGM_FunctionGroupList_isEmpty)
{
    Vector<ecucfg::FunctionGroupInfo> fgInfo = {};
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).WillRepeatedly(::testing::Return(fgInfo));

    m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_config, "FGM");

    EXPECT_EQ(m_fgm->m_functionGroups.size(), 0);
}

// Case: There are function groups configured.
// Result: List function group is not empty, configured function group names are verified.
TEST_F(ConfigManager_Test, FGM_FunctionGroupList_isNotEmpty)
{
    Vector<ecucfg::FunctionGroupInfo> fgInfo = m_fgList;

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).WillRepeatedly(::testing::Return(fgInfo));

    m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_config, "FGM");
    m_fgm->run();

    EXPECT_EQ(m_fgm->m_functionGroups.size(), 2);
    EXPECT_EQ(m_fgm->m_functionGroups.at(0)->getName(), "DefaultFG");
    EXPECT_EQ(m_fgm->m_functionGroups.at(1)->getName(), "PlatformFG");
}
