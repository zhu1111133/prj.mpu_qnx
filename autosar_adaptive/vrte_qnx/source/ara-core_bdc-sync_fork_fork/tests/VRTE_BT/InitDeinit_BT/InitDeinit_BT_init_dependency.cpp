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

#include <ara/core/future_error_domain.h>
#include <ara/core/initialization.h>
#include <gtest/gtest.h>

#include <algorithm>  // otherwise error when calling std::all_of on Linux
#include <atomic>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <vector>

using namespace ara::core;

extern void lib_name_dependency_1();

/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222565}
TEST(InitDeinit_BT, Dependency) {
    // calling this here so the linker won't remove the shared object
    lib_name_dependency_1();
    const Result<void> res = Initialize();
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error().SupportData(),
              static_cast<ErrorDomain::SupportDataType>(CoreInitErrc::kInitDependencyResolutionError));
}
