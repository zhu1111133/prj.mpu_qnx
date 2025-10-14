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

#include "viper_imager_omnivision_ox08d10/init_settings/ox08d_r1b_r3840x2160_30fps_hdr4_pwl12_mipi1700_25mhz_embdon_mirroron_ispoff_v1_0_modified_aecpadding/init_setting.h"

#include "vfc/core/vfc_static_assert.hpp"

#define ARRAYSIZE(x) (sizeof(x) / sizeof((x)[0]))

VFC_STATIC_ASSERT2(
    sizeof(viper_imager_omnivision_ox08d10_CImagerRegisterI2C) == 3 * 4,
    "invalid size of init setting struct");

VFC_STATIC_ASSERT2(IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_DELAY_DEFAULT == 42U, "invalid default i2c delay");

static const viper_imager_omnivision_ox08d10_CImagerRegisterI2C initSetting[] = // PRQA S 2755
    IMAGER_OMNIVISION_OX08D10_OX08D_R1B_R3840X2160_30FPS_HDR4_PWL12_MIPI1700_25MHZ_EMBDON_MIRRORON_ISPOFF_V1_0_MODIFIED_AECPADDING_INIT_SETTING_DEFAULT;

VFC_STATIC_ASSERT2(ARRAYSIZE(initSetting) > 0, "init setting is empty");
