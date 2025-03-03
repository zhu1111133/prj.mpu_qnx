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
/// @file      tests/VRTE_UT/ecuresetrequestplugin_UT/ecuresetrequestplugin_UT.cpp
/// @brief     Unit test of CEcuResetRequestPlugin
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CEcuResetRequestPlugin class.</ts_dd>
#include "ara/diag/mock_ecureset.hpp"
#define private public
#include "external_interfaces/ecureset_request/ecuresetrequestplugin.hpp"
#undef private
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"

#define private public
#define protected public
#include "external_interfaces/ecureset_request/ecuresetrequestimpl.hpp"
#undef protected
#undef private
#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.hpp"
#include <gtest/gtest.h>

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern bosch::vrte::stm::pluginmanager::CIPlugin* plugin_init();
}
#endif

#define LOG_INFO                                                                                                       \
    ::bosch::vrte::stm::CLogger({::bosch::vrte::stm::CLogger::LogLevel::Info,                                          \
                                 ::bosch::vrte::stm::CLogger::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __func__}) \
        .getStream

#define LOG_FATAL LOG_INFO
#define LOG_ERROR LOG_INFO
#define LOG_WARN LOG_INFO
#define LOG_DEBUG LOG_INFO
#define LOG_VERBOSE LOG_INFO

#include "bosch/vrte/stm/mock_cthread.hpp"

#define CThread MockCThread
#include <bosch/vrte/exm/Thread.hpp>
#undef CThread

#include "extras/plugins/external_interfaces/ecureset_request/ecuresetrequestimpl.cpp"

using ::testing::_;
using ::testing::Return;

bool startThreadReturn = true;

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
TEST(CEcuResetRequestPlugin, initPlugin)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

class CEcuResetRequestPlugin_Test : public StateManagementTest
{
public:
    eh::CIEventHandlerMockDelegate      m_eh;
    ecucfg::CIConfigManagerMockDelegate m_ecucfg;
};

/// <dt>Description</dt><dd>Instantiate external interface</dd>
/// <dt>Expected result</dt><dd>Interface is initiliazed</dd>
TEST_F(CEcuResetRequestPlugin_Test, createExternalInterface)
{
    auto                                          pluginHandle = std::make_shared<CEcuResetRequestPlugin>();
    persistency::CIPersistencyHandlerMockDelegate persistency;
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ara::diag::g_MockEcuResetPtr, Offer).Times(1);

    // We do not test the config elements given to the wrapper. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(m_eh, m_ecucfg, persistency);
    pluginHandle.reset();
}

/// <dt>Description</dt><dd>Destroy external interface</dd>
/// <dt>Expected result</dt><dd>Interface is destroyed</dd>
TEST_F(CEcuResetRequestPlugin_Test, destroyExternalInterface)
{
    auto                                          pluginHandle = std::make_shared<CEcuResetRequestPlugin>();
    persistency::CIPersistencyHandlerMockDelegate persistency;

    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ara::diag::g_MockEcuResetPtr, Offer).Times(1);

    // We do not test the config elements given to the wrapper. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(m_eh, m_ecucfg, persistency);
    pluginHandle->destroyExternalInterfaces();

    pluginHandle = nullptr;
}

/// <dt>Description</dt><dd>Try to create an already created interface</dd>
/// <dt>Expected result</dt><dd>No throw</dd>
TEST_F(CEcuResetRequestPlugin_Test, createExternalInterface_whenInterfaceIsAlreadyCreated_noThrow)
{
    auto                                          pluginHandle = std::make_shared<CEcuResetRequestPlugin>();
    persistency::CIPersistencyHandlerMockDelegate persistency;
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ara::diag::g_MockEcuResetPtr, Offer).Times(1);

    // We do not test the config elements given to the wrapper. This is outside the scope of unit test
    EXPECT_FALSE(pluginHandle->m_impl);
    pluginHandle->createExternalInterfaces(m_eh, m_ecucfg, persistency);
    EXPECT_TRUE(pluginHandle->m_impl);
    // try once more
    EXPECT_NO_THROW(pluginHandle->createExternalInterfaces(m_eh, m_ecucfg, persistency));
    EXPECT_TRUE(pluginHandle->m_impl);
    pluginHandle.reset();
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
