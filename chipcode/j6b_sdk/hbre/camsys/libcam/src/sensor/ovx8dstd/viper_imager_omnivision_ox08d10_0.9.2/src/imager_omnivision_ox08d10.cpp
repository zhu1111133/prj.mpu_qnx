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
#include "viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10_register_map.hpp" // PRQA S 1060 # Tool issue
#include "viper_imager_omnivision_ox08d10/version.hpp"

#include "vfc/core/vfc_static_assert.hpp"

namespace viper_imager_omnivision_ox08d10
{
namespace imager
{

VFC_STATIC_ASSERT(
    COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_MAX >=
    COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_ONE_VIRTUAL_CHANNEL);
VFC_STATIC_ASSERT(
    COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_MAX >=
    COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_TWO_VIRTUAL_CHANNELS);

// The following are fixes for undefined references errors
// https://stackoverflow.com/questions/8016780/undefined-reference-to-static-constexpr-char/8016853#8016853
constexpr vfc::int32_t              COmnivisionOX08D10::MAX_COARSE_INTEGRATION_TIME_VS;
constexpr vfc::int32_t              COmnivisionOX08D10::MIN_COARSE_INTEGRATION_TIME_VS;
constexpr vfc::int32_t              COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_ONE_VIRTUAL_CHANNEL;
constexpr vfc::int32_t              COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_TWO_VIRTUAL_CHANNELS;
constexpr vfc::CSI::si_second_f32_t COmnivisionOX08D10::IDLE_TIME_SEC_SUGGESTED;
constexpr vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::NUM_EXPOSURES> COmnivisionOX08D10::BITDEPTH_SUBEXPOSURES;
constexpr vfc::TCArray<vfc::int32_t, COmnivisionOX08D10::NUM_GROUPS>     COmnivisionOX08D10::CONFIGURABLE_GROUP_IDS;
constexpr vfc::TCArray<ERegisterAddress, COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_ONE_VIRTUAL_CHANNEL>
    COmnivisionOX08D10::EXPOSURE_CONTROL_REGISTER_ADDRESSES_ONE_VIRTUAL_CHANNEL;
constexpr vfc::TCArray<ERegisterAddress, COmnivisionOX08D10::EXPOSURE_CONTROL_NUM_REGISTERS_TWO_VIRTUAL_CHANNELS>
    COmnivisionOX08D10::EXPOSURE_CONTROL_REGISTER_ADDRESSES_TWO_VIRTUAL_CHANNELS;
constexpr vfc::TCArray<vfc::int32_t, COmnivisionOX08D10::NUM_GROUPS_FOR_CONTEXT_SWITCH>
    COmnivisionOX08D10::GROUP_IDS_FOR_CONTEXT_SWITCH;

namespace
{
/// @brief maximum operation temperature as per documentation
constexpr vfc::CSI::si_kelvin_f32_t TEMPERATURE_MAX{273.15F + 125.0F};

/// @brief emva1288 measurements where performed for room temperature and up, so use this as a lower limit in
///        temperature dependent calculations, to avoid extrapolation
constexpr vfc::CSI::si_kelvin_f32_t EMVA1288_TEMPERATURE_MEASURED_MIN{298.15F}; // 25C ~room temperature

constexpr vfc::float32_t            EMVA1288_SYSTEM_GAIN_BASE_HCG{0.3113421F};
constexpr vfc::float32_t            EMVA1288_VARIANCE_DARK_0_HCG{0.85135671F};
constexpr vfc::float32_t            EMVA1288_MU_I_REF_HCG{28.473643F};
constexpr vfc::CSI::si_kelvin_f32_t EMVA1288_TEMPERATURE_REF_HCG{358.15F};
constexpr vfc::CSI::si_kelvin_f32_t EMVA1288_TEMPERATURE_DOUBLING_HCG{6.2024783F};
constexpr vfc::float32_t            EMVA1288_SYSTEM_GAIN_BASE_LCG{0.066181818F};
constexpr vfc::float32_t            EMVA1288_VARIANCE_DARK_0_LCG{51.816103F};
constexpr vfc::float32_t            EMVA1288_MU_I_REF_LCG{21.8F};
constexpr vfc::CSI::si_kelvin_f32_t EMVA1288_TEMPERATURE_REF_LCG{358.15F};
constexpr vfc::CSI::si_kelvin_f32_t EMVA1288_TEMPERATURE_DOUBLING_LCG{6.F};
constexpr vfc::float32_t            EMVA1288_SYSTEM_GAIN_BASE_LOFIC{0.0035692308F};
constexpr vfc::float32_t            EMVA1288_VARIANCE_DARK_0_LOFIC{88200.151F};
constexpr vfc::float32_t            EMVA1288_MU_I_REF_LOFIC{4058.8F};
constexpr vfc::CSI::si_kelvin_f32_t EMVA1288_TEMPERATURE_REF_LOFIC{358.15F};
constexpr vfc::CSI::si_kelvin_f32_t EMVA1288_TEMPERATURE_DOUBLING_LOFIC{6.F};
constexpr vfc::float32_t            EMVA1288_SYSTEM_GAIN_BASE_VS{0.066181818F};
constexpr vfc::float32_t            EMVA1288_VARIANCE_DARK_0_VS{51.816103F};
constexpr vfc::float32_t            EMVA1288_MU_I_REF_VS{21.8F};
constexpr vfc::CSI::si_kelvin_f32_t EMVA1288_TEMPERATURE_REF_VS{358.15F};
constexpr vfc::CSI::si_kelvin_f32_t EMVA1288_TEMPERATURE_DOUBLING_VS{6.F};

constexpr vfc::TCArray<vfc::float32_t, 4> EMVA1288_SYSTEM_GAINS_BASE{{
    EMVA1288_SYSTEM_GAIN_BASE_HCG,
    EMVA1288_SYSTEM_GAIN_BASE_LCG,
    EMVA1288_SYSTEM_GAIN_BASE_LOFIC,
    EMVA1288_SYSTEM_GAIN_BASE_VS,
}};

constexpr vfc::TCArray<viper_imager_common::imager::emva1288::CParameters, 4> EMVA1288_PARAMETERS{
    {{0.0F,
      EMVA1288_VARIANCE_DARK_0_HCG,
      EMVA1288_MU_I_REF_HCG,
      EMVA1288_TEMPERATURE_REF_HCG,
      EMVA1288_TEMPERATURE_DOUBLING_HCG},
     {0.0F,
      EMVA1288_VARIANCE_DARK_0_LCG,
      EMVA1288_MU_I_REF_LCG,
      EMVA1288_TEMPERATURE_REF_LCG,
      EMVA1288_TEMPERATURE_DOUBLING_LCG},
     {0.0F,
      EMVA1288_VARIANCE_DARK_0_LOFIC,
      EMVA1288_MU_I_REF_LOFIC,
      EMVA1288_TEMPERATURE_REF_LOFIC,
      EMVA1288_TEMPERATURE_DOUBLING_LOFIC},
     {0.0F,
      EMVA1288_VARIANCE_DARK_0_VS,
      EMVA1288_MU_I_REF_VS,
      EMVA1288_TEMPERATURE_REF_VS,
      EMVA1288_TEMPERATURE_DOUBLING_VS}}};

constexpr vfc::TCArray<vfc::float32_t, 4> ILLUMINANCE_SENSITIVITIES_CLEAR_CIE_D65_SUNNY_120DEGREE_B1 = {
    {4532.5981F, 4532.5981F, 4532.5981F, 4532.5981F}};

// HCG, LCG, LOFIC use the same control registers for coarse/fine integration time
constexpr vfc::TCArray<EHeaderMapIndex, 8> COARSE_INTEGRATION_TIME_INDEX_R // PRQA S 4143 # Tool issue, see CDF-2922.
    {{                                                                     // HCG, LCG, LOFIC
      EHeaderMapIndex::EGC_HCG_CTRL_0E,
      EHeaderMapIndex::EGC_HCG_CTRL_0F,
      EHeaderMapIndex::EGC_HCG_CTRL_0E,
      EHeaderMapIndex::EGC_HCG_CTRL_0F,
      EHeaderMapIndex::EGC_HCG_CTRL_0E,
      EHeaderMapIndex::EGC_HCG_CTRL_0F,
      // VS
      EHeaderMapIndex::EGC_VS_CTRL_0E,
      EHeaderMapIndex::EGC_VS_CTRL_0F}};

constexpr vfc::TCArray<EHeaderMapIndex, 4> FINE_INTEGRATION_TIME_INDEX_R // PRQA S 4143 # Tool issue, see CDF-2922.
    {{EHeaderMapIndex::EGC_HCG_CTRL_10,
      EHeaderMapIndex::EGC_HCG_CTRL_10,
      EHeaderMapIndex::EGC_HCG_CTRL_10,
      EHeaderMapIndex::EGC_VS_CTRL_10}};

constexpr vfc::TCArray<EHeaderMapIndex, 8> ANALOG_GAIN_INDEX_R // PRQA S 4143 # Tool issue, see CDF-2922.
    {{                                                         // HCG
      EHeaderMapIndex::EGC_HCG_CTRL_1E,
      EHeaderMapIndex::EGC_HCG_CTRL_1F,
      // LCG
      EHeaderMapIndex::EGC_LCG_CTRL_1E,
      EHeaderMapIndex::EGC_LCG_CTRL_1F,
      // LOFIC
      EHeaderMapIndex::EGC_LOFIC_CTRL_1E,
      EHeaderMapIndex::EGC_LOFIC_CTRL_1F,
      // VS
      EHeaderMapIndex::EGC_VS_CTRL_1E,
      EHeaderMapIndex::EGC_VS_CTRL_1F}};

constexpr vfc::TCArray<EHeaderMapIndex, 12> DIGITAL_GAIN_INDEX_R // PRQA S 4143 # Tool issue, see CDF-2922.
    {{                                                           // HCG
      EHeaderMapIndex::EGC_HCG_CTRL_18,
      EHeaderMapIndex::EGC_HCG_CTRL_19,
      EHeaderMapIndex::EGC_HCG_CTRL_1A,
      // LCG
      EHeaderMapIndex::EGC_LCG_CTRL_18,
      EHeaderMapIndex::EGC_LCG_CTRL_19,
      EHeaderMapIndex::EGC_LCG_CTRL_1A,
      // LOFIC
      EHeaderMapIndex::EGC_LOFIC_CTRL_18,
      EHeaderMapIndex::EGC_LOFIC_CTRL_19,
      EHeaderMapIndex::EGC_LOFIC_CTRL_1A,
      // VS
      EHeaderMapIndex::EGC_VS_CTRL_18,
      EHeaderMapIndex::EGC_VS_CTRL_1A,
      EHeaderMapIndex::EGC_VS_CTRL_1A}};

constexpr vfc::TCArray<EHeaderMapIndex, 8> CONVERSION_GAIN_SCALE_INDEX_RW // PRQA S 4143 # Tool issue, see CDF-2922.
    {{                                                                    // HCG
      EHeaderMapIndex::L_SCALE_GAIN_H,
      EHeaderMapIndex::L_SCALE_GAIN_L,
      // LCG
      EHeaderMapIndex::M_SCALE_GAIN_H,
      EHeaderMapIndex::M_SCALE_GAIN_L,
      // LOFIC
      EHeaderMapIndex::S_SCALE_GAIN_H,
      EHeaderMapIndex::S_SCALE_GAIN_L,
      // VS
      EHeaderMapIndex::V_SCALE_GAIN_H,
      EHeaderMapIndex::V_SCALE_GAIN_L}};

constexpr vfc::TCArray<EHeaderMapIndex, 9> EFFECTIVE_RATIO_INDEX_R // PRQA S 4143 # Tool issue, see CDF-2922.
    {{                                                             // LOFIC/VS
      EHeaderMapIndex::COMBINE_0_ISP_RO_55,
      EHeaderMapIndex::COMBINE_0_ISP_RO_56,
      EHeaderMapIndex::COMBINE_0_ISP_RO_57,
      // LCG/LOFIC
      EHeaderMapIndex::COMBINE_1_ISP_RO_55,
      EHeaderMapIndex::COMBINE_1_ISP_RO_56,
      EHeaderMapIndex::COMBINE_1_ISP_RO_57,
      // HCG/LCG
      EHeaderMapIndex::COMBINE_2_ISP_RO_55,
      EHeaderMapIndex::COMBINE_2_ISP_RO_56,
      EHeaderMapIndex::COMBINE_2_ISP_RO_57}};

constexpr vfc::TCArray<EHeaderMapIndex, 10>
    NUM_OF_FRAMES_STAYING_IN_GROUP_INDEX_RW // PRQA S 4143 # Tool issue, see CDF-2922.
    {{
        EHeaderMapIndex::GRP_HOLD_CTRL_C,  // Group 0
        EHeaderMapIndex::GRP_HOLD_CTRL_D,  // Group 1
        EHeaderMapIndex::GRP_HOLD_CTRL_E,  // Group 2
        EHeaderMapIndex::GRP_HOLD_CTRL_F,  // Group 3
        EHeaderMapIndex::GRP_HOLD_CTRL_F,  // Group 4 has no assigned register, only placeholder
        EHeaderMapIndex::GRP_HOLD_CTRL_F,  // Group 5 has no assigned register, only placeholder
        EHeaderMapIndex::GRP_HOLD_CTRL_10, // Group 6
        EHeaderMapIndex::GRP_HOLD_CTRL_11, // Group 7
        EHeaderMapIndex::GRP_HOLD_CTRL_12, // Group 8
        EHeaderMapIndex::GRP_HOLD_CTRL_13, // Group 9
    }};

constexpr vfc::TCArray<EHeaderMapIndex, 33> COMPANDING_PWL0_X_POINT_INDEX_RW // PRQA S 4143 # Tool issue, see CDF-2922.
    {{EHeaderMapIndex::NON_RISC_1_1,   EHeaderMapIndex::NON_RISC_2_2,   EHeaderMapIndex::NON_RISC_3_3,
      EHeaderMapIndex::NON_RISC_4_4,   EHeaderMapIndex::NON_RISC_5_5,   EHeaderMapIndex::NON_RISC_6_6,
      EHeaderMapIndex::NON_RISC_7_7,   EHeaderMapIndex::NON_RISC_8_8,   EHeaderMapIndex::NON_RISC_9_9,
      EHeaderMapIndex::NON_RISC_A,     EHeaderMapIndex::NON_RISC_B,     EHeaderMapIndex::NON_RISC_C,
      EHeaderMapIndex::NON_RISC_D,     EHeaderMapIndex::NON_RISC_E,     EHeaderMapIndex::NON_RISC_F,
      EHeaderMapIndex::NON_RISC_10_10, EHeaderMapIndex::NON_RISC_11_11, EHeaderMapIndex::NON_RISC_12_12,
      EHeaderMapIndex::NON_RISC_13_13, EHeaderMapIndex::NON_RISC_14_14, EHeaderMapIndex::NON_RISC_15_15,
      EHeaderMapIndex::NON_RISC_16_16, EHeaderMapIndex::NON_RISC_17_17, EHeaderMapIndex::NON_RISC_18_18,
      EHeaderMapIndex::NON_RISC_19_19, EHeaderMapIndex::NON_RISC_1A,    EHeaderMapIndex::NON_RISC_1B,
      EHeaderMapIndex::NON_RISC_1C,    EHeaderMapIndex::NON_RISC_1D,    EHeaderMapIndex::NON_RISC_1E,
      EHeaderMapIndex::NON_RISC_1F,    EHeaderMapIndex::NON_RISC_20_20, EHeaderMapIndex::NON_RISC_21}};

constexpr vfc::TCArray<EHeaderMapIndex, 99> COMPANDING_PWL0_Y_POINT_INDEX_RW // PRQA S 4143 # Tool issue, see CDF-2922.
    {{EHeaderMapIndex::NON_RISC_22, EHeaderMapIndex::NON_RISC_23, EHeaderMapIndex::NON_RISC_24,
      EHeaderMapIndex::NON_RISC_25, EHeaderMapIndex::NON_RISC_26, EHeaderMapIndex::NON_RISC_27,
      EHeaderMapIndex::NON_RISC_28, EHeaderMapIndex::NON_RISC_29, EHeaderMapIndex::NON_RISC_2A,
      EHeaderMapIndex::NON_RISC_2B, EHeaderMapIndex::NON_RISC_2C, EHeaderMapIndex::NON_RISC_2D,
      EHeaderMapIndex::NON_RISC_2E, EHeaderMapIndex::NON_RISC_2F, EHeaderMapIndex::NON_RISC_30,
      EHeaderMapIndex::NON_RISC_31, EHeaderMapIndex::NON_RISC_32, EHeaderMapIndex::NON_RISC_33,
      EHeaderMapIndex::NON_RISC_34, EHeaderMapIndex::NON_RISC_35, EHeaderMapIndex::NON_RISC_36,
      EHeaderMapIndex::NON_RISC_37, EHeaderMapIndex::NON_RISC_38, EHeaderMapIndex::NON_RISC_39,
      EHeaderMapIndex::NON_RISC_3A, EHeaderMapIndex::NON_RISC_3B, EHeaderMapIndex::NON_RISC_3C,
      EHeaderMapIndex::NON_RISC_3D, EHeaderMapIndex::NON_RISC_3E, EHeaderMapIndex::NON_RISC_3F,
      EHeaderMapIndex::NON_RISC_40, EHeaderMapIndex::NON_RISC_41, EHeaderMapIndex::NON_RISC_42,
      EHeaderMapIndex::NON_RISC_43, EHeaderMapIndex::NON_RISC_44, EHeaderMapIndex::NON_RISC_45,
      EHeaderMapIndex::NON_RISC_46, EHeaderMapIndex::NON_RISC_47, EHeaderMapIndex::NON_RISC_48,
      EHeaderMapIndex::NON_RISC_49, EHeaderMapIndex::NON_RISC_4A, EHeaderMapIndex::NON_RISC_4B,
      EHeaderMapIndex::NON_RISC_4C, EHeaderMapIndex::NON_RISC_4D, EHeaderMapIndex::NON_RISC_4E,
      EHeaderMapIndex::NON_RISC_4F, EHeaderMapIndex::NON_RISC_50, EHeaderMapIndex::NON_RISC_51,
      EHeaderMapIndex::NON_RISC_52, EHeaderMapIndex::NON_RISC_53, EHeaderMapIndex::NON_RISC_54,
      EHeaderMapIndex::NON_RISC_55, EHeaderMapIndex::NON_RISC_56, EHeaderMapIndex::NON_RISC_57,
      EHeaderMapIndex::NON_RISC_58, EHeaderMapIndex::NON_RISC_59, EHeaderMapIndex::NON_RISC_5A,
      EHeaderMapIndex::NON_RISC_5B, EHeaderMapIndex::NON_RISC_5C, EHeaderMapIndex::NON_RISC_5D,
      EHeaderMapIndex::NON_RISC_5E, EHeaderMapIndex::NON_RISC_5F, EHeaderMapIndex::NON_RISC_60,
      EHeaderMapIndex::NON_RISC_61, EHeaderMapIndex::NON_RISC_62, EHeaderMapIndex::NON_RISC_63,
      EHeaderMapIndex::NON_RISC_64, EHeaderMapIndex::NON_RISC_65, EHeaderMapIndex::NON_RISC_66,
      EHeaderMapIndex::NON_RISC_67, EHeaderMapIndex::NON_RISC_68, EHeaderMapIndex::NON_RISC_69,
      EHeaderMapIndex::NON_RISC_6A, EHeaderMapIndex::NON_RISC_6B, EHeaderMapIndex::NON_RISC_6C,
      EHeaderMapIndex::NON_RISC_6D, EHeaderMapIndex::NON_RISC_6E, EHeaderMapIndex::NON_RISC_6F,
      EHeaderMapIndex::NON_RISC_70, EHeaderMapIndex::NON_RISC_71, EHeaderMapIndex::NON_RISC_72,
      EHeaderMapIndex::NON_RISC_73, EHeaderMapIndex::NON_RISC_74, EHeaderMapIndex::NON_RISC_75,
      EHeaderMapIndex::NON_RISC_76, EHeaderMapIndex::NON_RISC_77, EHeaderMapIndex::NON_RISC_78,
      EHeaderMapIndex::NON_RISC_79, EHeaderMapIndex::NON_RISC_7A, EHeaderMapIndex::NON_RISC_7B,
      EHeaderMapIndex::NON_RISC_7C, EHeaderMapIndex::NON_RISC_7D, EHeaderMapIndex::NON_RISC_7E,
      EHeaderMapIndex::NON_RISC_7F, EHeaderMapIndex::NON_RISC_80, EHeaderMapIndex::NON_RISC_81,
      EHeaderMapIndex::NON_RISC_82, EHeaderMapIndex::NON_RISC_83, EHeaderMapIndex::NON_RISC_84}};

constexpr vfc::TCArray<EHeaderMapIndex, 5> HISTOGRAM_BAYER_MASK_INDEX_RW // PRQA S 4143 # Tool issue, see CDF-2922.
    {{EHeaderMapIndex::STAT0_CTRL_01,
      EHeaderMapIndex::STAT1_CTRL_01,
      EHeaderMapIndex::STAT2_CTRL_01,
      EHeaderMapIndex::STAT3_CTRL_01,
      EHeaderMapIndex::STAT4_CTRL_01}};

constexpr vfc::TCArray<EHeaderMapIndex, 40> HISTOGRAM_ROI_INDEX_RW // PRQA S 4143 # Tool issue, see CDF-2922.
    {{                                                             // STAT0
      EHeaderMapIndex::STAT0_CTRL_04,
      EHeaderMapIndex::STAT0_CTRL_05,
      EHeaderMapIndex::STAT0_CTRL_06,
      EHeaderMapIndex::STAT0_CTRL_07,
      EHeaderMapIndex::STAT0_CTRL_08,
      EHeaderMapIndex::STAT0_CTRL_09,
      EHeaderMapIndex::STAT0_CTRL_0A,
      EHeaderMapIndex::STAT0_CTRL_0B,
      // STAT1
      EHeaderMapIndex::STAT1_CTRL_04,
      EHeaderMapIndex::STAT1_CTRL_05,
      EHeaderMapIndex::STAT1_CTRL_06,
      EHeaderMapIndex::STAT1_CTRL_07,
      EHeaderMapIndex::STAT1_CTRL_08,
      EHeaderMapIndex::STAT1_CTRL_09,
      EHeaderMapIndex::STAT1_CTRL_0A,
      EHeaderMapIndex::STAT1_CTRL_0B,
      // STAT2
      EHeaderMapIndex::STAT2_CTRL_04,
      EHeaderMapIndex::STAT2_CTRL_05,
      EHeaderMapIndex::STAT2_CTRL_06,
      EHeaderMapIndex::STAT2_CTRL_07,
      EHeaderMapIndex::STAT2_CTRL_08,
      EHeaderMapIndex::STAT2_CTRL_09,
      EHeaderMapIndex::STAT2_CTRL_0A,
      EHeaderMapIndex::STAT2_CTRL_0B,
      // STAT3
      EHeaderMapIndex::STAT3_CTRL_04,
      EHeaderMapIndex::STAT3_CTRL_05,
      EHeaderMapIndex::STAT3_CTRL_06,
      EHeaderMapIndex::STAT3_CTRL_07,
      EHeaderMapIndex::STAT3_CTRL_08,
      EHeaderMapIndex::STAT3_CTRL_09,
      EHeaderMapIndex::STAT3_CTRL_0A,
      EHeaderMapIndex::STAT3_CTRL_0B,
      // STAT4
      EHeaderMapIndex::STAT4_CTRL_04,
      EHeaderMapIndex::STAT4_CTRL_05,
      EHeaderMapIndex::STAT4_CTRL_06,
      EHeaderMapIndex::STAT4_CTRL_07,
      EHeaderMapIndex::STAT4_CTRL_08,
      EHeaderMapIndex::STAT4_CTRL_09,
      EHeaderMapIndex::STAT4_CTRL_0A,
      EHeaderMapIndex::STAT4_CTRL_0B}};

constexpr vfc::TCArray<EHeaderMapIndex, 10> HISTOGRAM_CONTROL_POINT_INDEX_RW // PRQA S 4143 # Tool issue, see CDF-2922.
    {{EHeaderMapIndex::STAT0_CTRL_02,
      EHeaderMapIndex::STAT0_CTRL_03,
      EHeaderMapIndex::STAT1_CTRL_02,
      EHeaderMapIndex::STAT1_CTRL_03,
      EHeaderMapIndex::STAT2_CTRL_02,
      EHeaderMapIndex::STAT2_CTRL_03,
      EHeaderMapIndex::STAT3_CTRL_02,
      EHeaderMapIndex::STAT3_CTRL_03,
      EHeaderMapIndex::STAT4_CTRL_02,
      EHeaderMapIndex::STAT4_CTRL_03}};

constexpr vfc::TCArray<EHeaderMapIndex, 5> HISTOGRAM_SOURCE_INDEX_RW // PRQA S 4143 # Tool issue, see CDF-2922.
    {{EHeaderMapIndex::STAT0_CTRL_16,
      EHeaderMapIndex::STAT1_CTRL_16,
      EHeaderMapIndex::STAT2_CTRL_16,
      EHeaderMapIndex::STAT3_CTRL_16,
      EHeaderMapIndex::STAT4_CTRL_16}};

constexpr vfc::TCArray<EHeaderMapIndex, 8> BLACK_LEVEL_TARGET_INDEX_RW // PRQA S 4143 # Tool issue, see CDF-2922.
    {{EHeaderMapIndex::BLK_LVL_TARGET_HCG_H,
      EHeaderMapIndex::BLK_LVL_TARGET_HCG_L,
      EHeaderMapIndex::BLK_LVL_TARGET_LCG_H,
      EHeaderMapIndex::BLK_LVL_TARGET_LCG_L,
      EHeaderMapIndex::BLK_LVL_TARGET_LOFIC_H,
      EHeaderMapIndex::BLK_LVL_TARGET_LOFIC_L,
      EHeaderMapIndex::BLK_LVL_TARGET_VS_H,
      EHeaderMapIndex::BLK_LVL_TARGET_VS_L}};

} // namespace

vfc::int32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getCoarseIntegrationTime(ESubexposure f_subexposure) const
{
    VFC_ASSERT((f_subexposure >= ESubexposure::FIRST) && (f_subexposure <= ESubexposure::LAST));
    const vfc::int32_t subexposureIdx{
        static_cast<vfc::int32_t>(vfc::clampValueToMinMax(ESubexposure::FIRST, f_subexposure, ESubexposure::LAST))};
    const vfc::uint32_t coarseIntegrationTime{
        (static_cast<vfc::uint32_t>(getItem(COARSE_INTEGRATION_TIME_INDEX_R[subexposureIdx * 2])) << 8U) |
        static_cast<vfc::uint32_t>(getItem(COARSE_INTEGRATION_TIME_INDEX_R[subexposureIdx * 2 + 1]))};
    return static_cast<vfc::int32_t>(coarseIntegrationTime);
}

vfc::int32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getFineIntegrationTime(ESubexposure f_subexposure) const
{
    VFC_ASSERT((f_subexposure >= ESubexposure::FIRST) && (f_subexposure <= ESubexposure::LAST));
    const vfc::int32_t subexposureIdx{
        static_cast<vfc::int32_t>(vfc::clampValueToMinMax(ESubexposure::FIRST, f_subexposure, ESubexposure::LAST))};
    const vfc::uint32_t fineIntegrationTime{
        (static_cast<vfc::uint32_t>(getItem(FINE_INTEGRATION_TIME_INDEX_R[subexposureIdx])) & 0xF0U) >> 4U};
    return static_cast<vfc::int32_t>(fineIntegrationTime);
}

vfc::CSI::si_second_f32_t COmnivisionOX08D10::CEmbeddedHeaderBase::calcExposureTimeSeconds(
    const vfc::int32_t             f_lineDurationClocks,
    const vfc::int32_t             f_coarseIntegrationTime,
    const vfc::int32_t             f_fineIntegrationTime,
    const vfc::CSI::si_hertz_f32_t f_systemClockHz)
{
    const vfc::float32_t exposureTimeClocks{
        (static_cast<vfc::float32_t>(f_coarseIntegrationTime) +
         static_cast<vfc::float32_t>(f_fineIntegrationTime) / 16.F) *
        static_cast<vfc::float32_t>(f_lineDurationClocks)};
    return exposureTimeClocks / f_systemClockHz;
}

vfc::CSI::si_second_f32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getExposureTime(
    ESubexposure             f_subexposure,
    vfc::CSI::si_hertz_f32_t f_systemClock) const
{
    const vfc::int32_t coarseIntegrationTime{getCoarseIntegrationTime(f_subexposure)};
    const vfc::int32_t fineIntegrationTime{getFineIntegrationTime(f_subexposure)};
    const vfc::int32_t lineDurationClock{getLineDurationClocks()};
    return calcExposureTimeSeconds(lineDurationClock, coarseIntegrationTime, fineIntegrationTime, f_systemClock);
}

vfc::float32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getAnalogGain(ESubexposure f_subexposure) const
{
    VFC_ASSERT((f_subexposure >= ESubexposure::FIRST) && (f_subexposure <= ESubexposure::LAST));
    const vfc::int32_t subexposureIdx{
        static_cast<vfc::int32_t>(vfc::clampValueToMinMax(ESubexposure::FIRST, f_subexposure, ESubexposure::LAST))};
    const vfc::float32_t analogGainInt{
        vfc::numeric_cast<vfc::float32_t>(getItem(ANALOG_GAIN_INDEX_R[subexposureIdx * 2]) & 0x0FU)};
    const vfc::float32_t analogGainFrac{
        vfc::numeric_cast<vfc::float32_t>(getItem(ANALOG_GAIN_INDEX_R[subexposureIdx * 2 + 1]) & 0x0FU) / 16.0F};
    return analogGainInt + analogGainFrac;
}
vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES>
COmnivisionOX08D10::CEmbeddedHeaderBase::getAnalogGains() const
{
    vfc::TCArray<vfc::float32_t, NUM_EXPOSURES> analogGains{};
    for (vfc::int32_t idx{0}; idx < NUM_EXPOSURES; ++idx)
    {
        analogGains[idx] = getAnalogGain(static_cast<ESubexposure>(idx));
    }
    return analogGains;
}
vfc::float32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getDigitalGain(ESubexposure f_subexposure) const
{
    VFC_ASSERT((f_subexposure >= ESubexposure::FIRST) && (f_subexposure <= ESubexposure::LAST));
    const vfc::int32_t subexposureIdx{
        static_cast<vfc::int32_t>(vfc::clampValueToMinMax(ESubexposure::FIRST, f_subexposure, ESubexposure::LAST))};
    const vfc::float32_t digitalGainInt{
        vfc::numeric_cast<vfc::float32_t>(getItem(DIGITAL_GAIN_INDEX_R[subexposureIdx * 3]))};
    const vfc::uint8_t  digitalGainFracMsb{getItem(DIGITAL_GAIN_INDEX_R[subexposureIdx * 3 + 1])};
    const vfc::uint8_t  digitalGainFracLsb{getItem(DIGITAL_GAIN_INDEX_R[subexposureIdx * 3 + 2])};
    const vfc::uint32_t digitalGainFrac_u32{
        (static_cast<vfc::uint32_t>(digitalGainFracMsb) << 2U) |
        ((static_cast<vfc::uint32_t>(digitalGainFracLsb) & 0xC0U) >> 6U)};
    const vfc::float32_t digitalGainFrac{vfc::numeric_cast<vfc::float32_t>(digitalGainFrac_u32) / 1024.0F}; // pow(2,10)
    return digitalGainInt + digitalGainFrac;
}
vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES>
COmnivisionOX08D10::CEmbeddedHeaderBase::getDigitalGains() const
{
    vfc::TCArray<vfc::float32_t, NUM_EXPOSURES> digitalGains{};
    for (vfc::int32_t idx{0}; idx < NUM_EXPOSURES; ++idx)
    {
        digitalGains[idx] = getDigitalGain(static_cast<ESubexposure>(idx));
    }
    return digitalGains;
}
vfc::float32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getConversionGainScale(ESubexposure f_subexposure) const
{
    VFC_ASSERT((f_subexposure >= ESubexposure::FIRST) && (f_subexposure <= ESubexposure::LAST));
    const vfc::int32_t subexposureIdx{
        static_cast<vfc::int32_t>(vfc::clampValueToMinMax(ESubexposure::FIRST, f_subexposure, ESubexposure::LAST))};
    const vfc::uint32_t conversionGainScaleInt{
        (static_cast<vfc::uint32_t>(getItem(CONVERSION_GAIN_SCALE_INDEX_RW[subexposureIdx * 2])) << 8U) |
        static_cast<vfc::uint32_t>(getItem(CONVERSION_GAIN_SCALE_INDEX_RW[subexposureIdx * 2 + 1]))};
    return static_cast<vfc::float32_t>(conversionGainScaleInt) / 64.0F; // pow(2,6)
}

vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES>
COmnivisionOX08D10::CEmbeddedHeaderBase::getConversionGainScales() const
{
    vfc::TCArray<vfc::float32_t, NUM_EXPOSURES> conversionGainScales{};
    for (vfc::int32_t idx{0}; idx < NUM_EXPOSURES; ++idx)
    {
        conversionGainScales[idx] = getConversionGainScale(static_cast<ESubexposure>(idx));
    }
    return conversionGainScales;
}

vfc::float32_t
COmnivisionOX08D10::CEmbeddedHeaderBase::getEffectiveRatioStepwise(EEffectiveRatioIndex f_effectiveRatioIdx) const
{
    VFC_ASSERT(
        (f_effectiveRatioIdx >= EEffectiveRatioIndex::LOFIC_VS) &&
        (f_effectiveRatioIdx <= EEffectiveRatioIndex::HCG_LCG));
    const vfc::int32_t  effectiveRatioIdx{static_cast<vfc::int32_t>(
        vfc::clampValueToMinMax(EEffectiveRatioIndex::LOFIC_VS, f_effectiveRatioIdx, EEffectiveRatioIndex::HCG_LCG))};
    const vfc::uint32_t effectiveRatiosStepwiseInt{
        ((static_cast<vfc::uint32_t>(getItem(EFFECTIVE_RATIO_INDEX_R[effectiveRatioIdx * 3])) & 0x0FU) << 16U) |
        (static_cast<vfc::uint32_t>(getItem(EFFECTIVE_RATIO_INDEX_R[effectiveRatioIdx * 3 + 1])) << 8U) |
        static_cast<vfc::uint32_t>(getItem(EFFECTIVE_RATIO_INDEX_R[effectiveRatioIdx * 3 + 2]))};
    return static_cast<vfc::float32_t>(effectiveRatiosStepwiseInt) / 1024.0F;
}

vfc::TCArray<vfc::float32_t, COmnivisionOX08D10::NUM_EXPOSURES>
COmnivisionOX08D10::CEmbeddedHeaderBase::getLdrToHdrScaleFactors() const
{
    const vfc::float32_t effectiveRatioHcgToLcg{getEffectiveRatioStepwise(EEffectiveRatioIndex::HCG_LCG)};
    const vfc::float32_t effectiveRatioLcgToLofic{getEffectiveRatioStepwise(EEffectiveRatioIndex::LCG_LOFIC)};
    const vfc::float32_t effectiveRatioLoficToVs{getEffectiveRatioStepwise(EEffectiveRatioIndex::LOFIC_VS)};
    vfc::TCArray<vfc::float32_t, NUM_EXPOSURES> ldrToHdrScaleFactors{};
    ldrToHdrScaleFactors[0] = 1.F;                                                // HCG always be 1
    ldrToHdrScaleFactors[1] = ldrToHdrScaleFactors[0] * effectiveRatioHcgToLcg;   // LCG
    ldrToHdrScaleFactors[2] = ldrToHdrScaleFactors[1] * effectiveRatioLcgToLofic; // LOFIC
    ldrToHdrScaleFactors[3] = ldrToHdrScaleFactors[2] * effectiveRatioLoficToVs;  // Vs
    return ldrToHdrScaleFactors;
}

vfc::int32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getLineDurationClocks() const
{
    const vfc::uint32_t hts1{
        (static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::HTS_DCG_H)) << 8U) |
        static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::HTS_DCG_L))};
    const vfc::uint32_t hts2{
        (static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::HTS_VS_H)) << 8U) |
        static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::HTS_VS_L))};
    const vfc::uint32_t hts{hts1 + hts2};
    return static_cast<vfc::int32_t>(hts);
}

