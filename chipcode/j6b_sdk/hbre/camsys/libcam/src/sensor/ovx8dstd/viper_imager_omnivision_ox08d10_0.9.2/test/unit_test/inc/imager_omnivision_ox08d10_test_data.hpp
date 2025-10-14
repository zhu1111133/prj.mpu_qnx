//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef IMAGER_OMNIVISION_OX08D10_TEST_DATA_HPP_INCLUDED
#define IMAGER_OMNIVISION_OX08D10_TEST_DATA_HPP_INCLUDED

#include "viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10.hpp"

namespace viper_imager_omnivision_ox08d10
{
namespace test
{
using imager::COmnivisionOX08D10;

inline COmnivisionOX08D10::CCompandingPwl createCompandingPwl(
    const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::COMPANDING_PWL_CAPACITY>& f_pwlLinear,
    const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::COMPANDING_PWL_CAPACITY>& f_pwlCompanded,
    vfc::uint32_t                                                                   f_bitdepthCompanded)
{
    const vfc::uint32_t                linearMax    = (1U << COmnivisionOX08D10::BITDEPTH) - 1U;
    const vfc::uint32_t                compandedMax = (1U << f_bitdepthCompanded) - 1U;
    COmnivisionOX08D10::CCompandingPwl compandingPwl{};
    for (vfc::int32_t idx = 0; idx < COmnivisionOX08D10::COMPANDING_PWL_CAPACITY; ++idx)
    {
        if ((f_pwlLinear[idx] > linearMax) || (f_pwlCompanded[idx] > compandedMax))
        {
            break;
        }
        if ((idx > 0) && (f_pwlLinear[idx] <= f_pwlLinear[idx - 1]))
        {
            break;
        }
        compandingPwl.m_linear.push_back(f_pwlLinear[idx]);
        compandingPwl.m_companded.push_back(f_pwlCompanded[idx]);
    }
    return compandingPwl;
}

namespace test_data_v1_0_8_long
{
extern const vfc::CSI::si_hertz_f32_t MASTER_CLOCK;
extern const vfc::int32_t             REGISTER_DELAY_IN_GROUP_LAUNCH;
extern const vfc::CSI::si_hertz_f32_t SYSTEM_CLOCK;
extern const vfc::int32_t             LINE_DURATION_CLOCKS;
extern const vfc::int32_t             FRAME_DURATION_LINES;
extern const vfc::int32_t             IDLE_TIME_LINES;
extern const vfc::int32_t             FINE_INTEGRATION_TIME_MAIN;
extern const vfc::int32_t             FINE_INTEGRATION_TIME_VS;
extern const vfc::CSI::si_hertz_f32_t FRAME_RATE;

extern const vfc::int32_t              COARSE_INTEGRATION_TIME_MAIN;
extern const vfc::int32_t              COARSE_INTEGRATION_TIME_VS;
extern const vfc::CSI::si_second_f32_t EXPOSURE_TIME_MAIN;
extern const vfc::CSI::si_second_f32_t EXPOSURE_TIME_VS;

extern const COmnivisionOX08D10::CConfigInit  CONFIG_INIT;
extern const COmnivisionOX08D10::CImagerState IMAGER_STATE;

extern const vfc::TCArray<vfc::CRect, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS>    HISTOGRAM_ROIS;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS> HISTOGRAM_CHANNEL_MASKS;
extern const vfc::TCArray<vfc::int32_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS>  HISTOGRAM_NUM_PIXELS;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS> HISTOGRAM_BITDEPTHS;
extern const vfc::TCArray<vfc::uint8_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS>  HISTOGRAM_CONTROL_POINT1;
extern const vfc::TCArray<vfc::uint8_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS>  HISTOGRAM_CONTROL_POINT2;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS> HISTOGRAM_MEANS;
extern const COmnivisionOX08D10::CHistogramEdgesBlock0                                HISTOGRAM_BIN_EDGES0;
extern const COmnivisionOX08D10::CHistogramEdgesBlock1_4                              HISTOGRAM_BIN_EDGES1;
extern const COmnivisionOX08D10::CHistogramEdgesBlock1_4                              HISTOGRAM_BIN_EDGES2;
extern const COmnivisionOX08D10::CHistogramEdgesBlock1_4                              HISTOGRAM_BIN_EDGES3;
extern const COmnivisionOX08D10::CHistogramEdgesBlock1_4                              HISTOGRAM_BIN_EDGES4;

extern const bool IS_VALID_CONTEXT_SWITCH_SETTING;

extern const vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES>          ANALOG_GAINS;
extern const vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES>          DIGITAL_GAINS;
extern const vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES>          CONVERSION_GAIN_SCALES;
extern const vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES>          LDR_TO_HDR_SCALE_FACTOR;
extern const vfc::TCArray<vfc::int32_t, COmnivisionOX08D10::NUM_EXPOSURES>            BLCAK_LEVEL_TARGETS;
extern const vfc::int32_t                                                             PEDESTAL_HDR;
extern const vfc::int32_t                                                             HDR_SATURATION_VALUE;
extern const vfc::uint32_t                                                            FRAME_COUNT;
extern const vfc::int32_t                                                             EFFECTIVE_GROUP_ID;
extern const vfc::int32_t                                                             EXPOSURE_CONTEXT;
extern const vfc::CSI::si_kelvin_f32_t                                                TEMPERATURE;
extern const COmnivisionOX08D10::ERevisionNumber                                      REVISION_NUMBER;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::COMPANDING_PWL_CAPACITY> COMPANDING_PWL_POINTS_X;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::COMPANDING_PWL_CAPACITY> COMPANDING_PWL_POINTS_Y;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::COMPANDING_PWL_CAPACITY> COMPANDING_PWL_LINEAR;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::COMPANDING_PWL_CAPACITY> COMPANDING_PWL_COMPANDED;
extern const vfc::uint32_t                                                            BITDEPTH_COMPANDED;
extern const COmnivisionOX08D10::ECompandingMode                                      COMPANDING_MODE;
extern const COmnivisionOX08D10::CCompandingPwl                                       COMPANDING_PWL;
extern const COmnivisionOX08D10::CEmbeddedDataFormat                                  EMBEDDED_HEADER_FORMAT;
extern const vfc::TCArray<vfc::uint16_t, 7680>                                        EMBEDDED_HEADER_DATA;
extern const vfc::TImageView<const vfc::uint8_t>                                      EMBEDDED_HEADER_VIEW;

extern const COmnivisionOX08D10::CEmbeddedDataFormat EMBEDDED_FOOTER_FORMAT;
extern const vfc::TCArray<vfc::uint16_t, 7680>       EMBEDDED_FOOTER_DATA;
extern const vfc::TImageView<const vfc::uint8_t>     EMBEDDED_FOOTER_VIEW;

extern const vfc::TCArray<vfc::uint16_t, 7680>    EMBEDDED_STATISTICS;
extern const vfc::TImageView<const vfc::uint16_t> EMBEDDED_STATISTICS_VIEW;
} // namespace test_data_v1_0_8_long

namespace test_data_v1_0_8_short
{
extern const vfc::int32_t                                                    COARSE_INTEGRATION_TIME_MAIN;
extern const vfc::int32_t                                                    COARSE_INTEGRATION_TIME_VS;
extern const vfc::CSI::si_second_f32_t                                       EXPOSURE_TIME_MAIN;
extern const vfc::CSI::si_second_f32_t                                       EXPOSURE_TIME_VS;
extern const vfc::uint32_t                                                   FRAME_COUNT;
extern const vfc::int32_t                                                    EXPOSURE_CONTEXT;
extern const vfc::int32_t                                                    EFFECTIVE_GROUP_ID;
extern const vfc::CSI::si_kelvin_f32_t                                       TEMPERATURE;
extern const vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES> LDR_TO_HDR_SCALE_FACTOR;
extern const vfc::TCArray<vfc::uint16_t, 7680>                               EMBEDDED_HEADER_DATA;
extern const vfc::TImageView<const vfc::uint8_t>                             EMBEDDED_HEADER_VIEW;
extern const COmnivisionOX08D10::CImagerState                                IMAGER_STATE;
} // namespace test_data_v1_0_8_short

namespace test_data_v1_0_7_short
{
extern const vfc::CSI::si_hertz_f32_t MASTER_CLOCK;
extern const vfc::int32_t             REGISTER_DELAY_IN_GROUP_LAUNCH;
extern const vfc::CSI::si_hertz_f32_t SYSTEM_CLOCK;
extern const vfc::int32_t             LINE_DURATION_CLOCKS;
extern const vfc::int32_t             FRAME_DURATION_LINES;
extern const vfc::int32_t             IDLE_TIME_LINES;
extern const vfc::int32_t             FINE_INTEGRATION_TIME_MAIN;
extern const vfc::int32_t             FINE_INTEGRATION_TIME_VS;
extern const vfc::CSI::si_hertz_f32_t FRAME_RATE;

extern const vfc::int32_t              COARSE_INTEGRATION_TIME_MAIN;
extern const vfc::int32_t              COARSE_INTEGRATION_TIME_VS;
extern const vfc::CSI::si_second_f32_t EXPOSURE_TIME_MAIN;
extern const vfc::CSI::si_second_f32_t EXPOSURE_TIME_VS;

extern const COmnivisionOX08D10::CConfigInit  CONFIG_INIT;
extern const COmnivisionOX08D10::CImagerState IMAGER_STATE;

extern const vfc::TCArray<vfc::CRect, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS>    HISTOGRAM_ROIS;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS> HISTOGRAM_CHANNEL_MASKS;
extern const vfc::TCArray<vfc::int32_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS>  HISTOGRAM_NUM_PIXELS;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS> HISTOGRAM_BITDEPTHS;
extern const vfc::TCArray<vfc::uint8_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS>  HISTOGRAM_CONTROL_POINT1;
extern const vfc::TCArray<vfc::uint8_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS>  HISTOGRAM_CONTROL_POINT2;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS> HISTOGRAM_MEANS;
extern const COmnivisionOX08D10::CHistogramEdgesBlock0                                HISTOGRAM_BIN_EDGES0;
extern const COmnivisionOX08D10::CHistogramEdgesBlock1_4                              HISTOGRAM_BIN_EDGES1;
extern const COmnivisionOX08D10::CHistogramEdgesBlock1_4                              HISTOGRAM_BIN_EDGES2;
extern const COmnivisionOX08D10::CHistogramEdgesBlock1_4                              HISTOGRAM_BIN_EDGES3;
extern const COmnivisionOX08D10::CHistogramEdgesBlock1_4                              HISTOGRAM_BIN_EDGES4;

extern const bool IS_VALID_CONTEXT_SWITCH_SETTING;

extern const vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES>          ANALOG_GAINS;
extern const vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES>          DIGITAL_GAINS;
extern const vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES>          CONVERSION_GAIN_SCALES;
extern const vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES>          LDR_TO_HDR_SCALE_FACTOR;
extern const vfc::TCArray<vfc::int32_t, COmnivisionOX08D10::NUM_EXPOSURES>            BLCAK_LEVEL_TARGETS;
extern const vfc::int32_t                                                             PEDESTAL_HDR;
extern const vfc::int32_t                                                             HDR_SATURATION_VALUE;
extern const vfc::uint32_t                                                            FRAME_COUNT;
extern const vfc::int32_t                                                             EFFECTIVE_GROUP_ID;
extern const vfc::int32_t                                                             EXPOSURE_CONTEXT;
extern const vfc::CSI::si_kelvin_f32_t                                                TEMPERATURE;
extern const COmnivisionOX08D10::ERevisionNumber                                      REVISION_NUMBER;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::COMPANDING_PWL_CAPACITY> COMPANDING_PWL_POINTS_X;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::COMPANDING_PWL_CAPACITY> COMPANDING_PWL_POINTS_Y;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::COMPANDING_PWL_CAPACITY> COMPANDING_PWL_LINEAR;
extern const vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::COMPANDING_PWL_CAPACITY> COMPANDING_PWL_COMPANDED;
extern const vfc::uint32_t                                                            BITDEPTH_COMPANDED;
extern const COmnivisionOX08D10::ECompandingMode                                      COMPANDING_MODE;
extern const COmnivisionOX08D10::CCompandingPwl                                       COMPANDING_PWL;
extern const COmnivisionOX08D10::CEmbeddedDataFormat                                  EMBEDDED_HEADER_FORMAT;
extern const vfc::TCArray<vfc::uint16_t, 7680>                                        EMBEDDED_HEADER_DATA;
extern const vfc::TImageView<const vfc::uint8_t>                                      EMBEDDED_HEADER_VIEW;

extern const COmnivisionOX08D10::CEmbeddedDataFormat EMBEDDED_FOOTER_FORMAT;
extern const vfc::TCArray<vfc::uint16_t, 7680>       EMBEDDED_FOOTER_DATA;
extern const vfc::TImageView<const vfc::uint8_t>     EMBEDDED_FOOTER_VIEW;

extern const vfc::TCArray<vfc::uint16_t, 7680>    EMBEDDED_STATISTICS;
extern const vfc::TImageView<const vfc::uint16_t> EMBEDDED_STATISTICS_VIEW;
} // namespace test_data_v1_0_7_short

namespace test_data_v1_0_7_long
{
extern const vfc::int32_t                                                    COARSE_INTEGRATION_TIME_MAIN;
extern const vfc::int32_t                                                    COARSE_INTEGRATION_TIME_VS;
extern const vfc::CSI::si_second_f32_t                                       EXPOSURE_TIME_MAIN;
extern const vfc::CSI::si_second_f32_t                                       EXPOSURE_TIME_VS;
extern const vfc::uint32_t                                                   FRAME_COUNT;
extern const vfc::int32_t                                                    EXPOSURE_CONTEXT;
extern const vfc::int32_t                                                    EFFECTIVE_GROUP_ID;
extern const vfc::CSI::si_kelvin_f32_t                                       TEMPERATURE;
extern const vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES> LDR_TO_HDR_SCALE_FACTOR;
extern const vfc::TCArray<vfc::uint16_t, 7680>                               EMBEDDED_HEADER_DATA;
extern const vfc::TImageView<const vfc::uint8_t>                             EMBEDDED_HEADER_VIEW;
extern const COmnivisionOX08D10::CImagerState                                IMAGER_STATE;
} // namespace test_data_v1_0_7_long

} // namespace test
} // namespace viper_imager_omnivision_ox08d10

#endif // IMAGER_OMNIVISION_OX08D10_TEST_DATA_HPP_INCLUDED
