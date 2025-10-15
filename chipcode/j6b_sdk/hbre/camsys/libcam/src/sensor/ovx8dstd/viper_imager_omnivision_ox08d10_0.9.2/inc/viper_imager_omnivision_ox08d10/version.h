//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_H_INCLUDED
#define VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

// configured by CMake
static const char* const VIPER_IMAGER_OMNIVISION_OX08D10_VERSION =
"0.9.2";

enum {
    VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MAJOR = 0,
    VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MINOR = 9,
    VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_PATCH = 2,
};

const char* viper_imager_omnivision_ox08d10_getVersion(void);

#ifdef __cplusplus
}
#endif

#endif // VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_H_INCLUDED