vfc::int32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getFrameDurationLines() const
{
    const vfc::uint32_t vts{
        (static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::VTS_H)) << 8U) |
        (static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::VTS_L)))};
    return static_cast<vfc::int32_t>(vts);
}

vfc::uint32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getFrameCount() const
{
    const uint32_t frameCount3{static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::VFIFO_FCNT3)) << 24U};
    const uint32_t frameCount2{static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::VFIFO_FCNT2)) << 16U};
    const uint32_t frameCount1{static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::VFIFO_FCNT1)) << 8U};
    const uint32_t frameCount0{static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::VFIFO_FCNT0))};
    return frameCount3 | frameCount2 | frameCount1 | frameCount0;
}

bool COmnivisionOX08D10::CEmbeddedHeaderBase::isGroupLaunchAutomated() const
{
    const uint32_t groupLaunchAutomated{
        (static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::GRP_HOLD_CTRL_17)) & 0x10U) >> 4U};
    return static_cast<bool>(groupLaunchAutomated);
}
bool COmnivisionOX08D10::CEmbeddedHeaderBase::isGroupLaunchRepeated() const
{
    const uint32_t groupLaunchRepeated{
        (static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::GRP_HOLD_CTRL_17)) & 0x20U) >> 5U};
    return static_cast<bool>(groupLaunchRepeated);
}
vfc::int32_t
COmnivisionOX08D10::CEmbeddedHeaderBase::getNumberOfFramesStayingInGroup(const vfc::int32_t f_groupId) const
{
    if (!COmnivisionOX08D10::isValidGroupId(f_groupId))
    {
        return -1;
    }
    return static_cast<vfc::int32_t>(getItem(NUM_OF_FRAMES_STAYING_IN_GROUP_INDEX_RW[f_groupId]));
}
bool COmnivisionOX08D10::CEmbeddedHeaderBase::isValidContextSwitchSetting() const
{
    if ((!isGroupLaunchAutomated()) || (!isGroupLaunchRepeated()))
    {
        return false;
    }
    for (const vfc::int32_t groupId : CONFIGURABLE_GROUP_IDS)
    {
        // number of frames staying in a group enabled for context switch should be exact 1
        // otherwise  0
        const bool         isContextSwitchGroupId{checkIsContextSwitchGroupId(groupId)};
        const vfc::int32_t numFramesInGroup{getNumberOfFramesStayingInGroup(groupId)};
        if (isContextSwitchGroupId && (numFramesInGroup != NUM_FRAMES_PER_GROUP))
        {
            return false;
        }
        if ((!isContextSwitchGroupId) && (numFramesInGroup != 0))
        {
            return false;
        }
    }
    return true;
}

