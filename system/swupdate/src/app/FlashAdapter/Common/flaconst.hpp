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

/// @file         src/lib/app/flaconst.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef FLACONST_HPP
#define FLACONST_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ota_const
{
constexpr UInt64 BACKUP_EXTRA_SPACE = 2 * 1024 * 1024;  // bytes, 2M for fla backup extra space. backup partition total space 98M, only stores fla binary and ucm backup package.
}
}  // namespace bsw
}  // namespace bosch
#endif
