//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file   Loader.hpp
/// @brief  Declaration of api getLoaderControl()
//====================================================================================

#ifndef _LDR_LOADER_HPP_
#define _LDR_LOADER_HPP_

#include "ldr/ILoaderControl.hpp"

namespace exm
{
namespace ldr
{

/// @brief get reference to global loader object
/// @return ILoaderControl Reference to global loader object
extern ILoaderControl& getLoaderControl();

} // namespace ldr
} // namespace exm

#endif /* header include protection */
