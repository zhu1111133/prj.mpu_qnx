//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef IMAGER_OMNIVISION_OX08D10_EMBEDDED_DATA_MAP_V01_HPP_INCLUDED
#define IMAGER_OMNIVISION_OX08D10_EMBEDDED_DATA_MAP_V01_HPP_INCLUDED

#include "viper_imager_common/imager_embedded_data_format.hpp"

#include "vfc/container/vfc_carray.hpp"
#include "vfc/core/vfc_types.hpp"

namespace viper_imager_omnivision_ox08d10
{
namespace imager
{
namespace r1d
{
namespace embedded_data_map_v01
{

enum class EHeaderMapIndex : vfc::int32_t
{
    EXT_SPARE_REG0        = 0,
    EXT_SPARE_REG1        = 1,
    EXT_SPARE_REG2        = 2,
    EXT_SPARE_REG3        = 3,
    EXT_SPARE_REG4        = 4,
    EXT_SPARE_REG5        = 5,
    EXT_SPARE_REG6        = 6,
    EXT_SPARE_REG7        = 7,
    EXT_SPARE_REG8        = 8,
    EXT_SPARE_REG9        = 9,
    EXT_SPARE_REG10       = 10,
    EXT_SPARE_REG11       = 11,
    EXT_SPARE_REG12       = 12,
    EXT_SPARE_REG13       = 13,
    EXT_SPARE_REG14       = 14,
    EXT_SPARE_REG15       = 15,
    SC_CTRL_2A            = 16,
    X_OUTPUT_SIZE_TRUNC_H = 17,
    X_OUTPUT_SIZE_TRUNC_L = 18,
    Y_OUTPUT_SIZE_TRUNC_H = 19,
    Y_OUTPUT_SIZE_TRUNC_L = 20,
    VFIFO_FCNT3           = 21,
    VFIFO_FCNT2           = 22,
    VFIFO_FCNT1           = 23,
    VFIFO_FCNT0           = 24,
    GRP_HOLD_CTRL_49      = 25,
    EGC_HCG_CTRL_01       = 26,
    EGC_HCG_CTRL_02       = 27,
    EGC_HCG_CTRL_06       = 28,
    EGC_HCG_CTRL_07       = 29,
    EGC_HCG_CTRL_08       = 30,
    EGC_HCG_CTRL_09       = 31,
    EGC_HCG_CTRL_0A       = 32,
    EGC_HCG_CTRL_0B       = 33,
    EGC_HCG_CTRL_0C       = 34,
    EGC_HCG_CTRL_0E       = 35,
    EGC_HCG_CTRL_0F       = 36,
    EGC_HCG_CTRL_10       = 37,
    EGC_HCG_CTRL_11       = 38,
    EGC_HCG_CTRL_18       = 39,
    EGC_HCG_CTRL_19       = 40,
    EGC_HCG_CTRL_1A       = 41,
    EGC_HCG_CTRL_1E       = 42,
    EGC_HCG_CTRL_1F       = 43,
    EGC_LOFIC_CTRL_08     = 44,
    EGC_LOFIC_CTRL_09     = 45,
    EGC_LOFIC_CTRL_0A     = 46,
    EGC_LOFIC_CTRL_0B     = 47,
    EGC_LOFIC_CTRL_0C     = 48,
    EGC_LOFIC_CTRL_18     = 49,
    EGC_LOFIC_CTRL_19     = 50,
    EGC_LOFIC_CTRL_1A     = 51,
    EGC_LOFIC_CTRL_1E     = 52,
    EGC_LOFIC_CTRL_1F     = 53,
    EGC_LCG_CTRL_08       = 54,
    EGC_LCG_CTRL_09       = 55,
    EGC_LCG_CTRL_0A       = 56,
    EGC_LCG_CTRL_0B       = 57,
    EGC_LCG_CTRL_0C       = 58,
    EGC_LCG_CTRL_18       = 59,
    EGC_LCG_CTRL_19       = 60,
    EGC_LCG_CTRL_1A       = 61,
    EGC_LCG_CTRL_1E       = 62,
    EGC_LCG_CTRL_1F       = 63,
    EGC_VS_CTRL_01        = 64,
    EGC_VS_CTRL_02        = 65,
    EGC_VS_CTRL_06        = 66,
    EGC_VS_CTRL_07        = 67,
    EGC_VS_CTRL_08        = 68,
    EGC_VS_CTRL_09        = 69,
    EGC_VS_CTRL_0A        = 70,
    EGC_VS_CTRL_0B        = 71,
    EGC_VS_CTRL_0C        = 72,
    EGC_VS_CTRL_0E        = 73,
    EGC_VS_CTRL_0F        = 74,
    EGC_VS_CTRL_10        = 75,
    EGC_VS_CTRL_11        = 76,
    EGC_VS_CTRL_18        = 77,
    EGC_VS_CTRL_19        = 78,
    EGC_VS_CTRL_1A        = 79,
    EGC_VS_CTRL_1E        = 80,
    EGC_VS_CTRL_1F        = 81,
    NON_RISC_1_1          = 82,
    NON_RISC_2_2          = 83,
    NON_RISC_3_3          = 84,
    NON_RISC_4_4          = 85,
    NON_RISC_5_5          = 86,
    NON_RISC_6_6          = 87,
    NON_RISC_7_7          = 88,
    NON_RISC_8_8          = 89,
    NON_RISC_9_9          = 90,
    NON_RISC_A            = 91,
    NON_RISC_B            = 92,
    NON_RISC_C            = 93,
    NON_RISC_D            = 94,
    NON_RISC_E            = 95,
    NON_RISC_F            = 96,
    NON_RISC_10_10        = 97,
    NON_RISC_11_11        = 98,
    NON_RISC_12_12        = 99,
    NON_RISC_13_13        = 100,
    NON_RISC_14_14        = 101,
    NON_RISC_15_15        = 102,
    NON_RISC_16_16        = 103,
    NON_RISC_17_17        = 104,
    NON_RISC_18_18        = 105,
    NON_RISC_19_19        = 106,
    NON_RISC_1A           = 107,
    NON_RISC_1B           = 108,
    NON_RISC_1C           = 109,
    NON_RISC_1D           = 110,
    NON_RISC_1E           = 111,
    NON_RISC_1F           = 112,
    NON_RISC_20_20        = 113,
    NON_RISC_21           = 114,
    NON_RISC_22           = 115,
    NON_RISC_23           = 116,
    NON_RISC_24           = 117,
    NON_RISC_25           = 118,
    NON_RISC_26           = 119,
    NON_RISC_27           = 120,
    NON_RISC_28           = 121,
    NON_RISC_29           = 122,
    NON_RISC_2A           = 123,
    NON_RISC_2B           = 124,
    NON_RISC_2C           = 125,
    NON_RISC_2D           = 126,
    NON_RISC_2E           = 127,
    NON_RISC_2F           = 128,
    NON_RISC_30           = 129,
    NON_RISC_31           = 130,
    NON_RISC_32           = 131,
    NON_RISC_33           = 132,
    NON_RISC_34           = 133,
    NON_RISC_35           = 134,
    NON_RISC_36           = 135,
    NON_RISC_37           = 136,
    NON_RISC_38           = 137,
    NON_RISC_39           = 138,
    NON_RISC_3A           = 139,
    NON_RISC_3B           = 140,
    NON_RISC_3C           = 141,
    NON_RISC_3D           = 142,
    NON_RISC_3E           = 143,
    NON_RISC_3F           = 144,
    NON_RISC_40           = 145,
    NON_RISC_41           = 146,
    NON_RISC_42           = 147,
    NON_RISC_43           = 148,
    NON_RISC_44           = 149,
    NON_RISC_45           = 150,
    NON_RISC_46           = 151,
    NON_RISC_47           = 152,
    NON_RISC_48           = 153,
    NON_RISC_49           = 154,
    NON_RISC_4A           = 155,
    NON_RISC_4B           = 156,
    NON_RISC_4C           = 157,
    NON_RISC_4D           = 158,
    NON_RISC_4E           = 159,
    NON_RISC_4F           = 160,
    NON_RISC_50           = 161,
    NON_RISC_51           = 162,
    NON_RISC_52           = 163,
    NON_RISC_53           = 164,
    NON_RISC_54           = 165,
    NON_RISC_55           = 166,
    NON_RISC_56           = 167,
    NON_RISC_57           = 168,
    NON_RISC_58           = 169,
    NON_RISC_59           = 170,
    NON_RISC_5A           = 171,
    NON_RISC_5B           = 172,
    NON_RISC_5C           = 173,
    NON_RISC_5D           = 174,
    NON_RISC_5E           = 175,
    NON_RISC_5F           = 176,
    NON_RISC_60           = 177,
    NON_RISC_61           = 178,
    NON_RISC_62           = 179,
    NON_RISC_63           = 180,
    NON_RISC_64           = 181,
    NON_RISC_65           = 182,
    NON_RISC_66           = 183,
    NON_RISC_67           = 184,
    NON_RISC_68           = 185,
    NON_RISC_69           = 186,
    NON_RISC_6A           = 187,
    NON_RISC_6B           = 188,
    NON_RISC_6C           = 189,
    NON_RISC_6D           = 190,
    NON_RISC_6E           = 191,
    NON_RISC_6F           = 192,
    NON_RISC_70           = 193,
    NON_RISC_71           = 194,
    NON_RISC_72           = 195,
    NON_RISC_73           = 196,
    NON_RISC_74           = 197,
    NON_RISC_75           = 198,
    NON_RISC_76           = 199,
    NON_RISC_77           = 200,
    NON_RISC_78           = 201,
    NON_RISC_79           = 202,
    NON_RISC_7A           = 203,
    NON_RISC_7B           = 204,
    NON_RISC_7C           = 205,
    NON_RISC_7D           = 206,
    NON_RISC_7E           = 207,
    NON_RISC_7F           = 208,
    NON_RISC_80           = 209,
    NON_RISC_81           = 210,
    NON_RISC_82           = 211,
    NON_RISC_83           = 212,
    NON_RISC_84           = 213,
    VTS_H                 = 214,
    VTS_L                 = 215,
    HTS_DCG_H             = 216,
    HTS_DCG_L             = 217,
    HTS_VS_H              = 218,
    HTS_VS_L              = 219,
    PLL1_CTRL1            = 220,
    PLL1_CTRL3            = 221,
    PLL1_CTRL4            = 222,
    PLL1_CTRL5            = 223,
    PLL1_CTRL6            = 224,
    PLL1_CTRL7            = 225,
    PLL1_CTRL8            = 226,
    PLL2_CTRL3            = 227,
    PLL2_CTRL4            = 228,
    PLL2_CTRL5            = 229,
    PLL2_CTRL6            = 230,
    PLL2_CTRL7            = 231,
    PLL2_CTRL9            = 232,
    PLL2_CTRLA            = 233,
    PLL2_CTRLB            = 234,
    PLL2_CTRLF            = 235,
    GRP_HOLD_CTRL_C       = 236,
    GRP_HOLD_CTRL_D       = 237,
    GRP_HOLD_CTRL_E       = 238,
    GRP_HOLD_CTRL_F       = 239,
    GRP_HOLD_CTRL_10      = 240,
    GRP_HOLD_CTRL_11      = 241,
    GRP_HOLD_CTRL_12      = 242,
    GRP_HOLD_CTRL_13      = 243,
    GRP_HOLD_CTRL_17      = 244,
    COMBINE_0_ISP_RO_55   = 245,
    COMBINE_0_ISP_RO_56   = 246,
    COMBINE_0_ISP_RO_57   = 247,
    COMBINE_1_ISP_RO_55   = 248,
    COMBINE_1_ISP_RO_56   = 249,
    COMBINE_1_ISP_RO_57   = 250,
    COMBINE_2_ISP_RO_55   = 251,
    COMBINE_2_ISP_RO_56   = 252,
    COMBINE_2_ISP_RO_57   = 253,
    FORMAT_REG_D          = 254,
    FORMAT_REG_E          = 255,
    FORMAT_REG_F          = 256,
    FORMAT_REG_10         = 257,
    FORMAT_REG_11         = 258,
    FORMAT_REG_17         = 259,
    NUM_HEADER_MAP_ITEMS // last entry to count number of items
};

static constexpr vfc::int32_t NUM_HEADER_MAP_ITEMS = static_cast<vfc::int32_t>(EHeaderMapIndex::NUM_HEADER_MAP_ITEMS);

extern const vfc::TCArray<viper_imager_common::imager::CEmbeddedItemInfo, NUM_HEADER_MAP_ITEMS> EMBEDDED_HEADER_MAP;

////////////////////////////////////////////////////////////////////////////////
// embedded footer

enum class EFooterMapIndex : vfc::int32_t
{
    STAT0_CTRL_02 = 0,
    STAT0_CTRL_03 = 1,
    STAT0_CTRL_04 = 2,
    STAT0_CTRL_05 = 3,
    STAT0_CTRL_06 = 4,
    STAT0_CTRL_07 = 5,
    STAT0_CTRL_08 = 6,
    STAT0_CTRL_09 = 7,
    STAT0_CTRL_0A = 8,
    STAT0_CTRL_0B = 9,
    STAT0_CTRL_16 = 10,
    STAT1_CTRL_02 = 11,
    STAT1_CTRL_03 = 12,
    STAT1_CTRL_04 = 13,
    STAT1_CTRL_05 = 14,
    STAT1_CTRL_06 = 15,
    STAT1_CTRL_07 = 16,
    STAT1_CTRL_08 = 17,
    STAT1_CTRL_09 = 18,
    STAT1_CTRL_0A = 19,
    STAT1_CTRL_0B = 20,
    STAT1_CTRL_16 = 21,
    STAT2_CTRL_02 = 22,
    STAT2_CTRL_03 = 23,
    STAT2_CTRL_04 = 24,
    STAT2_CTRL_05 = 25,
    STAT2_CTRL_06 = 26,
    STAT2_CTRL_07 = 27,
    STAT2_CTRL_08 = 28,
    STAT2_CTRL_09 = 29,
    STAT2_CTRL_0A = 30,
    STAT2_CTRL_0B = 31,
    STAT2_CTRL_16 = 32,
    STAT3_CTRL_02 = 33,
    STAT3_CTRL_03 = 34,
    STAT3_CTRL_04 = 35,
    STAT3_CTRL_05 = 36,
    STAT3_CTRL_06 = 37,
    STAT3_CTRL_07 = 38,
    STAT3_CTRL_08 = 39,
    STAT3_CTRL_09 = 40,
    STAT3_CTRL_0A = 41,
    STAT3_CTRL_0B = 42,
    STAT3_CTRL_16 = 43,
    STAT4_CTRL_02 = 44,
    STAT4_CTRL_03 = 45,
    STAT4_CTRL_04 = 46,
    STAT4_CTRL_05 = 47,
    STAT4_CTRL_06 = 48,
    STAT4_CTRL_07 = 49,
    STAT4_CTRL_08 = 50,
    STAT4_CTRL_09 = 51,
    STAT4_CTRL_0A = 52,
    STAT4_CTRL_0B = 53,
    STAT4_CTRL_16 = 54,
    NUM_FOOTER_MAP_ITEMS // last entry to count number of items
};

static constexpr vfc::int32_t NUM_FOOTER_MAP_ITEMS = static_cast<vfc::int32_t>(EFooterMapIndex::NUM_FOOTER_MAP_ITEMS);

extern const vfc::TCArray<viper_imager_common::imager::CEmbeddedItemInfo, NUM_FOOTER_MAP_ITEMS> EMBEDDED_FOOTER_MAP;

////////////////////////////////////////////////////////////////////////////////
// embedded data properties

struct CEmbeddedDataMapProperties
{
    static vfc::TSpan<const viper_imager_common::imager::CEmbeddedItemInfo> getEmbeddedHeaderMap()
    {
        return vfc::as_span(EMBEDDED_HEADER_MAP);
    }

    static constexpr vfc::int32_t getEmbeddedHeaderMapSize()
    {
        return EMBEDDED_HEADER_MAP.ArraySize;
    }

    // Footer

    static vfc::TSpan<const viper_imager_common::imager::CEmbeddedItemInfo> getEmbeddedFooterMap()
    {
        return vfc::as_span(EMBEDDED_FOOTER_MAP);
    }

    static constexpr vfc::int32_t getEmbeddedFooterMapSize()
    {
        return EMBEDDED_FOOTER_MAP.ArraySize;
    }
};
} // namespace embedded_data_map_v01
} // namespace r1d
} // namespace imager
} // namespace viper_imager_omnivision_ox08d10

#endif // IMAGER_OMNIVISION_OX08D10_EMBEDDED_DATA_MAP_V01_HPP_INCLUDED
