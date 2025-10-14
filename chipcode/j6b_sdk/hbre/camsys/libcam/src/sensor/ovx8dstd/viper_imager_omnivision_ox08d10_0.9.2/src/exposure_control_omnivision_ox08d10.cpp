//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "viper_imager_omnivision_ox08d10/exposure_control_omnivision_ox08d10.hpp"

namespace viper_imager_omnivision_ox08d10
{
namespace exposure
{
namespace
{

// TODO adapt parametrs in OVP-884

const auto egomotionVelocityPointsDefault_OmnivisionOX08D10 =
    viper_imager_common::exposure::convertArray<vfc::CSI::si_kilometre_per_hour_f32_t, vfc::float32_t, 5>(
        {5.F, 13.426748F, 36.055511F, 96.821655F, 260.F});

const auto egomotionYawRatePointsDefault_OmnivisionOX08D10 =
    viper_imager_common::exposure::convertArray<vfc::CSI::si_degree_per_second_f32_t, vfc::float32_t, 5>(
        {1.F, 2.3403473F, 5.4772258F, 12.81861F, 30.F});

/// @brief 2D exposure time LUT as contiguous memory. each "row" is for one velocity
const auto egomotionExposureTimesContextADefault_OmnivisionOX08D10 =
    viper_imager_common::exposure::convertArray<vfc::CSI::si_second_f32_t, vfc::float32_t, 25>({
        // clang-format off
            0.013F,        0.013F,        0.013F,        0.012365727F,  0.0053995564F,
            0.013F,        0.013F,        0.013F,        0.011628668F,  0.0052546584F,
            0.012544028F,  0.012544028F,  0.012544028F,  0.010012288F,  0.0048999521F,
            0.0066742674F, 0.0066742674F, 0.0066742674F, 0.0066742674F, 0.0045082388F,
            0.0050686952F, 0.0049709063F, 0.0047559342F, 0.0043179588F, 0.0035500519F,
        // clang-format on
    });

/// @brief context B is independent from egomotion, so just set a sufficiently high exposure time
// TODO it is unclear what is the upper limit for the exposure time for a specific number of FPS (see OVP-268)
// for now use 20ms, as this is sufficiently far away from the ~33ms frame time for 30 FPS
const auto egomotionExposureTimesContextBDefault_OmnivisionOX08D10 =
    viper_imager_common::exposure::createArray<vfc::CSI::si_second_f32_t, vfc::float32_t, 25>(0.020F);

} // namespace

bool checkExposureControlParameters(const CExposureControlParams_OmnivisionOX08D10& f_params)
{
    return viper_imager_common::exposure::checkExposureControlParameters(f_params.m_timeConstraintsMain) &&
           viper_imager_common::exposure::checkExposureControlParameters(f_params.m_timeConstraintsVs) &&
           viper_imager_common::exposure::checkExposureControlParameters(f_params.m_base);
}

CEgomotionLut getDefaultEgomotionLut_OmnivisionOX08D10(EContext f_context)
{
    if (f_context == EContext::ContextB)
    {
        return {
            vfc::as_span(egomotionVelocityPointsDefault_OmnivisionOX08D10),
            vfc::as_span(egomotionYawRatePointsDefault_OmnivisionOX08D10),
            // image view expects width x height, so pass yaw rates before velocities
            vfc::makeImageView<const vfc::CSI::si_second_f32_t>(
                egomotionExposureTimesContextBDefault_OmnivisionOX08D10.begin(),
                egomotionYawRatePointsDefault_OmnivisionOX08D10.size(),
                egomotionVelocityPointsDefault_OmnivisionOX08D10.size())};
    }
    // ContextA
    return {
        vfc::as_span(egomotionVelocityPointsDefault_OmnivisionOX08D10),
        vfc::as_span(egomotionYawRatePointsDefault_OmnivisionOX08D10),
        // image view expects width x height, so pass yaw rates before velocities
        vfc::makeImageView<const vfc::CSI::si_second_f32_t>(
            egomotionExposureTimesContextADefault_OmnivisionOX08D10.begin(),
            egomotionYawRatePointsDefault_OmnivisionOX08D10.size(),
            egomotionVelocityPointsDefault_OmnivisionOX08D10.size())};
}

CExposureControlParams_OmnivisionOX08D10 getDefaultExposureControlParams_OmnivisionOX08D10(const EContext f_context)
{
    auto params = CExposureControlParams_OmnivisionOX08D10{};
    if (f_context == EContext::ContextB)
    {
        params.m_base.m_egomotionLut                   = getDefaultEgomotionLut_OmnivisionOX08D10(f_context);
        params.m_base.m_underexposureQuantileThreshold = 0.06F; // depends on AE-ROI, OVP-5011
        params.m_base.m_underexposureSnrLimit          = 10.0F; // OVP-5168
        params.m_base.m_saturationQuantileThreshold    = 0.9999F;
        params.m_base.m_saturationIlluminanceLimit     = vfc::CSI::si_lux_f32_t{0.0F}; // disabled by default
        params.m_base.m_saturationNoiseMargin          = 3.0F;
        params.m_timeConstraintsMain.m_exposureTimeMin = vfc::CSI::si_second_f32_t{0.011F}; // LFM capable
        params.m_timeConstraintsMain.m_exposureTimeMax = vfc::CSI::si_second_f32_t{0.017F}; // limit from PACE
        params.m_timeConstraintsMain.m_exposureTimeRelativeChangeLimit = 2.0F;
        // very short subexposure is limited on imager-side to exposure control limits can be excessive
        params.m_timeConstraintsVs.m_exposureTimeMin                 = vfc::CSI::si_second_f32_t{0.0F};
        params.m_timeConstraintsVs.m_exposureTimeMax                 = vfc::CSI::si_second_f32_t{0.001F};
        params.m_timeConstraintsVs.m_exposureTimeRelativeChangeLimit = 2.0F;
    }
    else // Context A
    {
        params.m_base.m_egomotionLut                   = getDefaultEgomotionLut_OmnivisionOX08D10(f_context);
        params.m_base.m_underexposureQuantileThreshold = 0.06F; // depends on AE-ROI, OVP-5011
        params.m_base.m_underexposureSnrLimit          = 10.0F; // OVP-5168
        params.m_base.m_saturationQuantileThreshold    = 0.9999F;
        params.m_base.m_saturationIlluminanceLimit     = vfc::CSI::si_lux_f32_t{0.0F}; // disabled by default
        params.m_base.m_saturationNoiseMargin          = 3.0F;
        params.m_timeConstraintsMain.m_exposureTimeMin = vfc::CSI::si_second_f32_t{0.001F};
        params.m_timeConstraintsMain.m_exposureTimeMax = vfc::CSI::si_second_f32_t{0.013F}; // limit from PACE
        params.m_timeConstraintsMain.m_exposureTimeRelativeChangeLimit = 2.0F;
        // very short subexposure is limited on imager-side to exposure control limits can be excessive
        params.m_timeConstraintsVs.m_exposureTimeMin                 = vfc::CSI::si_second_f32_t{0.0F};
        params.m_timeConstraintsVs.m_exposureTimeMax                 = vfc::CSI::si_second_f32_t{0.001F};
        params.m_timeConstraintsVs.m_exposureTimeRelativeChangeLimit = 2.0F;
    }
    return params;
}

vfc::uint32_t setStatusBit(vfc::uint32_t f_status, EExposureControlStatusBit_OmnivisionOX08D10 f_statusBit)
{
    const vfc::uint32_t statusCode = 1U << static_cast<vfc::uint32_t>(f_statusBit);
    return static_cast<vfc::uint32_t>(f_status | statusCode);
}

bool isStatusBitSet(vfc::uint32_t f_status, EExposureControlStatusBit_OmnivisionOX08D10 f_statusBit)
{
    const vfc::uint32_t statusCode = 1U << static_cast<vfc::uint32_t>(f_statusBit);
    return static_cast<vfc::uint32_t>(f_status & statusCode) != 0U;
}

vfc::int32_t controlCoarseIntegrationTimeVs(
    const imager::COmnivisionOX08D10& f_imager,
    vfc::CSI::si_second_f32_t         f_exposureTimeMainNew)
{
    const vfc::CSI::si_slope_f32_t exposureTimeMainFactor{f_exposureTimeMainNew / f_imager.getExposureTimeMain()};
    const vfc::int32_t             saturationValueLdrVs{
        f_imager.getSaturationValueLdr(static_cast<vfc::int32_t>(imager::COmnivisionOX08D10::ESubexposure::VS))};
    const vfc::float32_t saturationValueOld{
        vfc::numeric_cast<vfc::float32_t>(saturationValueLdrVs) *
        f_imager.getLdrToHdrScaleFactor(imager::COmnivisionOX08D10::ESubexposure::VS)};
    const auto saturationValueCurrent = saturationValueOld * exposureTimeMainFactor;

    const vfc::float32_t saturationValueTarget{vfc::numeric_cast<vfc::float32_t>((1U << f_imager.BITDEPTH) - 1U)};
    const auto           scaleFactorVs               = saturationValueCurrent / saturationValueTarget;
    const auto           exposureTimeVsNewLowerLimit = f_imager.getExposureTimeVs() * scaleFactorVs;

    // ceiling the result is necessary to make sure that VS won't get saturated
    constexpr auto roundingMode = imager::COmnivisionOX08D10::ERoundingMode::CEIL;
    // max und min vs integration times are already considered inside calcCoarseIntegrationTimeVs
    return f_imager.calcCoarseIntegrationTimeVs(exposureTimeVsNewLowerLimit, roundingMode);
}

CExposureResult_OmnivisionOX08D10 controlExposureHdrHistogram_OmnivisionOX08D10(
    const CExposureControlParams_OmnivisionOX08D10& f_paramsContextA,
    const CExposureControlParams_OmnivisionOX08D10& f_paramsContextB,
    const imager::COmnivisionOX08D10&               f_imager,
    const CHistogramView&                           f_histogramView,
    vfc::CSI::si_kilometre_per_hour_f32_t           f_velocity_kph,
    vfc::CSI::si_degree_per_second_f32_t            f_yawRate_degps)
{
    const auto exposureTimeOldMain = f_imager.getExposureTime(0);
    const auto exposureTimeOldVs   = f_imager.getExposureTime(f_imager.getNumSubexposures() - 1);

    auto baseResult = controlExposureHdrHistogram(
        f_paramsContextA.m_base, f_paramsContextB.m_base, f_imager, f_histogramView, f_velocity_kph, f_yawRate_degps);
    // in case of base result error, return empty control registers
    if (baseResult.m_status != 0U)
    {
        return {
            baseResult.m_status,
            static_cast<EContext>(f_imager.getExposureContext()),
            exposureTimeOldMain,
            exposureTimeOldVs,
            {}};
    }

    // determine new exposure times from exposure time limits
    // underexposure impacts "main" exposure time, while saturation impacts "very short" exposure time
    // motion blur theoretically impacts both exposure times, but should realistically never impact "very short"
    const auto& params = (baseResult.m_context == EContext::ContextA) ? f_paramsContextA : f_paramsContextB;

    // "main" exposure time
    const auto exposureTimeLimitUnderexposureMain =
        exposureTimeOldMain * vfc::CSI::si_slope_f32_t{baseResult.m_exposureTimeScaleFactorUnderexposure};
    const auto exposureTimeTargetMain =
        vfc::min(exposureTimeLimitUnderexposureMain, baseResult.m_exposureTimeLimitMotionBlur);
    // clip to exposure time constraints
    const auto exposureTimeNewMain = viper_imager_common::exposure::clipExposureTime(
        params.m_timeConstraintsMain, exposureTimeTargetMain, exposureTimeOldMain);

    // "very short" exposure time
    const vfc::int32_t coarseIntegrationTargetVs{controlCoarseIntegrationTimeVs(f_imager, exposureTimeNewMain)};
    const auto         exposureTimeNewVs = f_imager.calcExposureTimeVs(coarseIntegrationTargetVs);

    // encode new parameter to the control registers
    auto               controlledRegisters    = decltype(CExposureResult_OmnivisionOX08D10::m_imagerRegisters){};
    const vfc::int32_t numControlledRegisters = f_imager.getNumControlledRegistersExposureControl();
    controlledRegisters.resize(numControlledRegisters);
    auto controlledRegistersSpan = vfc::as_span(controlledRegisters);
    if (f_imager.isValidContextSwitchSetting())
    {
        const auto isEncodingSuccessful{f_imager.i2cEncodeExposureControl(
            exposureTimeNewMain,
            exposureTimeNewVs,
            f_imager.getEffectiveGroupId(),
            f_velocity_kph,
            f_yawRate_degps,
            controlledRegistersSpan)};
        if (!isEncodingSuccessful)
        {
            baseResult.m_status = setStatusBit(
                baseResult.m_status,
                EExposureControlStatusBit_OmnivisionOX08D10::ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR);
        }
    }
    else
    {
        baseResult.m_status = setStatusBit(
            baseResult.m_status, EExposureControlStatusBit_OmnivisionOX08D10::CONTEXT_SWITCH_SETTING_ERROR);
    }
    if (baseResult.m_status != 0U)
    {
        return {
            baseResult.m_status,
            static_cast<EContext>(f_imager.getExposureContext()),
            exposureTimeOldMain,
            exposureTimeOldVs,
            controlledRegisters};
    }
    return {baseResult.m_status, baseResult.m_context, exposureTimeNewMain, exposureTimeNewVs, controlledRegisters};
}

} // namespace exposure
} // namespace viper_imager_omnivision_ox08d10
