//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
#include "viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10.hpp"
#include "viper_imager_omnivision_ox08d10/version.hpp"

#include "imager_omnivision_ox08d10_test_data.hpp"

#include "gtest/gtest.h"

namespace viper_imager_omnivision_ox08d10
{
namespace test
{

namespace
{

void compareImagerStates(const COmnivisionOX08D10::CImagerState& a, const COmnivisionOX08D10::CImagerState& b)
{
    for (vfc::int32_t histIdx = 0; histIdx < COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS; ++histIdx)
    {
        EXPECT_EQ(a.m_histogramRois[histIdx], b.m_histogramRois[histIdx]) << histIdx;
        EXPECT_EQ(a.m_histogramBayerMasks[histIdx], b.m_histogramBayerMasks[histIdx]) << histIdx;
        if (histIdx == 0)
        {
            for (vfc::int32_t idx{0}; idx < COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0 + 1; ++idx)
            {
                ASSERT_EQ(a.m_histogramBinEdges0[idx], b.m_histogramBinEdges0[idx]) << idx;
            }
        }
        else
        {
            for (vfc::int32_t idx{0}; idx < COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK1_4 + 1; ++idx)
            {
                ASSERT_EQ(a.m_histogramBinEdges1_4[histIdx - 1][idx], b.m_histogramBinEdges1_4[histIdx - 1][idx])
                    << idx;
            }
        }
    }
    for (vfc::int32_t idx{0}; idx < COmnivisionOX08D10::NUM_EXPOSURES; ++idx)
    {
        EXPECT_FLOAT_EQ(a.m_analogGains[idx], b.m_analogGains[idx]);
        EXPECT_FLOAT_EQ(a.m_digitalGains[idx], b.m_digitalGains[idx]);
        EXPECT_FLOAT_EQ(a.m_ldrToHdrScaleFactors[idx], b.m_ldrToHdrScaleFactors[idx]);
        EXPECT_EQ(a.m_pedestalsInLdr[idx], b.m_pedestalsInLdr[idx]);
    }
    ASSERT_EQ(a.m_compandingPwl.m_linear.size(), a.m_compandingPwl.m_companded.size());
    ASSERT_EQ(a.m_compandingPwl.m_linear.size(), b.m_compandingPwl.m_linear.size());
    ASSERT_EQ(a.m_compandingPwl.m_companded.size(), b.m_compandingPwl.m_companded.size());
    for (vfc::int32_t idx = 0; idx < a.m_compandingPwl.m_linear.size(); ++idx)
    {
        EXPECT_EQ(a.m_compandingPwl.m_linear[idx], b.m_compandingPwl.m_linear[idx]);
        EXPECT_EQ(a.m_compandingPwl.m_companded[idx], b.m_compandingPwl.m_companded[idx]);
    }

    EXPECT_EQ(a.m_systemClockHz, b.m_systemClockHz);
    EXPECT_EQ(a.m_lineDurationClocks, b.m_lineDurationClocks);
    EXPECT_EQ(a.m_frameDurationLines, b.m_frameDurationLines);
    EXPECT_EQ(a.m_idleTimeLines, b.m_idleTimeLines);
    EXPECT_EQ(a.m_fineIntegrationTimeMain, b.m_fineIntegrationTimeMain);
    EXPECT_EQ(a.m_fineIntegrationTimeVs, b.m_fineIntegrationTimeVs);
    EXPECT_EQ(a.m_frameRate, b.m_frameRate);
    EXPECT_EQ(a.m_coarseIntegrationTimeMain, b.m_coarseIntegrationTimeMain);
    EXPECT_EQ(a.m_coarseIntegrationTimeVs, b.m_coarseIntegrationTimeVs);
    EXPECT_EQ(a.m_frameCount, b.m_frameCount);
    EXPECT_EQ(a.m_isValidContextSwitchSetting, b.m_isValidContextSwitchSetting);
    EXPECT_EQ(a.m_effectiveGroupId, b.m_effectiveGroupId);
    EXPECT_EQ(a.m_exposureControlMode, b.m_exposureControlMode);
    EXPECT_EQ(a.m_virtualChannelMode, b.m_virtualChannelMode);
    EXPECT_EQ(a.m_exposureContext, b.m_exposureContext);
    EXPECT_FLOAT_EQ(a.m_exposureTimeMain.value(), b.m_exposureTimeMain.value());
    EXPECT_FLOAT_EQ(a.m_exposureTimeVs.value(), b.m_exposureTimeVs.value());
    EXPECT_EQ(a.m_temperature, b.m_temperature);
    EXPECT_EQ(a.m_revisionNumber, b.m_revisionNumber);
}

void checkHistogramBinEdges(const vfc::int32_t f_histogramIndex, const vfc::TSpan<const vfc::uint32_t>& f_binEdges)
{
    ASSERT_GE(f_binEdges[0], 0U);
    if (f_histogramIndex == 0)
    {
        ASSERT_GE(f_binEdges.size(), 257U);
    }
    else
    {
        ASSERT_GE(f_binEdges.size(), 65U);
    }

    const vfc::int32_t  numBins{f_binEdges.size() - 1};
    const vfc::uint32_t yKneePoint1 =
        1U << static_cast<vfc::uint32_t>(test_data_v1_0_8_long::HISTOGRAM_CONTROL_POINT1[f_histogramIndex]);
    const vfc::uint32_t yKneePoint2 =
        1U << static_cast<vfc::uint32_t>(test_data_v1_0_8_long::HISTOGRAM_CONTROL_POINT2[f_histogramIndex]);
    const vfc::uint32_t yMax =
        1U << static_cast<vfc::uint32_t>(test_data_v1_0_8_long::HISTOGRAM_BITDEPTHS[f_histogramIndex]);
    EXPECT_EQ(f_binEdges[numBins / 4], yKneePoint1);
    EXPECT_EQ(f_binEdges[numBins / 2], yKneePoint2);
    EXPECT_EQ(f_binEdges[numBins], yMax);
    for (vfc::int32_t idx = 1; idx < numBins + 1; ++idx)
    {
        ASSERT_GT(f_binEdges[idx], f_binEdges[idx - 1]) << idx;
        if (idx <= numBins / 4)
        {
            EXPECT_NEAR(
                static_cast<vfc::int32_t>(f_binEdges[idx] - f_binEdges[idx - 1]),
                static_cast<vfc::int32_t>(yKneePoint1) / (numBins / 4),
                1);
        }
        else if (idx <= numBins / 2)
        {
            EXPECT_NEAR(
                static_cast<vfc::int32_t>(f_binEdges[idx] - f_binEdges[idx - 1]),
                static_cast<vfc::int32_t>(yKneePoint2 - yKneePoint1) / (numBins / 4),
                1);
        }
        else
        {
            EXPECT_NEAR(
                static_cast<vfc::int32_t>(f_binEdges[idx] - f_binEdges[idx - 1]),
                static_cast<vfc::int32_t>(yMax - yKneePoint2) / (numBins / 2),
                1);
        }
    }
}

vfc::int32_t calculateHistogramMean(
    const vfc::TSpan<const vfc::uint32_t>& f_histogram,
    const vfc::TSpan<const vfc::uint32_t>& f_binEdges)
{
    vfc::uint64_t sum{0U};
    vfc::uint64_t pixelCount{0U};
    VFC_ASSERT(f_histogram.size() + 1 == f_binEdges.size());
    for (vfc::int32_t idx{0}; idx < f_histogram.size(); ++idx)
    {
        sum += (f_binEdges[idx] + f_binEdges[idx + 1]) / 2U * static_cast<vfc::uint64_t>(f_histogram[idx]);
        pixelCount += static_cast<vfc::uint64_t>(f_histogram[idx]);
    }
    return static_cast<vfc::int32_t>(sum / pixelCount);
}

bool isExposureControlSequenceEqual(
    const vfc::TSpan<const COmnivisionOX08D10::CRegister>& f_sequence1,
    const vfc::TSpan<const COmnivisionOX08D10::CRegister>& f_sequence2)
{
    for (vfc::int32_t idx{0}; idx < f_sequence1.size(); ++idx)
    {
        if ((f_sequence1[idx].m_address != f_sequence2[idx].m_address) ||
            (f_sequence1[idx].m_value != f_sequence2[idx].m_value))
        {
            return false;
        }
    }
    return true;
}

} // namespace

// The following suppressions are necessary for ASSERT_XXX or EXPECT_XXX e.g. EXPECT_EQ, EXPECT_THAT, ...
// PRQA S QACPP(3902) EOF # Warnings caused by GoogleTest framework. Deviation Record ISOC-FW-GTEST-QACPP-3902
// PRQA S QACPP(4018) EOF # Warnings caused by GoogleTest framework. Deviation Record ISOC-FW-GTEST-QACPP-4018
// PRQA S QACPP(4060) EOF # Warnings caused by GoogleTest framework. Deviation Record ISOC-FW-GTEST-QACPP-4060
// PRQA S QACPP(4061) EOF # Warnings caused by GoogleTest framework. Deviation Record ISOC-FW-GTEST-QACPP-4061
// PRQA S QACPP(4065) EOF # Warnings caused by GoogleTest framework. Deviation Record ISOC-FW-GTEST-QACPP-4065
// PRQA S QACPP(4068) EOF # Warnings caused by GoogleTest framework. Deviation Record ISOC-FW-GTEST-QACPP-4068
// PRQA S QACPP(4608) EOF # Warnings caused by GoogleTest framework. Deviation Record ISOC-FW-GTEST-QACPP-4608

TEST(imager_omnivision_ox08d10, decodeEmbeddedData_test)
{
    using namespace test_data_v1_0_8_long;
    // decode embedded header and check if decoded data is as expected
    auto embeddedHeaderDecoder =
        COmnivisionOX08D10::CEmbeddedHeaderDecoderOnDemand{EMBEDDED_HEADER_VIEW, EMBEDDED_HEADER_FORMAT};

    // test embedded header readout
    EXPECT_EQ(embeddedHeaderDecoder.getFrameCount(), FRAME_COUNT);
    EXPECT_EQ(embeddedHeaderDecoder.getRevisionNumber(), COmnivisionOX08D10::ERevisionNumber::R1D);
    EXPECT_EQ(embeddedHeaderDecoder.getEmbeddedDataMapVersion(), 4);
    EXPECT_EQ(embeddedHeaderDecoder.getEmbeddedDataCustomPrefix(), imager::EMBEDDED_DATA_CUSTOM_PREFIX);
    EXPECT_TRUE(embeddedHeaderDecoder.isEmbeddedDataSupported());

    EXPECT_EQ(
        embeddedHeaderDecoder.getCoarseIntegrationTime(COmnivisionOX08D10::ESubexposure::HCG),
        COARSE_INTEGRATION_TIME_MAIN);
    EXPECT_EQ(
        embeddedHeaderDecoder.getCoarseIntegrationTime(COmnivisionOX08D10::ESubexposure::VS),
        COARSE_INTEGRATION_TIME_VS);
    EXPECT_EQ(
        embeddedHeaderDecoder.getFineIntegrationTime(COmnivisionOX08D10::ESubexposure::HCG),
        FINE_INTEGRATION_TIME_MAIN);
    EXPECT_EQ(
        embeddedHeaderDecoder.getFineIntegrationTime(COmnivisionOX08D10::ESubexposure::VS), FINE_INTEGRATION_TIME_VS);

    auto analogGains          = embeddedHeaderDecoder.getAnalogGains();
    auto digtalGains          = embeddedHeaderDecoder.getDigitalGains();
    auto conversionGainScales = embeddedHeaderDecoder.getConversionGainScales();
    auto ldrToHdrScaleFactors = embeddedHeaderDecoder.getLdrToHdrScaleFactors();
    for (vfc::int32_t idx{0}; idx < COmnivisionOX08D10::NUM_EXPOSURES; ++idx)
    {
        EXPECT_EQ(analogGains[idx], ANALOG_GAINS[idx]);
        EXPECT_EQ(digtalGains[idx], DIGITAL_GAINS[idx]);
        EXPECT_EQ(conversionGainScales[idx], CONVERSION_GAIN_SCALES[idx]);
        EXPECT_EQ(ldrToHdrScaleFactors[idx], LDR_TO_HDR_SCALE_FACTOR[idx]);
    }

    EXPECT_EQ(embeddedHeaderDecoder.getCurrentGroupID(), 2U);
    EXPECT_TRUE(embeddedHeaderDecoder.isGroupLaunchRepeated());
    EXPECT_TRUE(embeddedHeaderDecoder.isGroupLaunchAutomated());

    // group 4 and 5 are not valid, thus -1
    const vfc::TCArray<vfc::int32_t, 10> numStayingInGroup{{1, 1, 1, 1, -1, -1, 0, 0, 0, 0}};
    for (vfc::int32_t groupId = 0; groupId < numStayingInGroup.size(); ++groupId)
    {
        EXPECT_EQ(embeddedHeaderDecoder.getNumberOfFramesStayingInGroup(groupId), numStayingInGroup[groupId]);
    }
    EXPECT_TRUE(embeddedHeaderDecoder.isValidContextSwitchSetting());
    EXPECT_EQ(embeddedHeaderDecoder.getEffectiveGroupId(REGISTER_DELAY_IN_GROUP_LAUNCH), EFFECTIVE_GROUP_ID);

    EXPECT_TRUE(embeddedHeaderDecoder.isPwlEnabled(COmnivisionOX08D10::EPwlIndex::PWL0));
    EXPECT_TRUE(embeddedHeaderDecoder.isPwlEnabled(COmnivisionOX08D10::EPwlIndex::PWL0));
    EXPECT_EQ(embeddedHeaderDecoder.getCompandingMode(COmnivisionOX08D10::EPwlIndex::PWL0), COMPANDING_MODE);
    EXPECT_EQ(embeddedHeaderDecoder.getCompandedBitdepth(COmnivisionOX08D10::EPwlIndex::PWL0), BITDEPTH_COMPANDED);
    auto dxPoints     = vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::COMPANDING_PWL_CAPACITY>{};
    auto dyPoints     = vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::COMPANDING_PWL_CAPACITY>{};
    auto dxPointsSpan = vfc::as_span(dxPoints);
    auto dyPointsSpan = vfc::as_span(dyPoints);
    EXPECT_TRUE(
        embeddedHeaderDecoder.getCompandingPwlPoints(COmnivisionOX08D10::EPwlIndex::PWL0, dxPointsSpan, dyPointsSpan));

    for (vfc::int32_t idx = 0; idx < COmnivisionOX08D10::COMPANDING_PWL_CAPACITY; ++idx)
    {
        EXPECT_EQ(dxPointsSpan[idx], COMPANDING_PWL_POINTS_X[idx]) << idx;
        EXPECT_EQ(dyPointsSpan[idx], COMPANDING_PWL_POINTS_Y[idx]) << idx;
    }
    auto compandingPwl = embeddedHeaderDecoder.getCompandingPwl(COmnivisionOX08D10::EPwlIndex::PWL0);
    for (vfc::int32_t idx = 0; idx < compandingPwl.m_linear.size(); ++idx)
    {
        EXPECT_EQ(compandingPwl.m_linear[idx], COMPANDING_PWL_LINEAR[idx]);
        EXPECT_EQ(compandingPwl.m_companded[idx], COMPANDING_PWL_COMPANDED[idx]);
    }

    // test histograms

    const auto histogramBayerMasks{embeddedHeaderDecoder.getHistogramBayerMasks()};

    for (vfc::int32_t histIdx = 0; histIdx < COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS; ++histIdx)
    {
        EXPECT_EQ(embeddedHeaderDecoder.getHistogramRoi(histIdx), HISTOGRAM_ROIS[histIdx]);
        EXPECT_EQ(embeddedHeaderDecoder.getHistogramBitdepth(histIdx), HISTOGRAM_BITDEPTHS[histIdx]);
        EXPECT_EQ(histogramBayerMasks[histIdx], HISTOGRAM_CHANNEL_MASKS[histIdx]);
        if (histIdx == 0)
        {
            using CHistogramBinEdgeType = COmnivisionOX08D10::CHistogramEdgesBlock0;
            CHistogramBinEdgeType histogramBinEdges{};
            embeddedHeaderDecoder.calcHistogramBinEdges(histIdx, vfc::as_span(histogramBinEdges));
            checkHistogramBinEdges(histIdx, vfc::as_span(histogramBinEdges).as_const());
        }
        else
        {
            using CHistogramBinEdgeType = COmnivisionOX08D10::CHistogramEdgesBlock1_4;
            CHistogramBinEdgeType histogramBinEdges{};
            embeddedHeaderDecoder.calcHistogramBinEdges(histIdx, vfc::as_span(histogramBinEdges));
            checkHistogramBinEdges(histIdx, vfc::as_span(histogramBinEdges).as_const());
        }
    }
    auto blackLevelTargets = embeddedHeaderDecoder.getBlackLevelTargets();
    for (vfc::int32_t idx{0}; idx < COmnivisionOX08D10::NUM_EXPOSURES; ++idx)
    {
        EXPECT_EQ(blackLevelTargets[idx], BLCAK_LEVEL_TARGETS[idx]);
    }
}

TEST(imager_omnivision_ox08d10, imager_test_v1_0_8_long)
{
    using namespace test_data_v1_0_8_long;
    const auto embeddedHeaderDecoder =
        COmnivisionOX08D10::CEmbeddedHeaderDecoderOnDemand{EMBEDDED_HEADER_VIEW, EMBEDDED_HEADER_FORMAT};

    // imager state initialization
    const auto imagerState = COmnivisionOX08D10::createState(CONFIG_INIT, embeddedHeaderDecoder);
    compareImagerStates(imagerState, IMAGER_STATE);

    // imager initialization
    const auto testImager = imager::COmnivisionOX08D10{imagerState};
    EXPECT_FLOAT_EQ(testImager.getSystemClock().value(), SYSTEM_CLOCK.value());
    EXPECT_FLOAT_EQ(testImager.getFrameRate().value(), FRAME_RATE.value());
    EXPECT_FLOAT_EQ(
        testImager.getExposureTime(COmnivisionOX08D10::ESubexposure::HCG).value(), EXPOSURE_TIME_MAIN.value());
    EXPECT_FLOAT_EQ(testImager.getExposureTime(COmnivisionOX08D10::ESubexposure::VS).value(), EXPOSURE_TIME_VS.value());

    EXPECT_EQ(testImager.getEffectiveGroupId(), EFFECTIVE_GROUP_ID);
    EXPECT_EQ(testImager.getExposureContext(), EXPOSURE_CONTEXT);
    EXPECT_EQ(testImager.getHdrPedestal(), PEDESTAL_HDR);
    EXPECT_EQ(testImager.getSaturationValueHdr(), HDR_SATURATION_VALUE);

    EXPECT_EQ(testImager.getBitDepthCompanded(), BITDEPTH_COMPANDED);
    const auto compandingPwl = testImager.getCompandingPwl();
    for (vfc::int32_t idx = 0; idx < compandingPwl.m_linear.size(); ++idx)
    {
        EXPECT_EQ(compandingPwl.m_linear[idx], COMPANDING_PWL_LINEAR[idx]);
        EXPECT_EQ(compandingPwl.m_companded[idx], COMPANDING_PWL_COMPANDED[idx]);
    }

    for (vfc::int32_t histIdx = 0; histIdx < COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS; ++histIdx)
    {
        EXPECT_EQ(testImager.getHistogramNumPixels(histIdx), HISTOGRAM_NUM_PIXELS[histIdx]);
    }

    const auto coarseIntegrationTimeMainMax =
        testImager.getCoarseIntegrationTimeMainMax(imagerState.m_frameDurationLines, imagerState.m_idleTimeLines);

    const auto testCoarseIntegrationTimeMain = testImager.calcCoarseIntegrationTime(
        EXPOSURE_TIME_MAIN,
        FINE_INTEGRATION_TIME_MAIN,
        COmnivisionOX08D10::MIN_COARSE_INTEGRATION_TIME_MAIN,
        coarseIntegrationTimeMainMax,
        COmnivisionOX08D10::ERoundingMode::ROUND);
    const auto testCoarseIntegrationTimeMain2 = testImager.calcCoarseIntegrationTimeMain(EXPOSURE_TIME_MAIN);
    EXPECT_EQ(testCoarseIntegrationTimeMain, COARSE_INTEGRATION_TIME_MAIN);
    EXPECT_EQ(testCoarseIntegrationTimeMain2, COARSE_INTEGRATION_TIME_MAIN);

    const auto testCoarseIntegrationTimeVs = testImager.calcCoarseIntegrationTime(
        EXPOSURE_TIME_VS,
        FINE_INTEGRATION_TIME_VS,
        COmnivisionOX08D10::MIN_COARSE_INTEGRATION_TIME_VS,
        COmnivisionOX08D10::MAX_COARSE_INTEGRATION_TIME_VS,
        COmnivisionOX08D10::ERoundingMode::ROUND);
    const auto testCoarseIntegrationTimeVs2 = testImager.calcCoarseIntegrationTimeVs(EXPOSURE_TIME_VS);
    EXPECT_EQ(testCoarseIntegrationTimeVs, 1); // minimal vs integration time is set to be 1
    EXPECT_EQ(testCoarseIntegrationTimeVs2, 1);
}

TEST(imager_omnivision_ox08d10, imager_test_v1_0_8_short)
{
    const auto embeddedHeaderDecoder = COmnivisionOX08D10::CEmbeddedHeaderDecoderOnDemand{
        test_data_v1_0_8_short::EMBEDDED_HEADER_VIEW, test_data_v1_0_8_long::EMBEDDED_HEADER_FORMAT};

    EXPECT_EQ(embeddedHeaderDecoder.getCurrentGroupID(), 3U);
    EXPECT_TRUE(embeddedHeaderDecoder.isGroupLaunchRepeated());
    EXPECT_TRUE(embeddedHeaderDecoder.isGroupLaunchAutomated());
    EXPECT_TRUE(embeddedHeaderDecoder.isValidContextSwitchSetting());
    EXPECT_EQ(
        embeddedHeaderDecoder.getEffectiveGroupId(test_data_v1_0_8_long::REGISTER_DELAY_IN_GROUP_LAUNCH),
        test_data_v1_0_8_short::EFFECTIVE_GROUP_ID);
    EXPECT_EQ(embeddedHeaderDecoder.getTemperature().value(), test_data_v1_0_8_short::TEMPERATURE.value());
    auto ldrToHdrScaleFactors2 = embeddedHeaderDecoder.getLdrToHdrScaleFactors();
    for (vfc::int32_t idx{0}; idx < COmnivisionOX08D10::NUM_EXPOSURES; ++idx)
    {
        EXPECT_EQ(ldrToHdrScaleFactors2[idx], test_data_v1_0_8_short::LDR_TO_HDR_SCALE_FACTOR[idx]);
    }

    auto imagerState = COmnivisionOX08D10::createState(test_data_v1_0_8_long::CONFIG_INIT, embeddedHeaderDecoder);
    compareImagerStates(imagerState, test_data_v1_0_8_short::IMAGER_STATE);
}

TEST(imager_omnivision_ox08d10, imager_test_context_switch)
{
    auto       imagerState = test_data_v1_0_8_short::IMAGER_STATE; // hardcoded for short frame
    const auto testImager  = COmnivisionOX08D10{imagerState};

    const int32_t                             numTestGroups{12};
    vfc::TCArray<vfc::int32_t, numTestGroups> testGroupIds{{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}};
    vfc::TCArray<bool, numTestGroups>         isValidGroupIdResult{
                {true, true, true, true, false, false, true, true, true, true, false, false}};
    vfc::TCArray<bool, numTestGroups> checkIsContextSwitchGroupIdResult{
        {true, true, true, true, false, false, false, false, false, false, false, false}};
    vfc::TCArray<vfc::uint8_t, numTestGroups> encodedGroupStartResult{
        {0x00U,
         0x01U,
         0x02U,
         0x03U,
         COmnivisionOX08D10::ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET,
         COmnivisionOX08D10::ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET,
         0x06U,
         0x07U,
         0x08U,
         0x09U,
         COmnivisionOX08D10::ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET,
         COmnivisionOX08D10::ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET}};
    vfc::TCArray<vfc::uint8_t, numTestGroups> encodedGroupEndResult{
        {0x10U,
         0x11U,
         0x12U,
         0x13U,
         COmnivisionOX08D10::ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET,
         COmnivisionOX08D10::ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET,
         0x16U,
         0x17U,
         0x18U,
         0x19U,
         COmnivisionOX08D10::ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET,
         COmnivisionOX08D10::ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET}};
    vfc::TCArray<vfc::int32_t, numTestGroups> exposureContextResult{
        {0,
         1,
         0,
         1,
         COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
         COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
         COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
         COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
         COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
         COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
         COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
         COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET}};

    for (vfc::int32_t idx{0}; idx < numTestGroups; ++idx)
    {
        EXPECT_EQ(COmnivisionOX08D10::isValidGroupId(testGroupIds[idx]), isValidGroupIdResult[idx]);
        EXPECT_EQ(
            COmnivisionOX08D10::checkIsContextSwitchGroupId(testGroupIds[idx]), checkIsContextSwitchGroupIdResult[idx]);
        EXPECT_EQ(
            COmnivisionOX08D10::encodeGroupHoldControlMode(
                COmnivisionOX08D10::EGroupHoldControlMode::HOLD_START, testGroupIds[idx]),
            encodedGroupStartResult[idx]);
        EXPECT_EQ(
            COmnivisionOX08D10::encodeGroupHoldControlMode(
                COmnivisionOX08D10::EGroupHoldControlMode::HOLD_END, testGroupIds[idx]),
            encodedGroupEndResult[idx]);
        EXPECT_EQ(
            COmnivisionOX08D10::calcExposureContext(
                COmnivisionOX08D10::EExposureControlMode::BIMODAL, testGroupIds[idx]),
            exposureContextResult[idx]);
    }

    const auto          velocity_kph  = vfc::CSI::si_kilometre_per_hour_f32_t{42.0F};
    const auto          yawRate_degps = vfc::CSI::si_degree_per_second_f32_t{1.0F};
    const vfc::uint32_t velocity_u32  = 42U;
    const vfc::uint32_t yawRate_u32   = 1U;

    const vfc::int32_t testGroupId{0};
    auto               testI2cSequence = vfc::TCArray<
        COmnivisionOX08D10::CRegister,
        COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_ONE_VIRTUAL_CHANNEL>{};
    auto       testI2cSequenceSpan  = vfc::as_span(testI2cSequence);
    const auto isEncodingSuccessful = testImager.i2cEncodeExposureControl(
        test_data_v1_0_8_short::EXPOSURE_TIME_MAIN,
        test_data_v1_0_8_short::EXPOSURE_TIME_VS,
        testGroupId,
        velocity_kph,
        yawRate_degps,
        testI2cSequenceSpan);
    EXPECT_TRUE(isEncodingSuccessful);
    const auto expectedDataSequence = vfc::
        TCArray<COmnivisionOX08D10::CRegister, COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_ONE_VIRTUAL_CHANNEL>{
            {{0x3208U, 0x00},
             {0x3501U, 0U},
             {0x3502U, 39U},
             {0x35C1U, 0U},
             {0x35C2U, 1U},
             {0x3208U, 0x10U},
             {0x3607U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MAJOR},
             {0x3608U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MINOR},
             {0x3609U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_PATCH},
             {0x360CU, velocity_u32},
             {0x360DU, yawRate_u32}}};
    auto expectedDataSequenceSpan = vfc::as_span(expectedDataSequence);
    EXPECT_TRUE(isExposureControlSequenceEqual(testI2cSequenceSpan.as_const(), expectedDataSequenceSpan.as_const()));
}

TEST(imager_omnivision_ox08d10, i2cEncodeExposureControl_egomotion)
{
    auto       imagerState = test_data_v1_0_8_short::IMAGER_STATE; // hardcoded for short frame
    const auto testImager  = COmnivisionOX08D10{imagerState};

    const vfc::int32_t testGroupId{0};
    auto               testI2cSequence = vfc::TCArray<
        COmnivisionOX08D10::CRegister,
        COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_ONE_VIRTUAL_CHANNEL>{};
    auto testI2cSequenceSpan = vfc::as_span(testI2cSequence);

    const vfc::int32_t expectedVelocityIdx  = 9;
    const vfc::int32_t expectedYawRateIdx   = 10;
    auto               expectedDataSequence = vfc::
        TCArray<COmnivisionOX08D10::CRegister, COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_ONE_VIRTUAL_CHANNEL>{
            {{0x3208U, 0x00},
             {0x3501U, 0U},
             {0x3502U, 39U},
             {0x35C1U, 0U},
             {0x35C2U, 1U},
             {0x3208U, 0x10U},
             {0x3607U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MAJOR},
             {0x3608U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MINOR},
             {0x3609U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_PATCH},
             {0x360CU, 0U},
             {0x360DU, 0U}}};
    const auto expectedDataSequenceSpan = vfc::as_span(expectedDataSequence);

    // no egomotion
    {
        const auto          velocity_kph  = vfc::CSI::si_kilometre_per_hour_f32_t{0.0F};
        const auto          yawRate_degps = vfc::CSI::si_degree_per_second_f32_t{0.0F};
        const vfc::uint32_t velocity_u32  = 0U;
        const vfc::uint32_t yawRate_u32   = 0U;

        const auto isEncodingSuccessful = testImager.i2cEncodeExposureControl(
            test_data_v1_0_8_short::EXPOSURE_TIME_MAIN,
            test_data_v1_0_8_short::EXPOSURE_TIME_VS,
            testGroupId,
            velocity_kph,
            yawRate_degps,
            testI2cSequenceSpan);
        ASSERT_TRUE(isEncodingSuccessful);
        expectedDataSequence[expectedVelocityIdx].m_value = velocity_u32;
        expectedDataSequence[expectedYawRateIdx].m_value  = yawRate_u32;
        EXPECT_TRUE(
            isExposureControlSequenceEqual(testI2cSequenceSpan.as_const(), expectedDataSequenceSpan.as_const()));
    }

    // positive egomotion
    {
        const auto          velocity_kph  = vfc::CSI::si_kilometre_per_hour_f32_t{42.0F};
        const auto          yawRate_degps = vfc::CSI::si_degree_per_second_f32_t{5.0F};
        const vfc::uint32_t velocity_u32  = 42U;
        const vfc::uint32_t yawRate_u32   = 5U;

        const auto isEncodingSuccessful = testImager.i2cEncodeExposureControl(
            test_data_v1_0_8_short::EXPOSURE_TIME_MAIN,
            test_data_v1_0_8_short::EXPOSURE_TIME_VS,
            testGroupId,
            velocity_kph,
            yawRate_degps,
            testI2cSequenceSpan);
        ASSERT_TRUE(isEncodingSuccessful);
        expectedDataSequence[expectedVelocityIdx].m_value = velocity_u32;
        expectedDataSequence[expectedYawRateIdx].m_value  = yawRate_u32;
        EXPECT_TRUE(
            isExposureControlSequenceEqual(testI2cSequenceSpan.as_const(), expectedDataSequenceSpan.as_const()));
    }

    // negative egomotion
    {
        const auto          velocity_kph  = vfc::CSI::si_kilometre_per_hour_f32_t{-42.0F};
        const auto          yawRate_degps = vfc::CSI::si_degree_per_second_f32_t{-5.0F};
        const vfc::uint32_t velocity_u32  = 42U;
        const vfc::uint32_t yawRate_u32   = 5U;

        const auto isEncodingSuccessful = testImager.i2cEncodeExposureControl(
            test_data_v1_0_8_short::EXPOSURE_TIME_MAIN,
            test_data_v1_0_8_short::EXPOSURE_TIME_VS,
            testGroupId,
            velocity_kph,
            yawRate_degps,
            testI2cSequenceSpan);
        ASSERT_TRUE(isEncodingSuccessful);
        expectedDataSequence[expectedVelocityIdx].m_value = velocity_u32;
        expectedDataSequence[expectedYawRateIdx].m_value  = yawRate_u32;
        EXPECT_TRUE(
            isExposureControlSequenceEqual(testI2cSequenceSpan.as_const(), expectedDataSequenceSpan.as_const()));
    }

    // too large egomotion
    {
        const auto          velocity_kph  = vfc::CSI::si_kilometre_per_hour_f32_t{123456.0F};
        const auto          yawRate_degps = vfc::CSI::si_degree_per_second_f32_t{123456.0F};
        const vfc::uint32_t velocity_u32  = 255U;
        const vfc::uint32_t yawRate_u32   = 255U;

        const auto isEncodingSuccessful = testImager.i2cEncodeExposureControl(
            test_data_v1_0_8_short::EXPOSURE_TIME_MAIN,
            test_data_v1_0_8_short::EXPOSURE_TIME_VS,
            testGroupId,
            velocity_kph,
            yawRate_degps,
            testI2cSequenceSpan);
        ASSERT_TRUE(isEncodingSuccessful);
        expectedDataSequence[expectedVelocityIdx].m_value = velocity_u32;
        expectedDataSequence[expectedYawRateIdx].m_value  = yawRate_u32;
        EXPECT_TRUE(
            isExposureControlSequenceEqual(testI2cSequenceSpan.as_const(), expectedDataSequenceSpan.as_const()));
    }
}

TEST(imager_omnivision_ox08d10, getNumControlledRegistersExposureControl)
{
    auto       imagerState = test_data_v1_0_8_long::IMAGER_STATE;
    const auto testImager  = COmnivisionOX08D10{imagerState};

    imagerState.m_virtualChannelMode = COmnivisionOX08D10::EVirtualChannelMode::ONE;
    EXPECT_EQ(
        testImager.getNumControlledRegistersExposureControl(),
        COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_ONE_VIRTUAL_CHANNEL);
    imagerState.m_virtualChannelMode = COmnivisionOX08D10::EVirtualChannelMode::TWO;
    EXPECT_EQ(
        testImager.getNumControlledRegistersExposureControl(),
        COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_TWO_VIRTUAL_CHANNELS);
}

TEST(imager_omnivision_ox08d10, i2cEncodeExposureControl_EVirtualChannelMode)
{
    using namespace test_data_v1_0_8_short; // hardcoded for short frame
    auto                imagerState   = IMAGER_STATE;
    const auto          testImager    = COmnivisionOX08D10{imagerState};
    const auto          velocity_kph  = vfc::CSI::si_kilometre_per_hour_f32_t{42.0F};
    const auto          yawRate_degps = vfc::CSI::si_degree_per_second_f32_t{1.0F};
    const vfc::uint32_t velocity_u32  = 42U;
    const vfc::uint32_t yawRate_u32   = 1U;

    {
        imagerState.m_virtualChannelMode = COmnivisionOX08D10::EVirtualChannelMode::ONE;
        const vfc::int32_t testGroupId{0};
        auto               testI2cSequence = vfc::TCArray<
            COmnivisionOX08D10::CRegister,
            COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_ONE_VIRTUAL_CHANNEL>{};
        auto       testI2cSequenceSpan  = vfc::as_span(testI2cSequence);
        const auto isEncodingSuccessful = testImager.i2cEncodeExposureControl(
            EXPOSURE_TIME_MAIN, EXPOSURE_TIME_VS, testGroupId, velocity_kph, yawRate_degps, testI2cSequenceSpan);
        ASSERT_TRUE(isEncodingSuccessful);
        const auto expectedDataSequence = vfc::TCArray<
            COmnivisionOX08D10::CRegister,
            COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_ONE_VIRTUAL_CHANNEL>{
            {{0x3208U, 0x00},
             {0x3501U, 0U},
             {0x3502U, 39U},
             {0x35C1U, 0U},
             {0x35C2U, 1U},
             {0x3208U, 0x10U},
             {0x3607U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MAJOR},
             {0x3608U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MINOR},
             {0x3609U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_PATCH},
             {0x360CU, velocity_u32},
             {0x360DU, yawRate_u32}}};
        auto expectedDataSequenceSpan = vfc::as_span(expectedDataSequence);
        EXPECT_TRUE(
            isExposureControlSequenceEqual(testI2cSequenceSpan.as_const(), expectedDataSequenceSpan.as_const()));
    }
    {
        imagerState.m_virtualChannelMode = COmnivisionOX08D10::EVirtualChannelMode::TWO;
        const vfc::int32_t testGroupId{0};
        auto               testI2cSequence = vfc::TCArray<
            COmnivisionOX08D10::CRegister,
            COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_TWO_VIRTUAL_CHANNELS>{};
        auto       testI2cSequenceSpan  = vfc::as_span(testI2cSequence);
        const auto isEncodingSuccessful = testImager.i2cEncodeExposureControl(
            EXPOSURE_TIME_MAIN, EXPOSURE_TIME_VS, testGroupId, velocity_kph, yawRate_degps, testI2cSequenceSpan);
        ASSERT_TRUE(isEncodingSuccessful);
        const auto expectedDataSequence = vfc::TCArray<
            COmnivisionOX08D10::CRegister,
            COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_TWO_VIRTUAL_CHANNELS>{
            {{0x3208U, 0x00},
             {0x3501U, 0U},
             {0x3502U, 39U},
             {0x35C1U, 0U},
             {0x35C2U, 1U},
             {0x4813U, 0xE1U},
             {0x3208U, 0x10U},
             {0x3607U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MAJOR},
             {0x3608U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MINOR},
             {0x3609U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_PATCH},
             {0x360CU, velocity_u32},
             {0x360DU, yawRate_u32}}};
        auto expectedDataSequenceSpan = vfc::as_span(expectedDataSequence);
        EXPECT_TRUE(
            isExposureControlSequenceEqual(testI2cSequenceSpan.as_const(), expectedDataSequenceSpan.as_const()));
    }
    {
        imagerState.m_virtualChannelMode = COmnivisionOX08D10::EVirtualChannelMode::TWO;
        const vfc::int32_t testGroupId{1};
        auto               testI2cSequence = vfc::TCArray<
            COmnivisionOX08D10::CRegister,
            COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_TWO_VIRTUAL_CHANNELS>{};
        auto       testI2cSequenceSpan  = vfc::as_span(testI2cSequence);
        const auto isEncodingSuccessful = testImager.i2cEncodeExposureControl(
            EXPOSURE_TIME_MAIN, EXPOSURE_TIME_VS, testGroupId, velocity_kph, yawRate_degps, testI2cSequenceSpan);
        ASSERT_TRUE(isEncodingSuccessful);
        const auto expectedDataSequence = vfc::TCArray<
            COmnivisionOX08D10::CRegister,
            COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_TWO_VIRTUAL_CHANNELS>{
            {{0x3208U, 0x01},
             {0x3501U, 0U},
             {0x3502U, 39U},
             {0x35C1U, 0U},
             {0x35C2U, 1U},
             {0x4813U, 0xE4U},
             {0x3208U, 0x11U},
             {0x3607U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MAJOR},
             {0x3608U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MINOR},
             {0x3609U, VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_PATCH},
             {0x360CU, velocity_u32},
             {0x360DU, yawRate_u32}}};
        auto expectedDataSequenceSpan = vfc::as_span(expectedDataSequence);
        EXPECT_TRUE(
            isExposureControlSequenceEqual(testI2cSequenceSpan.as_const(), expectedDataSequenceSpan.as_const()));
    }
}

TEST(imager_omnivision_ox08d10, imager_test_context_switch_monomodal_simplified)
{
    for (vfc::int32_t case_idx{0}; case_idx < 2; ++case_idx)
    {
        auto imagerState = test_data_v1_0_8_long::IMAGER_STATE;
        if (case_idx == 0)
        {
            imagerState.m_exposureControlMode = COmnivisionOX08D10::EExposureControlMode::MONOMODAL_SHORT_FRAME;
        }
        else
        {
            imagerState.m_exposureControlMode = COmnivisionOX08D10::EExposureControlMode::MONOMODAL_LONG_FRAME;
        }

        const auto testImager = COmnivisionOX08D10{imagerState};

        const int32_t                             numTestGroups{10};
        vfc::TCArray<vfc::int32_t, numTestGroups> testGroupIds{{0, 1, 2, 3, 4, 5, 6, 7, 8, 9}};
        vfc::TCArray<bool, numTestGroups>         checkIsContextSwitchGroupIdResult{
                    {true, true, true, true, false, false, false, false, false, false}};
        vfc::TCArray<vfc::int32_t, numTestGroups> exposureContextResult{};
        if (case_idx == 0)
        {
            // MONOMODAL_SHORT_FRAME: group 0,1,2,3 assigned for exposure context 0
            exposureContextResult = vfc::TCArray<vfc::int32_t, numTestGroups>{
                {0,
                 0,
                 0,
                 0,
                 COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
                 COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
                 COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
                 COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
                 COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
                 COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET}};
        }
        else
        {
            // MONOMODAL_LONG_FRAME: group 0,1,2,3 assigned for exposure context 1
            exposureContextResult = vfc::TCArray<vfc::int32_t, numTestGroups>{
                {1,
                 1,
                 1,
                 1,
                 COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
                 COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
                 COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
                 COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
                 COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET,
                 COmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR_RET}};
        }
        for (vfc::int32_t idx{0}; idx < numTestGroups; ++idx)
        {
            EXPECT_EQ(
                COmnivisionOX08D10::checkIsContextSwitchGroupId(testGroupIds[idx]),
                checkIsContextSwitchGroupIdResult[idx]);
            EXPECT_EQ(
                COmnivisionOX08D10::calcExposureContext(imagerState.m_exposureControlMode, testGroupIds[idx]),
                exposureContextResult[idx]);
        }
    }
}

TEST(imager_omnivision_ox08d10, decodeEmbeddedStatistic_test)
{
    using namespace test_data_v1_0_8_long;

    const auto embeddedHeaderDecoder =
        COmnivisionOX08D10::CEmbeddedHeaderDecoderOnDemand{EMBEDDED_HEADER_VIEW, EMBEDDED_HEADER_FORMAT};

    for (vfc::int32_t histIdx = 0; histIdx < COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS; ++histIdx)
    {
        COmnivisionOX08D10::CHistogramEdgesBlock0   histogramBinEdge0{};
        COmnivisionOX08D10::CHistogramEdgesBlock1_4 histogramBinEdge1_4{};
        auto histogramBinEdges = (histIdx == 0) ? vfc::as_span(histogramBinEdge0) : vfc::as_span(histogramBinEdge1_4);
        embeddedHeaderDecoder.calcHistogramBinEdges(histIdx, histogramBinEdges);

        vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0>   histogramBuffer0{};
        vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK1_4> histogramBuffer1_4{};
        auto histogram = (histIdx == 0) ? vfc::as_span(histogramBuffer0) : vfc::as_span(histogramBuffer1_4);

        COmnivisionOX08D10::CEmbeddedStatisticsFormat embeddedStatisticsFormat{};
        embeddedStatisticsFormat.m_bitOffset = 4U;
        const auto isSuccessful              = COmnivisionOX08D10::decodeEmbeddedStatistics(
            EMBEDDED_STATISTICS_VIEW, embeddedStatisticsFormat, histIdx, histogram);
        const auto histogramMeanDecoded = COmnivisionOX08D10::decodeEmbeddedStatisticsMean(
            EMBEDDED_STATISTICS_VIEW, embeddedStatisticsFormat, histIdx);
        ASSERT_TRUE(isSuccessful);
        EXPECT_EQ(HISTOGRAM_MEANS[histIdx], histogramMeanDecoded);
        const auto histogramMeanCalculated = calculateHistogramMean(histogram.as_const(), histogramBinEdges.as_const());
        const vfc::int32_t absDiff =
            vfc::abs(static_cast<vfc::int32_t>(histogramMeanDecoded) - histogramMeanCalculated);
        const vfc::float32_t relDiff =
            static_cast<vfc::float32_t>(absDiff) / static_cast<vfc::float32_t>(histogramMeanDecoded);

        constexpr vfc::float32_t relTol{0.20F}; // TODO clarify mean calculation
        EXPECT_LE(relDiff, relTol) << "histogram: " << histIdx << " calculated mean: " << histogramMeanCalculated
                                   << " decoded mean: " << histogramMeanDecoded;
    }
}

} // namespace test
} // namespace viper_imager_omnivision_ox08d10