vfc::int32_t
COmnivisionOX08D10::CEmbeddedHeaderBase::getEffectiveGroupId(const vfc::int32_t f_registerDelayInGroupLaunch) const
{
    if (f_registerDelayInGroupLaunch > NUM_GROUPS_FOR_CONTEXT_SWITCH)
    {
        VFC_ASSERT2(false, "invalid register delay in group launch");
        return CONTEXT_SWITCH_SETTING_ERROR_RET;
    }

    if (isValidContextSwitchSetting())
    {
        const vfc::int32_t effectiveGroupId{getCurrentGroupID() - f_registerDelayInGroupLaunch};
        if (effectiveGroupId >= 0)
        {
            return effectiveGroupId % NUM_GROUPS_FOR_CONTEXT_SWITCH;
        }
        return (effectiveGroupId + NUM_GROUPS_FOR_CONTEXT_SWITCH) % NUM_GROUPS_FOR_CONTEXT_SWITCH;
    }
    return CONTEXT_SWITCH_SETTING_ERROR_RET;
}

vfc::CSI::si_kelvin_f32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getTemperature() const
{
    const vfc::uint32_t temperatureRawInt = static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::TPM_REG_26));
    const vfc::uint32_t temperatureRawDec = static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::TPM_REG_27));
    const vfc::uint32_t temperatureRaw    = (temperatureRawInt << 8U) | temperatureRawDec;

    const vfc::float32_t temperatureFractional = static_cast<vfc::float32_t>(temperatureRawDec) / 256.0F;
    vfc::float32_t       temperatureCelsius{0.F};
    if (temperatureRaw <= 0xC000U)
    {
        const vfc::float32_t temperatureIntegral = static_cast<vfc::float32_t>(temperatureRawInt) - 50.0F;
        temperatureCelsius                       = temperatureIntegral + temperatureFractional;
    }
    else
    {
        const vfc::float32_t temperatureIntegral = 142.0F - static_cast<vfc::float32_t>(temperatureRawInt);
        temperatureCelsius                       = temperatureIntegral - temperatureFractional;
    }
    return vfc::CSI::si_kelvin_f32_t{temperatureCelsius + 273.15F};
}

