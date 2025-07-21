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

/// @file      Defs.hpp
/// @brief     Header file for the typedefs
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef LDR_DEFS_HPP_INCLUDED
#define LDR_DEFS_HPP_INCLUDED

namespace exm
{
namespace ldr
{
using id_t = int32_t;                  ///< @brief type to hold exe and instance id
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
static constexpr id_t INVALID_ID = -1; ///< @brief if id_t type is not valid or < 0 INVALID_ID should be returned
} /* namespace ldr */
} /* namespace exm */
#endif /*! End of DEFS_HPP */
