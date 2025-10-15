#ifndef VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_HPP_INCLUDED
#define VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"

namespace viper_imager_omnivision_ox08d10
{

// configured by CMake
static constexpr const char* const VIPER_IMAGER_OMNIVISION_OX08D10_VERSION =
    "0.9.2";

static constexpr vfc::uint8_t VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MAJOR =
    0U;

static constexpr vfc::uint8_t VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_MINOR =
    9U;

static constexpr vfc::uint8_t VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_PATCH =
    2U;

const char* getVersion();

} // namespace viper_imager_omnivision_ox08d10

#endif // VIPER_IMAGER_OMNIVISION_OX08D10_VERSION_HPP_INCLUDED
