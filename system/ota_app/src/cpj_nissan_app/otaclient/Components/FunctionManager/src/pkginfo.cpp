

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/pkginfo.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "pkginfo.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
PkgInfo::PkgInfo(ComponentParameterRef& paraRef, const String& packageFullPath)
    : m_paraRef{paraRef}
    , m_packageFullPath{packageFullPath}
{
}
}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
