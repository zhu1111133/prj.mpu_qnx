//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/updateallowedinterfaceplugin_UT/updateallowedinterfaceplugin_UT.cpp
/// @brief     unit test for updateallowedinterfaceplugin
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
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
#include "extras/plugins/external_interfaces/update_allowed/mock_updateallowedinterfaceimpl.hpp"

#define private public
#include "extras/plugins/external_interfaces/update_allowed/updateallowedinterfaceplugin.cpp"
#undef private

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Return;

namespace ara
{
namespace sm
{
namespace skeleton
{
// Initialization of set-handler hook
UpdateAllowedSetHandler_t UpdateAllowedServiceSkeletonMock::m_updateAllowedGenericSetHandler{nullptr};
struct UpdateAllowedServiceSkeletonMock::UpdateReturn       UpdateAllowedServiceSkeletonMock::updateReturn;
struct UpdateAllowedServiceSkeletonMock::OfferServiceReturn UpdateAllowedServiceSkeletonMock::offerServiceReturn;

}  // namespace skeleton
}  // namespace sm
}  // namespace ara
namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// @defgroup CUpdateAllowedSkeletonPlugin_Test CUpdateAllowedSkeletonPlugin unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CUpdateAllowedSkeletonPlugin_UT
///     :id: TS_UNIT_CUpdateAllowedSkeletonPlugin_UT
///     :tags: test_interface 
///
///     Tests creation and deletion of UpdateAllowedSkeleton plugin 
///
/// @endverbatim

class CUpdateAllowedSkeletonPlugin_UT : public StateManagementTest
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

TEST_F(CUpdateAllowedSkeletonPlugin_UT, ConstructorDestructor_Success)
{
    pluginmanager::CIPlugin* plugin = plugin_init();
    ASSERT_TRUE(plugin);
    // check type
    EXPECT_NE(nullptr, dynamic_cast<CUpdateAllowedPlugin*>(plugin));
    delete plugin;
}

TEST_F(CUpdateAllowedSkeletonPlugin_UT, CreateDestroy)
{
    std::shared_ptr<CUpdateAllowedPlugin> m_obj;
    EXPECT_NO_THROW(m_obj = std::make_shared<CUpdateAllowedPlugin>());
    m_obj->createExternalInterfaces(m_eh, m_configmanager, m_persistency);
    ASSERT_TRUE(m_obj->m_impl);
    auto save_m_impl = m_obj->m_impl.get();
    m_obj->createExternalInterfaces(m_eh, m_configmanager, m_persistency);
    ASSERT_TRUE(m_obj->m_impl);
    // check if "m_impl" was not newly created
    EXPECT_EQ(reinterpret_cast<void*>(m_obj->m_impl.get()), reinterpret_cast<CIExternalInterface*>(save_m_impl));
    m_obj->destroyExternalInterfaces();
    ASSERT_FALSE(m_obj->m_impl);
    m_obj->createExternalInterfaces(m_eh, m_configmanager, m_persistency);
    EXPECT_TRUE(m_obj->m_impl);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
