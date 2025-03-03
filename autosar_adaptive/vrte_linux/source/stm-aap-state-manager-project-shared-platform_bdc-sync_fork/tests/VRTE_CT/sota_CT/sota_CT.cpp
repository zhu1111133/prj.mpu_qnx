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
/// @file      tests/VRTE_CT/sota_CT/sota_CT.cpp
/// @brief     Component tests for STM SOTA functionality.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Component test for the SOTA functionality.</ts_dd>
#include <gtest/gtest.h>

#include "mockupdaterequestinterface.hpp"

// stm_generic
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

// stm_project
#include "bosch/vrte/stm/cm/componentmanagerpluginversion.hpp"
#include "bosch/vrte/stm/cm/componentmanagerproject.hpp"
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#include "bosch/vrte/stm/osm/operationalstatemanagerproject.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/sm/startupmanagerproject.hpp"

// FSMs
#include "cm/fsmexamplecomponent/fsmexamplecomponentimpl.hpp"
#include "cm/lookupdefault/lookupdefaultimpl.hpp"
#include "osm/fsmmanagerosm/fsmmanagerosmimpl.hpp"
#include "osm/fsmmanagerosm/fsmmanagerosmplugin.hpp"

// Mocks
#include "ara/exec/mock_istateclient.h"
#include "ara/per/mock_persistency.h"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"

#include <ara/core/future.h>
#include <ara/core/promise.h>

#include <cstdio>  // std::rename

// Includes for ::stat()
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <stack>

namespace ara
{
namespace per
{
core::Result<SharedHandle<KeyValueStorage>> GKeyValueStorage::g_openKeyValueStorageResult =
    core::Result<SharedHandle<KeyValueStorage>>::FromValue();
}  // namespace per
}  // namespace ara

using namespace bosch::vrte::stm;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Return;

/**
 * @todo: Test FG stops components in CM which will then be removed.
 */

/// @brief SOTA Test class
class Sota_Test : public ::testing::Test
{
protected:
    /// @brief FG configuration
    ///
    /// This struct contains the name of the plugin
    /// as well as the filenames of the FSM and ExtIf plugins.
    /// We need those names in order to move the files.
    ///
    /// All plugins are always located in the library folder,
    /// but in order to simulate installation and removal,
    /// plugins not present are called "librb-removed-..."
    /// to indicate that they are not currently installed.
    /// Since this name does not match the pattern that the
    /// CPluginManager is looking for, the plugins will
    /// not be loaded.
    struct FGData
    {
        std::string               fsmPluginName;
        std::string               fsmPluginFile;
        std::string               extIfPluginName;
        std::string               extIfPluginFile;
        ecucfg::FunctionGroupInfo config;
    };

    /// @brief Map plugin data to short plugin names used in test parameters.
    std::map<std::string, FGData> m_fgMap = {
        {"DefaultFG",
         {"librb-sm-plugin-fgm-defaultfg.so",
          "librb-sm-plugin-fgm-defaultfg.so",
          "librb-sm-plugin-if-fg-defaultfg.so",
          "librb-sm-plugin-if-fg-defaultfg-sota-mock.so",
          {"DefaultFG", "Off", {"Off", "On", "Calibrate", "Verify", "ErrorState"}, {}, true}}},
        {"MachineFG",
         {"MachineFG",
          "librb-sm-plugin-fgm-machinefg.so",
          "librb-sm-plugin-if-fg-machinefg.so",
          "librb-sm-plugin-if-fg-machinefg-sota-mock.so",
          {"MachineFG", "Startup", {"Off", "Restart", "RestartOS", "Shutdown", "ShutdownOS", "Startup"}, {}, true}}},
        {"updatefg",
         {"UpdateFG",
          "librb-sm-plugin-fgm-updatefg.so",
          "librb-sm-plugin-if-fg-updatefg.so",
          "librb-sm-plugin-if-fg-updatefg-sota-mock.so",
          {"updatefg", "Off", {"Off", "On"}, {}, true}}},
        {"PlatformFG",
         {"PlatformFG",
          "librb-sm-plugin-fgm-platformfg.so",
          "librb-sm-plugin-if-fg-platformfg.so",
          "librb-sm-plugin-if-fg-platformfg-sota-mock.so",
          {"PlatformFG", "Off", {"Off", "On", "Verify", "ErrorState"}, {}, true}}},
        {"remove1fg",
         {"librb-sm-plugin-fgm-remove1fg.so",
          "librb-sm-plugin-fgm-remove1fg-sota-mock.so",
          "librb-sm-plugin-if-fg-remove1fg.so",
          "librb-sm-plugin-if-fg-remove1fg-sota-mock.so",
          {"remove1fg", "Off", {"Off", "On"}, {}, true}}},
        {"remove2fg",
         {"librb-sm-plugin-fgm-remove2fg.so",
          "librb-sm-plugin-fgm-remove2fg-sota-mock.so",
          "librb-sm-plugin-if-fg-remove2fg.so",
          "librb-sm-plugin-if-fg-remove2fg-sota-mock.so",
          {"remove2fg", "Off", {"Off", "On"}, {}, true}}},
        {"update1fg",
         {"librb-sm-plugin-fgm-update1fg.so",
          "librb-sm-plugin-fgm-update1fg-sota-mock.so",
          "librb-sm-plugin-if-fg-update1fg.so",
          "librb-sm-plugin-if-fg-update1fg-sota-mock.so",
          {"update1fg", "Off", {"Off", "On"}, {}, true}}},
        {"update2fg",
         {"librb-sm-plugin-fgm-update2fg.so",
          "librb-sm-plugin-fgm-update2fg-sota-mock.so",
          "librb-sm-plugin-if-fg-update2fg.so",
          "librb-sm-plugin-if-fg-update2fg-sota-mock.so",
          {"update2fg", "Off", {"Off", "On"}, {}, true}}},
        {"add1fg",
         {"librb-sm-plugin-fgm-add1fg.so",
          "librb-sm-plugin-fgm-add1fg-sota-mock.so",
          "librb-sm-plugin-if-fg-add1fg.so",
          "librb-sm-plugin-if-fg-add1fg-sota-mock.so",
          {"add1fg", "Off", {"Off", "On"}, {}, true}}},
        {"add2fg",
         {"librb-sm-plugin-fgm-add2fg.so",
          "librb-sm-plugin-fgm-add2fg-sota-mock.so",
          "librb-sm-plugin-if-fg-add2fg.so",
          "librb-sm-plugin-if-fg-add2fg-sota-mock.so",
          {"add2fg", "Off", {"Off", "On"}, {}, true}}},
        {"nointerfacefg",
         {"librb-sm-plugin-fgm-nointerfacefg.so",
          "librb-sm-plugin-fgm-nointerfacefg-sota-mock.so",
          "",
          "",
          {"nointerfacefg", "Off", {"Off", "On"}, {}, false}}}};

