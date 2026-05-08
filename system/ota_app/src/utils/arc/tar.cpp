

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

/// @file         src/lib/arc/tar.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "tar.hpp"
#include "tarwrapper.hpp"

#include <cassert>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace arc
{
void Tar::openArchive()
{
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Archive::List Tar::listArchive()
{
    auto tmp = TarWrapper::list(m_path);
    const auto len = tmp.size();
    List res(len, Item{{}, 0});
    // coco begin validated: TarWrapper stub provides empty/default returns
    for (std::size_t i = 0; i < len; ++i) {
        /* PRQA S 3534 EOF #RB_DEVIATION_PJ-W3_qacpp_3534 */
        res[i].path = tmp[i].path;
        res[i].size = tmp[i].size;
    }
    // coco end
    return static_cast<List&&>(res);
}
void Tar::closeArchive()
{
}

void Tar::extractArchive(const String& glob)
{
    // coco begin validated: TarWrapper stub provides empty/default returns
    TarWrapper::extractGlob(m_path, m_root, glob);
}
// coco end

Tar::~Tar()
{
    try {
        close();
    }
    // coco begin validated: close() never throws, catch block is unreachable
    catch (...) {
        assert(false);
    }
    // coco end
}
}  // namespace arc
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
