//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/networkstateimplplugin_UT/networkstateimplplugin_UT.cpp
/// @brief     Unit test for NetworkStatePlugin
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the NetworkStatePlugin class.</ts_dd>

#include "ara/core/core_error_domain.h"
#include "ara/core/promise.hpp"
#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.h"
#include "mocks/bosch/vrte/stm/cm/mock_componentmanager.h"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"
#include "network_state_impl.hpp"
#include "network_state_plugin.hpp"

#include <ara/core/vector.h>

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern bosch::vrte::stm::pluginmanager::CIPlugin* plugin_init();
}
#endif

namespace ara
{
namespace nm
{
namespace proxy
{
std::vector<NetworkStateProxy::HandleType>                  NetworkStateProxy::m_instances;
std::shared_ptr<NetworkStateProxy>                          NetworkStateProxy::m_proxyInstance      = nullptr;
ara::com::FindServiceHandler<NetworkStateProxy::HandleType> NetworkStateProxy::m_findServiceHandler = nullptr;
}  // namespace proxy
}  // namespace nm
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

class NetworkStatePluginTest : public ::testing::Test
{

public:
    void SetUp() override
    {
        ara::nm::proxy::NetworkStateProxy::m_proxyInstance = std::make_shared<ara::nm::proxy::NetworkStateProxy>();
    }

    void TearDown() override
    {
        ara::nm::proxy::NetworkStateProxy::m_proxyInstance = nullptr;
    }

    void SetExpectationOnStartFindService(bool f_status = true)
    {
        if (f_status)  // expectation set with return value success
        {
            ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{0};
            EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance), MockStartFindService())
                .Times(1)
                .WillOnce(Return(startFindServiceResult));
        }
        else  // expectation set with error code
        {
            ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{
                ara::core::Result<ara::com::FindServiceHandle>::FromError(
                    ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))};

            EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance), MockStartFindService())
                .Times(1)
                .WillOnce(Return(startFindServiceResult));
        }
    }

protected:
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            ecucfg;
    persistency::testing::CMockIPersistencyHandler persistency;
};

#ifndef STM_USES_STATIC_LINKING
/// <dt>Description</dt><dd>Initialize plugin</dd>
/// <dt>Expected result</dt><dd>Plugin is initialized</dd>
TEST_F(NetworkStatePluginTest, initPlugin)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

/// <dt>Description</dt><dd>Instantiate external interface</dd>
/// <dt>Expected result</dt><dd>Interface is initialized</dd>
TEST_F(NetworkStatePluginTest, createExternalInterface)
{
    EXPECT_CALL(eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(ecucfg, getNmConfig()).Times(1);
    SetExpectationOnStartFindService();

    auto pluginHandle = std::make_shared<NetworkStatePlugin>();
    EXPECT_NE(nullptr, pluginHandle);

    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
}

/// <dt>Description</dt><dd>Destroy external interface</dd>
/// <dt>Expected result</dt><dd>Interface is destroyed</dd>
TEST_F(NetworkStatePluginTest, destroyExternalInterface)
{
    EXPECT_CALL(eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(ecucfg, getNmConfig()).Times(1);
    SetExpectationOnStartFindService();

    auto pluginHandle = std::make_shared<NetworkStatePlugin>();
    EXPECT_NE(nullptr, pluginHandle);

    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    pluginHandle->destroyExternalInterfaces();
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