vfc::TCArray<vfc::uint32_t, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS>
COmnivisionOX08D10::CEmbeddedHeaderBase::getHistogramBayerMasks() const
{
    vfc::TCArray<vfc::uint32_t, NUM_EMBEDDED_HISTOGRAMS> bayerMasks{};
    for (vfc::int32_t histogramIndex{0}; histogramIndex < NUM_EMBEDDED_HISTOGRAMS; ++histogramIndex)
    {
        bayerMasks[histogramIndex] =
            static_cast<vfc::uint32_t>(getItem(HISTOGRAM_BAYER_MASK_INDEX_RW[histogramIndex])) & 0x0FU;
    }
    return bayerMasks;
}

COmnivisionOX08D10::CPllParams COmnivisionOX08D10::CEmbeddedHeaderBase::getPllParams() const
{
    const vfc::uint32_t pll2Predivp{(static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::PLL2_CTRL6)) & 0x80U) >> 7U};
    const vfc::uint32_t pll2Prediv{static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::PLL2_CTRL3)) & 0x07U};
    const vfc::uint32_t pll2Divp_h{(static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::PLL2_CTRL4)) & 0x03U) << 8U};
    const vfc::uint32_t pll2Divp_l{static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::PLL2_CTRL5))};
    const vfc::uint32_t pll2Divp{pll2Divp_h | pll2Divp_l};
    const vfc::uint32_t pll2Plldiv{(static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::PLL2_CTRLF)) & 0x02U) >> 1U};
    const vfc::uint32_t pll2DivsysPre{static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::PLL2_CTRLA)) & 0x0FU};
    const vfc::uint32_t pll2Divsys{static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::PLL2_CTRLB)) & 0x0FU};
    const vfc::uint32_t pll2SelBakDivs{
        (static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::PLL2_CTRLB)) & 0x40U) >> 6U};
    CPllParams pllParams{};
    pllParams.m_pll2Predivp    = static_cast<vfc::int32_t>(pll2Predivp);
    pllParams.m_pll2Prediv     = static_cast<vfc::int32_t>(pll2Prediv);
    pllParams.m_pll2Divp       = static_cast<vfc::int32_t>(pll2Divp);
    pllParams.m_pll2Plldiv     = static_cast<vfc::int32_t>(pll2Plldiv);
    pllParams.m_pll2DivsysPre  = static_cast<vfc::int32_t>(pll2DivsysPre);
    pllParams.m_pll2Divsys     = static_cast<vfc::int32_t>(pll2Divsys);
    pllParams.m_pll2SelBakDivs = static_cast<vfc::int32_t>(pll2SelBakDivs);
    return pllParams;
}

bool COmnivisionOX08D10::CEmbeddedHeaderBase::isPwlEnabled(const EPwlIndex f_pwlIdx) const
{
    if (f_pwlIdx == EPwlIndex::PWL0)
    {
        return (getItem(EHeaderMapIndex::FORMAT_REG_1F) & 0x20U) > 0U;
    }
    if (f_pwlIdx == EPwlIndex::PWL1)
    {
        return (getItem(EHeaderMapIndex::FORMAT_REG_1F) & 0x04U) > 0U;
    }
    VFC_ASSERT2(false, "invalid pwl index");
    return false;
}

COmnivisionOX08D10::ECompandingMode
COmnivisionOX08D10::CEmbeddedHeaderBase::getCompandingMode(const EPwlIndex f_pwlIdx) const
{
    if (f_pwlIdx == EPwlIndex::PWL0)
    {
        const vfc::uint32_t compandingMode{
            (static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::FORMAT_REG_1F)) >> 3U) & 0x03U};
        return static_cast<ECompandingMode>(compandingMode);
    }
    if (f_pwlIdx == EPwlIndex::PWL1)
    {
        const vfc::uint32_t compandingMode{static_cast<vfc::uint32_t>(getItem(EHeaderMapIndex::FORMAT_REG_1F)) & 0x03U};
        return static_cast<ECompandingMode>(compandingMode);
    }
    VFC_ASSERT2(false, "invalid pwl index");
    return COmnivisionOX08D10::ECompandingMode{};
}
vfc::uint32_t COmnivisionOX08D10::CEmbeddedHeaderBase::calcCompandedBitdepth(const ECompandingMode f_compandingMode)
{
    switch (f_compandingMode)
    {
    case ECompandingMode::COMPANDING_BITDEPTH_12:
    {
        return 12U;
    }
    case ECompandingMode::COMPANDING_BITDEPTH_14:
    {
        return 14U;
    }
    case ECompandingMode::COMPANDING_BITDEPTH_16:
    {
        return 16U;
    }
    case ECompandingMode::COMPANDING_BITDEPTH_20:
    {
        return 20U;
    }
    default:
    {
        VFC_ASSERT2(false, "unsupported companding bitdepth");
        return {};
    }
    }
}

vfc::uint32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getCompandedBitdepth(const EPwlIndex f_pwlIdx) const
{
    return calcCompandedBitdepth(getCompandingMode(f_pwlIdx));
}

// TODO extend the reading of pwl1 if necessary
bool COmnivisionOX08D10::CEmbeddedHeaderBase::getCompandingPwlPoints(
    const EPwlIndex           f_pwlIdx,
    vfc::TSpan<vfc::uint32_t> f_dxPoints_r,
    vfc::TSpan<vfc::uint32_t> f_dyPoints_r) const
{
    if (f_pwlIdx != EPwlIndex::PWL0)
    {
        VFC_ASSERT2(false, "currently only pwl0 is supported");
        return false;
    }
    if ((f_dxPoints_r.size() != COMPANDING_PWL_CAPACITY) || (f_dyPoints_r.size() != COMPANDING_PWL_CAPACITY))
    {
        VFC_ASSERT2(false, "invalid input format");
        return false;
    }
    for (vfc::int32_t idx = 0; idx < COMPANDING_PWL_CAPACITY; ++idx)
    {
        const vfc::uint32_t dxExp{getItem(COMPANDING_PWL0_X_POINT_INDEX_RW[idx]) & 0x1FU};
        f_dxPoints_r[idx] = (dxExp > 0) ? (1U << dxExp) : 0U;
        const vfc::uint32_t value1{getItem(COMPANDING_PWL0_Y_POINT_INDEX_RW[idx * 3]) & 0x0FU};
        const vfc::uint32_t value2{getItem(COMPANDING_PWL0_Y_POINT_INDEX_RW[idx * 3 + 1])};
        const vfc::uint32_t value3{getItem(COMPANDING_PWL0_Y_POINT_INDEX_RW[idx * 3 + 2])};
        f_dyPoints_r[idx] = (value1 << 16U) | (value2 << 8U) | value3;
    }
    return true;
}

