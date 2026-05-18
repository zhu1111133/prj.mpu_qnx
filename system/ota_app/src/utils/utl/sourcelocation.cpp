

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/utl/sourcelocation.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "sourcelocation.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
std::uint32_t SourceLocation::getLine() const
{
    return m_line;
}
const char* SourceLocation::getFilename() const
{
    return m_filename;
}
const char* SourceLocation::getFunction() const
{
    return m_function;
}

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
