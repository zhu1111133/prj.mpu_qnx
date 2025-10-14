//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef IMAGER_OMNIVISION_OX08D10_EMBEDDED_DATA_MAP_HPP_INCLUDED
#define IMAGER_OMNIVISION_OX08D10_EMBEDDED_DATA_MAP_HPP_INCLUDED

#include "viper_imager_omnivision_ox08d10/embedded_data_maps/imager_omnivision_ox08d10_r1d_embedded_data_map_v04.hpp"

namespace viper_imager_omnivision_ox08d10
{
namespace imager
{

// TODO refactor this hardcoding to support older versions too
constexpr vfc::int32_t  EMBEDDED_DATA_MAP_VERSION   = 4;
constexpr vfc::uint32_t EMBEDDED_DATA_CUSTOM_PREFIX = 0xAECAECU;
using r1d::embedded_data_map_v04::CEmbeddedDataMapProperties;
using r1d::embedded_data_map_v04::EFooterMapIndex;
using r1d::embedded_data_map_v04::EHeaderMapIndex;

} // namespace imager
} // namespace viper_imager_omnivision_ox08d10

#endif // IMAGER_OMNIVISION_OX08D10_EMBEDDED_DATA_MAP_HPP_INCLUDED
