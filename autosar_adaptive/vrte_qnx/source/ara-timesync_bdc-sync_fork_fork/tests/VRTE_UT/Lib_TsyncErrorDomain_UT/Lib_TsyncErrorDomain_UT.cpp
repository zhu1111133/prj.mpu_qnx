// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <gtest/gtest.h>

#include "ara/tsync/tsync_error_domain.h"

using namespace ara::tsync;

class TsyncErrorDomainTestFixture : public ::testing::Test {
   protected:
    void SetUp() override {
    }

    void TearDown() override {
    }

    TsyncErrorDomain tsync_error_domain_;
};

class TsyncErrorDomainMessageTestFixture : public TsyncErrorDomainTestFixture,
                                           public ::testing::WithParamInterface<std::tuple<TsyncErrc, std::string>> {};

// Considered test cases:
// kDaemonConnectionLost - returns message about lost connection.
// kTimeCannotSet - returns message that time can't be set.
// kLimitsExceeded - returns message that value out of bounds.
// Any error code which is not part of enum - returns that error code is unknown.
INSTANTIATE_TEST_SUITE_P(TsyncErrorDomainMessageTests, TsyncErrorDomainMessageTestFixture,
                         ::testing::Values(std::make_tuple(TsyncErrc::kDaemonConnectionLost, "Daemon connection lost"),
                                           std::make_tuple(TsyncErrc::kTimeCannotSet, "Time cannot be set"),
                                           std::make_tuple(TsyncErrc::kLimitsExceeded, "value out of bounds"),
                                           std::make_tuple(static_cast<TsyncErrc>(0xFF), "unknown tsync error")));

namespace testing {
namespace lib_tsyncerrordomain_ut {

// Test whether Name return correct name of TSync domain.
TEST_F(TsyncErrorDomainTestFixture, Name_SucessCase_ReturnCorrectName) {
    // Arrange
    char expected_name[] = "tsync";

    // Act
    auto res = tsync_error_domain_.Name();

    // Assert
    ASSERT_TRUE(0 == memcmp(res, expected_name, sizeof(expected_name)));
}

// Test whether Message return correct string for error code. In case if error code is invalid, it would return that the
// error code is unknown.
TEST_P(TsyncErrorDomainMessageTestFixture, Message_DifferentErrorCodes_RetrunCorrectDescription) {
    // Arrange
    auto parameters = GetParam();
    auto& error_code = std::get<0>(parameters);
    auto& expected_result = std::get<1>(parameters);

    // Act
    auto message = tsync_error_domain_.Message(static_cast<ara::core::ErrorDomain::CodeType>(error_code));

    // Assert
    ASSERT_EQ(message, expected_result);
}

// Test whether ThrowAsException throws an exception with correct code.
TEST_F(TsyncErrorDomainTestFixture, ThrowAsException_ValidCase_ThrowsException) {
    // Arrange
    auto error_code = static_cast<ara::core::ErrorCode>(TsyncErrc::kDaemonConnectionLost);

    // Act and assert
    ASSERT_THROW(
        {
            try {
                tsync_error_domain_.ThrowAsException(error_code);
            } catch (const ara::core::Exception& exception) {
                ASSERT_EQ(exception.what(), std::string("Daemon connection lost"));
                throw;
            }
        },
        ara::core::Exception);
}

}  // namespace lib_tsyncerrordomain_ut
}  // namespace testing
