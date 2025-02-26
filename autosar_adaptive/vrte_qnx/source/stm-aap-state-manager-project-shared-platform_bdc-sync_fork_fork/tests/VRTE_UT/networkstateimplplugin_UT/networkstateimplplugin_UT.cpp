//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/networkstateimplplugin_UT/networkstateimplplugin_UT.cpp
/// @brief     Unit test for NetworkStatePlugin
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "extras/plugins/external_interfaces/network_state/mock_network_state_impl.hpp"

#define private public
#define protected public
#include "external_interfaces/network_state/network_state_plugin.hpp"
#undef private
#undef protected

#include "bosch/vrte/stm/mock_logging.hpp"

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Return;

using namespace bosch::vrte::stm;

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern pluginmanager::CIPlugin* plugin_init();
}
#endif

/// @defgroup NetworkStatePlugin_Test NetworkStatePlugin unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: NetworkStatePlugin_Test
///     :id: TS_UNIT_NetworkStatePlugin_Test
///     :tags: test_interface
///
///     Tests NetworkStatePlugin instantiation and functions
///
///     .. doxygengroup:: NetworkStatePlugin_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class NetworkStatePlugin_Test : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }

protected:
    eh::CIEventHandlerMockDelegate                eh;
    ecucfg::CConfigManagerProject                 ecucfg;
    persistency::CIPersistencyHandlerMockDelegate persistency;
    std::shared_ptr<eh::NetworkStatePlugin>       m_networkPlugin;
};

#ifndef STM_USES_STATIC_LINKING
TEST_F(NetworkStatePlugin_Test, pluginInit)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

/// @addtogroup NetworkStatePlugin_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: createExternalInterface**
///
/// Description:
///       Instantiate external interface
/// Expected Result:
///       Interface is initialized
///
/// @endverbatim
TEST_F(NetworkStatePlugin_Test, createExternalInterface)
{
    m_networkPlugin = std::make_shared<eh::NetworkStatePlugin>();
    EXPECT_NE(nullptr, m_networkPlugin);

    m_networkPlugin->createExternalInterfaces(eh, ecucfg, persistency);
}

/// @addtogroup NetworkStatePlugin_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: destroyExternalInterface**
///
/// Description:
///       Destroy external interface
/// Expected Result:
///       Interface is destroyed
///
/// @endverbatim
TEST_F(NetworkStatePlugin_Test, destroyExternalInterface)
{
    m_networkPlugin = std::make_shared<eh::NetworkStatePlugin>();
    EXPECT_NE(nullptr, m_networkPlugin);

    m_networkPlugin->destroyExternalInterfaces();
}

TEST_F(NetworkStatePlugin_Test, createExternalInterface_notNull)
{
    m_networkPlugin = std::make_shared<eh::NetworkStatePlugin>();
    EXPECT_NE(nullptr, m_networkPlugin);

    m_networkPlugin->m_impl = std::make_unique<eh::NetworkStateProxyImpl>(eh, ecucfg);
    m_networkPlugin->createExternalInterfaces(eh, ecucfg, persistency);
}
