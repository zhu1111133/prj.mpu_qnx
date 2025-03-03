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
/// @file      tests/VRTE_UT/triggeroutstatemachineplugin_UT/triggeroutstatemachineplugin_UT.cpp
/// @brief     Unit tests for triggeroutstatemachineplugin
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#include "bosch/vrte/stm/mock_base.hpp"

#include "ara/core/mock_abort.hpp"
#include "ara/per/mock_persistency.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_plugin.hpp"
#include "extras/plugins/external_interfaces/trigger_out_state_machine/mock_triggeroutstatemachine_impl.hpp"
#include "extras/plugins/external_interfaces/trigger_out_state_machine/mock_triggeroutstatemachineinterface_impl.hpp"
#define private public
#include "extras/plugins/external_interfaces/trigger_out_state_machine/trigger_out_state_machine_plugin.cpp"
#undef private

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Return;

ara::sm::skeleton::TriggerOut_StateMachineSkeleton::RegisterGetHandlerReturn
    ara::sm::skeleton::TriggerOut_StateMachineSkeleton::registerGetHandlerReturn;
ara::sm::skeleton::TriggerOut_StateMachineSkeleton::OfferServiceReturn
    ara::sm::skeleton::TriggerOut_StateMachineSkeleton::offerServiceReturn;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class CTriggerOutStateMachinePlugin_UT : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, start()).Times(AnyNumber());
    }

    void TearDown() override
    {
        StateManagementTest::TearDown();
    }

protected:
    CIEventHandlerMockDelegate                            m_eh;
    bosch::vrte::stm::ecucfg::CIConfigManagerMockDelegate m_configmanager;
    persistency::CIPersistencyHandlerMockDelegate         m_persistency;
};

TEST_F(CTriggerOutStateMachinePlugin_UT, ConstructorDestructor_Success)
{
    bosch::vrte::stm::pluginmanager::CIPlugin* plugin = plugin_init();
    ASSERT_TRUE(plugin);
    // check type
    EXPECT_NE(nullptr, dynamic_cast<CTriggerOutStateMachinePlugin*>(plugin));
    delete plugin;
}

TEST_F(CTriggerOutStateMachinePlugin_UT, CreateDestroy)
{
    std::shared_ptr<CTriggerOutStateMachinePlugin> m_obj;
    EXPECT_NO_THROW(m_obj = std::make_shared<CTriggerOutStateMachinePlugin>());
    m_obj->createExternalInterfaces(m_eh, m_configmanager, m_persistency);
    ASSERT_TRUE(m_obj->m_impl);
    auto save_m_impl = m_obj->m_impl.get();
    m_obj->createExternalInterfaces(m_eh, m_configmanager, m_persistency);
    ASSERT_TRUE(m_obj->m_impl);
    // check if "m_impl" was not newly created
    EXPECT_EQ(reinterpret_cast<void*>(m_obj->m_impl.get()),
              reinterpret_cast<bosch::vrte::stm::eh::CIExternalInterface*>(save_m_impl));
    m_obj->destroyExternalInterfaces();
    ASSERT_FALSE(m_obj->m_impl);
    m_obj->createExternalInterfaces(m_eh, m_configmanager, m_persistency);
    EXPECT_TRUE(m_obj->m_impl);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
