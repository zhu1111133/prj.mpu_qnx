//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "viper_imager_omnivision_ox08d10/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/imager_state.hpp"

#include "gtest/gtest.h"

namespace viper_imager_omnivision_ox08d10
{
namespace test
{

TEST(ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff, getCompandingPwlDefault)
{
    const auto compandingPwl = imager::
        ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff::getCompandingPwlDefault();
    EXPECT_EQ(compandingPwl.m_linear.size(), compandingPwl.m_companded.size());
    // TODO maximum value is not exactly hit, is this an issue? OVP-4804
    EXPECT_LE(compandingPwl.m_linear[compandingPwl.m_linear.size() - 1], (1U << 24U) - 1U);
    EXPECT_GT(compandingPwl.m_linear[compandingPwl.m_linear.size() - 1], 1U << 23U);
    EXPECT_LE(compandingPwl.m_companded[compandingPwl.m_companded.size() - 1], (1U << 12U) - 1U);
    EXPECT_GT(compandingPwl.m_companded[compandingPwl.m_companded.size() - 1], 1U << 11U);
}

TEST(ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff, getImagerStateDefault)
{
    const auto exposureControlMode = imager::COmnivisionOX08D10::EExposureControlMode::BIMODAL;
    const auto virtualChannelMode  = imager::COmnivisionOX08D10::EVirtualChannelMode::TWO;
    const auto configInit =
        imager::ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff::
            getImagerConfigInit(exposureControlMode, virtualChannelMode);
    const auto imagerState =
        imager::ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff::
            getImagerStateDefault(configInit);
    EXPECT_EQ(imagerState.m_exposureControlMode, imager::COmnivisionOX08D10::EExposureControlMode::BIMODAL);
    EXPECT_EQ(imagerState.m_virtualChannelMode, imager::COmnivisionOX08D10::EVirtualChannelMode::TWO);
    EXPECT_GE(imagerState.m_ldrToHdrScaleFactors[0], 1.0F);
    for (vfc::int32_t idx = 1; idx < imager::COmnivisionOX08D10::NUM_EXPOSURES; ++idx)
    {
        EXPECT_GT(imagerState.m_ldrToHdrScaleFactors[idx], imagerState.m_ldrToHdrScaleFactors[idx - 1]);
    }
    EXPECT_NEAR(imagerState.m_exposureTimeMain.value(), 0.010991F, 1e-4F);
}

TEST(ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff, getImagerConfigInit)
{
    const auto exposureControlMode = imager::COmnivisionOX08D10::EExposureControlMode::BIMODAL;
    const auto virtualChannelMode  = imager::COmnivisionOX08D10::EVirtualChannelMode::ONE;
    const auto configInit =
        imager::ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff::
            getImagerConfigInit(exposureControlMode, virtualChannelMode);
    EXPECT_EQ(configInit.m_exposureControlMode, exposureControlMode);
    EXPECT_EQ(configInit.m_virtualChannelMode, virtualChannelMode);
}

} // namespace test
} // namespace viper_imager_omnivision_ox08d10
