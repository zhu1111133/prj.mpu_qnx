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
/// @file      tests/VRTE_UT/diagnosticconversationplugin_UT/diagnosticconversationplugin_UT.cpp
/// @brief     Unit test for CDiagnosticConversationPlugin
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CDiagnosticConversationPlugin class.</ts_dd>

#define private public
#include "diagnosticconversationplugin.hpp"
#undef private

#include "mocks/bosch/vrte/stm/cm/mock_componentmanager.h"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"

#include <ara/core/vector.h>
#include <ara/diag/conversation.h>

#include <gtest/gtest.h>

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern bosch::vrte::stm::pluginmanager::CIPlugin* plugin_init();
}
#endif

namespace ara
{
namespace diag
{
ara::core::Vector<ara::diag::Conversation::ConversationRef> Conversation::m_conversations;
}  // namespace diag
}  // namespace ara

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
TEST(CDiagnosticConversationPlugin, initPlugin)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

/// <dt>Description</dt><dd>Instantiate external interface</dd>
/// <dt>Expected result</dt><dd>Interface is initialized</dd>
TEST(CDiagnosticConversationPlugin, createExternalInterface)
{
    auto pluginHandle = std::make_shared<CDiagnosticConversationPlugin>();
    EXPECT_NE(nullptr, pluginHandle);
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            ecucfg;
    persistency::testing::CMockIPersistencyHandler persistency;
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
}

/// <dt>Description</dt><dd>Destroy external interface</dd>
/// <dt>Expected result</dt><dd>Interface is destroyed</dd>
TEST(CDiagnosticConversationPlugin, destroyExternalInterface)
{
    auto pluginHandle = std::make_shared<CDiagnosticConversationPlugin>();
    EXPECT_NE(nullptr, pluginHandle);
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            ecucfg;
    persistency::testing::CMockIPersistencyHandler persistency;
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    pluginHandle->destroyExternalInterfaces();
}

/// <dt>Description</dt><dd>Try to create an already created interface</dd>
/// <dt>Expected result</dt><dd>No throw</dd>
TEST(CDefaultFgPlugin, createExternalInterface_whenInterfaceIsAlreadyCreated_noThrow)
{
    auto pluginHandle = std::make_shared<CDiagnosticConversationPlugin>();
    EXPECT_NE(nullptr, pluginHandle);
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            ecucfg;
    persistency::testing::CMockIPersistencyHandler persistency;

    EXPECT_FALSE(pluginHandle->m_impl);
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    EXPECT_TRUE(pluginHandle->m_impl);
    // try once more
    EXPECT_NO_THROW(pluginHandle->createExternalInterfaces(eh, ecucfg, persistency));
    EXPECT_TRUE(pluginHandle->m_impl);
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