COmnivisionOX08D10::CCompandingPwl COmnivisionOX08D10::CEmbeddedHeaderBase::calcCompandingPwl(
    const vfc::TSpan<const vfc::uint32_t>& f_encodedPwlPointsX,
    const vfc::TSpan<const vfc::uint32_t>& f_encodedPwlPointsY,
    const vfc::uint32_t                    f_bitdepthCompanded)
{
    COmnivisionOX08D10::CCompandingPwl compandingPwl{};
    if ((f_encodedPwlPointsX.size() != COMPANDING_PWL_CAPACITY) ||
        (f_encodedPwlPointsY.size() != COMPANDING_PWL_CAPACITY))
    {
        VFC_ASSERT2(false, "invalid input format");
        return compandingPwl;
    }

    const vfc::uint32_t xMax = (1U << BITDEPTH) - 1U;
    const vfc::uint32_t yMax = (1U << f_bitdepthCompanded) - 1U;

    // first value
    vfc::uint32_t xVal = 0;
    vfc::uint32_t yVal = 0;
    if (f_encodedPwlPointsY[0] < yMax)
    {
        for (vfc::int32_t idx = 0; idx < compandingPwl.CAPACITY; ++idx)
        {
            xVal += f_encodedPwlPointsX[idx];
            yVal += f_encodedPwlPointsY[idx];
            if ((yVal > yMax) || (xVal > xMax))
            {
                break;
            }
            compandingPwl.m_linear.push_back(xVal);
            compandingPwl.m_companded.push_back(yVal);
        }
    }
    return compandingPwl;
}

COmnivisionOX08D10::CCompandingPwl
COmnivisionOX08D10::CEmbeddedHeaderBase::getCompandingPwl(const EPwlIndex f_pwlIdx) const
{
    if (!isPwlEnabled(f_pwlIdx))
    {
        VFC_ASSERT2(false, "pwl for this input index is disabled by configuration");
        return COmnivisionOX08D10::CCompandingPwl{};
    }
    auto dxPoints      = vfc::TCArray<vfc::uint32_t, COMPANDING_PWL_CAPACITY>{};
    auto dyPoints      = vfc::TCArray<vfc::uint32_t, COMPANDING_PWL_CAPACITY>{};
    auto dxPointsSpan  = vfc::as_span(dxPoints);
    auto dyPointsSpan  = vfc::as_span(dyPoints);
    auto compandingPwl = CCompandingPwl{};
    if (!getCompandingPwlPoints(f_pwlIdx, dxPointsSpan, dyPointsSpan))
    {
        VFC_ASSERT2(false, "failed to read pwl point parameters");
        return compandingPwl;
    }
    const vfc::uint32_t bitdepthCompanded = calcCompandedBitdepth(getCompandingMode(f_pwlIdx));
    return calcCompandingPwl(dxPointsSpan.as_const(), dyPointsSpan.as_const(), bitdepthCompanded);
}

vfc::CRect COmnivisionOX08D10::CEmbeddedHeaderBase::getHistogramRoi(const vfc::int32_t f_histogramIndex) const
{
    if (f_histogramIndex >= 5)
    {
        VFC_ASSERT2(false, "invalid histogram index");
        return vfc::CRect{0, 0, 0, 0};
    }
    const vfc::uint32_t histRoiTop{
        (static_cast<vfc::uint32_t>(getItem(HISTOGRAM_ROI_INDEX_RW[f_histogramIndex * 8])) << 8U) |
        static_cast<vfc::uint32_t>(getItem(HISTOGRAM_ROI_INDEX_RW[f_histogramIndex * 8 + 1]))};
    const vfc::uint32_t histRoiBottom{
        (static_cast<vfc::uint32_t>(getItem(HISTOGRAM_ROI_INDEX_RW[f_histogramIndex * 8 + 2])) << 8U) |
        static_cast<vfc::uint32_t>(getItem(HISTOGRAM_ROI_INDEX_RW[f_histogramIndex * 8 + 3]))};
    const vfc::uint32_t histRoiLeft{
        (static_cast<vfc::uint32_t>(getItem(HISTOGRAM_ROI_INDEX_RW[f_histogramIndex * 8 + 4])) << 8U) |
        static_cast<vfc::uint32_t>(getItem(HISTOGRAM_ROI_INDEX_RW[f_histogramIndex * 8 + 5]))};
    const vfc::uint32_t histRoiRight{
        (static_cast<vfc::uint32_t>(getItem(HISTOGRAM_ROI_INDEX_RW[f_histogramIndex * 8 + 6])) << 8U) |
        static_cast<vfc::uint32_t>(getItem(HISTOGRAM_ROI_INDEX_RW[f_histogramIndex * 8 + 7]))};

    VFC_ASSERT2((histRoiRight > histRoiLeft) && (histRoiBottom > histRoiTop), "invalid histogram ROI setting");
    const vfc::uint32_t histRoiWidth{histRoiRight - histRoiLeft};
    const vfc::uint32_t histRoiHeight{histRoiBottom - histRoiTop};
    return vfc::CRect{
        static_cast<vfc::int32_t>(histRoiLeft),
        static_cast<vfc::int32_t>(histRoiTop),
        static_cast<vfc::int32_t>(histRoiWidth),
        static_cast<vfc::int32_t>(histRoiHeight)};
}
vfc::TCArray<vfc::CRect, COmnivisionOX08D10::NUM_EMBEDDED_HISTOGRAMS>
COmnivisionOX08D10::CEmbeddedHeaderBase::getHistogramRois() const
{
    VFC_STATIC_ASSERT(NUM_EMBEDDED_HISTOGRAMS == 5);
    return {getHistogramRoi(0), getHistogramRoi(1), getHistogramRoi(2), getHistogramRoi(3), getHistogramRoi(4)};
}

vfc::uint32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getHistogramBitdepth(const vfc::int32_t f_histogramIndex) const
{
    switch (getItem(HISTOGRAM_SOURCE_INDEX_RW[f_histogramIndex]))
    {
    case 0U:
    {
        return BITDEPTH;
    }
    case 1U:
    {
        return BITDEPTH_SUBEXPOSURES[0]; // HCG
    }
    case 2U:
    {
        return BITDEPTH_SUBEXPOSURES[1]; // LCG
    }
    case 3U:
    {
        return BITDEPTH_SUBEXPOSURES[3]; // VS
    }
    case 4U:
    {
        return BITDEPTH_SUBEXPOSURES[2]; // LOFIG
    }
    default:
    {
        return 0U;
    }
    }
}

void COmnivisionOX08D10::CEmbeddedHeaderBase::calcHistogramBinEdges(
    const vfc::int32_t        f_histogramIndex,
    vfc::TSpan<vfc::uint32_t> f_histogramBinEdges_r) const
{
    const vfc::float32_t controlPointT1{
        vfc::numeric_cast<vfc::float32_t>(getItem(HISTOGRAM_CONTROL_POINT_INDEX_RW[f_histogramIndex * 2]) & 0x1FU)};
    const vfc::float32_t controlPointT2{
        vfc::numeric_cast<vfc::float32_t>(getItem(HISTOGRAM_CONTROL_POINT_INDEX_RW[f_histogramIndex * 2 + 1]) & 0x1FU)};
    const vfc::float32_t bitdepth{vfc::numeric_cast<vfc::float32_t>(getHistogramBitdepth(f_histogramIndex))};

    const vfc::int32_t numHistogramBins{
        (f_histogramIndex == 0) ? NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0 : NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK1_4};
    VFC_ASSERT2(f_histogramBinEdges_r.size() == (numHistogramBins + 1), "invalid size for histogram bin edges ");

    // Fill the first quarter of bin edges
    for (vfc::int32_t idx{0}; idx < (numHistogramBins / 4); ++idx)
    {
        f_histogramBinEdges_r[idx] = vfc::numeric_cast<vfc::uint32_t>(vfc::round(
            vfc::pow(2.F, controlPointT1) * static_cast<vfc::float32_t>(idx) /
            vfc::numeric_cast<vfc::float32_t>(numHistogramBins / 4)));
    }

    // Fill the second quarter of bin edges
    for (vfc::int32_t idx{numHistogramBins / 4}; idx < (numHistogramBins / 2); ++idx)
    {
        f_histogramBinEdges_r[idx] = vfc::numeric_cast<vfc::uint32_t>(vfc::round(
            vfc::pow(2.F, controlPointT1) + (vfc::pow(2.F, controlPointT2) - vfc::pow(2.F, controlPointT1)) *
                                                vfc::numeric_cast<vfc::float32_t>(idx - numHistogramBins / 4) /
                                                vfc::numeric_cast<vfc::float32_t>(numHistogramBins / 4)));
    }

    // Fill the last half of bin edges
    for (vfc::int32_t idx{numHistogramBins / 2}; idx <= numHistogramBins; ++idx)
    {
        f_histogramBinEdges_r[idx] = vfc::numeric_cast<vfc::uint32_t>(vfc::round(
            vfc::pow(2.F, controlPointT2) + (vfc::pow(2.F, bitdepth) - vfc::pow(2.F, controlPointT2)) *
                                                vfc::numeric_cast<vfc::float32_t>(idx - numHistogramBins / 2) /
                                                vfc::numeric_cast<vfc::float32_t>(numHistogramBins / 2)));
    }
}

vfc::int32_t COmnivisionOX08D10::CEmbeddedHeaderBase::getBlackLevelTarget(ESubexposure f_subexposure) const
{
    VFC_ASSERT((f_subexposure >= ESubexposure::FIRST) && (f_subexposure <= ESubexposure::LAST));
    const vfc::int32_t subexposureIdx{
        static_cast<vfc::int32_t>(vfc::clampValueToMinMax(ESubexposure::FIRST, f_subexposure, ESubexposure::LAST))};
    const vfc::uint32_t blackLevelTarget{
        (static_cast<vfc::uint32_t>(getItem(BLACK_LEVEL_TARGET_INDEX_RW[subexposureIdx * 2])) << 8) |
        static_cast<vfc::uint32_t>(getItem(BLACK_LEVEL_TARGET_INDEX_RW[subexposureIdx * 2 + 1]))};
    return static_cast<vfc::int32_t>(blackLevelTarget);
}
vfc::TCArray<vfc::int32_t, COmnivisionOX08D10::NUM_EXPOSURES>
COmnivisionOX08D10::CEmbeddedHeaderBase::getBlackLevelTargets() const
{
    vfc::TCArray<vfc::int32_t, NUM_EXPOSURES> blackLevelTargets{};
    for (vfc::int32_t idx{0}; idx < NUM_EXPOSURES; ++idx)
    {
        blackLevelTargets[idx] = getBlackLevelTarget(static_cast<ESubexposure>(idx));
    }
    return blackLevelTargets;
}

vfc::int32_t COmnivisionOX08D10::getCoarseIntegrationTimeMainMax(
    const vfc::int32_t f_frameDurationLines,
    const vfc::int32_t f_idleTimeLines)
{
    if (f_frameDurationLines <= f_idleTimeLines)
    {
        VFC_ASSERT2(false, "invalid input");
        return 0;
    }
    return f_frameDurationLines - f_idleTimeLines;
}

vfc::CSI::si_kelvin_f32_t COmnivisionOX08D10::getTemperatureMax()
{
    return TEMPERATURE_MAX;
}

vfc::float32_t COmnivisionOX08D10::calcSystemGain(
    ESubexposure   f_subexposure,
    vfc::float32_t f_analogGain,
    vfc::float32_t f_digitalGain)
{
    VFC_ASSERT((f_subexposure >= ESubexposure::FIRST) && (f_subexposure <= ESubexposure::LAST));
    const vfc::int32_t subexposureIdx{
        static_cast<vfc::int32_t>(vfc::clampValueToMinMax(ESubexposure::FIRST, f_subexposure, ESubexposure::LAST))};
    const vfc::float32_t systemGainBase = EMVA1288_SYSTEM_GAINS_BASE[subexposureIdx];
    return systemGainBase * f_analogGain * f_digitalGain;
}