    struct EventPair
    {
        uint64_t forwardEvent;
        uint64_t expectEvent;
    };

    // EV_INVALID can be set when either forwarding or receiving is not desired
    std::map<std::string, EventPair> m_osmStateMap{
        {"calibrate", {EV_EH_OSM_REQUEST_STATE_CALIBRATE, EV_OSM_STATE_CALIBRATE_REACHED}}};

    // Wait until condition is satisfied with timeout
    template <typename T> bool waitWhileCondition(T cond, std::chrono::milliseconds maxWaitTime)
    {

        auto end = std::chrono::steady_clock::now() + maxWaitTime;

        while (cond() && std::chrono::steady_clock::now() < end)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        return cond();
    }

public:
    Sota_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        // Mock the state client and recovery action.
        ara::exec::mockStateClient = new ara::exec::MockIStateClient();
        EXPECT_CALL(*ara::exec::mockStateClient, GetExecutionErrorWorks()).WillRepeatedly(Return(true));
        EXPECT_CALL(m_config, getFGRecoveryAction(_, _, _)).WillRepeatedly(Return(true));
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
        EXPECT_CALL((m_config), getStmConfigParameter(_, _, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(m_config, getDuration(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_DEFAULT_VALUE));
        EXPECT_CALL(m_config, getDuration(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_DEFAULT_VALUE));
        EXPECT_CALL(m_config, getDuration(ecucfg::AFTERRUN_TIMER_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::AFTERRUN_TIMEOUT_DEFAULT_VALUE));
        EXPECT_CALL(m_config, getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE));

        // ECUcfg mock returns configuration for all currently installed plugins.
        // (Those that do not have "deleted-" in their filename.)
        EXPECT_CALL(m_config, getFGDataInfoList()).WillRepeatedly(Invoke([this]() {
            std::vector<ecucfg::FunctionGroupInfo> ret;

            for (const auto& fg : m_fgMap)
            {
                const auto& fgData = fg.second;

                // Only add currently installed fgm plugins to the config.
                struct stat buffer;
                std::string path = m_pluginsDir + "/" + fgData.fsmPluginFile;
                if (::stat(path.c_str(), &buffer) == 0 || m_addToEcuConfig.count(fgData.config.m_fgName))
                {
                    ret.push_back(fgData.config);
                }
            }

            return ret;
        }));

        m_ucmPlugin = std::make_shared<MockUpdateRequestInterface>();

        // Update Request Interface Plugin
        m_plugins.loadPluginStatic(m_ucmPlugin);

        // Component FSM Plugins
        m_plugins.loadPluginStatic(std::make_shared<cm::CFsmExampleComponent>());
        m_plugins.loadPluginStatic(std::make_shared<cm::CLookUpDefaultImpl>());

        // OSM FSM Plugin
        m_plugins.loadPluginStatic(std::make_shared<osm::CFsmManagerOsmPlugin>());

        const char* envPluginsPath = ::getenv("LOAD_STM_PLUGINS_PATH");
        EXPECT_TRUE(envPluginsPath);
        if (envPluginsPath)
        {
            m_pluginsDir = envPluginsPath;
            m_plugins.load(m_pluginsDir);
        }

        m_eh = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_config, m_eventNames, m_persistency);
        m_ucmPlugin->registerAtEH(m_eh, "PLUGIN_UCM", false);

        EXPECT_CALL(m_persistency, readFromFile(PER_KEY_UPDATE_SESSION, _)).WillOnce(Return(true));
        m_sm  = std::make_shared<sm::CStartupManagerProject>(*m_eh, m_persistency, "SM");
        m_osm = std::make_shared<osm::COperationalStateManagerProject>(*m_eh, m_plugins, m_config, "OSM");
        m_cm  = std::make_shared<cm::CComponentManagerProject>(*m_eh, m_plugins, m_config, "CM");
        m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_plugins, m_config, "FGM");

        m_eh->registerClient(m_sm.get(), m_sm->getSubsystemName(), false);
        m_eh->registerClient(m_osm.get(), m_osm->getSubsystemName(), false);
        m_eh->registerClient(m_cm.get(), m_cm->getSubsystemName(), false);
        m_eh->registerClient(m_fgm.get(), m_fgm->getSubsystemName(), false);

        m_eh->run();

        m_eh->runExternalInterfaces();
        m_cm->run();
        m_fgm->run();
        m_sm->run();
        m_osm->run();
    }

    void TearDown() override
    {
        m_eh->stop();
        m_eh->destroyExternalInterfaces();

        m_fgm.reset();
        m_cm.reset();
        m_osm.reset();
        m_sm.reset();
        m_eh.reset();
        m_ucmPlugin.reset();

        if (ara::exec::mockStateClient)
        {
            delete ara::exec::mockStateClient;
            ara::exec::mockStateClient = nullptr;
        }

        // undo plugin renames
        while (!m_undoRenames.empty())
        {
            auto r = m_undoRenames.top();
            m_undoRenames.pop();

            std::cout << "undo: " << r.second << " --> " << r.first << std::endl;
            EXPECT_EQ(std::rename((m_pluginsDir + "/" + r.second).c_str(), (m_pluginsDir + "/" + r.first).c_str()), 0);
        }
    }

