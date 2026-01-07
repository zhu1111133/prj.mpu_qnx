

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

/// @file         src/lib/arc/archivefactoryimpl.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "archivefactoryimpl.hpp"
#include "tar.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace arc
{
bool ArchiveFactoryImpl::isSupported(const String& type) noexcept
{
    try {
        return (type == "tar");
    }
    catch (...) {
        return false;
    }
}
std::unique_ptr<Archive> ArchiveFactoryImpl::archive(const String& type)
{
    if (type == "tar") {
        return std::make_unique<Tar>();
    }
    else {
        return std::nullptr_t();
    }
}
}  // namespace arc
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
