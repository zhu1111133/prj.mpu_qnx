//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2020-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <ara/core/initialization.h>
#include <gtest/gtest.h>

using namespace ara::core;

extern void lib_name_1();
extern void lib_name_2();

/// @traceid{SWS_CORE_10001}
TEST(InitDeinit_BT, Init) {
    // calling this here so the linker won't remove the shared object
    lib_name_1();
    lib_name_2();
    EXPECT_DEATH({Initialize();}, "Explicit Abort Operation: \\[core-types\\]\\[Initialization-Framework\\]\\[FATAL\\] Duplicate 'lib_init_dup_feature_x' shared object was added to the features-vector, aborting!");
}