vfc::float32_t COmnivisionOX08D10::getSystemGain(ESubexposure f_subexposure) const
{
    return calcSystemGain(
        f_subexposure,
        state().m_analogGains[static_cast<vfc::int32_t>(f_subexposure)],
        state().m_digitalGains[static_cast<vfc::int32_t>(f_subexposure)]);
}

vfc::int32_t COmnivisionOX08D10::calcCoarseIntegrationTime(
    const vfc::CSI::si_second_f32_t f_exposureTime,
    const vfc::int32_t              f_fineIntegrationTime,
    const vfc::int32_t              f_coarseIntegrationTimeMin,
    const vfc::int32_t              f_coarseIntegrationTimeMax,
    const ERoundingMode             f_roundingMode) const
{
    const vfc::float32_t integrationTimePixels_f32{
        (f_exposureTime * state().m_systemClockHz).value() - vfc::numeric_cast<vfc::float32_t>(f_fineIntegrationTime)};
    const vfc::float32_t coarseIntegrationTime_f32{
        integrationTimePixels_f32 / vfc::numeric_cast<vfc::float32_t>(state().m_lineDurationClocks)};
    const vfc::int32_t coarseIntegrationTime{
        (f_roundingMode == ERoundingMode::CEIL)
            ? vfc::numeric_cast<vfc::int32_t>(vfc::ceil(coarseIntegrationTime_f32))
            : vfc::numeric_cast<vfc::int32_t>(vfc::round(coarseIntegrationTime_f32))};
    return vfc::max(f_coarseIntegrationTimeMin, vfc::min(coarseIntegrationTime, f_coarseIntegrationTimeMax));
}

vfc::CSI::si_second_f32_t COmnivisionOX08D10::calcExposureTimeMain(const vfc::int32_t f_coarseIntegrationTimeMain) const
{
    return CEmbeddedHeaderBase::calcExposureTimeSeconds(
        state().m_lineDurationClocks,
        f_coarseIntegrationTimeMain,
        state().m_fineIntegrationTimeMain,
        state().m_systemClockHz);
}

vfc::CSI::si_second_f32_t COmnivisionOX08D10::calcExposureTimeVs(const vfc::int32_t f_coarseIntegrationTimeVs) const
{
    return CEmbeddedHeaderBase::calcExposureTimeSeconds(
        state().m_lineDurationClocks,
        f_coarseIntegrationTimeVs,
        state().m_fineIntegrationTimeVs,
        state().m_systemClockHz);
}

vfc::CSI::si_hertz_f32_t
COmnivisionOX08D10::calcSystemClock(const vfc::CSI::si_hertz_f32_t f_masterClockHz, const CPllParams& f_params)
{
    const vfc::int32_t preDivp{f_params.m_pll2Predivp + 1};
    const vfc::int32_t preDiv{
        (f_params.m_pll2Prediv < 5) ? (f_params.m_pll2Prediv / 2 + 1) : ((f_params.m_pll2Prediv - 3) * 2)};
    const vfc::int32_t   multiplier{f_params.m_pll2Divp};
    const vfc::int32_t   postDiv2{f_params.m_pll2Plldiv + 1};
    const vfc::float32_t tcPreDivider{static_cast<vfc::float32_t>(f_params.m_pll2DivsysPre) + 1.F};
    const vfc::float32_t divSys{static_cast<vfc::float32_t>(f_params.m_pll2Divsys)};
    vfc::float32_t       tcDivider{0.F};
    if (f_params.m_pll2SelBakDivs == 0)
    {
        tcDivider = (divSys > 13.F) ? 1.F : (divSys < 8.F) ? (divSys / 2.F + 1.F) : (divSys - 1.F);
    }
    else
    {
        tcDivider = (divSys > 7.F) ? ((divSys < 15.F) ? (divSys - 8.F) / 2.F + 1.F : 5.F)
                                   : ((divSys < 7.F) ? (divSys / 2.F + 1.F) : 5.F);
    }
    const vfc::int64_t vco{vfc::numeric_cast<vfc::int64_t>(f_masterClockHz.value()) * multiplier / preDivp / preDiv};
    const vfc::CSI::si_hertz_f32_t system_clock{
        vfc::numeric_cast<vfc::float32_t>(vco / postDiv2) / tcPreDivider / tcDivider};
    if (system_clock.value() <= 0.F)
    {
        VFC_ASSERT2(false, "invalid system clock setting");
        return {};
    }
    return system_clock;
}

vfc::CSI::si_hertz_f32_t COmnivisionOX08D10::calcFrameRate(
    vfc::CSI::si_hertz_f32_t f_systemClockHz,
    vfc::int32_t             f_lineDurationClocks,
    vfc::int32_t             f_frameDurationLines)
{
    const vfc::CSI::si_second_f32_t lineDurationSeconds{
        static_cast<vfc::float32_t>(f_lineDurationClocks) / f_systemClockHz};
    const vfc::CSI::si_second_f32_t frameDurationSeconds{
        static_cast<vfc::float32_t>(f_frameDurationLines) * lineDurationSeconds};
    return 1.0F / frameDurationSeconds;
}

bool COmnivisionOX08D10::isValidGroupId(const vfc::int32_t f_groupId)
{
    for (const int32_t validGroupid : CONFIGURABLE_GROUP_IDS)
    {
        if (f_groupId == validGroupid)
        {
            return true;
        }
    }
    return false;
}

bool COmnivisionOX08D10::checkIsContextSwitchGroupId(const vfc::int32_t f_groupId)
{
    for (const int32_t validGroupid : GROUP_IDS_FOR_CONTEXT_SWITCH)
    {
        if (f_groupId == validGroupid)
        {
            return true;
        }
    }
    return false;
}

vfc::int32_t
COmnivisionOX08D10::calcExposureContext(const EExposureControlMode f_exposureControlMode, const vfc::int32_t f_groupID)
{
    if (!checkIsContextSwitchGroupId(f_groupID))
    {
        return CONTEXT_SWITCH_SETTING_ERROR_RET;
    }
    if (f_exposureControlMode == EExposureControlMode::MONOMODAL_SHORT_FRAME)
    {
        return 0;
    }
    else if (f_exposureControlMode == EExposureControlMode::MONOMODAL_LONG_FRAME)
    {
        return 1;
    }
    else if (f_exposureControlMode == EExposureControlMode::BIMODAL)
    {
        return f_groupID % 2;
    }
    else
    {
        return CONTEXT_SWITCH_SETTING_ERROR_RET;
    }
}

vfc::uint8_t COmnivisionOX08D10::encodeGroupHoldControlMode(
    const EGroupHoldControlMode f_groupControlMode,
    const vfc::int32_t          f_groupId)
{
    if (!isValidGroupId(f_groupId))
    {
        return ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET;
    }
    const uint32_t      groupControlModeMsbs{static_cast<vfc::uint32_t>(f_groupControlMode) << 4U};
    const vfc::uint32_t encodedGroupHoldControlMode{groupControlModeMsbs | static_cast<vfc::uint32_t>(f_groupId)};
    return static_cast<vfc::uint8_t>(encodedGroupHoldControlMode);
}

bool COmnivisionOX08D10::decodeEmbeddedStatistics(
    const vfc::TImageView<const vfc::uint16_t>& f_embeddedStatistics,
    const CEmbeddedStatisticsFormat&            f_embeddedStatisticsFormat,
    const vfc::int32_t                          f_histogramIndex,
    vfc::TSpan<vfc::uint32_t>&                  f_decondedEmbeddedHistogram_r)
{
    if (f_embeddedStatistics.getHeight() != FOOTER_EMBEDDED_STATISTICS_HEIGHT)
    {
        VFC_ASSERT2(false, "invalid embedded statistics height");
        return false;
    }

    const vfc::int32_t numHistogramBins{
        (f_histogramIndex == 0) ? NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0 : NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK1_4};
    if (f_decondedEmbeddedHistogram_r.size() != numHistogramBins)
    {
        VFC_ASSERT2(false, "invalid histogram size");
        return false;
    }

    const vfc::int32_t blockLength{numHistogramBins * 2 + 4};
    const vfc::int32_t offset = {
        (f_histogramIndex == 0) ? 0
                                : (NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0 * 2 + 4 + blockLength * (f_histogramIndex - 1))};
    const auto             statisticsBlock = vfc::makeSubImageView(f_embeddedStatistics, offset, 0, blockLength, 2);
    constexpr vfc::int32_t numLsbs{12};
    const vfc::uint32_t    bitOffset{f_embeddedStatisticsFormat.m_bitOffset};

    for (vfc::int32_t idx{0}; idx < (numHistogramBins / 2); ++idx)
    {
        if ((statisticsBlock(idx * 4 + 2, 0) != 0U) || (statisticsBlock(idx * 4 + 3, 0) != 0U) ||
            (statisticsBlock(idx * 4 + 2, 1) != 0U) || (statisticsBlock(idx * 4 + 3, 1) != 0U))
        {
            VFC_ASSERT2(false, "unsupported embedded statistic format");
            return false;
        }
        const vfc::uint32_t lsbs_even = static_cast<vfc::uint32_t>(statisticsBlock(idx * 4, 0)) >> bitOffset;
        const vfc::uint32_t msbs_even = static_cast<vfc::uint32_t>(statisticsBlock(idx * 4 + 1, 0)) >> bitOffset;
        f_decondedEmbeddedHistogram_r[idx * 2] = lsbs_even + (msbs_even << numLsbs);

        const vfc::uint32_t lsbs_odd = static_cast<vfc::uint32_t>(statisticsBlock(idx * 4, 1)) >> bitOffset;
        const vfc::uint32_t msbs_odd = static_cast<vfc::uint32_t>(statisticsBlock(idx * 4 + 1, 1)) >> bitOffset;
        f_decondedEmbeddedHistogram_r[idx * 2 + 1] = lsbs_odd + (msbs_odd << numLsbs);
    }
    if ((statisticsBlock(blockLength - 2, 0) != 0U) || (statisticsBlock(blockLength - 1, 0) != 0U) ||
        (statisticsBlock(blockLength - 4, 1) != 0U) || (statisticsBlock(blockLength - 3, 1) != 0U) ||
        (statisticsBlock(blockLength - 2, 1) != 0U) || (statisticsBlock(blockLength - 1, 1) != 0U))
    {
        VFC_ASSERT2(false, "unsupported embedded statistic format");
        return false;
    }
    return true;
}

vfc::uint32_t COmnivisionOX08D10::decodeEmbeddedStatisticsMean(
    const vfc::TImageView<const vfc::uint16_t>& f_embeddedStatistics,
    const CEmbeddedStatisticsFormat&            f_embeddedStatisticsFormat,
    const vfc::int32_t                          f_histogramIndex)
{
    VFC_ASSERT(f_embeddedStatistics.getHeight() == FOOTER_EMBEDDED_STATISTICS_HEIGHT);
    if (f_embeddedStatistics.getHeight() != FOOTER_EMBEDDED_STATISTICS_HEIGHT)
    {
        return 0U;
    }

    const vfc::int32_t numHistogramBins = {
        (f_histogramIndex == 0) ? NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0 : NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK1_4};
    const vfc::int32_t blockLength{numHistogramBins * 2 + 4};
    const vfc::int32_t offset = {
        (f_histogramIndex == 0) ? 0
                                : (NUM_EMBEDDED_HISTOGRAM_BINS_BLOCK0 * 2 + 4 + blockLength * (f_histogramIndex - 1))};
    const auto statisticsBlock = vfc::makeSubImageView(f_embeddedStatistics, offset, 0, blockLength, 2);
    for (vfc::int32_t idx{0}; idx < (numHistogramBins / 2); ++idx)
    {
        if ((statisticsBlock(idx * 4 + 2, 0) != 0U) || (statisticsBlock(idx * 4 + 3, 0) != 0U) ||
            (statisticsBlock(idx * 4 + 2, 1) != 0U) || (statisticsBlock(idx * 4 + 3, 1) != 0U))
        {
            VFC_ASSERT2(false, "unsupported embedded statistic format");
            return 0U;
        }
    }
    if ((statisticsBlock(blockLength - 2, 0) != 0U) || (statisticsBlock(blockLength - 1, 0) != 0U) ||
        (statisticsBlock(blockLength - 4, 1) != 0U) || (statisticsBlock(blockLength - 3, 1) != 0U) ||
        (statisticsBlock(blockLength - 2, 1) != 0U) || (statisticsBlock(blockLength - 1, 1) != 0U))
    {
        VFC_ASSERT2(false, "unsupported embedded statistic format");
        return 0U;
    }
    const vfc::uint32_t lsbs_mean =
        static_cast<vfc::uint32_t>(statisticsBlock(blockLength - 4, 0)) >> f_embeddedStatisticsFormat.m_bitOffset;
    const vfc::uint32_t msbs_mean =
        static_cast<vfc::uint32_t>(statisticsBlock(blockLength - 3, 0)) >> f_embeddedStatisticsFormat.m_bitOffset;
    constexpr vfc::int32_t numLsbs{12};
    return lsbs_mean + (msbs_mean << numLsbs);
}

