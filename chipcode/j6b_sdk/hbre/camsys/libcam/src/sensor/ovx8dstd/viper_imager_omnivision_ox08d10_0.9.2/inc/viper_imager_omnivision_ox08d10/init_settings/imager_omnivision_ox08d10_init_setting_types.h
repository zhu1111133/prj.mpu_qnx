//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef IMAGER_OMNIVISION_OX08D10_INIT_SETTING_TYPES_H_INCLUDED
#define IMAGER_OMNIVISION_OX08D10_INIT_SETTING_TYPES_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

// wrap definition in a preprocessor guard, so projects can customize it if required
#ifdef IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_NO_DELAY_DEFINED
#define IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_DELAY_DEFAULT
    typedef struct
    {
        uint32_t m_address;
        uint32_t m_value;
    } viper_imager_omnivision_ox08d10_CImagerRegisterI2C;
#endif

#ifdef IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_DELAY_DEFAULT_VALUE
#ifdef IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_NO_DELAY_DEFINED
    _Static_assert(
        0,
        "Only use one of the two defines: IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_NO_DELAY_DEFINED or "
        "IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_DELAY_DEFAULT_VALUE");
#endif
    typedef struct
    {
        uint32_t m_address;
        uint32_t m_value;
        uint32_t m_i2cDelay;
    } viper_imager_omnivision_ox08d10_CImagerRegisterI2C;

// In case of error "operator '>=' has no left operand" then
// IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_DELAY_DEFAULT_VALUE was not defined with a value
#if IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_DELAY_DEFAULT_VALUE >= 0
    enum
    {
        IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_DELAY_DEFAULT =
            IMAGER_OMNIVISION_OX08D10_INIT_SETTING_I2C_DELAY_DEFAULT_VALUE
    };
#endif
#endif

#ifdef __cplusplus
}
#endif

#endif
