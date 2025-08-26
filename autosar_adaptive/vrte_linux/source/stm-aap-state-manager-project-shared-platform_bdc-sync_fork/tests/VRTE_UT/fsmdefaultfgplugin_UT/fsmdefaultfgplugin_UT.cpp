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
/// @file      tests/VRTE_UT/fsmdefaultfgplugin_UT/fsmdefaultfgplugin_UT.cpp
/// @brief     Unit test of CFsmDefaultFgPlugin
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>

#define private public
#define protected public
#include "fsmdefaultfgplugin.hpp"
#undef protected
#undef public

#include "fsmdefaultfgimpl.hpp"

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

class MockCFsmDefaultFgImpl
{
public:
    MOCK_CONST_METHOD0(getCurrentState, const char*());
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
};

MockCFsmDefaultFgImpl* g_mockImpl = nullptr;

const char* CFsmDefaultFgImpl::getCurrentState() const
{
    return g_mockImpl->getCurrentState();
}

void CFsmDefaultFgImpl::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    g_mockImpl->acceptEvent(f_event, f_data);
}

void CFsmDefaultFgImpl::entryDefaultFunctionGroupCalibrate(void* /*pArg*/) {}
void CFsmDefaultFgImpl::entryDefaultFunctionGroupVerify(void* /*pArg*/) {}
void CFsmDefaultFgImpl::entryDefaultFunctionGroupOff(void* /*pArg*/) {}
void CFsmDefaultFgImpl::entryDefaultFunctionGroupOn(void* /*pArg*/) {}
void CFsmDefaultFgImpl::entryErrorState(void* /*pArg*/) {}
void CFsmDefaultFgImpl::exitDefaultFunctionGroupCalibrate(void* /*pArg*/) {}
void CFsmDefaultFgImpl::exitDefaultFunctionGroupVerify(void* /*pArg*/) {}
void CFsmDefaultFgImpl::exitDefaultFunctionGroupOff(void* /*pArg*/) {}
void CFsmDefaultFgImpl::exitDefaultFunctionGroupOn(void* /*pArg*/) {}
void CFsmDefaultFgImpl::exitErrorState(void* /*pArg*/) {}
void CFsmDefaultFgImpl::requestSetStateCalibrate(void* /*pArg*/) {}
void CFsmDefaultFgImpl::requestSetStateVerify(void* /*pArg*/) {}
void CFsmDefaultFgImpl::requestSetStateOff(void* /*pArg*/) {}
void CFsmDefaultFgImpl::requestSetStateOn(void* /*pArg*/) {}

CFsmDefaultFgImpl::CFsmDefaultFgImpl(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg)
    : m_eh(f_eh)
    , m_fg(f_fg)
    , m_fsm(nullptr)
{
}

CFsmDefaultFgImpl::~CFsmDefaultFgImpl() {}

CREATE_MOCK_INSTANCE(MockCFsmDefaultFgImpl, g_mockImpl);

namespace test
{

class CFsmDefaultFgPlugin_Test : public ::testing::Test
{
public:
    CFsmDefaultFgPlugin_Test()
        : m_fg(FunctionGroupDefaultFunctionGroup::STM_DEFAULTFUNCTIONGROUP_FUNCTIONGROUP)
    {
    }

protected:
    static void TearDownTestCase()
    {
        DELETE_ALL_MOCKS;
    }

    void SetUp() override
    {
        m_plugin = std::make_shared<CFsmDefaultFgPlugin>();
    }

    void TearDown() override
    {
        VERIFY_ALL_MOCKS;
    }

    std::shared_ptr<CFsmDefaultFgPlugin> m_plugin;
    eh::testing::CMockEventHandler       m_eh;
    testing::CMockIFunctionGroup         m_fg;
};

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern pluginmanager::CIPlugin* plugin_init();
}

TEST_F(CFsmDefaultFgPlugin_Test, plugin_init)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

TEST_F(CFsmDefaultFgPlugin_Test, acceptEvent_noImpl_noAction)
{
    EXPECT_FALSE(m_plugin->m_impl);
    EXPECT_CALL(*g_mockImpl, acceptEvent(_, _)).Times(0);
    m_plugin->acceptEvent(EV_INVALID, "");
}

TEST_F(CFsmDefaultFgPlugin_Test, acceptEvent_implCreated_eventForwarded)
{
    EXPECT_FALSE(m_plugin->m_impl);
    m_plugin->create(m_eh, m_fg);
    EXPECT_TRUE(m_plugin->m_impl);

    EXPECT_CALL(*g_mockImpl, acceptEvent(42, "some-data")).Times(1);
    m_plugin->acceptEvent(42, "some-data");
}

TEST_F(CFsmDefaultFgPlugin_Test, destroy_noImpl_noAction)
{
    EXPECT_FALSE(m_plugin->m_impl);
    m_plugin->destroy();
    EXPECT_FALSE(m_plugin->m_impl);
}

TEST_F(CFsmDefaultFgPlugin_Test, destroy_implCreated_implDestroyed)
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
