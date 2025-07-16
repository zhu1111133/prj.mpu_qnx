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
/// @file      tests/VRTE_UT/updaterequestinterfaceplugin_UT/updaterequestinterfaceplugin_UT.cpp
/// @brief     Unit test of updaterequestinterfaceplugin_UT class
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#include "ara/core/mock_abort.hpp"
#include "ara/per/mock_persistency.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_timeout.hpp"
#include "bosch/vrte/stm/mock_timeouttypes.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_plugin.hpp"
#include "extras/plugins/external_interfaces/update_request/mock_updatepersistency.hpp"
#include "extras/plugins/external_interfaces/update_request/mock_updaterequestinterfaceimpl.hpp"

#ifdef CM_ACTIVATED
#include "bosch/vrte/stm/cm/icomponentmanager.hpp"
#endif

#define private public
#include "extras/plugins/external_interfaces/update_request/updaterequestinterfaceplugin.cpp"
#undef private

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// @defgroup Updaterequestinterfaceplugin_Test Updaterequestinterfaceplugin unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Updaterequestinterfaceplugin_UT
///     :id: TS_UNIT_Updaterequestinterfaceplugin_UT
///     :tags: test_interface
///
///     Tests UpdateRequestInterface creation and deletion.
///
/// @endverbatim
class Updaterequestinterfaceplugin_UT : public StateManagementTest
{
public:
    CIEventHandlerMockDelegate                    m_eh;
    ecucfg::CIConfigManagerMockDelegate           m_ecucfg;
    persistency::CIPersistencyHandlerMockDelegate m_persistency;
};

TEST_F(Updaterequestinterfaceplugin_UT, ConstructorDestructor)
{
    pluginmanager::CIPlugin* plugin = plugin_init();
    ASSERT_TRUE(plugin);
    // check type
    EXPECT_NE(nullptr, dynamic_cast<CUpdateRequestPlugin*>(plugin));
    delete plugin;
}

TEST_F(Updaterequestinterfaceplugin_UT, CreateDestroy)
{
    CUpdateRequestPlugin obj{};
    ASSERT_FALSE(obj.m_impl);
    obj.createExternalInterfaces(m_eh, m_ecucfg, m_persistency);
    ASSERT_TRUE(obj.m_impl);
    auto save_m_impl = obj.m_impl.get();
    obj.createExternalInterfaces(m_eh, m_ecucfg, m_persistency);
    ASSERT_TRUE(obj.m_impl);
    // check if "m_impl" was not newly created
    EXPECT_EQ(reinterpret_cast<void*>(obj.m_impl.get()), reinterpret_cast<void*>(save_m_impl));
    obj.destroyExternalInterfaces();
    ASSERT_FALSE(obj.m_impl);
    obj.createExternalInterfaces(m_eh, m_ecucfg, m_persistency);
    EXPECT_TRUE(obj.m_impl);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
