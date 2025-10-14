//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

// check if init settings can be used with a delay --> set arbitrary value
// (set before include init settings to override)
#define IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_DELAY_DEFAULT_VALUE 42U

#include "viper_imager_omnivision_ox08d10/init_settings/ox08d_r1d_r3840x2160_30fps_hdr4_pwl12_mipi1100_25mhz_embdon_mirroroff_flipon_ispoff/init_setting.h"

#include "vfc/core/vfc_static_assert.hpp"

#define ARRAYSIZE(x) (sizeof(x) / sizeof((x)[0]))

VFC_STATIC_ASSERT2(
    sizeof(viper_imager_omnivision_ox08d10_CImagerRegisterI2C) == 3 * 4,
    "invalid size of init setting struct");

VFC_STATIC_ASSERT2(IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_DELAY_DEFAULT == 42U, "invalid default i2c delay");

static const viper_imager_omnivision_ox08d10_CImagerRegisterI2C initSettingBimodalTwoVC[] = // PRQA S 2755
    VIPER_IMAGER_OMNIVISION_OX08D10_OX08D_R1D_R3840X2160_30FPS_HDR4_PWL12_MIPI1100_25MHZ_EMBDON_MIRROROFF_FLIPON_ISPOFF_INIT_SETTING_RAW12_METADATA_RAW12_BIMODAL_TWO_VIRTUAL_CHANNEL;
VFC_STATIC_ASSERT2(ARRAYSIZE(initSettingBimodalTwoVC) > 0, "init setting is empty!");

static const viper_imager_omnivision_ox08d10_CImagerRegisterI2C initSettingBimodalOneVC[] = // PRQA S 2755
    VIPER_IMAGER_OMNIVISION_OX08D10_OX08D_R1D_R3840X2160_30FPS_HDR4_PWL12_MIPI1100_25MHZ_EMBDON_MIRROROFF_FLIPON_ISPOFF_INIT_SETTING_RAW12_METADATA_RAW12_BIMODAL_TWO_VIRTUAL_CHANNEL;
VFC_STATIC_ASSERT2(ARRAYSIZE(initSettingBimodalOneVC) > 0, "init setting is empty!");

static const viper_imager_omnivision_ox08d10_CImagerRegisterI2C
    initSettingCustomMetadataDatatypesTwoVC[] = // PRQA S 2755
    VIPER_IMAGER_OMNIVISION_OX08D10_OX08D_R1D_R3840X2160_30FPS_HDR4_PWL12_MIPI1100_25MHZ_EMBDON_MIRROROFF_FLIPON_ISPOFF_INIT_SETTING_RAW12_METADATA_RAW8_BIMODAL_TWO_VIRTUAL_CHANNEL;
VFC_STATIC_ASSERT2(ARRAYSIZE(initSettingCustomMetadataDatatypesTwoVC) > 0, "init setting is empty!");

static const viper_imager_omnivision_ox08d10_CImagerRegisterI2C
    initSettingCustomMetadataDatatypesOneVC[] = // PRQA S 2755
    VIPER_IMAGER_OMNIVISION_OX08D10_OX08D_R1D_R3840X2160_30FPS_HDR4_PWL12_MIPI1100_25MHZ_EMBDON_MIRROROFF_FLIPON_ISPOFF_INIT_SETTING_RAW12_METADATA_RAW8_BIMODAL_ONE_VIRTUAL_CHANNEL;
VFC_STATIC_ASSERT2(ARRAYSIZE(initSettingCustomMetadataDatatypesOneVC) > 0, "init setting is empty!");

static const viper_imager_omnivision_ox08d10_CImagerRegisterI2C initSettingMonomodal[] = // PRQA S 2755
    VIPER_IMAGER_OMNIVISION_OX08D10_OX08D_R1D_R3840X2160_30FPS_HDR4_PWL12_MIPI1100_25MHZ_EMBDON_MIRROROFF_FLIPON_ISPOFF_INIT_SETTING_RAW12_METADATA_RAW12_MONOMODAL;
VFC_STATIC_ASSERT2(ARRAYSIZE(initSettingMonomodal) > 0, "init setting is empty!");

static const viper_imager_omnivision_ox08d10_CImagerRegisterI2C
    initSettingCustomMetadataDatatypesMonomodal[] = // PRQA S 2755
    VIPER_IMAGER_OMNIVISION_OX08D10_OX08D_R1D_R3840X2160_30FPS_HDR4_PWL12_MIPI1100_25MHZ_EMBDON_MIRROROFF_FLIPON_ISPOFF_INIT_SETTING_RAW12_METADATA_RAW8_MONOMODAL;
VFC_STATIC_ASSERT2(ARRAYSIZE(initSettingCustomMetadataDatatypesMonomodal) > 0, "init setting is empty!");
