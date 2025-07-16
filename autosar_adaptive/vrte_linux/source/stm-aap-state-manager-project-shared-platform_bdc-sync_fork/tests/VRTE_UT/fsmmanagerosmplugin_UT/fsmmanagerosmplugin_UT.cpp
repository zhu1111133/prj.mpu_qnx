//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/fsmmanagerosmplugin_UT/fsmmanagerosmplugin_UT.cpp
/// @brief     Unit test of CFsmDefaultFgPlugin
/// @copyright Robert Bosch GmbH 2022-2023
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>

#define private public
#define protected public
#include "fsmmanagerosmplugin.hpp"
#undef protected
#undef public

#include "fsmmanagerosmimpl.hpp"

#include "mock_base.h"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/osm/mock_ioperationalstatemanager.h"

#include <gtest/gtest.h>

#include <memory>

using ::testing::_;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace osm
{

class MockCFsmManagerOsmImpl
{
public:
    MOCK_CONST_METHOD0(getCurrentState, std::string());
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
};

MockCFsmManagerOsmImpl* g_mockImpl = nullptr;

std::string CFsmManagerOsmImpl::getCurrentState() const
{
    return g_mockImpl->getCurrentState();
}

void CFsmManagerOsmImpl::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    g_mockImpl->acceptEvent(f_event, f_data);
}

void CFsmManagerOsmImpl::EntryCalibrate(void* /*pArg*/) {}
void CFsmManagerOsmImpl::EntryDiagnostic(void* /*pArg*/) {}
void CFsmManagerOsmImpl::EntryDiagnosticReset(void* /*pArg*/) {}
void CFsmManagerOsmImpl::EntryInit(void* /*pArg*/) {}
void CFsmManagerOsmImpl::EntryPrepare_Shutdown(void* /*pArg*/) {}
void CFsmManagerOsmImpl::EntryRun(void* /*pArg*/) {}
void CFsmManagerOsmImpl::EntryShutdown(void* /*pArg*/) {}
void CFsmManagerOsmImpl::EntryUpdate(void* /*pArg*/) {}
void CFsmManagerOsmImpl::ExitCalibrate(void* /*pArg*/) {}
void CFsmManagerOsmImpl::ExitDiagnostic(void* /*pArg*/) {}
void CFsmManagerOsmImpl::ExitDiagnosticReset(void* /*pArg*/) {}
void CFsmManagerOsmImpl::ExitInit(void* /*pArg*/) {}
void CFsmManagerOsmImpl::ExitPrepare_Shutdown(void* /*pArg*/) {}
void CFsmManagerOsmImpl::ExitRun(void* /*pArg*/) {}
void CFsmManagerOsmImpl::ExitUpdate(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vActivateUCMActivity(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vCalibrateEntered(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vDeactivateUCMActivity(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vDiagnosticEntered(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vDiagnosticResetEntered(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vPointOfNoReturnReached(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vPrepareShutdownEntered(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vPrepareShutdownReached(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vRunEntered(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vSendDiagnosticResetReqNOK(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vSendDiagnosticResetReqOK(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vSendStartUpdateReqNOK(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vSetPreventShutdown(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vShutdownEntered(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vShutdownReached(void* /*pArg*/) {}
void CFsmManagerOsmImpl::vUpdateEntered(void* /*pArg*/) {}
bool CFsmManagerOsmImpl::isDiagNotActivated(void* /*pArg*/)
{
    return true;
}
bool CFsmManagerOsmImpl::isPONRnotReached(void* /*pArg*/)
{
    return true;
}
bool CFsmManagerOsmImpl::isUCMNOTActivated(void* /*pArg*/)
{
    return true;
}

CFsmManagerOsmImpl::CFsmManagerOsmImpl(eh::CIEventHandler&        f_eh,
                                       CIOperationalStateManager& f_osm,
                                       const ecucfg::CIConfigManager& /*f_ecucfg*/)
    : m_eh(f_eh)
    , m_osm(f_osm)
    , m_fsm(nullptr)
    , m_prepareShutdownTimeoutThread("OSM_TimeoutThread_Ref", "Prepare_Shutdown_Timeout")
    , m_preventShutdownTimeoutThread("OSM_TimeoutThread_Ref", "Prevent_Shutdown_Timeout")
    , m_delayShutdownTimeoutThread("OSM_TimeoutThread_Ref", "Delay_Shutdown_Timeout")
{
}

CREATE_MOCK_INSTANCE(MockCFsmManagerOsmImpl, g_mockImpl);

namespace testing
{

class CFsmManagerOsmPlugin_Test : public ::testing::Test
{
protected:
    static void TearDownTestCase()
    {
        DELETE_ALL_MOCKS;
    }

    void SetUp() override
    {
        m_plugin = std::make_shared<CFsmManagerOsmPlugin>();
    }

    void TearDown() override
    {
        VERIFY_ALL_MOCKS;
    }

    CMockIOperationalStateManager         m_osm;
    ecucfg::testing::CMockConfigManager   m_ecucfg;
    eh::testing::CMockEventHandler        m_eh;
    std::shared_ptr<CFsmManagerOsmPlugin> m_plugin;
};

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern pluginmanager::CIPlugin* plugin_init();
}

TEST_F(CFsmManagerOsmPlugin_Test, plugin_init)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

TEST_F(CFsmManagerOsmPlugin_Test, acceptEvent_noImpl_noAction)
{
    CFsmManagerOsmPlugin plugin;
    EXPECT_FALSE(plugin.m_impl);
    EXPECT_CALL(*g_mockImpl, acceptEvent(_, _)).Times(0);
    plugin.acceptEvent(EV_INVALID, "");
}

TEST_F(CFsmManagerOsmPlugin_Test, acceptEvent_implCreated_eventForwarded)
{
    EXPECT_FALSE(m_plugin->m_impl);
    m_plugin->create(m_eh, m_osm, m_ecucfg);
    EXPECT_TRUE(m_plugin->m_impl);

    EXPECT_CALL(*g_mockImpl, acceptEvent(42, "some-data"));
    m_plugin->acceptEvent(42, "some-data");
}

TEST_F(CFsmManagerOsmPlugin_Test, destroy_noImpl_noAction)
{
    EXPECT_FALSE(m_plugin->m_impl);
    m_plugin->destroy();
    EXPECT_FALSE(m_plugin->m_impl);
}

TEST_F(CFsmManagerOsmPlugin_Test, destroy_implCreated_implDestroyed)
{
    EXPECT_FALSE(m_plugin->m_impl);
    m_plugin->create(m_eh, m_osm, m_ecucfg);
    EXPECT_TRUE(m_plugin->m_impl);
    m_plugin->destroy();
    EXPECT_FALSE(m_plugin->m_impl);
}

TEST_F(CFsmManagerOsmPlugin_Test, getCurrentState_noImpl_emptyString)
{
    EXPECT_CALL(*g_mockImpl, getCurrentState()).Times(0);
    m_plugin->getCurrentState();
}

TEST_F(CFsmManagerOsmPlugin_Test, getCurrentState_implCreated_getCurrentStateCalled)
{
    CFsmManagerOsmPlugin plugin;
    EXPECT_CALL(*g_mockImpl, getCurrentState());
    plugin.create(m_eh, m_osm, m_ecucfg);
    plugin.getCurrentState();
    plugin.destroy();
}

}  // namespace testing
}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
