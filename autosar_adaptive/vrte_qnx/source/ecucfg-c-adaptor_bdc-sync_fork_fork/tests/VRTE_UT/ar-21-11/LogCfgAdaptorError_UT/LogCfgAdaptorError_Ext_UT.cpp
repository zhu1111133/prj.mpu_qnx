//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <typeinfo>

// clang-format off
#include "mock_throw.h"
// clang-format on
#include "ara/core/core_error_domain.h"
#include "log_cfg_adaptor_error.h"
#include "unmock_throw.h"

using namespace ::testing;
using namespace ara::core;
using namespace bosch::vrte::log::core;

class LogCfgAdaptorErrorDomain_UT : public Test {
   protected:
    LogCfgAdaptorErrorDomain_UT() {
    }

    ~LogCfgAdaptorErrorDomain_UT() override = default;

    // Called before each test
    void SetUp() override {
        is_mocked_terminate_called = false;
    }

    // called after each test
    void TearDown() override {
    }
};

TEST_F(LogCfgAdaptorErrorDomain_UT, ThrowAsException_IsCalledSuccessfully) {
    // Arrange
    ErrorCode const error_code(log_cfg_adaptor_errc::kInitializationError);
    constexpr LogCfgAdaptorErrorDomain cfg_adaptor_error_domain;
    ASSERT_FALSE(is_mocked_terminate_called);

    // Act
    cfg_adaptor_error_domain.ThrowAsException(error_code);

    // Assert
    ASSERT_TRUE(is_mocked_terminate_called);
}
