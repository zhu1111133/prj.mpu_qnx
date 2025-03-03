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
/// @file      tests/VRTE_UT/fsmmachinefgplugin_UT/fsmmachinefgplugin_UT.cpp
/// @brief     Unit test of CFsmMachineFgPlugin
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>

#define private public
#define protected public
#include "fsmmachinefgplugin.hpp"
#undef protected
#undef public

#include "fsmmachinefgimpl.hpp"

#include "mock_base.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/fgm/mock_ifunctiongroup.h"

#include <gtest/gtest.h>

#include <memory>

using ::testing::_;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

class MockCFsmMachineFgImpl
{
public:
    MOCK_CONST_METHOD0(getCurrentState, const char*());
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
};

MockCFsmMachineFgImpl* g_mockImpl = nullptr;

const char* CFsmMachineFgImpl::getCurrentState() const
{
    return g_mockImpl->getCurrentState();
}

void CFsmMachineFgImpl::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    g_mockImpl->acceptEvent(f_event, f_data);
}

void CFsmMachineFgImpl::entryErrorState(void* /*pArg*/) {}
void CFsmMachineFgImpl::entryRestart(void* /*pArg*/) {}
void CFsmMachineFgImpl::entryRestartOS(void* /*pArg*/) {}
void CFsmMachineFgImpl::entryShutdown(void* /*pArg*/) {}
void CFsmMachineFgImpl::entryShutdownOS(void* /*pArg*/) {}
void CFsmMachineFgImpl::entryStartup(void* /*pArg*/) {}
void CFsmMachineFgImpl::exitErrorState(void* /*pArg*/) {}
void CFsmMachineFgImpl::exitRestart(void* /*pArg*/) {}
void CFsmMachineFgImpl::exitRestartOS(void* /*pArg*/) {}
void CFsmMachineFgImpl::exitShutdown(void* /*pArg*/) {}
void CFsmMachineFgImpl::exitShutdownOS(void* /*pArg*/) {}
void CFsmMachineFgImpl::exitStartup(void* /*pArg*/) {}
void CFsmMachineFgImpl::requestShutdown(void* /*pArg*/) {}
void CFsmMachineFgImpl::setTriggerRestart(void* /*pArg*/) {}
void CFsmMachineFgImpl::setTriggerShutdown(void* /*pArg*/) {}

CFsmMachineFgImpl::CFsmMachineFgImpl(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg)
    : m_eh(f_eh)
    , m_fg(f_fg)
    , m_fsm(nullptr)
{
}

CFsmMachineFgImpl::~CFsmMachineFgImpl() {}

CREATE_MOCK_INSTANCE(MockCFsmMachineFgImpl, g_mockImpl);

namespace test
{

class CFsmMachineFgPlugin_Test : public ::testing::Test
{
public:
    CFsmMachineFgPlugin_Test()
        : m_fg(FunctionGroupMachineFG::STM_MACHINEFG_FUNCTIONGROUP)
    {
    }

protected:
    static void TearDownTestCase()
    {
        DELETE_ALL_MOCKS;
    }

    void SetUp() override
    {
        m_plugin = std::make_shared<CFsmMachineFgPlugin>();
    }

    void TearDown() override
    {
        VERIFY_ALL_MOCKS;
    }

    std::shared_ptr<CFsmMachineFgPlugin> m_plugin;
    eh::testing::CMockEventHandler       m_eh;
    testing::CMockIFunctionGroup         m_fg;
};

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern pluginmanager::CIPlugin* plugin_init();
}

TEST_F(CFsmMachineFgPlugin_Test, plugin_init)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

TEST_F(CFsmMachineFgPlugin_Test, acceptEvent_noImpl_noAction)
{
    EXPECT_FALSE(m_plugin->m_impl);
    EXPECT_CALL(*g_mockImpl, acceptEvent(_, _)).Times(0);
    m_plugin->acceptEvent(EV_INVALID, "");
}

TEST_F(CFsmMachineFgPlugin_Test, acceptEvent_implCreated_eventForwarded)
{
    EXPECT_FALSE(m_plugin->m_impl);
    m_plugin->create(m_eh, m_fg);
    EXPECT_TRUE(m_plugin->m_impl);

    EXPECT_CALL(*g_mockImpl, acceptEvent(42, "some-data")).Times(1);
    m_plugin->acceptEvent(42, "some-data");
}

TEST_F(CFsmMachineFgPlugin_Test, destroy_noImpl_noAction)
{
    EXPECT_FALSE(m_plugin->m_impl);
    m_plugin->destroy();
    EXPECT_FALSE(m_plugin->m_impl);
}

TEST_F(CFsmMachineFgPlugin_Test, destroy_implCreated_implDestroyed)
{
    EXPECT_FALSE(m_plugin->m_impl);
    m_plugin->create(m_eh, m_fg);
    EXPECT_TRUE(m_plugin->m_impl);
    m_plugin->destroy();
    EXPECT_FALSE(m_plugin->m_impl);
}

}  // namespace test
}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
