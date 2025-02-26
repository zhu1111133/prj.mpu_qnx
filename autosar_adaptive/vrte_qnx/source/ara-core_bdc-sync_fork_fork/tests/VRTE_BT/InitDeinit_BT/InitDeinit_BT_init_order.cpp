//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <ara/core/initialization.h>
#include <gtest/gtest.h>

#include "InitDeinit_BT_init_order_globals.h"

using namespace ara::core;

extern void lib_name_1();
extern void lib_name_2();

bool init_called = false;
bool deinit_called = false;

/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222566}
TEST(InitDeinit_BT, InitDeinitOrder) {
    // calling this here so the linker won't remove the shared object
    lib_name_1();
    lib_name_2();

    auto res = Initialize();
    EXPECT_TRUE(res.HasValue());

    res = Deinitialize();
    EXPECT_TRUE(res.HasValue());
}
