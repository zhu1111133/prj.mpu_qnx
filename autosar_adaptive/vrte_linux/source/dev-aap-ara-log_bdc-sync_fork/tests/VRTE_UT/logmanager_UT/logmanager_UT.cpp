//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2020-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "core/log_manager.h"

using namespace bosch::vrte::log;

TEST(LogManager_UT, GetLogManager_ReturnsSameLogManagerInstance_CalledMultipleTimes) {
    // Arrange & Act
    auto& lm1 = GetLogManager();
    auto& lm2 = GetLogManager();

    // Assert
    EXPECT_EQ(&lm1, &lm2);
}
