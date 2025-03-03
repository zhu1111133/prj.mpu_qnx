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
/// @file      tests/VRTE_UT/sehecurstreqplugin_UT/sehecurstreqplugin_UT.cpp
/// @brief     Unit test of CSehEcuRstReqPlugin
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CSehEcuRstReqPlugin class.</ts_dd>
#include "ara/core/mock_abort.hpp"
#include "ara/diag/mock_ecureset.hpp"
#ifdef CM_ACTIVATED
#include "bosch/vrte/stm/cm/mock_componentmanager.hpp"
#endif
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_plugin.hpp"
#define private public
#define protected public
#include "eh/seh_ecuresetrequest/sehecurstreqplugin.hpp"
#undef private
#undef protected
#include "extras/plugins/eh/mock_sehecustreqimpl.hpp"

#include <gtest/gtest.h>

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern bosch::vrte::stm::pluginmanager::CIPlugin* plugin_init();
}
#endif

using ::testing::_;
using ::testing::Return;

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

/// @defgroup CSehEcuRstReqPlugin_Test CSehEcuRstReqPlugin unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CSehEcuRstReqPlugin
///     :id: TS_UNIT_CSehEcuRstReqPlugin
///     :tags: test_interface
///
///     Tests instantiation and initialization of CSehEcuRstReqPlugin.
///
///     .. doxygengroup:: CSehEcuRstReqPlugin_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class CSehEcuRstReqPlugin : public StateManagementTest
{
};

#ifndef STM_USES_STATIC_LINKING
/// @addtogroup CSehEcuRstReqPlugin_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: initPlugin**
///
/// Description:
///       Initialize plugin
/// Expected Result:
///       Plugin is initialized
///
/// @endverbatim
TEST_F(CSehEcuRstReqPlugin, initPlugin)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

/// @addtogroup CSehEcuRstReqPlugin_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: createExternalInterface**
///
/// Description:
///       Instantiate external interface
/// Expected Result:
///       Interface is initiliazed
///
/// @endverbatim
TEST_F(CSehEcuRstReqPlugin, createExternalInterface)
{
    auto                                pluginHandle = std::make_shared<bosch::vrte::stm::eh::CSehEcuRstReqPlugin>();
    eh::CIEventHandlerMockDelegate      eh;
    ecucfg::CIConfigManagerMockDelegate ecucfg;
    persistency::CIPersistencyHandlerMockDelegate persistency;

    // We do not test the config elements given to the wrapper. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    // second call is done to check if the implementation is not created twice
    auto old_impl = pluginHandle->m_impl.get();
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    EXPECT_EQ(old_impl, pluginHandle->m_impl.get());
    pluginHandle.reset();
}

/// @addtogroup CSehEcuRstReqPlugin_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: destroyExternalInterface**
///
/// Description:
///       Destroy external interface
/// Expected Result:
///       Interface is destroyed
///
/// @endverbatim
TEST_F(CSehEcuRstReqPlugin, destroyExternalInterface)
{
    auto                                pluginHandle = std::make_shared<bosch::vrte::stm::eh::CSehEcuRstReqPlugin>();
    eh::CIEventHandlerMockDelegate      eh;
    ecucfg::CIConfigManagerMockDelegate ecucfg;
    persistency::CIPersistencyHandlerMockDelegate persistency;

    // We do not test the config elements given to the wrapper. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    pluginHandle->destroyExternalInterfaces();
    EXPECT_FALSE(pluginHandle->m_impl);
    pluginHandle = nullptr;
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