protected:
    /// @brief Rename a plugin file.
    ///
    /// @param f_before     Previous plugin filename (without path)
    /// @param f_after      New plugin filename (without path)
    bool rename(const std::string& f_before, const std::string& f_after)
    {
        bool ret{false};

        if (0 == std::rename((m_pluginsDir + "/" + f_before).c_str(), (m_pluginsDir + "/" + f_after).c_str()))
        {
            m_undoRenames.push({f_before, f_after});
            ret = true;
        }

        return ret;
    }

    /// @brief Simulate plugin file removal.
    ///
    /// We "remove" by changing the filename of the plugin so
    /// that CPluginManager will not find it anymore.
    ///
    /// @param f_pluginFile Plugin filename (without path)
    bool remove(const std::string& f_pluginFile)
    {
        std::string removed = f_pluginFile;

        // replace "librb" with "librb-removed";
        removed.replace(0, 5, "librb-removed");

        return rename(f_pluginFile, removed);
    }

    /// @brief Simulate plugin file installation.
    ///
    /// We "install" by changing the filename of the plugin so
    /// that CPluginManager will find it.
    ///
    /// @param f_pluginFile Plugin filename (without path)
    bool install(const std::string& f_pluginFile)
    {
        std::string removed = f_pluginFile;

        // replace "librb" with "librb-removed";
        removed.replace(0, 5, "librb-removed");

        return rename(removed, f_pluginFile);
    }

    std::string getOsmState()
    {

        auto osmfsmplugin = m_plugins.get(pluginmanager::EServerPlugin::osm, osm::OSM_FSM_LIB_NAME).lock();
        if (osmfsmplugin)
        {
            auto plugin = std::dynamic_pointer_cast<osm::CFsmManagerOsmPlugin>(osmfsmplugin);
            if (plugin)
            {
                return plugin->getCurrentState();
            }
        }

        return std::string();
    }

    /// This stack holds all plugin file rename actions performed by a test.
    /// This way we can undo the changes before running the next test.
    std::stack<std::pair<std::string, std::string>> m_undoRenames;

    /// Plugin file library dir.
    std::string m_pluginsDir;

    std::set<std::string> m_addToEcuConfig;

    pluginmanager::CPluginManager                  m_plugins;
    std::shared_ptr<MockUpdateRequestInterface>    m_ucmPlugin;
    eh::CEventNames                                m_eventNames;
    ecucfg::testing::CMockConfigManager            m_config;
    persistency::testing::CMockIPersistencyHandler m_persistency;

    std::shared_ptr<eh::CEventHandlerProject>             m_eh;
    std::shared_ptr<sm::CStartupManagerProject>           m_sm;
    std::shared_ptr<osm::COperationalStateManagerProject> m_osm;
    std::shared_ptr<cm::CComponentManagerProject>         m_cm;
    std::shared_ptr<fgm::CFunctionGroupManagerProject>    m_fgm;
};

class Sota_Test_Reject_FG_Parameterized : public ::testing::WithParamInterface<std::string>, public Sota_Test
{
public:
    Sota_Test_Reject_FG_Parameterized() {}
};

INSTANTIATE_TEST_CASE_P(RejectFG_Parameterized,
                        Sota_Test_Reject_FG_Parameterized,
                        ::testing::Values("MachineFG", "PlatformFG"));

/// <dt>Description</dt><dd>Send EV_EH_START_UPDATE before STM reaches OSM RUN state</dd>
/// <dt>Expected result</dt><dd>EV_OSM_START_UPDATE_OK received in UCM IF plugin</dd>
///
/// Disabled, because it makes the assumption that start is not finished before StartUpdate() is called.
TEST_F(Sota_Test, DISABLED_StartUpdate_BeforeOSMRunReached)
{
    // Send StartUpdate request and wait for NOK.
    EXPECT_TRUE(m_ucmPlugin->StartUpdate(false));
}

/// <dt>Description</dt><dd>Send EV_EH_START_UPDATE after STM reaches SM finished startup</dd>
/// <dt>Expected result</dt><dd>EV_OSM_START_UPDATE_OK received in UCM IF plugin</dd>
TEST_F(Sota_Test, StartUpdate_AfterOSMRunReached)
{
    // Wait for startup finished
    EXPECT_TRUE(m_ucmPlugin->waitForEvent(SM_STARTUP_FINISHED, std::chrono::seconds(15)));

    // Send StartUpdate request and wait for OK.
    EXPECT_TRUE(m_ucmPlugin->StartUpdate());

    // Check that we are in OSM UPDATE now.
    EXPECT_STREQ("UPDATE", getOsmState().c_str());
}

/// <dt>Description</dt><dd>Run StartUpdate and PrepareUpdate</dd>
/// <dt>Expected result</dt><dd>Both, external interface and state machine plugins for updated function groups are
/// unloaded.</dd>
TEST_F(Sota_Test, PrepareUpdate)
{
    std::vector<std::string> fgs           = {"DefaultFG"};
    std::vector<std::string> fgPluginNames = {"librb-sm-plugin-fgm-defaultfg.so"};

    // Wait for startup finished
    EXPECT_TRUE(m_ucmPlugin->waitForEvent(SM_STARTUP_FINISHED, std::chrono::seconds(15)));

    // Send StartUpdate request and wait for OK.
    EXPECT_TRUE(m_ucmPlugin->StartUpdate());

    // Check that we are in OSM UPDATE now.
    EXPECT_STREQ("UPDATE", getOsmState().c_str());

    /// Verify that FGs exist
    for (const auto& fgName : fgs)
    {
        EXPECT_TRUE(m_fgm->getFunctionGroup(fgName));
    }

    // Verify that FSM plugins exist.
    for (const auto& fgName : fgPluginNames)
    {
        EXPECT_FALSE(m_plugins.get(pluginmanager::EServerPlugin::fgm, fgName).expired());
    }

    // Send PrepareUpdate request with "DefaultFG" as only entry in FG list and wait for SUCCESS.
    EXPECT_TRUE(m_ucmPlugin->PrepareUpdate(fgs, std::chrono::seconds(15)));

    /// Verify that FGs have been removed
    for (const auto& fgName : fgs)
    {
        EXPECT_FALSE(m_fgm->getFunctionGroup(fgName));
    }

    // Verify that FSM plugins have been unloaded.
    for (const auto& fgName : fgPluginNames)
    {
        EXPECT_TRUE(m_plugins.get(pluginmanager::EServerPlugin::fgm, fgName).expired()) << fgName;
    }

    // Check that we are in OSM UPDATE now.
    EXPECT_STREQ("UPDATE", getOsmState().c_str());
}

