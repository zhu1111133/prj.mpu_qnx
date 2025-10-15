//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "viper_imager_omnivision_ox08d10/version.h"
#include "viper_imager_omnivision_ox08d10/version.hpp"

namespace viper_imager_omnivision_ox08d10
{

const char* getVersion()
{
    return VIPER_IMAGER_OMNIVISION_OX08D10_VERSION;
}

} // namespace viper_imager_omnivision_ox08d10

// C wrapper

const char* viper_imager_omnivision_ox08d10_getVersion(void)
{
    return VIPER_IMAGER_OMNIVISION_OX08D10_VERSION;
}
