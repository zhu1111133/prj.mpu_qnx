//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "viper_imager_omnivision_ox08d10/embedded_data_maps/imager_omnivision_ox08d10_r1b_embedded_data_map_v0.hpp"

namespace viper_imager_omnivision_ox08d10
{
namespace imager
{
namespace r1b
{
namespace embedded_data_map_v0
{
constexpr vfc::TCArray<viper_imager_common::imager::CEmbeddedItemInfo, NUM_HEADER_MAP_ITEMS>
    EMBEDDED_HEADER_MAP // PRQA S 4143 # Tool issue, see CDF-2922.
    {{
        {0, 1, 1, 0U, 7U, 0xFFU},   // EXT_SPARE_REG0
        {0, 3, 1, 0U, 7U, 0xFFU},   // EXT_SPARE_REG1
        {0, 5, 1, 0U, 7U, 0xFFU},   // EXT_SPARE_REG2
        {0, 13, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG3
        {0, 15, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG4
        {0, 17, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG5
        {0, 19, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG6
        {0, 21, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG7
        {0, 23, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG8
        {0, 25, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG9
        {0, 27, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG10
        {0, 29, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG11
        {0, 31, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG12
        {0, 33, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG13
        {0, 35, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG14
        {0, 37, 1, 0U, 7U, 0xFFU},  // EXT_SPARE_REG15
        {0, 51, 1, 0U, 7U, 0xFFU},  // SC_CTRL_2A
        {0, 53, 1, 0U, 7U, 0xFFU},  // X_OUTPUT_SIZE_TRUNC_H
        {0, 55, 1, 0U, 7U, 0xFFU},  // X_OUTPUT_SIZE_TRUNC_L
        {0, 57, 1, 0U, 7U, 0xFFU},  // Y_OUTPUT_SIZE_TRUNC_H
        {0, 59, 1, 0U, 7U, 0xFFU},  // Y_OUTPUT_SIZE_TRUNC_L
        {0, 61, 1, 0U, 7U, 0xFFU},  // VFIFO_FCNT3
        {0, 63, 1, 0U, 7U, 0xFFU},  // VFIFO_FCNT2
        {0, 65, 1, 0U, 7U, 0xFFU},  // VFIFO_FCNT1
        {0, 67, 1, 0U, 7U, 0xFFU},  // VFIFO_FCNT0
        {0, 75, 1, 0U, 7U, 0xFFU},  // GRP_HOLD_CTRL_49
        {0, 77, 1, 0U, 7U, 0xFFU},  // EGC_HCG_CTRL_01
        {0, 79, 1, 0U, 7U, 0xFFU},  // EGC_HCG_CTRL_02
        {0, 87, 1, 0U, 7U, 0xFFU},  // EGC_HCG_CTRL_06
        {0, 89, 1, 0U, 7U, 0xFFU},  // EGC_HCG_CTRL_07
        {0, 91, 1, 0U, 7U, 0xFFU},  // EGC_HCG_CTRL_08
        {0, 93, 1, 0U, 7U, 0xFFU},  // EGC_HCG_CTRL_09
        {0, 95, 1, 0U, 7U, 0xFFU},  // EGC_HCG_CTRL_0A
        {0, 97, 1, 0U, 7U, 0xFFU},  // EGC_HCG_CTRL_0B
        {0, 99, 1, 0U, 7U, 0xFFU},  // EGC_HCG_CTRL_0C
        {0, 103, 1, 0U, 7U, 0xFFU}, // EGC_HCG_CTRL_0E
        {0, 105, 1, 0U, 7U, 0xFFU}, // EGC_HCG_CTRL_0F
        {0, 107, 1, 0U, 7U, 0xFFU}, // EGC_HCG_CTRL_10
        {0, 109, 1, 0U, 7U, 0xFFU}, // EGC_HCG_CTRL_11
        {0, 123, 1, 0U, 7U, 0xFFU}, // EGC_HCG_CTRL_18
        {0, 125, 1, 0U, 7U, 0xFFU}, // EGC_HCG_CTRL_19
        {0, 127, 1, 0U, 7U, 0xFFU}, // EGC_HCG_CTRL_1A
        {0, 135, 1, 0U, 7U, 0xFFU}, // EGC_HCG_CTRL_1E
        {0, 137, 1, 0U, 7U, 0xFFU}, // EGC_HCG_CTRL_1F
        {0, 159, 1, 0U, 7U, 0xFFU}, // EGC_LOFIC_CTRL_08
        {0, 161, 1, 0U, 7U, 0xFFU}, // EGC_LOFIC_CTRL_09
        {0, 163, 1, 0U, 7U, 0xFFU}, // EGC_LOFIC_CTRL_0A
        {0, 165, 1, 0U, 7U, 0xFFU}, // EGC_LOFIC_CTRL_0B
        {0, 167, 1, 0U, 7U, 0xFFU}, // EGC_LOFIC_CTRL_0C
        {0, 191, 1, 0U, 7U, 0xFFU}, // EGC_LOFIC_CTRL_18
        {0, 193, 1, 0U, 7U, 0xFFU}, // EGC_LOFIC_CTRL_19
        {0, 195, 1, 0U, 7U, 0xFFU}, // EGC_LOFIC_CTRL_1A
        {0, 203, 1, 0U, 7U, 0xFFU}, // EGC_LOFIC_CTRL_1E
        {0, 205, 1, 0U, 7U, 0xFFU}, // EGC_LOFIC_CTRL_1F
        {0, 227, 1, 0U, 7U, 0xFFU}, // EGC_LCG_CTRL_08
        {0, 229, 1, 0U, 7U, 0xFFU}, // EGC_LCG_CTRL_09
        {0, 231, 1, 0U, 7U, 0xFFU}, // EGC_LCG_CTRL_0A
        {0, 233, 1, 0U, 7U, 0xFFU}, // EGC_LCG_CTRL_0B
        {0, 235, 1, 0U, 7U, 0xFFU}, // EGC_LCG_CTRL_0C
        {0, 259, 1, 0U, 7U, 0xFFU}, // EGC_LCG_CTRL_18
        {0, 261, 1, 0U, 7U, 0xFFU}, // EGC_LCG_CTRL_19
        {0, 263, 1, 0U, 7U, 0xFFU}, // EGC_LCG_CTRL_1A
        {0, 271, 1, 0U, 7U, 0xFFU}, // EGC_LCG_CTRL_1E
        {0, 273, 1, 0U, 7U, 0xFFU}, // EGC_LCG_CTRL_1F
        {0, 281, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_01
        {0, 283, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_02
        {0, 291, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_06
        {0, 293, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_07
        {0, 295, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_08
        {0, 297, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_09
        {0, 299, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_0A
        {0, 301, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_0B
        {0, 303, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_0C
        {0, 307, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_0E
        {0, 309, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_0F
        {0, 311, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_10
        {0, 313, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_11
        {0, 327, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_18
        {0, 329, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_19
        {0, 331, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_1A
        {0, 339, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_1E
        {0, 341, 1, 0U, 7U, 0xFFU}, // EGC_VS_CTRL_1F
        {0, 509, 1, 0U, 7U, 0xFFU}, // NON_RISC_1_1
        {0, 511, 1, 0U, 7U, 0xFFU}, // NON_RISC_2_2
        {0, 513, 1, 0U, 7U, 0xFFU}, // NON_RISC_3_3
        {0, 515, 1, 0U, 7U, 0xFFU}, // NON_RISC_4_4
        {0, 517, 1, 0U, 7U, 0xFFU}, // NON_RISC_5_5
        {0, 519, 1, 0U, 7U, 0xFFU}, // NON_RISC_6_6
        {0, 521, 1, 0U, 7U, 0xFFU}, // NON_RISC_7_7
        {0, 523, 1, 0U, 7U, 0xFFU}, // NON_RISC_8_8
        {0, 525, 1, 0U, 7U, 0xFFU}, // NON_RISC_9_9
        {0, 527, 1, 0U, 7U, 0xFFU}, // NON_RISC_A
        {0, 529, 1, 0U, 7U, 0xFFU}, // NON_RISC_B
        {0, 531, 1, 0U, 7U, 0xFFU}, // NON_RISC_C
        {0, 533, 1, 0U, 7U, 0xFFU}, // NON_RISC_D
        {0, 535, 1, 0U, 7U, 0xFFU}, // NON_RISC_E
        {0, 537, 1, 0U, 7U, 0xFFU}, // NON_RISC_F
        {0, 539, 1, 0U, 7U, 0xFFU}, // NON_RISC_10_10
        {0, 541, 1, 0U, 7U, 0xFFU}, // NON_RISC_11_11
        {0, 543, 1, 0U, 7U, 0xFFU}, // NON_RISC_12_12
        {0, 545, 1, 0U, 7U, 0xFFU}, // NON_RISC_13_13
        {0, 547, 1, 0U, 7U, 0xFFU}, // NON_RISC_14_14
        {0, 549, 1, 0U, 7U, 0xFFU}, // NON_RISC_15_15
        {0, 551, 1, 0U, 7U, 0xFFU}, // NON_RISC_16_16
        {0, 553, 1, 0U, 7U, 0xFFU}, // NON_RISC_17_17
        {0, 555, 1, 0U, 7U, 0xFFU}, // NON_RISC_18_18
        {0, 557, 1, 0U, 7U, 0xFFU}, // NON_RISC_19_19
        {0, 559, 1, 0U, 7U, 0xFFU}, // NON_RISC_1A
        {0, 561, 1, 0U, 7U, 0xFFU}, // NON_RISC_1B
        {0, 563, 1, 0U, 7U, 0xFFU}, // NON_RISC_1C
        {0, 565, 1, 0U, 7U, 0xFFU}, // NON_RISC_1D
        {0, 567, 1, 0U, 7U, 0xFFU}, // NON_RISC_1E
        {0, 569, 1, 0U, 7U, 0xFFU}, // NON_RISC_1F
        {0, 571, 1, 0U, 7U, 0xFFU}, // NON_RISC_20_20
        {0, 573, 1, 0U, 7U, 0xFFU}, // NON_RISC_21
        {0, 575, 1, 0U, 7U, 0xFFU}, // NON_RISC_22
        {0, 577, 1, 0U, 7U, 0xFFU}, // NON_RISC_23
        {0, 579, 1, 0U, 7U, 0xFFU}, // NON_RISC_24
        {0, 581, 1, 0U, 7U, 0xFFU}, // NON_RISC_25
        {0, 583, 1, 0U, 7U, 0xFFU}, // NON_RISC_26
        {0, 585, 1, 0U, 7U, 0xFFU}, // NON_RISC_27
        {0, 587, 1, 0U, 7U, 0xFFU}, // NON_RISC_28
        {0, 589, 1, 0U, 7U, 0xFFU}, // NON_RISC_29
        {0, 591, 1, 0U, 7U, 0xFFU}, // NON_RISC_2A
        {0, 593, 1, 0U, 7U, 0xFFU}, // NON_RISC_2B
        {0, 595, 1, 0U, 7U, 0xFFU}, // NON_RISC_2C
        {0, 597, 1, 0U, 7U, 0xFFU}, // NON_RISC_2D
        {0, 599, 1, 0U, 7U, 0xFFU}, // NON_RISC_2E
        {0, 601, 1, 0U, 7U, 0xFFU}, // NON_RISC_2F
        {0, 603, 1, 0U, 7U, 0xFFU}, // NON_RISC_30
        {0, 605, 1, 0U, 7U, 0xFFU}, // NON_RISC_31
        {0, 607, 1, 0U, 7U, 0xFFU}, // NON_RISC_32
        {0, 609, 1, 0U, 7U, 0xFFU}, // NON_RISC_33
        {0, 611, 1, 0U, 7U, 0xFFU}, // NON_RISC_34
        {0, 613, 1, 0U, 7U, 0xFFU}, // NON_RISC_35
        {0, 615, 1, 0U, 7U, 0xFFU}, // NON_RISC_36
        {0, 617, 1, 0U, 7U, 0xFFU}, // NON_RISC_37
        {0, 619, 1, 0U, 7U, 0xFFU}, // NON_RISC_38
        {0, 621, 1, 0U, 7U, 0xFFU}, // NON_RISC_39
        {0, 623, 1, 0U, 7U, 0xFFU}, // NON_RISC_3A
        {0, 625, 1, 0U, 7U, 0xFFU}, // NON_RISC_3B
        {0, 627, 1, 0U, 7U, 0xFFU}, // NON_RISC_3C
        {0, 629, 1, 0U, 7U, 0xFFU}, // NON_RISC_3D
        {0, 631, 1, 0U, 7U, 0xFFU}, // NON_RISC_3E
        {0, 633, 1, 0U, 7U, 0xFFU}, // NON_RISC_3F
        {0, 635, 1, 0U, 7U, 0xFFU}, // NON_RISC_40
        {0, 637, 1, 0U, 7U, 0xFFU}, // NON_RISC_41
        {0, 639, 1, 0U, 7U, 0xFFU}, // NON_RISC_42
        {0, 641, 1, 0U, 7U, 0xFFU}, // NON_RISC_43
        {0, 643, 1, 0U, 7U, 0xFFU}, // NON_RISC_44
        {0, 645, 1, 0U, 7U, 0xFFU}, // NON_RISC_45
        {0, 647, 1, 0U, 7U, 0xFFU}, // NON_RISC_46
        {0, 649, 1, 0U, 7U, 0xFFU}, // NON_RISC_47
        {0, 651, 1, 0U, 7U, 0xFFU}, // NON_RISC_48
        {0, 653, 1, 0U, 7U, 0xFFU}, // NON_RISC_49
        {0, 655, 1, 0U, 7U, 0xFFU}, // NON_RISC_4A
        {0, 657, 1, 0U, 7U, 0xFFU}, // NON_RISC_4B
        {0, 659, 1, 0U, 7U, 0xFFU}, // NON_RISC_4C
        {0, 661, 1, 0U, 7U, 0xFFU}, // NON_RISC_4D
        {0, 663, 1, 0U, 7U, 0xFFU}, // NON_RISC_4E
        {0, 665, 1, 0U, 7U, 0xFFU}, // NON_RISC_4F
        {0, 667, 1, 0U, 7U, 0xFFU}, // NON_RISC_50
        {0, 669, 1, 0U, 7U, 0xFFU}, // NON_RISC_51
        {0, 671, 1, 0U, 7U, 0xFFU}, // NON_RISC_52
        {0, 673, 1, 0U, 7U, 0xFFU}, // NON_RISC_53
        {0, 675, 1, 0U, 7U, 0xFFU}, // NON_RISC_54
        {0, 677, 1, 0U, 7U, 0xFFU}, // NON_RISC_55
        {0, 679, 1, 0U, 7U, 0xFFU}, // NON_RISC_56
        {0, 681, 1, 0U, 7U, 0xFFU}, // NON_RISC_57
        {0, 683, 1, 0U, 7U, 0xFFU}, // NON_RISC_58
        {0, 685, 1, 0U, 7U, 0xFFU}, // NON_RISC_59
        {0, 687, 1, 0U, 7U, 0xFFU}, // NON_RISC_5A
        {0, 689, 1, 0U, 7U, 0xFFU}, // NON_RISC_5B
        {0, 691, 1, 0U, 7U, 0xFFU}, // NON_RISC_5C
        {0, 693, 1, 0U, 7U, 0xFFU}, // NON_RISC_5D
        {0, 695, 1, 0U, 7U, 0xFFU}, // NON_RISC_5E
        {0, 697, 1, 0U, 7U, 0xFFU}, // NON_RISC_5F
        {0, 699, 1, 0U, 7U, 0xFFU}, // NON_RISC_60
        {0, 701, 1, 0U, 7U, 0xFFU}, // NON_RISC_61
        {0, 703, 1, 0U, 7U, 0xFFU}, // NON_RISC_62
        {0, 705, 1, 0U, 7U, 0xFFU}, // NON_RISC_63
        {0, 707, 1, 0U, 7U, 0xFFU}, // NON_RISC_64
        {0, 709, 1, 0U, 7U, 0xFFU}, // NON_RISC_65
        {0, 711, 1, 0U, 7U, 0xFFU}, // NON_RISC_66
        {0, 713, 1, 0U, 7U, 0xFFU}, // NON_RISC_67
        {0, 715, 1, 0U, 7U, 0xFFU}, // NON_RISC_68
        {0, 717, 1, 0U, 7U, 0xFFU}, // NON_RISC_69
        {0, 719, 1, 0U, 7U, 0xFFU}, // NON_RISC_6A
        {0, 721, 1, 0U, 7U, 0xFFU}, // NON_RISC_6B
        {0, 723, 1, 0U, 7U, 0xFFU}, // NON_RISC_6C
        {0, 725, 1, 0U, 7U, 0xFFU}, // NON_RISC_6D
        {0, 727, 1, 0U, 7U, 0xFFU}, // NON_RISC_6E
        {0, 729, 1, 0U, 7U, 0xFFU}, // NON_RISC_6F
        {0, 731, 1, 0U, 7U, 0xFFU}, // NON_RISC_70
        {0, 733, 1, 0U, 7U, 0xFFU}, // NON_RISC_71
        {0, 735, 1, 0U, 7U, 0xFFU}, // NON_RISC_72
        {0, 737, 1, 0U, 7U, 0xFFU}, // NON_RISC_73
        {0, 739, 1, 0U, 7U, 0xFFU}, // NON_RISC_74
        {0, 741, 1, 0U, 7U, 0xFFU}, // NON_RISC_75
        {0, 743, 1, 0U, 7U, 0xFFU}, // NON_RISC_76
        {0, 745, 1, 0U, 7U, 0xFFU}, // NON_RISC_77
        {0, 747, 1, 0U, 7U, 0xFFU}, // NON_RISC_78
        {0, 749, 1, 0U, 7U, 0xFFU}, // NON_RISC_79
        {0, 751, 1, 0U, 7U, 0xFFU}, // NON_RISC_7A
        {0, 753, 1, 0U, 7U, 0xFFU}, // NON_RISC_7B
        {0, 755, 1, 0U, 7U, 0xFFU}, // NON_RISC_7C
        {0, 757, 1, 0U, 7U, 0xFFU}, // NON_RISC_7D
        {0, 759, 1, 0U, 7U, 0xFFU}, // NON_RISC_7E
        {0, 761, 1, 0U, 7U, 0xFFU}, // NON_RISC_7F
        {0, 763, 1, 0U, 7U, 0xFFU}, // NON_RISC_80
        {0, 765, 1, 0U, 7U, 0xFFU}, // NON_RISC_81
        {0, 767, 1, 0U, 7U, 0xFFU}, // NON_RISC_82
        {0, 769, 1, 0U, 7U, 0xFFU}, // NON_RISC_83
        {0, 771, 1, 0U, 7U, 0xFFU}, // NON_RISC_84
        {0, 777, 1, 0U, 7U, 0xFFU}, // VTS_H
        {0, 779, 1, 0U, 7U, 0xFFU}, // VTS_L
        {0, 781, 1, 0U, 7U, 0xFFU}, // HTS_DCG_H
        {0, 783, 1, 0U, 7U, 0xFFU}, // HTS_DCG_L
        {0, 789, 1, 0U, 7U, 0xFFU}, // HTS_VS_H
        {0, 791, 1, 0U, 7U, 0xFFU}, // HTS_VS_L
        {0, 793, 1, 0U, 7U, 0xFFU}, // PLL1_CTRL1
        {0, 795, 1, 0U, 7U, 0xFFU}, // PLL1_CTRL3
        {0, 797, 1, 0U, 7U, 0xFFU}, // PLL1_CTRL4
        {0, 799, 1, 0U, 7U, 0xFFU}, // PLL1_CTRL5
        {0, 801, 1, 0U, 7U, 0xFFU}, // PLL1_CTRL6
        {0, 803, 1, 0U, 7U, 0xFFU}, // PLL1_CTRL7
        {0, 805, 1, 0U, 7U, 0xFFU}, // PLL1_CTRL8
        {0, 807, 1, 0U, 7U, 0xFFU}, // PLL2_CTRL3
        {0, 809, 1, 0U, 7U, 0xFFU}, // PLL2_CTRL4
        {0, 811, 1, 0U, 7U, 0xFFU}, // PLL2_CTRL5
        {0, 813, 1, 0U, 7U, 0xFFU}, // PLL2_CTRL6
        {0, 815, 1, 0U, 7U, 0xFFU}, // PLL2_CTRL7
        {0, 817, 1, 0U, 7U, 0xFFU}, // PLL2_CTRL9
        {0, 819, 1, 0U, 7U, 0xFFU}, // PLL2_CTRLA
        {0, 821, 1, 0U, 7U, 0xFFU}, // PLL2_CTRLB
    }};

constexpr vfc::TCArray<viper_imager_common::imager::CEmbeddedItemInfo, NUM_FOOTER_MAP_ITEMS>
    EMBEDDED_FOOTER_MAP // PRQA S 4143 # Tool issue, see CDF-2922.
    {{
        {0, 987, 1, 0U, 7U, 0xFFU},  // STAT0_CTRL_02
        {0, 989, 1, 0U, 7U, 0xFFU},  // STAT0_CTRL_03
        {0, 991, 1, 0U, 7U, 0xFFU},  // STAT0_CTRL_04
        {0, 993, 1, 0U, 7U, 0xFFU},  // STAT0_CTRL_05
        {0, 995, 1, 0U, 7U, 0xFFU},  // STAT0_CTRL_06
        {0, 997, 1, 0U, 7U, 0xFFU},  // STAT0_CTRL_07
        {0, 999, 1, 0U, 7U, 0xFFU},  // STAT0_CTRL_08
        {0, 1001, 1, 0U, 7U, 0xFFU}, // STAT0_CTRL_09
        {0, 1003, 1, 0U, 7U, 0xFFU}, // STAT0_CTRL_0A
        {0, 1005, 1, 0U, 7U, 0xFFU}, // STAT0_CTRL_0B
        {0, 1027, 1, 0U, 7U, 0xFFU}, // STAT0_CTRL_16
        {0, 1051, 1, 0U, 7U, 0xFFU}, // STAT1_CTRL_02
        {0, 1053, 1, 0U, 7U, 0xFFU}, // STAT1_CTRL_03
        {0, 1055, 1, 0U, 7U, 0xFFU}, // STAT1_CTRL_04
        {0, 1057, 1, 0U, 7U, 0xFFU}, // STAT1_CTRL_05
        {0, 1059, 1, 0U, 7U, 0xFFU}, // STAT1_CTRL_06
        {0, 1061, 1, 0U, 7U, 0xFFU}, // STAT1_CTRL_07
        {0, 1063, 1, 0U, 7U, 0xFFU}, // STAT1_CTRL_08
        {0, 1065, 1, 0U, 7U, 0xFFU}, // STAT1_CTRL_09
        {0, 1067, 1, 0U, 7U, 0xFFU}, // STAT1_CTRL_0A
        {0, 1069, 1, 0U, 7U, 0xFFU}, // STAT1_CTRL_0B
        {0, 1091, 1, 0U, 7U, 0xFFU}, // STAT1_CTRL_16
        {0, 1115, 1, 0U, 7U, 0xFFU}, // STAT2_CTRL_02
        {0, 1117, 1, 0U, 7U, 0xFFU}, // STAT2_CTRL_03
        {0, 1119, 1, 0U, 7U, 0xFFU}, // STAT2_CTRL_04
        {0, 1121, 1, 0U, 7U, 0xFFU}, // STAT2_CTRL_05
        {0, 1123, 1, 0U, 7U, 0xFFU}, // STAT2_CTRL_06
        {0, 1125, 1, 0U, 7U, 0xFFU}, // STAT2_CTRL_07
        {0, 1127, 1, 0U, 7U, 0xFFU}, // STAT2_CTRL_08
        {0, 1129, 1, 0U, 7U, 0xFFU}, // STAT2_CTRL_09
        {0, 1131, 1, 0U, 7U, 0xFFU}, // STAT2_CTRL_0A
        {0, 1133, 1, 0U, 7U, 0xFFU}, // STAT2_CTRL_0B
        {0, 1155, 1, 0U, 7U, 0xFFU}, // STAT2_CTRL_16
        {0, 1179, 1, 0U, 7U, 0xFFU}, // STAT3_CTRL_02
        {0, 1181, 1, 0U, 7U, 0xFFU}, // STAT3_CTRL_03
        {0, 1183, 1, 0U, 7U, 0xFFU}, // STAT3_CTRL_04
        {0, 1185, 1, 0U, 7U, 0xFFU}, // STAT3_CTRL_05
        {0, 1187, 1, 0U, 7U, 0xFFU}, // STAT3_CTRL_06
        {0, 1189, 1, 0U, 7U, 0xFFU}, // STAT3_CTRL_07
        {0, 1191, 1, 0U, 7U, 0xFFU}, // STAT3_CTRL_08
        {0, 1193, 1, 0U, 7U, 0xFFU}, // STAT3_CTRL_09
        {0, 1195, 1, 0U, 7U, 0xFFU}, // STAT3_CTRL_0A
        {0, 1197, 1, 0U, 7U, 0xFFU}, // STAT3_CTRL_0B
        {0, 1219, 1, 0U, 7U, 0xFFU}, // STAT3_CTRL_16
        {0, 1243, 1, 0U, 7U, 0xFFU}, // STAT4_CTRL_02
        {0, 1245, 1, 0U, 7U, 0xFFU}, // STAT4_CTRL_03
        {0, 1247, 1, 0U, 7U, 0xFFU}, // STAT4_CTRL_04
        {0, 1249, 1, 0U, 7U, 0xFFU}, // STAT4_CTRL_05
        {0, 1251, 1, 0U, 7U, 0xFFU}, // STAT4_CTRL_06
        {0, 1253, 1, 0U, 7U, 0xFFU}, // STAT4_CTRL_07
        {0, 1255, 1, 0U, 7U, 0xFFU}, // STAT4_CTRL_08
        {0, 1257, 1, 0U, 7U, 0xFFU}, // STAT4_CTRL_09
        {0, 1259, 1, 0U, 7U, 0xFFU}, // STAT4_CTRL_0A
        {0, 1261, 1, 0U, 7U, 0xFFU}, // STAT4_CTRL_0B
        {0, 1283, 1, 0U, 7U, 0xFFU}, // STAT4_CTRL_16
    }};
} // namespace embedded_data_map_v0
} // namespace r1b
} // namespace imager
} // namespace viper_imager_omnivision_ox08d10