viper_imager_common::imager::emva1288::CParameters
COmnivisionOX08D10::getEmva1288Parameters(ESubexposure f_subexposure) const
{
    auto params          = EMVA1288_PARAMETERS[static_cast<vfc::int32_t>(f_subexposure)];
    params.m_system_gain = getSystemGain(f_subexposure);
    return params;
}

// hdr
vfc::int32_t COmnivisionOX08D10::getSaturationValueLdr(vfc::int32_t f_subexposureIdx) const
{
    const vfc::uint32_t saturationValue{(1U << BITDEPTH_SUBEXPOSURES[f_subexposureIdx]) - 1U};
    return static_cast<vfc::int32_t>(saturationValue);
}

vfc::float32_t COmnivisionOX08D10::calcLdrToHdrScaleFactorLast(
    vfc::CSI::si_second_f32_t f_exposureTimeMain,
    vfc::CSI::si_second_f32_t f_exposureTimeVs) const
{
    const auto           exposureTimeMainFactor = f_exposureTimeMain / getExposureTimeMain();
    const auto           exposureTimeVsFactor   = f_exposureTimeVs / getExposureTimeVs();
    const vfc::float32_t ldrToHdrScaleFactorLast{getLdrToHdrScaleFactor(ESubexposure::LAST)};
    return ldrToHdrScaleFactorLast * exposureTimeMainFactor.value() / exposureTimeVsFactor.value();
}

vfc::int32_t COmnivisionOX08D10::calcSaturationValueHdrNoClipping(
    vfc::CSI::si_second_f32_t f_exposureTimeMain,
    vfc::CSI::si_second_f32_t f_exposureTimeVs) const
{
    const vfc::int32_t   pedestalInLdrLast{getPedestalInLdr(ESubexposure::LAST)};
    const vfc::int32_t   pedestalHdr{getHdrPedestal()};
    const vfc::int32_t   saturationValueLdrLastNoPedestal{getSaturationValueLdr(NUM_EXPOSURES - 1) - pedestalInLdrLast};
    const vfc::float32_t ldrToHdrScaleFactorLast{calcLdrToHdrScaleFactorLast(f_exposureTimeMain, f_exposureTimeVs)};
    const vfc::float32_t saturationValueLast_f32{
        vfc::floor(static_cast<vfc::float32_t>(saturationValueLdrLastNoPedestal) * ldrToHdrScaleFactorLast)};

    return vfc::numeric_cast<vfc::int32_t>(saturationValueLast_f32) + pedestalHdr;
}

vfc::int32_t COmnivisionOX08D10::calcSaturationValueHdr(
    vfc::CSI::si_second_f32_t f_exposureTimeMain,
    vfc::CSI::si_second_f32_t f_exposureTimeVs) const
{
    const uint32_t maxHdrValue{(1U << BITDEPTH) - 1U};
    return vfc::min(
        calcSaturationValueHdrNoClipping(f_exposureTimeMain, f_exposureTimeVs), static_cast<vfc::int32_t>(maxHdrValue));
}

vfc::int32_t COmnivisionOX08D10::getSaturationValueHdr() const
{
    return calcSaturationValueHdr(getExposureTimeMain(), getExposureTimeVs());
}
vfc::float32_t COmnivisionOX08D10::calcNoiseLdr(
    ESubexposure              f_subexposure,
    vfc::int32_t              f_ldrValue,
    vfc::CSI::si_second_f32_t f_exposureTime) const
{
    const auto                      emva1288Params = getEmva1288Parameters(f_subexposure);
    const vfc::CSI::si_kelvin_f32_t temperature{
        vfc::clampValueToMinMax(EMVA1288_TEMPERATURE_MEASURED_MIN, getTemperature(), getTemperatureMax())};
    const vfc::float32_t ldrVariance{viper_imager_common::imager::emva1288::calcTotalVariance(
        emva1288Params, f_exposureTime, temperature, static_cast<vfc::float32_t>(f_ldrValue))};
    return vfc::sqrt(vfc::max(0.0F, ldrVariance));
}
vfc::float32_t COmnivisionOX08D10::calcNoiseLdr(
    vfc::int32_t              f_subexposureIdx,
    vfc::int32_t              f_ldrValue,
    vfc::CSI::si_second_f32_t f_exposureTime) const
{
    VFC_ASSERT((0 <= f_subexposureIdx) && (f_subexposureIdx < NUM_EXPOSURES));
    const auto subexposure = static_cast<ESubexposure>(vfc::clampValueToMinMax(0, f_subexposureIdx, NUM_EXPOSURES - 1));
    return calcNoiseLdr(subexposure, f_ldrValue, f_exposureTime);
}

vfc::float32_t COmnivisionOX08D10::calcNoiseHdrFirstSubexposure(
    vfc::int32_t              f_hdrValue,
    vfc::CSI::si_second_f32_t f_exposureTimeFirst) const
{
    // for the first subexposure the effective exposure scaling is 1, so the HDR value is the same as the LDR value
    VFC_ASSERT(vfc::abs(getLdrToHdrScaleFactor(ESubexposure::FIRST) - 1.0F) < 1e-6F);
    const vfc::int32_t hdrValueNoPedestal{vfc::max(0, f_hdrValue - getHdrPedestal())};
    return calcNoiseLdr(static_cast<vfc::int32_t>(ESubexposure::FIRST), hdrValueNoPedestal, f_exposureTimeFirst);
}

vfc::float32_t COmnivisionOX08D10::calcNoiseHdrLastSubexposure(
    vfc::int32_t              f_hdrValue,
    vfc::CSI::si_second_f32_t f_exposureTimeLast) const
{
    const vfc::int32_t   hdrValueNoPedestal{vfc::max(0, f_hdrValue - getHdrPedestal())};
    const vfc::float32_t ldrToHdrScaleFactorLast{getLdrToHdrScaleFactor(ESubexposure::LAST)};
    const vfc::float32_t ldrValue_f32{static_cast<vfc::float32_t>(hdrValueNoPedestal) / ldrToHdrScaleFactorLast};
    const vfc::int32_t   ldrValue{vfc::numeric_cast<vfc::int32_t>(vfc::floor(ldrValue_f32))};
    VFC_ASSERT(static_cast<vfc::uint32_t>(ldrValue) <= (1U << BITDEPTH_SUBEXPOSURES[NUM_EXPOSURES - 1]));
    const vfc::float32_t ldrNoise{
        calcNoiseLdr(static_cast<vfc::int32_t>(ESubexposure::LAST), ldrValue, f_exposureTimeLast)};
    return ldrNoise * ldrToHdrScaleFactorLast;
}

vfc::float32_t COmnivisionOX08D10::getIlluminanceSensitivity(ESubexposure f_subexposure)
{
    return ILLUMINANCE_SENSITIVITIES_CLEAR_CIE_D65_SUNNY_120DEGREE_B1[static_cast<vfc::int32_t>(f_subexposure)];
}

vfc::CSI::si_lux_f32_t
COmnivisionOX08D10::calcLin2LuxFactorLdr(ESubexposure f_subexposure, vfc::CSI::si_second_f32_t f_exposureTime) const
{
    const vfc::float32_t sysGain{getSystemGain(f_subexposure)};
    const vfc::float32_t sensitivity{getIlluminanceSensitivity(f_subexposure)};
    return vfc::CSI::si_lux_f32_t{1.0F / (sysGain * sensitivity * f_exposureTime.value())};
    ;
}

vfc::CSI::si_lux_f32_t COmnivisionOX08D10::getLin2LuxFactorHdr() const
{
    const auto lin2luxLdr = calcLin2LuxFactorLdr(ESubexposure::LAST, getExposureTime(ESubexposure::LAST));
    const vfc::CSI::si_slope_f32_t ldrToHdrScaleFactor{getLdrToHdrScaleFactor(ESubexposure::LAST)};
    return lin2luxLdr / ldrToHdrScaleFactor;
}

vfc::CSI::si_lux_f32_t
COmnivisionOX08D10::calcIlluminanceHdr(vfc::int32_t f_hdrValue, vfc::CSI::si_lux_f32_t f_lin2luxFactor) const
{
    const vfc::int32_t hdrValueLinear{vfc::max(f_hdrValue - getHdrPedestal(), 0)};
    return static_cast<vfc::float32_t>(hdrValueLinear) * f_lin2luxFactor;
}

vfc::int32_t COmnivisionOX08D10::calcHistogramNumPixels(const vfc::CRect& f_roi, const vfc::uint32_t f_histogramMask)
{
    vfc::int32_t countUsedChannels{0};
    for (vfc::uint32_t bitshift{0}; bitshift < static_cast<vfc::uint32_t>(NUM_EMBEDDED_HISTOGRAM_CHANNELS); ++bitshift)
    {
        if (((f_histogramMask >> bitshift) & 0x1U) > 0U)
        {
            countUsedChannels += 1;
        }
    }
    return f_roi.area() * countUsedChannels / NUM_EMBEDDED_HISTOGRAM_CHANNELS;
}

COmnivisionOX08D10::CImagerState
COmnivisionOX08D10::createState(const CConfigInit& f_configInit, const CEmbeddedHeaderBase& f_embeddedHeaderHandler)
{
    auto imagerState                         = COmnivisionOX08D10::CImagerState{};
    imagerState.m_masterClockHz              = f_configInit.m_masterClockHz;
    imagerState.m_exposureControlMode        = f_configInit.m_exposureControlMode;
    imagerState.m_pedestalHdr                = f_configInit.m_pedestalHdr;
    imagerState.m_registerDelayInGroupLaunch = f_configInit.m_registerDelayInGroupLaunch;
    imagerState.m_virtualChannelMode         = f_configInit.m_virtualChannelMode;
    updateStaticState(imagerState, f_embeddedHeaderHandler);
    updateDynamicState(imagerState, f_embeddedHeaderHandler);
    return imagerState;
}

