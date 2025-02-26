//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/phmrecoveryactionplugin_UT/phmrecoveryactionplugin_UT.cpp
/// @brief     unit test for phmrecoveryaction plugin
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "extras/plugins/phm/phmrecoveryaction/phmrecoveryactionplugin.hpp"

// The below code is a copy from the generated file "sern_rb_stm.cpp" which is located
// under _build/_gen/ara/phm/recovery_action/InstanceSpecifier. But even with a cmake
// dependency of this unit test to the generator call of vrteb_generate_phm() the
// file "sern_rb_stm.cpp" is not generated at the time the related CMakeLists.txt
// file calls the stm_unittest() build function. So for the moment we use the below
// copy/paste code from "sern_rb_stm.cpp".
#include "ara/core/instance_specifier.h"
namespace ara
{
namespace phm
{
namespace recovery_action
{
namespace rb_stm
{
namespace rootswcomponentprototype_stm
{
namespace swcomponentprototype_stm_phm
{

ara::core::InstanceSpecifier getInstanceSpecifier_PSP_Port() noexcept(false)
{
    const char*                 path{"rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_phm/pSP_Port"};
    const ara::core::StringView pathView{path};
    ara::core::Result<ara::core::InstanceSpecifier> specifier{ara::core::InstanceSpecifier::Create(pathView)};
    assert(specifier.HasValue());
    return specifier.Value();
}

}  // namespace swcomponentprototype_stm_phm
}  // namespace rootswcomponentprototype_stm
}  // namespace rb_stm
}  // namespace recovery_action
}  // namespace phm
}  // namespace ara

// Mocks from STM project
#include "bosch/vrte/stm/pluginmanager/mock_plugin.hpp"
#include "extras/plugins/phm/phmrecoveryaction/mock_phmrecoveryaction.hpp"
// Mocks imported from "stm-generic-lib" package
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
// Mocks imported from "phm-recovery-lib" package
#include "ara/phm/MockRecoveryAction.hpp"

using ::testing::_;
using ::testing::Return;

using namespace bosch::vrte::stm;
using namespace ara::phm::recovery_action::rb_stm::rootswcomponentprototype_stm::swcomponentprototype_stm_phm;

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern bosch::vrte::stm::pluginmanager::CIPlugin* plugin_init();
}
#endif

/// @defgroup PhmRecoveryActionPlugin_UT_Test PhmRecoveryActionPlugin_UT unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: PhmRecoveryActionPlugin_UT
///     :id: TS_UNIT_PhmRecoveryActionPlugin_UT
///     :tags: test_interface
///
///     Test creates and destroy external interfaces instances
///
///     
/// @endverbatim
class PhmRecoveryActionPlugin_UT : public StateManagementTest
{
};

TEST_F(PhmRecoveryActionPlugin_UT, createAndDestroyExternalInterfaces)
{
    eh::CPhmRecoveryActionPlugin                  phmRecoveryActionPlugin;
    eh::CIEventHandlerMockDelegate                eh;
    ecucfg::CIConfigManagerMockDelegate           ecucfg;
    persistency::CIPersistencyHandlerMockDelegate persistency;

    EXPECT_CALL(*bosch::vrte::stm::eh::mockPhmRecoveryActionPtr, ConstructorCalled()).Times(1);

    EXPECT_NO_THROW(phmRecoveryActionPlugin.createExternalInterfaces(eh, ecucfg, persistency));
    // create is second time to check if this is possible. Function will to nothing in this case.
    EXPECT_NO_THROW(phmRecoveryActionPlugin.createExternalInterfaces(eh, ecucfg, persistency));
    EXPECT_NO_THROW(phmRecoveryActionPlugin.destroyExternalInterfaces());
}

#ifndef STM_USES_STATIC_LINKING
TEST_F(PhmRecoveryActionPlugin_UT, plugin_init)
{
    auto plugin = plugin_init();
    EXPECT_NE(nullptr, plugin);
    EXPECT_NO_THROW(delete plugin);
}
#endif
