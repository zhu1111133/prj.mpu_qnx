//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
#include "viper_imager_omnivision_ox08d10/exposure_control_omnivision_ox08d10.hpp"
#include "imager_omnivision_ox08d10_test_data.hpp"
#include "viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10.hpp"

#include "viper_imager_common/image_histogram.hpp"
#include "gtest/gtest.h"

namespace viper_imager_omnivision_ox08d10
{
namespace test
{
TEST(exposure_control_omnivision_ox08d10, default_exposure_control_parameters)
{
    EXPECT_TRUE(checkExposureControlParameters(
        exposure::getDefaultExposureControlParams_OmnivisionOX08D10(exposure::EContext::ContextA)));
    EXPECT_TRUE(checkExposureControlParameters(
        exposure::getDefaultExposureControlParams_OmnivisionOX08D10(exposure::EContext::ContextB)));
}

TEST(exposure_control_omnivision_ox08d10, control_exposure_vs_by_main)
{
    const vfc::TCArray<vfc::float32_t, 11> exposureTimeMainTests{
        {0.001F, 0.003F, 0.004F, 0.005F, 0.008F, 0.011F, 0.013F, 0.015F, 0.017F, 0.020F, 0.025F}};
    auto       imagerState = test_data_v1_0_8_short::IMAGER_STATE;
    const auto testImager  = COmnivisionOX08D10{imagerState};
    for (vfc::int32_t scenarioIdx = 0; scenarioIdx < exposureTimeMainTests.size(); ++scenarioIdx)
    {
        const vfc::CSI::si_second_f32_t testExposureTimeMain{exposureTimeMainTests[scenarioIdx]};
        const vfc::int32_t              coarseIntegrationTimeVs =
            exposure::controlCoarseIntegrationTimeVs(testImager, testExposureTimeMain);
        EXPECT_LE(coarseIntegrationTimeVs, COmnivisionOX08D10::MAX_COARSE_INTEGRATION_TIME_VS);
        EXPECT_GE(coarseIntegrationTimeVs, COmnivisionOX08D10::MIN_COARSE_INTEGRATION_TIME_VS);

        const auto         exposureTimeVs = testImager.calcExposureTimeVs(coarseIntegrationTimeVs);
        const vfc::int32_t saturationValueHDR =
            testImager.calcSaturationValueHdrNoClipping(testExposureTimeMain, exposureTimeVs);
        EXPECT_LE(saturationValueHDR, static_cast<vfc::int32_t>((1U << testImager.BITDEPTH) - 1U));
    }
}

TEST(exposure_control_omnivision_ox08d10, control_exposure_embedded_histogram_extreme_cases)
{
    for (vfc::int32_t exposureContext = 0; exposureContext < 2; ++exposureContext)
    {
        auto imagerState =
            (exposureContext == 0) ? test_data_v1_0_8_short::IMAGER_STATE : test_data_v1_0_8_long::IMAGER_STATE;
        const auto testImager          = COmnivisionOX08D10{imagerState};
        const auto hdrHistgramBinEdges = vfc::as_span(testImager.state().m_histogramBinEdges0);
        // hdr histogram is stored in the histogram 0
        const vfc::int32_t numhdrHistogramBin = COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0;
        EXPECT_EQ(hdrHistgramBinEdges.size(), numhdrHistogramBin + 1);
        const vfc::int32_t numPixels =
            testImager.getHistogramNumPixels(COmnivisionOX08D10::HDR_EMBEDDED_HISTOGRAM_INDEX);
        auto velocity = vfc::CSI::si_kilometre_per_hour_f32_t{0.0F};
        auto yawRate  = vfc::CSI::si_degree_per_second_f32_t{0.0F};

        auto       histogramBuffer = vfc::TCArray<vfc::uint32_t, numhdrHistogramBin>{};
        auto       histogram       = vfc::as_span(histogramBuffer);
        const auto histogramView   = viper_imager_common::exposure::CHistogramView{
            histogram.as_const(), hdrHistgramBinEdges.as_const(), numPixels};
        const vfc::int32_t saturationBin = viper_imager_common::image_histogram::findBinIndex(
            hdrHistgramBinEdges, static_cast<vfc::uint32_t>(testImager.getSaturationValueHdr()));

        for (vfc::int32_t scenarioIdx = 0; scenarioIdx < 2; ++scenarioIdx)
        {
            switch (scenarioIdx)
            {
            case 0: // dark histogram
            {
                if (exposureContext == 0)
                {
                    imagerState.m_exposureTimeMain = vfc::CSI::si_second_f32_t{0.001F};
                }
                else
                {
                    imagerState.m_exposureTimeMain = vfc::CSI::si_second_f32_t{0.011F};
                }
                histogram[0] = static_cast<vfc::uint32_t>(numPixels);
                break;
            }
            case 1: // saturation
            {
                if (exposureContext == 0)
                {
                    imagerState.m_exposureTimeMain = vfc::CSI::si_second_f32_t{0.011F};
                }
                else
                {
                    imagerState.m_exposureTimeMain = vfc::CSI::si_second_f32_t{0.017F};
                }
                histogram[0]             = 0U;
                histogram[saturationBin] = static_cast<vfc::uint32_t>(numPixels);
                break;
            }
            default:
            {
                VFC_ASSERT(false);
                break;
            }
            }
            imagerState.m_exposureTimeVs = testImager.calcExposureTimeVs(
                exposure::controlCoarseIntegrationTimeVs(testImager, imagerState.m_exposureTimeMain));
            const auto exposureTimeMainOld = testImager.getExposureTimeMain();
            const auto exposureTimeVsOld   = testImager.getExposureTimeVs();
            const auto paramsA =
                exposure::getDefaultExposureControlParams_OmnivisionOX08D10(exposure::EContext::ContextA);
            const auto paramsB =
                exposure::getDefaultExposureControlParams_OmnivisionOX08D10(exposure::EContext::ContextB);
            auto exposureResult = controlExposureHdrHistogram_OmnivisionOX08D10(
                paramsA, paramsB, testImager, histogramView, velocity, yawRate);

            EXPECT_EQ(exposureResult.m_status, 0U);
            if (exposureContext == 0)
            {
                EXPECT_EQ(static_cast<vfc::int32_t>(exposureResult.m_context), 0);
                EXPECT_GE(
                    exposureResult.m_exposureTimeMain.value(), paramsA.m_timeConstraintsMain.m_exposureTimeMin.value());
                EXPECT_LE(
                    exposureResult.m_exposureTimeMain.value(), paramsA.m_timeConstraintsMain.m_exposureTimeMax.value());
                EXPECT_GE(
                    exposureResult.m_exposureTimeVs.value(), paramsA.m_timeConstraintsVs.m_exposureTimeMin.value());
                EXPECT_LE(
                    exposureResult.m_exposureTimeVs.value(), paramsA.m_timeConstraintsVs.m_exposureTimeMax.value());
            }
            else
            {
                EXPECT_EQ(static_cast<vfc::int32_t>(exposureResult.m_context), 1);
                EXPECT_GE(
                    exposureResult.m_exposureTimeMain.value(), paramsB.m_timeConstraintsMain.m_exposureTimeMin.value());
                EXPECT_LE(
                    exposureResult.m_exposureTimeMain.value(), paramsB.m_timeConstraintsMain.m_exposureTimeMax.value());
                EXPECT_GE(
                    exposureResult.m_exposureTimeVs.value(), paramsB.m_timeConstraintsVs.m_exposureTimeMin.value());
                EXPECT_LE(
                    exposureResult.m_exposureTimeVs.value(), paramsB.m_timeConstraintsVs.m_exposureTimeMax.value());
            }
            switch (scenarioIdx)
            {
            case 0: // dark histogram
            {
                EXPECT_GT(exposureResult.m_exposureTimeMain.value(), exposureTimeMainOld.value());
                EXPECT_GE(exposureResult.m_exposureTimeVs.value(), exposureTimeVsOld.value());
                break;
            }
            case 1: // saturation
            {
                EXPECT_LT(exposureResult.m_exposureTimeMain.value(), exposureTimeMainOld.value());
                EXPECT_LE(exposureResult.m_exposureTimeVs.value(), exposureTimeVsOld.value());
                break;
            }
            default:
            {
                assert(false);
                break;
            }
            }
        }
    }
}
TEST(exposure_control_omnivision_ox08d10, control_exposure_error_bits)
{
    for (vfc::int32_t scenarioIdx = 0; scenarioIdx < 1; ++scenarioIdx)
    {
        auto imagerState = test_data_v1_0_8_long::IMAGER_STATE;
        switch (scenarioIdx)
        {
        case 0: // invalid context switch setting
        {
            imagerState.m_isValidContextSwitchSetting = false;
            break;
        }
        default:
        {
            VFC_ASSERT(false);
            break;
        }
        }
        const auto testImager          = COmnivisionOX08D10{imagerState};
        const auto hdrHistgramBinEdges = vfc::as_span(testImager.state().m_histogramBinEdges0);
        // hdr histogram is stored in the histogram 0
        const vfc::int32_t numhdrHistogramBin = COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0;
        EXPECT_EQ(hdrHistgramBinEdges.size(), numhdrHistogramBin + 1);
        const vfc::int32_t numPixels =
            testImager.getHistogramNumPixels(COmnivisionOX08D10::HDR_EMBEDDED_HISTOGRAM_INDEX);

        auto       histogramBuffer = vfc::TCArray<vfc::uint32_t, numhdrHistogramBin>{};
        auto       histogram       = vfc::as_span(histogramBuffer);
        const auto histogramView   = viper_imager_common::exposure::CHistogramView{
            histogram.as_const(), hdrHistgramBinEdges.as_const(), numPixels};
        COmnivisionOX08D10::CEmbeddedStatisticsFormat embeddedStatisticsFormat{};
        embeddedStatisticsFormat.m_bitOffset = 4U;
        const bool isSuccessful              = COmnivisionOX08D10::decodeEmbeddedStatistics(
            test_data_v1_0_8_long::EMBEDDED_STATISTICS_VIEW, embeddedStatisticsFormat, 0, histogram);
        EXPECT_EQ(isSuccessful, true);

        auto       velocity            = vfc::CSI::si_kilometre_per_hour_f32_t{0.0F};
        auto       yawRate             = vfc::CSI::si_degree_per_second_f32_t{0.0F};
        const auto exposureTimeMainOld = testImager.getExposureTimeMain();
        const auto exposureTimeVsOld   = testImager.getExposureTimeVs();

        const auto paramsA = exposure::getDefaultExposureControlParams_OmnivisionOX08D10(exposure::EContext::ContextA);
        const auto paramsB = exposure::getDefaultExposureControlParams_OmnivisionOX08D10(exposure::EContext::ContextB);
        auto       exposureResult = controlExposureHdrHistogram_OmnivisionOX08D10(
            paramsA, paramsB, testImager, histogramView, velocity, yawRate);

        EXPECT_NE(exposureResult.m_status, 0U);
        EXPECT_FLOAT_EQ(exposureResult.m_exposureTimeMain.value(), exposureTimeMainOld.value());
        EXPECT_FLOAT_EQ(exposureResult.m_exposureTimeVs.value(), exposureTimeVsOld.value());
        EXPECT_EQ(static_cast<vfc::int32_t>(exposureResult.m_context), imagerState.m_exposureContext);
        switch (scenarioIdx)
        {
        case 0: // invalid context switch setting
        {
            EXPECT_EQ(
                exposure::isStatusBitSet(
                    exposureResult.m_status,
                    exposure::EExposureControlStatusBit_OmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR),
                true);
            break;
        }
        default:
        {
            assert(false);
            break;
        }
        }
    }
}
} // namespace test
} // namespace viper_imager_omnivision_ox08d10