/// <dt>Description</dt><dd>Run StartUpdate and PrepareUpdate</dd>
/// <dt>Expected result</dt><dd>Prepare Update rejects because MachineFG is the updated FG list </dd>
TEST_P(Sota_Test_Reject_FG_Parameterized, PrepareUpdate_Reject_MachineFG_PlatformFG)
{
    // Wait for startup finished
    EXPECT_TRUE(m_ucmPlugin->waitForEvent(SM_STARTUP_FINISHED, std::chrono::seconds(15)));

    // Send StartUpdate request and wait for OK.
    EXPECT_TRUE(m_ucmPlugin->StartUpdate());

    // Check that we are in OSM UPDATE now.
    EXPECT_STREQ("UPDATE", getOsmState().c_str());

    // Send PrepareUpdate request with "MachineFG" as only entry in FG list and wait for FAIL.
    EXPECT_FALSE(m_ucmPlugin->PrepareUpdate({GetParam()}, std::chrono::seconds(15)));

    // Check that we are in OSM UPDATE now.
    EXPECT_STREQ("UPDATE", getOsmState().c_str());
}

/// <dt>Description</dt><dd>Run StartUpdate, PrepareUpdate, and VerifyUpdate</dd>
/// <dt>Expected result</dt><dd>Both, external interface and state machine plugins for updated function groups are
/// reloaded.</dd>
TEST_F(Sota_Test, VerifyUpdate)
{
    std::vector<std::string> fgs           = {"DefaultFG"};
    std::vector<std::string> fgPluginNames = {"librb-sm-plugin-fgm-defaultfg.so"};

    // Wait for startup finished
    EXPECT_TRUE(m_ucmPlugin->waitForEvent(SM_STARTUP_FINISHED, std::chrono::seconds(15)));

    // Send StartUpdate request and wait for OK.
    EXPECT_TRUE(m_ucmPlugin->StartUpdate());

    // Check that we are in OSM UPDATE now.
    EXPECT_STREQ("UPDATE", getOsmState().c_str());

    // Send PrepareUpdate request with "DefaultFG" as only entry in FG list and wait for SUCCESS.
    EXPECT_TRUE(m_ucmPlugin->PrepareUpdate(fgs, std::chrono::seconds(15)));

    /// Verify that FGs have been removed
    for (const auto& fgName : fgs)
    {
        EXPECT_FALSE(m_fgm->getFunctionGroup(fgName));
    }

    // Verify that FSM plugins have been unloaded.
    for (const auto& fgName : fgPluginNames)
    {
        EXPECT_TRUE(m_plugins.get(pluginmanager::EServerPlugin::fgm, fgName).expired());
    }

    // Send VerifyUpdate request with "DefaultFG" as only entry in FG list and wait for SUCCESS.
    EXPECT_TRUE(m_ucmPlugin->VerifyUpdate(fgs, std::chrono::seconds(15)));

    /// Verify that FGs have been recreated
    for (const auto& fgName : fgs)
    {
        EXPECT_TRUE(m_fgm->getFunctionGroup(fgName));
    }

    // Verify that FSM plugins have been reloaded.
    for (const auto& fgName : fgPluginNames)
    {
        EXPECT_FALSE(m_plugins.get(pluginmanager::EServerPlugin::fgm, fgName).expired());
    }

    // Send PrepareRollback request with "DefaultFG" as only entry in FG list and wait for SUCCESS.
    EXPECT_TRUE(m_ucmPlugin->PrepareRollback(fgs, std::chrono::seconds(15)));

    /// Verify that FGs have been removed
    for (const auto& fgName : fgs)
    {
        EXPECT_FALSE(m_fgm->getFunctionGroup(fgName));
    }

    // Verify that FSM plugins have been unloaded.
    for (const auto& fgName : fgPluginNames)
    {
        EXPECT_TRUE(m_plugins.get(pluginmanager::EServerPlugin::fgm, fgName).expired());
    }

    // Send VerifyUpdate request with "DefaultFG" as only entry in FG list and wait for SUCCESS.
    EXPECT_TRUE(m_ucmPlugin->VerifyUpdate(fgs, std::chrono::seconds(15)));

    /// Verify that FGs have been recreated
    for (const auto& fgName : fgs)
    {
        EXPECT_TRUE(m_fgm->getFunctionGroup(fgName));
    }

    // Verify that FSM plugins have been reloaded.
    for (const auto& fgName : fgPluginNames)
    {
        EXPECT_FALSE(m_plugins.get(pluginmanager::EServerPlugin::fgm, fgName).expired());
    }

    // Send StopUpdate request with "DefaultFG" as only entry in FG list and wait for SUCCESS.
    EXPECT_TRUE(m_ucmPlugin->StopUpdate(fgs, std::chrono::seconds(15)));

    // let's wait sometime before state is switched successfully
    waitWhileCondition([this]() -> bool { return ("UPDATE" == getOsmState()); }, std::chrono::milliseconds{100});

    // Check that we are in OSM RUN now.
    EXPECT_STREQ("RUN", getOsmState().c_str());
}

/// <dt>Description</dt><dd>Run StartUpdate, PrepareUpdate and VerifyUpdate</dd>
/// <dt>Expected result</dt><dd>VerifyUpdate rejects because MachineFG is the updated FG list </dd>
TEST_P(Sota_Test_Reject_FG_Parameterized, Verify_Reject_MachineFG_PlatformFG)
{
    std::vector<std::string> fgs = {"DefaultFG"};
    // std::vector<std::string> fgPluginNames = {"librb-sm-plugin-fgm-defaultfg.so"};

    // Wait for startup finished
    EXPECT_TRUE(m_ucmPlugin->waitForEvent(SM_STARTUP_FINISHED, std::chrono::seconds(15)));

    // Send StartUpdate request and wait for OK.
    EXPECT_TRUE(m_ucmPlugin->StartUpdate());

    // Check that we are in OSM UPDATE now.
    EXPECT_STREQ("UPDATE", getOsmState().c_str());

    // Send PrepareUpdate request with "DefaultFG" as only entry in FG list and wait for SUCCESS.
    EXPECT_TRUE(m_ucmPlugin->PrepareUpdate(fgs, std::chrono::seconds(15)));

    // Send VerifyUpdate request with "MachineFG" as only entry in FG list and wait for FAILURE
    EXPECT_FALSE(m_ucmPlugin->VerifyUpdate({GetParam()}, std::chrono::seconds(15)));

    // Check that we are in OSM UPDATE now.
    EXPECT_STREQ("UPDATE", getOsmState().c_str());
}