void COmnivisionOX08D10::updateStaticState(CImagerState& f_state_r, const CEmbeddedHeaderBase& f_embeddedHeaderHandler)
{
    const auto                     pllParams = f_embeddedHeaderHandler.getPllParams();
    const vfc::CSI::si_hertz_f32_t systemClockHz{calcSystemClock(f_state_r.m_masterClockHz, pllParams)};
    const vfc::int32_t             lineDurationClocks{f_embeddedHeaderHandler.getLineDurationClocks()};
    const vfc::int32_t             frameDurationLines{f_embeddedHeaderHandler.getFrameDurationLines()};
    const vfc::int32_t             idleTimeLines{vfc::numeric_cast<vfc::int32_t>(
        (IDLE_TIME_SEC_SUGGESTED * systemClockHz).value() / static_cast<vfc::float32_t>(lineDurationClocks))};
    const auto                     frameRate = calcFrameRate(systemClockHz, lineDurationClocks, frameDurationLines);
    f_state_r.m_systemClockHz                = systemClockHz;
    f_state_r.m_lineDurationClocks           = lineDurationClocks;
    f_state_r.m_frameDurationLines           = frameDurationLines;
    f_state_r.m_idleTimeLines                = idleTimeLines;
    f_state_r.m_fineIntegrationTimeMain      = f_embeddedHeaderHandler.getFineIntegrationTime(ESubexposure::HCG);
    f_state_r.m_fineIntegrationTimeVs        = f_embeddedHeaderHandler.getFineIntegrationTime(ESubexposure::VS);
    f_state_r.m_frameRate                    = frameRate;
    f_state_r.m_bitdepthCompanded            = f_embeddedHeaderHandler.getCompandedBitdepth(EPwlIndex::PWL0);
    f_state_r.m_compandingPwl                = f_embeddedHeaderHandler.getCompandingPwl(EPwlIndex::PWL0);
    f_state_r.m_histogramRois                = f_embeddedHeaderHandler.getHistogramRois();
    f_state_r.m_histogramBayerMasks          = f_embeddedHeaderHandler.getHistogramBayerMasks();
    f_state_r.m_analogGains                  = f_embeddedHeaderHandler.getAnalogGains();
    f_state_r.m_digitalGains                 = f_embeddedHeaderHandler.getDigitalGains();
    f_state_r.m_pedestalsInLdr               = f_embeddedHeaderHandler.getBlackLevelTargets();
    f_state_r.m_isValidContextSwitchSetting  = f_embeddedHeaderHandler.isValidContextSwitchSetting();
    f_state_r.m_revisionNumber               = f_embeddedHeaderHandler.getRevisionNumber();
    for (vfc::int32_t idx{0}; idx < NUM_EMBEDDED_HISTOGRAMS; ++idx)
    {
        if (idx == 0)
        {
            f_embeddedHeaderHandler.calcHistogramBinEdges(idx, vfc::as_span(f_state_r.m_histogramBinEdges0));
        }
        else
        {
            f_embeddedHeaderHandler.calcHistogramBinEdges(idx, vfc::as_span(f_state_r.m_histogramBinEdges1_4[idx - 1]));
        }
        f_state_r.m_histogramBitdepths[idx] = f_embeddedHeaderHandler.getHistogramBitdepth(idx);
    }
}

void COmnivisionOX08D10::updateDynamicState(CImagerState& f_state_r, const CEmbeddedHeaderBase& f_embeddedHeaderHandler)
{
    f_state_r.m_frameCount = f_embeddedHeaderHandler.getFrameCount();
    const vfc::int32_t effectiveGroupId{
        f_embeddedHeaderHandler.getEffectiveGroupId(f_state_r.m_registerDelayInGroupLaunch)};
    const vfc::int32_t exposureContext{calcExposureContext(f_state_r.m_exposureControlMode, effectiveGroupId)};
    f_state_r.m_effectiveGroupId          = effectiveGroupId;
    f_state_r.m_exposureContext           = exposureContext;
    f_state_r.m_coarseIntegrationTimeMain = f_embeddedHeaderHandler.getCoarseIntegrationTime(ESubexposure::HCG);
    f_state_r.m_coarseIntegrationTimeVs   = f_embeddedHeaderHandler.getCoarseIntegrationTime(ESubexposure::VS);
    f_state_r.m_exposureTimeMain =
        f_embeddedHeaderHandler.getExposureTime(ESubexposure::HCG, f_state_r.m_systemClockHz);
    f_state_r.m_exposureTimeVs = f_embeddedHeaderHandler.getExposureTime(ESubexposure::VS, f_state_r.m_systemClockHz);
    f_state_r.m_ldrToHdrScaleFactors = f_embeddedHeaderHandler.getLdrToHdrScaleFactors();
    f_state_r.m_temperature          = f_embeddedHeaderHandler.getTemperature();
}

////////////////////////////////////////////////////////////////////////////////
// register i2c encoding

vfc::int32_t COmnivisionOX08D10::getNumControlledRegistersExposureControl() const
{
    const auto virtualChannelMode = state().m_virtualChannelMode;
    switch (virtualChannelMode)
    {
    case EVirtualChannelMode::ONE:
    {
        return EXPOSURE_CONTROL_NUM_REGISTERS_ONE_VIRTUAL_CHANNEL;
    }
    case EVirtualChannelMode::TWO:
    {
        return EXPOSURE_CONTROL_NUM_REGISTERS_TWO_VIRTUAL_CHANNELS;
    }
    default:
    {
        VFC_ASSERT2(false, "invalid virtual channel mode");
        return 0;
    }
    }
}

vfc::TSpan<const ERegisterAddress> COmnivisionOX08D10::getControlledRegisterAddressesExposureControl() const
{
    const auto virtualChannelMode = state().m_virtualChannelMode;
    switch (virtualChannelMode)
    {
    case EVirtualChannelMode::ONE:
    {
        return vfc::as_span(EXPOSURE_CONTROL_REGISTER_ADDRESSES_ONE_VIRTUAL_CHANNEL);
    }
    case EVirtualChannelMode::TWO:
    {
        return vfc::as_span(EXPOSURE_CONTROL_REGISTER_ADDRESSES_TWO_VIRTUAL_CHANNELS);
    }
    default:
    {
        VFC_ASSERT2(false, "invalid virtual channel mode");
        return {};
    }
    }
}

bool COmnivisionOX08D10::i2cEncodeExposureControl(
    const vfc::CSI::si_second_f32_t       f_exposureTimeMain,
    const vfc::CSI::si_second_f32_t       f_exposureTimeVs,
    const vfc::int32_t                    f_groupId,
    vfc::CSI::si_kilometre_per_hour_f32_t f_velocity_kph,
    vfc::CSI::si_degree_per_second_f32_t  f_yawRate_degps,
    vfc::TSpan<CRegister>&                f_encodedRegisters_r) const
{
    // encode register addresses
    const auto controlledRegistersAddresses = getControlledRegisterAddressesExposureControl();
    if (f_encodedRegisters_r.size() != controlledRegistersAddresses.size())
    {
        VFC_ASSERT2(false, "invalid size of encoded registers output");
        return false;
    }
    const vfc::int32_t numRegisters = f_encodedRegisters_r.size();
    for (vfc::int32_t idx = 0; idx < numRegisters; ++idx)
    {
        f_encodedRegisters_r[idx].m_address = static_cast<vfc::uint16_t>(controlledRegistersAddresses[idx]);
    }

    // encode register values
    return i2cEncodeExposureControlRegisterValues(
        f_exposureTimeMain, f_exposureTimeVs, f_groupId, f_velocity_kph, f_yawRate_degps, f_encodedRegisters_r);
}

bool COmnivisionOX08D10::i2cEncodeExposureControlRegisterValues(
    const vfc::CSI::si_second_f32_t       f_exposureTimeMain,
    const vfc::CSI::si_second_f32_t       f_exposureTimeVs,
    const vfc::int32_t                    f_groupId,
    vfc::CSI::si_kilometre_per_hour_f32_t f_velocity_kph,
    vfc::CSI::si_degree_per_second_f32_t  f_yawRate_degps,
    vfc::TSpan<CRegister>&                f_encodedRegisters_r) const
{
    if (!checkIsContextSwitchGroupId(f_groupId))
    {
        VFC_ASSERT2(false, "invalid group id");
        return false;
    }

    const vfc::uint8_t encodedHoldStart = encodeGroupHoldControlMode(EGroupHoldControlMode::HOLD_START, f_groupId);
    const vfc::uint8_t encodedHoldEnd   = encodeGroupHoldControlMode(EGroupHoldControlMode::HOLD_END, f_groupId);
    if ((encodedHoldStart == ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET) ||
        (encodedHoldEnd == ENCODED_GROUP_HOLD_CONTROL_MODE_ERROR_RET))
    {
        VFC_ASSERT2(false, "failed to encode group control mode.");
        return false;
    }

    const auto         virtualChannelMode = state().m_virtualChannelMode;
    const vfc::int32_t coarseIntegrationTimeMain{calcCoarseIntegrationTimeMain(f_exposureTimeMain)};
    const vfc::int32_t coarseIntegrationTimeVs{calcCoarseIntegrationTimeVs(f_exposureTimeVs)};

    bool               groupHoldStarted = false;
    const vfc::int32_t numRegisters     = f_encodedRegisters_r.size();
    for (vfc::int32_t idx = 0; idx < numRegisters; ++idx)
    {
        const auto registerAddress = static_cast<ERegisterAddress>(f_encodedRegisters_r[idx].m_address);
        switch (registerAddress)
        {
        case ERegisterAddress::GRP_HOLD_CTRL_8:
        {
            f_encodedRegisters_r[idx].m_value = groupHoldStarted ? encodedHoldEnd : encodedHoldStart;
            groupHoldStarted                  = !groupHoldStarted;
            break;
        }
        case ERegisterAddress::EGC_HCG_CTRL_01:
        {
            const vfc::uint32_t value{(static_cast<vfc::uint32_t>(coarseIntegrationTimeMain) >> 8U) & 0xFFU};
            f_encodedRegisters_r[idx].m_value = static_cast<vfc::uint8_t>(value);
            break;
        }
        case ERegisterAddress::EGC_HCG_CTRL_02:
        {
            const vfc::uint32_t value{static_cast<vfc::uint32_t>(coarseIntegrationTimeMain) & 0xFFU};
            f_encodedRegisters_r[idx].m_value = static_cast<vfc::uint8_t>(value);
            break;
        }
        case ERegisterAddress::EGC_VS_CTRL_01:
        {
            const vfc::uint32_t value{(static_cast<vfc::uint32_t>(coarseIntegrationTimeVs) >> 8U) & 0xFFU};
            f_encodedRegisters_r[idx].m_value = static_cast<vfc::uint8_t>(value);
            break;
        }
        case ERegisterAddress::EGC_VS_CTRL_02:
        {
            const vfc::uint32_t value{static_cast<vfc::uint32_t>(coarseIntegrationTimeVs) & 0xFFU};
            f_encodedRegisters_r[idx].m_value = static_cast<vfc::uint8_t>(value);
            break;
        }
        case ERegisterAddress::MIPI_CTRL13:
        {
            const auto exposureContext = calcExposureContext(state().m_exposureControlMode, f_groupId);
            f_encodedRegisters_r[idx].m_value =
                ((virtualChannelMode == EVirtualChannelMode::TWO) && (exposureContext == 0)) ? 0xE1U : 0xE4U;
            break;
        }
        case ERegisterAddress::EXT_SPARE_REG7:
        {
            f_encodedRegisters_r[idx].m_value = VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MAJOR;
            break;
        }
        case ERegisterAddress::EXT_SPARE_REG8:
        {
            f_encodedRegisters_r[idx].m_value = VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MINOR;
            break;
        }
        case ERegisterAddress::EXT_SPARE_REG9:
        {
            f_encodedRegisters_r[idx].m_value = VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_PATCH;
            break;
        }
        case ERegisterAddress::EXT_SPARE_REG12:
        {
            const vfc::uint32_t velocity_u32  = vfc::numeric_cast<vfc::uint32_t>(vfc::abs(f_velocity_kph.value()));
            const vfc::uint8_t  velocity_u8   = static_cast<vfc::uint8_t>(vfc::min(velocity_u32, 255U));
            f_encodedRegisters_r[idx].m_value = velocity_u8;
            break;
        }
        case ERegisterAddress::EXT_SPARE_REG13:
        {
            const vfc::uint32_t yawRate_u32   = vfc::numeric_cast<vfc::uint32_t>(vfc::abs(f_yawRate_degps.value()));
            const vfc::uint8_t  yawRate_u8    = static_cast<vfc::uint8_t>(vfc::min(yawRate_u32, 255U));
            f_encodedRegisters_r[idx].m_value = yawRate_u8;
            break;
        }
        default:
        {
            VFC_ASSERT2(false, "unsupported register address while encoding");
            return false;
        }
        }
    }
    return true;
}

} // namespace imager
} // namespace viper_imager_omnivision_ox08d10
