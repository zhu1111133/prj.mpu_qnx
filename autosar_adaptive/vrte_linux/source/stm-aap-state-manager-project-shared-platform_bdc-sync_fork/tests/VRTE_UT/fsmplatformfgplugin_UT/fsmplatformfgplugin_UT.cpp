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
/// @file      tests/VRTE_UT/fsmplatformfgplugin_UT/fsmplatformfgplugin_UT.cpp
/// @brief     Unit test of CFsmPlatformFgPlugin
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>

#define private public
#define protected public
#include "fsmplatformfgplugin.hpp"
#undef protected
#undef public

#include "fsmplatformfgimpl.hpp"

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

class MockCFsmPlatformFgImpl
{
public:
    MOCK_CONST_METHOD0(getCurrentState, const char*());
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
};

MockCFsmPlatformFgImpl* g_mockImpl = nullptr;

const char* CFsmPlatformFgImpl::getCurrentState() const
{
    return g_mockImpl->getCurrentState();
}

void CFsmPlatformFgImpl::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    g_mockImpl->acceptEvent(f_event, f_data);
}

void CFsmPlatformFgImpl::entryPlatformFunctionGroupVerify(void* /*pArg*/) {}
void CFsmPlatformFgImpl::entryPlatformFunctionGroupOff(void* /*pArg*/) {}
void CFsmPlatformFgImpl::entryPlatformFunctionGroupOn(void* /*pArg*/) {}
void CFsmPlatformFgImpl::entryErrorState(void* /*pArg*/) {}
void CFsmPlatformFgImpl::exitPlatformFunctionGroupVerify(void* /*pArg*/) {}
void CFsmPlatformFgImpl::exitPlatformFunctionGroupOff(void* /*pArg*/) {}
void CFsmPlatformFgImpl::exitPlatformFunctionGroupOn(void* /*pArg*/) {}
void CFsmPlatformFgImpl::exitErrorState(void* /*pArg*/) {}
void CFsmPlatformFgImpl::requestSetStateVerify(void* /*pArg*/) {}
void CFsmPlatformFgImpl::requestSetStateOff(void* /*pArg*/) {}
void CFsmPlatformFgImpl::requestSetStateOn(void* /*pArg*/) {}

CFsmPlatformFgImpl::CFsmPlatformFgImpl(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg)
    : m_eh(f_eh)
    , m_fg(f_fg)
    , m_fsm(nullptr)
{
}

CFsmPlatformFgImpl::~CFsmPlatformFgImpl() {}

CREATE_MOCK_INSTANCE(MockCFsmPlatformFgImpl, g_mockImpl);

namespace test
{

class CFsmPlatformFgPlugin_Test : public ::testing::Test
{
public:
    CFsmPlatformFgPlugin_Test()
        : m_fg(FuncGroupPlatformFunctionGroup::STM_PLATFORMFUNCTIONGROUP_FUNCTIONGROUP)
    {
    }

protected:
    static void TearDownTestCase()
    {
        DELETE_ALL_MOCKS;
    }

    void SetUp() override
    {
        m_plugin = std::make_shared<CFsmPlatformFgPlugin>();
    }

    void TearDown() override
    {
        VERIFY_ALL_MOCKS;
    }

    std::shared_ptr<CFsmPlatformFgPlugin> m_plugin;
    eh::testing::CMockEventHandler        m_eh;
    testing::CMockIFunctionGroup          m_fg;
};

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern pluginmanager::CIPlugin* plugin_init();
}

TEST_F(CFsmPlatformFgPlugin_Test, plugin_init)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

TEST_F(CFsmPlatformFgPlugin_Test, acceptEvent_noImpl_noAction)
{
    EXPECT_FALSE(m_plugin->m_impl);
    EXPECT_CALL(*g_mockImpl, acceptEvent(_, _)).Times(0);
    m_plugin->acceptEvent(EV_INVALID, "");
}

TEST_F(CFsmPlatformFgPlugin_Test, acceptEvent_implCreated_eventForwarded)
{
    EXPECT_FALSE(m_plugin->m_impl);
    m_plugin->create(m_eh, m_fg);
    EXPECT_TRUE(m_plugin->m_impl);

    EXPECT_CALL(*g_mockImpl, acceptEvent(42, "some-data")).Times(1);
    m_plugin->acceptEvent(42, "some-data");
}

TEST_F(CFsmPlatformFgPlugin_Test, destroy_noImpl_noAction)
{
    EXPECT_FALSE(m_plugin->m_impl);
    m_plugin->destroy();
    EXPECT_FALSE(m_plugin->m_impl);
}

TEST_F(CFsmPlatformFgPlugin_Test, destroy_implCreated_implDestroyed)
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
