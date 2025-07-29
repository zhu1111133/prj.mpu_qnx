//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================
#include "common/ExcludeCoverageAdapter.h"
EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "core/log_config_flatcfg.h"
EXCLUDE_COVERAGE_END
#include "core/log_manager.h"

#define xstr(s) str_(s)
#define str_(s) #s

using ::testing::_;

using namespace ara::core;
using namespace bosch::vrte::log;

/// @brief LogManagerBase_Ext class Unit-Tests
///
/// @page LogManagerBaseExtUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogManagerBase_Ext_UT
///    :id: TS_UT_LogManagerBaseExt
///    :status: accepted
///    :tests: SC_LOG_CORE
///    :satisfied_by: UT_TESTFILE_LOGMANAGER_BASE_EXT
///    :tags: test_interface, no_test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::LogManagerBase` class and its methods are validated for the logical correctness of their implementation.
///    - A ``LogManager`` instance is created after loading a valid LOG flat-configuration to check whether it is read in by the object created.
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
///    3. The requirements-based tests are performed on SWE.6 i.e Binary test level, and hence excluded from this unit-test.
///
///@endverbatim

namespace logmanagerbase_ext_ut {

TEST(LogManagerBase_Ext_UT, LogManagerBase_LoadFlatCfg_Success) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);

    // Act
    auto lm = std::make_unique<LogManager>();

    EXPECT_TRUE(lm->IsConfigLoaded());
}

} //namespace logmanagerbase_ext_ut
