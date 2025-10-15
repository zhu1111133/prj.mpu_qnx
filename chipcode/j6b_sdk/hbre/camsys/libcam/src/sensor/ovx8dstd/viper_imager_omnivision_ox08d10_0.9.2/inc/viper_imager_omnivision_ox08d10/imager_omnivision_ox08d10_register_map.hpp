//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef IMAGER_OMNIVISION_OX08D10_REGISTER_MAP_HPP_INCLUDED
#define IMAGER_OMNIVISION_OX08D10_REGISTER_MAP_HPP_INCLUDED

#include "viper_imager_omnivision_ox08d10/imager_omnivision_ox08d10_embedded_data_map.hpp"

#include "vfc/container/vfc_carray.hpp"
#include "vfc/core/vfc_types.hpp"

namespace viper_imager_omnivision_ox08d10
{
namespace imager
{

enum class ERegisterAddress : vfc::uint16_t
{
    GRP_HOLD_CTRL_8 = 0x3208U,
    EGC_HCG_CTRL_01 = 0x3501U,
    EGC_HCG_CTRL_02 = 0x3502U,
    EGC_VS_CTRL_01  = 0x35C1U,
    EGC_VS_CTRL_02  = 0x35C2U,
    MIPI_CTRL13     = 0x4813U,
    EXT_SPARE_REG7  = 0x3607U,
    EXT_SPARE_REG8  = 0x3608U,
    EXT_SPARE_REG9  = 0x3609U,
    EXT_SPARE_REG12 = 0x360CU,
    EXT_SPARE_REG13 = 0x360DU,
};

} // namespace imager
} // namespace viper_imager_omnivision_ox08d10

#endif // IMAGER_OMNIVISION_OX08D10_REGISTER_MAP_HPP_INCLUDED