/// <dt>Description</dt><dd>Run StartUpdate, PrepareUpdate, VerifyUpdate and PrepareRollbackUpdate</dd>
/// <dt>Expected result</dt><dd>PrepareRollbackUpdate rejects because MachineFG is the updated FG list </dd>
TEST_P(Sota_Test_Reject_FG_Parameterized, PrepareRollback_Reject_MachineFG_PlatformFG)
{
    std::vector<std::string> fgs = {"DefaultFG"};

    // Wait for startup finished
    EXPECT_TRUE(m_ucmPlugin->waitForEvent(SM_STARTUP_FINISHED, std::chrono::seconds(15)));

    // Send StartUpdate request and wait for OK.
    EXPECT_TRUE(m_ucmPlugin->StartUpdate());

    // Check that we are in OSM UPDATE now.
    EXPECT_STREQ("UPDATE", getOsmState().c_str());

    // Send PrepareUpdate request with "DefaultFG" as only entry in FG list and wait for SUCCESS.
    EXPECT_TRUE(m_ucmPlugin->PrepareUpdate(fgs, std::chrono::seconds(15)));

    // Send VerifyUpdate request with "DefaultFG" as only entry in FG list and wait for SUCCESS.
    EXPECT_TRUE(m_ucmPlugin->VerifyUpdate(fgs, std::chrono::seconds(15)));

    // Send PrepareRollback request with "MachineFG" as only entry in FG list and wait for FAILURE.
    EXPECT_FALSE(m_ucmPlugin->PrepareRollback({GetParam()}, std::chrono::seconds(15)));

    // Check that we are in OSM UPDATE now.
    EXPECT_STREQ("UPDATE", getOsmState().c_str());
}

/// Type for a update step (event sent, fgs requested, event response expected)
typedef std::tuple<uint64_t, std::vector<std::string>, uint64_t> sota_step_t;

/// @brief : Test fixture with parameterized test support for testing SOTA use-cases
class Sota_Test_Parameterized : public ::testing::WithParamInterface<std::vector<sota_step_t>>, public Sota_Test
{
public:
    Sota_Test_Parameterized() {}

protected:
    std::map<ara::core::String, std::vector<ara::core::String>> fgStateHistoryMap;
    std::set<ara::core::String>                                 stateRejectList;
};

