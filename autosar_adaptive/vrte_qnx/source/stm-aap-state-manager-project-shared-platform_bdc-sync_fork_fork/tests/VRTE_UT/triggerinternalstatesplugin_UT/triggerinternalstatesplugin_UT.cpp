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
/// @file      tests/VRTE_UT/triggerinternalstatesplugin_UT/triggerinternalstatesplugin_UT.cpp
/// @brief     Unit test of CTriggerInternalStatesPlugin class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/mock_base.hpp"

#include "ara/core/mock_abort.hpp"
#include "ara/per/mock_persistency.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_plugin.hpp"
#ifdef CM_ACTIVATED
#include "bosch/vrte/stm/cm/mock_componentmanager.hpp"
#endif

#define private public
#include "extras/plugins/external_interfaces/trigger_internal_states/triggerinternalstatesplugin.cpp"
#undef private

bosch::vrte::stm::eh::CTriggerInternalStates::CTriggerInternalStates(bosch::vrte::stm::eh::CIEventHandler& f_eh)
    : m_eh(f_eh)
{
}

namespace bosch
{
namespace vrte
{
namespace sm
{
namespace skeleton
{
TriggerIn_GenericSkeletonMock::OfferServiceReturn
    bosch::vrte::sm::skeleton::TriggerIn_GenericSkeletonMock::offerServiceReturn;
}
}  // namespace sm

namespace stm
{

namespace eh
{

class CTriggerInternalStatesPlugin_UT : public StateManagementTest
{
public:
    CIEventHandlerMockDelegate                    m_eh;
    ecucfg::CIConfigManagerMockDelegate           m_ecucfg;
    persistency::CIPersistencyHandlerMockDelegate m_persistency;
};

TEST_F(CTriggerInternalStatesPlugin_UT, ConstructorDestructor)
{
    bosch::vrte::stm::pluginmanager::CIPlugin* plugin = plugin_init();
    ASSERT_TRUE(plugin);
    // check type
    EXPECT_NE(nullptr, dynamic_cast<CTriggerInternalStatesPlugin*>(plugin));
    delete plugin;
}

TEST_F(CTriggerInternalStatesPlugin_UT, CreateDestroy)
{
    std::shared_ptr<CTriggerInternalStatesPlugin> m_obj;
    EXPECT_NO_THROW(m_obj = std::make_shared<CTriggerInternalStatesPlugin>());
    m_obj->createExternalInterfaces(m_eh, m_ecucfg, m_persistency);
    ASSERT_TRUE(m_obj->m_impl);
    auto save_m_impl = m_obj->m_impl.get();
    m_obj->createExternalInterfaces(m_eh, m_ecucfg, m_persistency);
    ASSERT_TRUE(m_obj->m_impl);
    // check if "m_impl" was not newly created
    EXPECT_EQ(m_obj->m_impl.get(), reinterpret_cast<bosch::vrte::stm::eh::CIExternalInterface*>(save_m_impl));
    m_obj->destroyExternalInterfaces();
    ASSERT_FALSE(m_obj->m_impl);
    m_obj->createExternalInterfaces(m_eh, m_ecucfg, m_persistency);
    EXPECT_TRUE(m_obj->m_impl);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
