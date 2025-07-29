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

using namespace ara::core;

/// @traceid{SWS_CORE_10001}
TEST(InitDeinit_BT, InitEmpty) {
    auto res = Initialize();
    EXPECT_TRUE(res.HasValue());

    res = Deinitialize();
    EXPECT_TRUE(res.HasValue());
}
