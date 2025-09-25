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

/// @file         src/lib/utl/uuid.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "uuid.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
Array<std::uint8_t, 16> UUID::getId()
{
    return m_id.getUIDT();
}

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
