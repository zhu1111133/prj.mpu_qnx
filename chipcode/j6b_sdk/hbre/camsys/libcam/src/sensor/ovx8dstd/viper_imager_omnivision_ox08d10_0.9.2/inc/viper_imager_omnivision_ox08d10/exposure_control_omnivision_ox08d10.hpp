//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef EXPOSURE_CONTROL_OMNIVISION_OX08D10_HPP_INCLUDED
#define EXPOSURE_CONTROL_OMNIVISION_OX08D10_HPP_INCLUDED

#include "viper_imager_common/exposure_control_base.hpp"
#include "viper_imager_common/exposure_control_parameters.hpp"
#include "viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10.hpp"

#include "vfc/container/vfc_carray.hpp"
#include "vfc/container/vfc_fixedvector.hpp"
#include "vfc/container/vfc_span.hpp"
#include "vfc/core/vfc_siunits_convenienttypes.hpp"
#include "vfc/core/vfc_types.hpp"

namespace viper_imager_omnivision_ox08d10
{
namespace exposure
{

// types
using viper_imager_common::exposure::CEgomotionLut;
using viper_imager_common::exposure::CHistogramView;
using viper_imager_common::exposure::EContext;
using viper_imager_common::exposure::EExposureControlStatusBit;

/// @brief parameters for controlling exposure
struct CExposureControlParams_OmnivisionOX08D10
{
    /// @brief parameters for base exposure control
    viper_imager_common::exposure::CExposureControlParamsBase m_base;

    /// @brief parameters for exposure time constraints of "main" exposure time
    viper_imager_common::exposure::CExposureControlParamsTimeConstraints m_timeConstraintsMain;

    /// @brief parameters for exposure time constraints of "very short" exposure time
    viper_imager_common::exposure::CExposureControlParamsTimeConstraints m_timeConstraintsVs;
};

/// @brief check validity of exposure control parameters
bool checkExposureControlParameters(const CExposureControlParams_OmnivisionOX08D10& f_params);

/// @brief get default egomotion LUT for a certain context
CEgomotionLut getDefaultEgomotionLut_OmnivisionOX08D10(EContext f_context);

/// @brief default parameters for controlling exposure of Omnivision OX08D10 for certain context
/// @details choosing an exposure time is mainly a trade-off between SNR and motion blur. for a "driving" use case, the
///          minimal exposure time that still has sufficient SNR (i.e. no underexposure) is selected to optimize motion
///          blur. however, saturation and stricter egomotion constraints will reduce this "minimal exposure time" even
///          further as they are deemed more important
CExposureControlParams_OmnivisionOX08D10 getDefaultExposureControlParams_OmnivisionOX08D10(const EContext f_context);

/// @brief bits encoded into exposure control status specific for Omnivision OX08D10
enum class EExposureControlStatusBit_OmnivisionOX08D10 : vfc::int32_t
{
    CONTEXT_SWITCH_SETTING_ERROR          = static_cast<vfc::int32_t>(EExposureControlStatusBit::NUM_BITS) + 0,
    ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR = static_cast<vfc::int32_t>(EExposureControlStatusBit::NUM_BITS) + 1,
};

/// @brief return new exposure control status with given status bit active
vfc::uint32_t setStatusBit(vfc::uint32_t f_status, EExposureControlStatusBit_OmnivisionOX08D10 f_statusBit);

/// @brief return if status bit is set for exposure control status
bool isStatusBitSet(vfc::uint32_t f_status, EExposureControlStatusBit_OmnivisionOX08D10 f_statusBit);

/// @brief control coarse integration time of Vs, based on the target exposure time of main exposures
vfc::int32_t controlCoarseIntegrationTimeVs(
    const imager::COmnivisionOX08D10& f_imager,
    vfc::CSI::si_second_f32_t         f_exposureTimeMainNew);

/// @brief struct for returning an exposure result
struct CExposureResult_OmnivisionOX08D10
{
    /// @brief status code bit mask indicating state of the exposure control. 0U (= no bit is set) indicates valid
    vfc::uint32_t m_status;
    /// @brief exposure control context for which the new exposure time should be applied
    EContext m_context;
    /// @brief proposed new exposure time selected by the exposure control
    vfc::CSI::si_second_f32_t m_exposureTimeMain;
    /// @brief proposed new exposure time selected by the exposure control for "Very Short" subexposure
    vfc::CSI::si_second_f32_t m_exposureTimeVs;
    /// @brief imager registers to set to establish proposed exposure time
    vfc::TFixedVector<
        imager::COmnivisionOX08D10::CRegister,
        imager::COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_MAX>
        m_imagerRegisters;
};

CExposureResult_OmnivisionOX08D10 controlExposureHdrHistogram_OmnivisionOX08D10(
    const CExposureControlParams_OmnivisionOX08D10& f_paramsContextA,
    const CExposureControlParams_OmnivisionOX08D10& f_paramsContextB,
    const imager::COmnivisionOX08D10&               f_imager,
    const CHistogramView&                           f_histogramView,
    vfc::CSI::si_kilometre_per_hour_f32_t           f_velocity_kph,
    vfc::CSI::si_degree_per_second_f32_t            f_yawRate_degps);

} // namespace exposure
} // namespace viper_imager_omnivision_ox08d10

#endif // EXPOSURE_CONTROL_OMNIVISION_OX08D10_HPP_INCLUDED
