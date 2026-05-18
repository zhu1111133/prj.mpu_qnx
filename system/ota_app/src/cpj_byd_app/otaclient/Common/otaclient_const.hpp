/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/app/otaclient_const.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef OTACLIENT_CONST_HPP
#define OTACLIENT_CONST_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
constexpr UInt16 DID_INVALID_DID = 0x0000;

// ReadDataByIdentifier


// File paths
constexpr Char SW_VERSION_FILE_PATH[] = "/opt/version";

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
