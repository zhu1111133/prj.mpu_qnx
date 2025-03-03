//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility model or design.
//
//*********************************************************************************************************************
/// @file      FVMImpl_T.cpp
/// @brief     Unit test for FVMImpl class
/// @author    VRTE security team
/// @copyright 2021
///

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <fvm/FVMImpl.hpp>

/// @brief Unit Test of class FVMImpl Dummy
///
/// @defgroup TS_FVMIMPLDUMMY_UT FVMImpl Dummy Unit Test Specification
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FVMImplDummy_UT
///      :id: TS_FVMIMPLDUMMY_UT
///      :status: accepted
///      :tests: SWS_CM_11286, SWS_CM_11345, SWS_CM_11287_impl, SWS_CM_11288_impl,SWS_CM_11289_impl, SWS_CM_11290_impl, SWS_CM_11344_impl, SC_FVM_DUMMY 
///      :satisfied_by:
///
///      **Test Scope**
///
///      | The local FVMImpl is only a dummy implementation
///      | This test verify, that FVMImpl is in accordance to AR Spec.
///      | We only verify, that the required APIs are available and callable.
///      | Any real, customer-specific implementation need to be dedicatedly tested.
///
///      **Test Design**
///
///      Usage of all FVM APIs
///
/// @endverbatim

namespace testing
{
namespace FVMImpl_UT
{

class FVMImplDummy_UT : public ::testing::Test
{
};

TEST_F(FVMImplDummy_UT, Initialize)
{
    ara::com::secoc::FVMImpl fvm{};

    auto result = fvm.Initialize();
    ASSERT_TRUE(result.HasValue());
}

TEST_F(FVMImplDummy_UT, GetRxFreshness)
{
    ara::com::secoc::FVMImpl fvm{};
    std::uint16_t dummyFreshnessId = 1U;
    ara::com::secoc::FVContainer dummyFvc{};
    std::uint16_t dummyVerifyAttempts = 1U;

    auto result = fvm.GetRxFreshness(dummyFreshnessId, dummyFvc, dummyVerifyAttempts);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(FVMImplDummy_UT, GetRxFreshnessNegative)
{
    ara::com::secoc::FVMImpl fvm{};
    ara::core::Vector<std::uint16_t> freshnessIds{0x11U, 0x13U};

    for (const auto& freshnessId: freshnessIds)
    {
        ara::com::secoc::FVContainer dummyFvc{};
        std::uint16_t dummyVerifyAttempts = 1U;
        auto result = fvm.GetRxFreshness(freshnessId, dummyFvc, dummyVerifyAttempts);
        ASSERT_FALSE(result.HasValue());
    }
}

TEST_F(FVMImplDummy_UT, GetRxFreshnessRetries)
{
    ara::com::secoc::FVMImpl fvm{};
    std::uint16_t freshnessId = 0x12U;
    ara::com::secoc::FVContainer dummyFvc{};
    std::uint16_t dummyVerifyAttempts = 1U;

    auto result = fvm.GetRxFreshness(freshnessId, dummyFvc, dummyVerifyAttempts);
    ASSERT_FALSE(result.HasValue());
    result = fvm.GetRxFreshness(freshnessId, dummyFvc, dummyVerifyAttempts);
    ASSERT_FALSE(result.HasValue());

    result = fvm.GetRxFreshness(freshnessId, dummyFvc, dummyVerifyAttempts);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(FVMImplDummy_UT, GetTxFreshness)
{
    ara::com::secoc::FVMImpl fvm{};
    std::uint16_t dummyFreshnessId = 1U;

    auto result = fvm.GetTxFreshness(dummyFreshnessId);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(FVMImplDummy_UT, GetTxFreshnessNegative)
{
    ara::com::secoc::FVMImpl fvm{};
    ara::core::Vector<std::uint16_t> freshnessIds{0x11U, 0x13U};

    for (const auto& freshnessId: freshnessIds)
    {
        auto result = fvm.GetTxFreshness(freshnessId);
        ASSERT_FALSE(result.HasValue());
    }
}

TEST_F(FVMImplDummy_UT, GetTxFreshnessRetries)
{
    ara::com::secoc::FVMImpl fvm{};
    std::uint16_t freshnessId = 0x12U;

    auto result = fvm.GetTxFreshness(freshnessId);
    ASSERT_FALSE(result.HasValue());
    result = fvm.GetTxFreshness(freshnessId);
    ASSERT_FALSE(result.HasValue());

    result = fvm.GetTxFreshness(freshnessId);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(FVMImplDummy_UT, SetVerificationStatus)
{
    ara::com::secoc::FVMImpl fvm{};
    std::uint16_t dummyFreshnessId = 1U;
    bosch::vrte::sec::secoc::SecOcStatusResult dummyResult{};

    auto result = fvm.SetVerificationStatus(dummyFreshnessId, dummyResult);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(FVMImplDummy_UT, FVContainer)
{
    ara::com::secoc::FVContainer fvc;

    fvc.length = 1U;
    fvc.value = {1U, 2U};

    // No need to actually check any values, we only verify that we can use them, to verify AR
    // definitions.
    ASSERT_EQ(1, fvc.length);
    ASSERT_THAT(fvc.value, ElementsAre(1U, 2U));
}

} // namespace FVMImpl_UT
} // namespace testing
