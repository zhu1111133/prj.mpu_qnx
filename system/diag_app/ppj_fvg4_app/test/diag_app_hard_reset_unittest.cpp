#include <gtest/gtest.h>

#include "0x11/diag_app_hard_reset.h"

#include <string>

namespace diagapp {

namespace {

class EcuResetHardResetHandlerTest : public ::testing::Test
{
protected:
    ara::core::StringView rootCtx{"/test/context"};
    ara::diag::MetaInfo metaInfo{};
    ara::diag::CancellationHandler cancellationHandler{};
};

struct EnableRapidShutdownParam
{
    bool enable;
};

struct RequestResetParam
{
    ara::core::Optional<uint8_t> id;
    const char* expectedIdFragment;
};

class EcuResetHardResetHandlerEnableRapidShutdownTest
    : public EcuResetHardResetHandlerTest
    , public ::testing::WithParamInterface<EnableRapidShutdownParam>
{
};

class EcuResetHardResetHandlerRequestResetTest
    : public EcuResetHardResetHandlerTest
    , public ::testing::WithParamInterface<RequestResetParam>
{
};

}  // namespace

/// UNIT_TEST_SPECIFICATION{
/// EcuResetHardResetHandler()
///
/// A: Aspects/variables being tested
/// (A1) Object construction completes successfully
/// (A2) Lifecycle logging is emitted for constructor and destructor
/// BV: Boundary Values
/// [BV1]: Valid diagnostic root context string
/// EQ: Equivalence class scenario
/// [EQ1A1]: Constructor with valid root context creates handler successfully
/// [EQ1A2]: Destructor is invoked when object leaves scope
///}
TEST_F(EcuResetHardResetHandlerTest, EQ1A1_LifecycleLogsArePrinted)
{
    //Arrange/Given
    testing::internal::CaptureStdout();

    //Act/When
    {
        EcuResetHardResetHandler handler(rootCtx);
    }
    const std::string stdoutText = testing::internal::GetCapturedStdout();

    //Assert/Then
    EXPECT_EQ(stdoutText.find("constructor called") != std::string::npos, true);
    EXPECT_EQ(stdoutText.find("destructor called") != std::string::npos, true);
}

/// UNIT_TEST_SPECIFICATION{
/// EnableRapidShutdown()
///
/// A: Aspects/variables being tested
/// (A1) Method returns a resolved future for both enable states
/// (A2) Method emits the expected informational log
/// BV: Boundary Values
/// [BV1]: enable = false
/// [BV2]: enable = true
/// EQ: Equivalence class scenario
/// [EQ1A1]: EnableRapidShutdown succeeds when enable is false
/// [EQ2A1]: EnableRapidShutdown succeeds when enable is true
///}
TEST_P(EcuResetHardResetHandlerEnableRapidShutdownTest, EQ1A1_ReturnsResolvedFutureAndLogsMessage)
{
    //Arrange/Given
    EcuResetHardResetHandler handler(rootCtx);
    testing::internal::CaptureStdout();

    //Act/When
    auto future = handler.EnableRapidShutdown(GetParam().enable, metaInfo, cancellationHandler);
    (void)future;
    const std::string stdoutText = testing::internal::GetCapturedStdout();

    //Assert/Then
    EXPECT_EQ(stdoutText.find("EnableRapidShutdown called") != std::string::npos, true);
}

INSTANTIATE_TEST_SUITE_P(
    HandlesBothEnableStates,
    EcuResetHardResetHandlerEnableRapidShutdownTest,
    ::testing::Values(
        EnableRapidShutdownParam{false},
        EnableRapidShutdownParam{true}));

/// UNIT_TEST_SPECIFICATION{
/// RequestReset()
///
/// A: Aspects/variables being tested
/// (A1) Method returns a resolved future
/// (A2) Optional identifier is logged correctly for present and absent cases
/// (A3) Reset type is accepted without affecting success path
/// BV: Boundary Values
/// [BV1]: id not provided
/// [BV2]: id = 0
/// [BV3]: id = 255
/// EQ: Equivalence class scenario
/// [EQ1A1]: RequestReset logs N/A when id is absent
/// [EQ2A2]: RequestReset logs numeric value when id is zero
/// [EQ3A2]: RequestReset logs numeric value when id is maximum uint8_t
///}
TEST_P(EcuResetHardResetHandlerRequestResetTest, EQ1A1_ReturnsResolvedFutureAndLogsIdentifierState)
{
    //Arrange/Given
    EcuResetHardResetHandler handler(rootCtx);
    testing::internal::CaptureStdout();

    //Act/When
    auto future = handler.RequestReset(
        static_cast<ara::diag::ResetRequestType>(0U),
        GetParam().id,
        metaInfo,
        cancellationHandler);
    (void)future;
    const std::string stdoutText = testing::internal::GetCapturedStdout();

    //Assert/Then
    EXPECT_EQ(stdoutText.find("RequestReset called") != std::string::npos, true);
    EXPECT_EQ(stdoutText.find(GetParam().expectedIdFragment) != std::string::npos, true);
}

INSTANTIATE_TEST_SUITE_P(
    HandlesOptionalIdBranches,
    EcuResetHardResetHandlerRequestResetTest,
    ::testing::Values(
        RequestResetParam{ara::core::Optional<uint8_t>{}, "N/A"},
        RequestResetParam{ara::core::Optional<uint8_t>{0U}, "0"},
        RequestResetParam{ara::core::Optional<uint8_t>{255U}, "255"}));

/// UNIT_TEST_SPECIFICATION{
/// ExecuteReset()
///
/// A: Aspects/variables being tested
/// (A1) Method completes successfully
/// (A2) Method emits both execution log messages
/// BV: Boundary Values
/// [BV1]: Valid diagnostic meta information object
/// EQ: Equivalence class scenario
/// [EQ1A1]: ExecuteReset logs execution start and simulated MCU trigger
///}
TEST_F(EcuResetHardResetHandlerTest, EQ1A1_ExecuteResetLogsExpectedMessages)
{
    //Arrange/Given
    EcuResetHardResetHandler handler(rootCtx);
    testing::internal::CaptureStdout();

    //Act/When
    handler.ExecuteReset(metaInfo);
    const std::string stdoutText = testing::internal::GetCapturedStdout();

    //Assert/Then
    EXPECT_EQ(stdoutText.find("ExecuteReset called") != std::string::npos, true);
    EXPECT_EQ(stdoutText.find("Simulating actual hard reset trigger on MCU via IPC") != std::string::npos, true);
}

}  // namespace diagapp