/// <dt>Description</dt><dd>Parameterized test for SOTA use-cases</dd>
/// <dt>Expected result</dt><dd>All steps defined in parameters are successfull.</dd>
TEST_P(Sota_Test_Parameterized, UseCases)
{
    const auto& steps = GetParam();
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .WillRepeatedly(Invoke([this](ara::exec::FunctionGroupState const& state) {
            fgStateHistoryMap[state.short_name_fg].emplace_back(state.short_name_state);
            ara::core::Promise<void> p;
            ara::core::Future<void>  future = p.get_future();
            if (0U == stateRejectList.count(state.short_name_fg))
            {
                p.set_value();
            }
            return future;
        }));

    // Wait for startup finished
    EXPECT_TRUE(m_ucmPlugin->waitForEvent(SM_STARTUP_FINISHED, std::chrono::seconds(15)));

    for (const auto& step : steps)
    {
        uint64_t                        event       = std::get<0>(step);
        const std::vector<std::string>& fgs         = std::get<1>(step);
        uint64_t                        resultEvent = std::get<2>(step);
        std::string                     resultData{""};
        bool                            resetMachineSuccessCase =
            (EV_EH_RESET_MACHINE_SET_FG_STATE == event) && (EV_FGM_SET_FG_STATE_SUCCESS == resultEvent);

        fgStateHistoryMap.empty();  // clear FG state history before each step

        if (EV_INVALID == event)
        {
            // We use EV_INVALID to add plugin remove and add operations into the step list.
            if (fgs[0] == "remove")
            {
                // Move FSM plugin
                ASSERT_TRUE(remove(m_fgMap[fgs[1]].fsmPluginFile));

                if (m_fgMap[fgs[1]].config.m_hasTriggerInOutInterface)
                {
                    // Move ExtIf plugin
                    ASSERT_TRUE(remove(m_fgMap[fgs[1]].extIfPluginFile));
                }
            }
            else if (fgs[0] == "add")
            {
                // Move FSM plugin
                ASSERT_TRUE(install(m_fgMap[fgs[1]].fsmPluginFile));

                if (m_fgMap[fgs[1]].config.m_hasTriggerInOutInterface)
                {
                    // Move ExtIf plugin
                    ASSERT_TRUE(install(m_fgMap[fgs[1]].extIfPluginFile));
                }
            }
            else if (fgs[0] == "osm")
            {
                EXPECT_TRUE(m_osmStateMap.count(fgs[1]));
                if (m_osmStateMap.count(fgs[1]))
                {
                    const auto& ev = m_osmStateMap.at(fgs[1]);

                    if (EV_INVALID != ev.forwardEvent)
                    {
                        m_eh->acceptEvent(ev.forwardEvent);
                    }

                    if (EV_INVALID != ev.expectEvent)
                    {
                        EXPECT_TRUE(m_ucmPlugin->waitForEvent(ev.expectEvent, std::chrono::seconds{10U}))
                            << "OSM state " << fgs[1] << " has not reached.";
                    }
                }
            }
            else if (fgs[0] == "addToConfig")
            {
                m_addToEcuConfig.insert(fgs[1]);
            }
            else if (fgs[0] == "rejectStateChange")
            {
                stateRejectList.insert(fgs[1]);
            }
            else if (fgs[0] == "acceptStateChange")
            {
                stateRejectList.erase(fgs[1]);
            }
            else
            {
                FAIL() << "Unsupported keyword : " << fgs[0];
            }
        }
        else
        {
            if (resetMachineSuccessCase)
            {
                resultData = "MachineFG;RestartOS";
            }

            ASSERT_TRUE(m_ucmPlugin->updateStep(event, fgs, resultEvent, resultData, std::chrono::seconds(60)))
                << "Update step " << m_eh->getEventInfo(event) << " failed.";
        }

        // if step is successfull
        if (std::set<uint64_t>{EV_OSM_START_UPDATE_OK, EV_EH_PREPARE_UPDATE_SUCCESS, EV_EH_VERIFY_UPDATE_SUCCESS,
                               EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS, EV_EH_STOP_UPDATE_SUCCESS}
                .count(resultEvent) ||
            resetMachineSuccessCase)
        {
            if (fgs.size())
            {
                std::this_thread::sleep_for(
                    std::chrono::milliseconds(100));  // give sometime to finalize plugin operations
            }

            //  Depending on 'event', check if plugins have been loaded or unloaded.
            switch (event)
            {
            case EV_EH_PREPARE_UPDATE:
            case EV_EH_PREPARE_ROLLBACK:
            {
                /// Verify that FGs have been removed and plugins unloaded.
                for (const auto& fg : fgs)
                {
                    ASSERT_FALSE(m_fgm->getFunctionGroup(fg)) << fg << " was not destroyed!";
                    const auto& fsmPlugin   = m_fgMap[fg].fsmPluginName;
                    const auto& extIfPlugin = m_fgMap[fg].extIfPluginName;
                    ASSERT_TRUE(m_plugins.get(pluginmanager::EServerPlugin::fgm, fsmPlugin).expired())
                        << fsmPlugin << " was not unloaded!";

                    // check only when an interface is configured
                    if (m_fgMap[fg].config.m_hasTriggerInOutInterface)
                    {
                        ASSERT_TRUE(m_plugins.get(pluginmanager::EServerPlugin::eh, extIfPlugin).expired())
                            << extIfPlugin << " was not unloaded!";
                    }

                    // check if they are sent to expected state before unloading
                    auto hasHistory = (fgStateHistoryMap.count(fg) && fgStateHistoryMap.at(fg).size());
                    ASSERT_TRUE(hasHistory) << fg << " was not sent to Off!";
                    if (hasHistory)
                    {
                        ASSERT_EQ(fgStateHistoryMap.at(fg).back(), "Off")
                            << fg << " was sent to " << fgStateHistoryMap.at(fg).back() << ", instead of Off!";
                    }
                }
            }
            break;
            case EV_EH_VERIFY_UPDATE:
            case EV_EH_STOP_UPDATE:
            {
                const std::string expectedState{(event == EV_EH_VERIFY_UPDATE) ? "Verify" : "On"};
                /// Verify that FGs have been created and plugins loaded.
                for (const auto& fg : fgs)
                {
                    ASSERT_TRUE(m_fgm->getFunctionGroup(fg)) << fg << " was not created!";
                    const auto& fsmPlugin   = m_fgMap[fg].fsmPluginName;
                    const auto& extIfPlugin = m_fgMap[fg].extIfPluginName;
                    ASSERT_FALSE(m_plugins.get(pluginmanager::EServerPlugin::fgm, fsmPlugin).expired())
                        << fsmPlugin << " was not loaded!";

                    // check only when an interface is configured
                    if (m_fgMap[fg].config.m_hasTriggerInOutInterface)
                    {
                        ASSERT_FALSE(m_plugins.get(pluginmanager::EServerPlugin::eh, extIfPlugin).expired())
                            << extIfPlugin << " was not loaded!";
                    }

                    // check if they are sent to expected state after loading
                    auto hasHistory = (fgStateHistoryMap.count(fg) && fgStateHistoryMap.at(fg).size());
                    ASSERT_TRUE(hasHistory) << fg << " was not sent to " << expectedState << "!";
                    if (hasHistory)
                    {
                        ASSERT_EQ(fgStateHistoryMap.at(fg).back(), expectedState)
                            << fg << " was sent to " << fgStateHistoryMap.at(fg).back() << ", instead of "
                            << expectedState << "!";
                    }
                }
            }
            break;
            case EV_EH_RESET_MACHINE_SET_FG_STATE:
            {
                auto hasHistory = (fgStateHistoryMap.count("MachineFG") && fgStateHistoryMap.at("MachineFG").size());
                ASSERT_TRUE(hasHistory) << "MachineFG was not sent to RestartOS!";
                if (hasHistory)
                {
                    ASSERT_EQ(fgStateHistoryMap.at("MachineFG").back(), "RestartOS")
                        << "MachineFG was sent to " << fgStateHistoryMap.at("MachineFG").back()
                        << ", instead of RestartOS!";
                }
            }
            break;
            default:
                break;  // noop
            }
        }

        // after each success step, check if stm is in right osm state
        std::string expectedOsmState{""};

        switch (resultEvent)
        {
        case EV_OSM_START_UPDATE_OK:
        case EV_EH_PREPARE_UPDATE_SUCCESS:
        case EV_EH_VERIFY_UPDATE_SUCCESS:
        case EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS:
            expectedOsmState = "UPDATE";
            break;
        case EV_EH_STOP_UPDATE_SUCCESS:
            expectedOsmState = "RUN";
            break;
        default:
            if (resetMachineSuccessCase)
            {
                expectedOsmState = "SHUTDOWN";
            }
            break;
        }

        if (expectedOsmState.size())
        {
            waitWhileCondition([&expectedOsmState, this]() -> bool { return expectedOsmState != getOsmState(); },
                               std::chrono::seconds{5});

            ASSERT_EQ(expectedOsmState, getOsmState());
        }
        else
        {
            if (std::set<uint64_t>{EV_EH_PREPARE_UPDATE_FAILURE, EV_EH_VERIFY_UPDATE_FAILURE,
                                   EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE}
                    .count(resultEvent))
            {
                ASSERT_EQ("UPDATE", getOsmState());
            }
            else if (EV_EH_STOP_UPDATE_FAILURE == resultEvent)
            {
                // let's wait sometime before state is switched successfully
                waitWhileCondition([this]() -> bool { return ("UPDATE" == getOsmState()); },
                                   std::chrono::milliseconds{100});
                ASSERT_EQ("RUN", getOsmState());
            }
        }
    }

    {
        // at the end of each test case, check if stm did not stuck in update state
        waitWhileCondition([this]() -> bool { return ("" == getOsmState() || "UPDATE" == getOsmState()); },
                           std::chrono::seconds{5});
        ASSERT_NE("", getOsmState());
        ASSERT_NE("UPDATE", getOsmState());
    }
}

