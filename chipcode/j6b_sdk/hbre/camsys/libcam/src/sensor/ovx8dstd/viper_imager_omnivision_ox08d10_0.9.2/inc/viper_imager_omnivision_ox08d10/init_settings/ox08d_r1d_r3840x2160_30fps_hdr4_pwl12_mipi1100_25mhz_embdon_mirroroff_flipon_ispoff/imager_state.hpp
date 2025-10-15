//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef VIPER_IMAGER_OMNIVISION_OX08D10_OX08D_R1D_R3840X2160_30FPS_HDR4_PWL12_MIPI1100_25MHZ_EMBDON_MIRROROFF_FLIPON_ISPOFF_IMAGER_STATE_HPP_INCLUDED
#define VIPER_IMAGER_OMNIVISION_OX08D10_OX08D_R1D_R3840X2160_30FPS_HDR4_PWL12_MIPI1100_25MHZ_EMBDON_MIRROROFF_FLIPON_ISPOFF_IMAGER_STATE_HPP_INCLUDED

#include "viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10.hpp"

namespace viper_imager_omnivision_ox08d10
{
namespace imager
{
namespace ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff
{

constexpr vfc::int32_t ACTIVE_IMAGE_WIDTH{3840};
constexpr vfc::int32_t ACTIVE_IMAGE_HEIGHT{2160};
constexpr vfc::int32_t HEADER_HEIGHT{2};
constexpr vfc::int32_t FOOTER_HEIGHT{12};

/// @brief get imager state corresponding to the imager init setting
/// @details for dynamic state variables (e.g. status monitorings) that change during runtime (e.g. frame count or
///          temperature) reasonable defaults are chosen, but they need to be adapted as necessary
COmnivisionOX08D10::CImagerState getImagerStateDefault(const COmnivisionOX08D10::CConfigInit& f_configInit);

/// @brief get imager initialization config corresponding to the imager init setting
COmnivisionOX08D10::CConfigInit getImagerConfigInit(
    COmnivisionOX08D10::EExposureControlMode f_exposureControlMode,
    COmnivisionOX08D10::EVirtualChannelMode  f_virtualChannelMode);

/// @brief get companding PWL
COmnivisionOX08D10::CCompandingPwl getCompandingPwlDefault();

} // namespace ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff
} // namespace imager
} // namespace viper_imager_omnivision_ox08d10

#endif
