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
/// @file      tests/VRTE_UT/phmreporterplugin_UT/phmreporterplugin_UT.cpp
/// @brief     Unit test for CPhmReporterPlugin
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CPhmReporterPlugin class.</ts_dd>

#ifdef CM_ACTIVATED
#include "bosch/vrte/stm/cm/mock_componentmanager.hpp"
#endif
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_event.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_plugin.hpp"
#include "phm/phmsupervision/phmreporter.hpp"
#define private public
#include "extras/plugins/phm/phmsupervision/mock_phmreporter.hpp"
#include "phm/phmsupervision/phmreporterplugin.hpp"
#undef private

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

/// @defgroup CPhmReporterPlugin_Test CPhmReporterPlugin unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CPhmReporterPlugin
///     :id: TS_UNIT_CPhmReporterPlugin
///     :tags: test_interface
///
///     Tests initialization, instantiation, and functions of CPhmReporterPlugin interface
///
///     .. doxygengroup:: CPhmReporterPlugin_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class CPhmReporterPlugin : public StateManagementTest
{
};

#ifndef STM_USES_STATIC_LINKING
/// @addtogroup CPhmReporterPlugin_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: initPlugin**
///
/// Description:
///       Initialize plugin
/// Expected Result:
///       Plugin is initialized
///
/// @endverbatim
TEST_F(CPhmReporterPlugin, initPlugin)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

/// @addtogroup CPhmReporterPlugin_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: createExternalInterface**
///
/// Description:
///       Instantiate external interface
/// Expected Result:
///       Interface is initiliazed
///
/// @endverbatim
TEST_F(CPhmReporterPlugin, createExternalInterface)
{
    auto                                pluginHandle = std::make_shared<bosch::vrte::stm::eh::CPhmReporterPlugin>();
    eh::CIEventHandlerMockDelegate      eh;
    ecucfg::CIConfigManagerMockDelegate ecucfg;
    persistency::CIPersistencyHandlerMockDelegate persistency;

    // We do not test the config elements given to the plugin. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    pluginHandle.reset();
}

/// @addtogroup CPhmReporterPlugin_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: destroyExternalInterface**
///
/// Description:
///       Destroy external interface
/// Expected Result:
///       Interface is destroyed
///
/// @endverbatim
TEST_F(CPhmReporterPlugin, destroyExternalInterface)
{
    auto                                pluginHandle = std::make_shared<bosch::vrte::stm::eh::CPhmReporterPlugin>();
    eh::CIEventHandlerMockDelegate      eh;
    ecucfg::CIConfigManagerMockDelegate ecucfg;
    persistency::CIPersistencyHandlerMockDelegate persistency;
    // We do not test the config elements given to the plugin. This is outside the scope of unit test
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    pluginHandle->destroyExternalInterfaces();
    pluginHandle.reset();
}

/// @addtogroup CPhmReporterPlugin_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: createExternalInterface_whenInterfaceIsAlreadyCreated_noThrow**
///
/// Description:
///       Try to create an already created interface
/// Expected Result:
///       No throw
///
/// @endverbatim
TEST_F(CPhmReporterPlugin, createExternalInterface_whenInterfaceIsAlreadyCreated_noThrow)
{
    auto                                pluginHandle = std::make_shared<bosch::vrte::stm::eh::CPhmReporterPlugin>();
    eh::CIEventHandlerMockDelegate      eh;
    ecucfg::CIConfigManagerMockDelegate ecucfg;
    persistency::CIPersistencyHandlerMockDelegate persistency;

    EXPECT_FALSE(pluginHandle->m_impl);
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    EXPECT_TRUE(pluginHandle->m_impl);
    auto old_ptr = pluginHandle->m_impl.get();
    // try once more
    pluginHandle->createExternalInterfaces(eh, ecucfg, persistency);
    EXPECT_EQ(old_ptr, pluginHandle->m_impl.get());
    pluginHandle.reset();
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