// Every test contains a list of: Event sent, function group list, expected response
// By using EV_INVALID we embed the file move operations neccessary to simulate fg remove and add.
static const std::vector<sota_step_t> g_values[] = {
    // Case 0: Update of one Software Cluster
    // Result: Sw Cluster is updated successfully
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"DefaultFG", "update1fg", "remove1fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_INVALID, {"remove", "remove1fg"}, EV_INVALID},  // file move operation
     {EV_INVALID, {"add", "add1fg"}, EV_INVALID},        // file move operation
     {EV_EH_VERIFY_UPDATE, {"DefaultFG", "update1fg", "add1fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"DefaultFG", "update1fg", "add1fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 1: Update of one Software Cluster (update two fgs, remove one fg, add one fg)
    // Result: Sw Cluster is updated successfully
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "update2fg", "remove1fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_INVALID, {"remove", "remove1fg"}, EV_INVALID},  // file move operation
     {EV_INVALID, {"add", "add1fg"}, EV_INVALID},        // file move operation
     {EV_EH_VERIFY_UPDATE, {"update1fg", "update2fg", "add1fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"update1fg", "update2fg", "add1fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 2: Update of two Software Cluster
    // Result: Sw Clusters are updated successfully
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"DefaultFG", "update1fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_EH_PREPARE_UPDATE, {"update2fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {"DefaultFG", "update1fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {"update2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"DefaultFG", "update1fg", "update2fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 3: Update two fgs, but then rollback after verify.
    // Result: Rollback update is successful
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "update2fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {"update1fg", "update2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_PREPARE_ROLLBACK, {"update1fg", "update2fg"}, EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {"update1fg", "update2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"update1fg", "update2fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 4: Update two fgs, but then rollback after verify.
    //       In this case, we simulate a bug in UpdateRequestIF, where PrepareRollback does not reset
    //       the VerifyUpdate fg list. It should work nonetheless.
    // Result: Rollback update is succesfull
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "update2fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {"update1fg", "update2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_PREPARE_ROLLBACK, {"update1fg", "update2fg"}, EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {"update1fg", "update2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"update1fg", "update2fg", "update1fg", "update2fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 5: Adding a software function cluster
    // Result: Sw cluster is installed successfully
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_INVALID, {"add", "add1fg"}, EV_INVALID},  // file move operation
     {EV_INVALID, {"add", "add2fg"}, EV_INVALID},  // file move operation
     {EV_EH_VERIFY_UPDATE, {"add1fg", "add2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"add1fg", "add2fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 6: Removing a software cluster
    // Result: Sw cluster is removed successfully
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "update2fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_INVALID, {"remove", "update1fg"}, EV_INVALID},  // file move operation
     {EV_INVALID, {"remove", "update2fg"}, EV_INVALID},  // file move operation
     {EV_EH_STOP_UPDATE, {}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 7: PrepareUpdate without any function groups while installing new software cluster
    // Result: Request is accepted and sw cluster is added
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_INVALID, {"add", "add1fg"}, EV_INVALID},  // file move operation
     {EV_EH_VERIFY_UPDATE, {"add1fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"add1fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 8: VerifyUpdate without any function groups while updating software cluster
    // Result: Request is accepted and sw cluster is updated successfully
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "update2fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {"update1fg", "update2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"update1fg", "update2fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 9: PrepareRollback without any function groups while reverting a software cluster update
    // Result: Request is accepted and sw cluster update is restored successfully
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_ROLLBACK, {}, EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS},
     {EV_EH_PREPARE_ROLLBACK, {"update1fg", "update2fg"}, EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {"update1fg", "update2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"update1fg", "update2fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 10: StopUpdate without any function groups while update of a software cluster
    // Result: Request is accepted and sw cluster is updated successfully
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "update2fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {"update1fg", "update2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 11: All steps without any function groups
    // Result: All requests are accepted
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_PREPARE_ROLLBACK, {}, EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 12: PrepareUpdate with a non-existing function group while update of a software cluster
    // Result: Request is rejected and update is failed
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "UnknownFG", "update2fg"}, EV_EH_PREPARE_UPDATE_FAILURE},
     {EV_EH_STOP_UPDATE, {}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 13: VerifyUpdate with a non-existing function group while adding a software cluster
    // Result: Request is rejected and update is failed
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "update2fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {"update1fg", "UnknownFG", "update2fg"}, EV_EH_VERIFY_UPDATE_FAILURE},
     {EV_EH_PREPARE_ROLLBACK, {"update1fg", "UnknownFG", "update2fg"}, EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE},
     {EV_EH_PREPARE_ROLLBACK, {}, EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 14: PrepareRollback with a non-existing function group while reverting an software cluster upgrade
    // Result: Request is rejected
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_ROLLBACK, {"update1fg", "UnknownFG", "update2fg"}, EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE},
     {EV_EH_STOP_UPDATE, {}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 15: Update a sw cluster that contains a function group without an external interface.
    // Result: Sw Cluster is updated successfully
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "nointerfacefg", "update2fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {"update1fg", "nointerfacefg", "update2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"update1fg", "nointerfacefg", "update2fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 16: Rollback a sw cluster update that contains a function group without an external interface.
    // Result: Rollback is successful
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_ROLLBACK, {"update1fg", "nointerfacefg", "update2fg"}, EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS},
     {EV_EH_VERIFY_UPDATE, {"update1fg", "nointerfacefg", "update2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"update1fg", "nointerfacefg", "update2fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 17: Remove a function group that does not have an external interface in one update session then add it in
    // next
    // Result: Both update sessions are successful
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "nointerfacefg", "update2fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_INVALID, {"remove", "nointerfacefg"}, EV_INVALID},  // file move operation
     {EV_EH_VERIFY_UPDATE, {"update1fg", "update2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"update1fg", "update2fg"}, EV_EH_STOP_UPDATE_SUCCESS},
     {EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "update2fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_INVALID, {"add", "nointerfacefg"}, EV_INVALID},  // file move operation
     {EV_EH_VERIFY_UPDATE, {"update1fg", "nointerfacefg", "update2fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"update1fg", "nointerfacefg", "update2fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 18: StartUpdate when update is already active.
    // Result: Request is rejected
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_REQ_NOK},
     {EV_EH_STOP_UPDATE, {}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 19: StartUpdate when OSM is not in appropriate state
    // Result: Request is rejected
    {{EV_INVALID, {"osm", "calibrate"}, EV_INVALID},  // send osm to Calibrate state
     {EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_REQ_NOK}},

    // Case 20: StartUpdate then StopUpdate
    // Result: Requests are accepted
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK}, {EV_EH_STOP_UPDATE, {}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 21: Update session one after another
    //        In initial session one FG is removed fro a sw cluster, in second session another FG is added to it
    // Result: Both update sessions are successful
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "remove1fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_INVALID, {"remove", "remove1fg"}, EV_INVALID},  // file move operation
     {EV_EH_VERIFY_UPDATE, {"update1fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"update1fg"}, EV_EH_STOP_UPDATE_SUCCESS},
     {EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_INVALID, {"add", "add1fg"}, EV_INVALID},  // file move operation
     {EV_EH_VERIFY_UPDATE, {"update1fg", "add1fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"update1fg", "add1fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 22: VerifyUpdate fails due to missing plugin file while updating a sw cluster
    //        Remove an FG and install a new one without plugin file, then revert the update
    // Result: VerifyUpdate step fails, reverting update succeeds
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_EH_PREPARE_UPDATE, {"update1fg", "remove1fg"}, EV_EH_PREPARE_UPDATE_SUCCESS},
     {EV_INVALID, {"remove", "remove1fg"}, EV_INVALID},    // file move operation
     {EV_INVALID, {"addToConfig", "add1fg"}, EV_INVALID},  // defined in config but plugin file is not present
     {EV_EH_VERIFY_UPDATE, {"update1fg", "add1fg"}, EV_EH_VERIFY_UPDATE_FAILURE},
     {EV_EH_PREPARE_ROLLBACK, {"update1fg", "add1fg"}, EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE},  // undefined behaviour!
     {EV_INVALID, {"add", "remove1fg"}, EV_INVALID},                                            // file move operation
     {EV_EH_VERIFY_UPDATE, {"update1fg", "remove1fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_EH_STOP_UPDATE, {"update1fg", "remove1fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 23:  PrepareRollback fails due to missing plugin file
    // Result: PrepareRollback step fails
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_INVALID, {"addToConfig", "add1fg"}, EV_INVALID},  // defined in config but plugin file is not present
     {EV_EH_PREPARE_ROLLBACK, {"add1fg"}, EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE},  // undefined behaviour!
     {EV_EH_STOP_UPDATE, {}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 24: PrepareUpdate fails due to failure to send FG to Off while updating a software cluster
    // Result: PrepareUpdate and PrepareRollback step fails, MachineReset is triggered
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_INVALID, {"rejectStateChange", "update1fg"}, EV_INVALID},  // reject state change
     {EV_EH_PREPARE_UPDATE, {"update1fg", "update2fg"}, EV_EH_PREPARE_UPDATE_FAILURE},
     {EV_EH_PREPARE_ROLLBACK, {"update1fg", "update2fg"}, EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE},
     {EV_EH_RESET_MACHINE_SET_FG_STATE, {}, EV_FGM_SET_FG_STATE_SUCCESS}},

    // Case 25: VerifyUpdate fails due to failure to send FG to Verify while intalling a new sw cluster
    // Result: VerifyUpdate and PrepareRollback steps fail, reverting update is successful
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_INVALID, {"add", "add1fg"}, EV_INVALID},                // file move operation
     {EV_INVALID, {"rejectStateChange", "add1fg"}, EV_INVALID},  // reject state change
     {EV_EH_VERIFY_UPDATE, {"add1fg"}, EV_EH_VERIFY_UPDATE_FAILURE},
     {EV_EH_PREPARE_ROLLBACK, {"add1fg"}, EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE},
     {EV_INVALID, {"remove", "add1fg"}, EV_INVALID},  // file move operation
     {EV_EH_STOP_UPDATE, {}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 26: PrepareRollback fails due to failure to send FG to On while updating a sw cluster
    // Result: PrepareRollback step fails, subsequent VerifyUpdate fails as well
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_INVALID, {"rejectStateChange", "update1fg"}, EV_INVALID},  // reject state change
     {EV_EH_PREPARE_ROLLBACK, {"update1fg", "update2fg"}, EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE},
     {EV_INVALID, {"acceptStateChange", "update1fg"}, EV_INVALID},  // accept state change
     {EV_EH_VERIFY_UPDATE, {"update1fg", "update2fg"}, EV_EH_VERIFY_UPDATE_FAILURE},
     {EV_EH_STOP_UPDATE, {"update1fg", "update2fg"}, EV_EH_STOP_UPDATE_SUCCESS}},

    // Case 27: StopUpdate fails due to failure to send FG to On while installing a new function cluster
    // Result: StopUpdate step fails
    {{EV_EH_START_UPDATE, {}, EV_OSM_START_UPDATE_OK},
     {EV_INVALID, {"add", "add1fg"}, EV_INVALID},  // file move operation
     {EV_EH_VERIFY_UPDATE, {"add1fg"}, EV_EH_VERIFY_UPDATE_SUCCESS},
     {EV_INVALID, {"rejectStateChange", "add1fg"}, EV_INVALID},  // reject state change
     {EV_EH_STOP_UPDATE, {"add1fg"}, EV_EH_STOP_UPDATE_FAILURE}},
};

INSTANTIATE_TEST_SUITE_P(Sota_Test_Parameterized_Instantiation, Sota_Test_Parameterized, ::testing::ValuesIn(g_values));
