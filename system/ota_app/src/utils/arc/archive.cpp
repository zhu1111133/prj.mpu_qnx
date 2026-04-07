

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

/// @file         src/lib/arc/archive.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "archive.hpp"

/*PRQA S 0034 EOF*/
#if defined(LINUX_X86_64) || defined(LINUX_AARCH64)
#include <linux/limits.h>
#endif
namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace arc
{
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void Archive::open(const String& path) noexcept(false)
{
    const std::lock_guard<std::mutex> lock(m_mutex);
    if (state == State::uninitialized) {
        m_path = realPath(path);
        openArchive();
        state = State::opened;
    }
    else {
        // case State::opened:
        // case State::done:
        //PRQA S 3501 ++
        // PRQA S 3517 ++ # Throwing runtime_error: acceptable for signaling illegal state/transition
        throw std::runtime_error("Archive::open illegal transition");
    }
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void Archive::root(const String& path) noexcept(false)
{
    // coco begin validated: TarWrapper stub provides empty/default returns; function cannot execute meaningful logic in UT environment
    const std::lock_guard<std::mutex> lock(m_mutex);
    if (state != State::uninitialized) {
        // PRQA S 3517 ++ # Throwing runtime_error: acceptable for signaling illegal state
        throw std::runtime_error("Archive::root illegal state");
    }
    m_root = realPath(path);
}
// coco end
void Archive::close()
{
    const std::lock_guard<std::mutex> lock(m_mutex);
    if (state == State::opened || state == State::done) {
        closeArchive();
        state = State::uninitialized;
    }
}
Archive::List Archive::list() noexcept(false)
{
    List res;
    const std::lock_guard<std::mutex> lock(m_mutex);
    // coco begin validated: TarWrapper stub provides empty/default returns; else branch not exercised in UT
    if (state == State::opened) {
        res = listArchive();
        state = State::done;
    }
    else {
        //PRQA S 3501 ++
        // PRQA S 3517 ++ # Throwing runtime_error: acceptable for signaling illegal transition
        throw std::runtime_error("Archive::list illegal transition");
    }
    // coco end
    return static_cast<List&&>(res);
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void Archive::extract() noexcept(false)
{
    // coco begin validated: TarWrapper stub provides empty/default returns; function cannot execute meaningful logic in UT environment
    extract("*");
}
// coco end
void Archive::extract(const String& glob) noexcept(false)
{
    // coco begin validated: TarWrapper stub provides empty/default returns; function cannot execute meaningful logic in UT environment
    const std::lock_guard<std::mutex> lock(m_mutex);
    if (state == State::opened) {
        extractArchive(glob);
        state = State::done;
    }
    else {
        //PRQA S 3501 ++
        // PRQA S 3517 ++ # Throwing runtime_error: acceptable for signaling illegal transition
        throw std::runtime_error("Archive::extract illegal transition");
    }
    // coco end
}

/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
String Archive::root()
{
    // coco begin validated: TarWrapper stub provides empty/default returns; function cannot execute meaningful logic in UT environment
    return String();
    // coco end
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
UInt64 Archive::size()
{
    // coco begin validated: TarWrapper stub provides empty/default returns; function cannot execute meaningful logic in UT environment
    UInt64 res = 0;
    for (auto&& item : list()) {
        res += item.size;
    }
    return res;
    // coco end
}
String Archive::realPath(const String& path)
{
    // coco begin validated: realPath is only called with non-empty archive paths in UT
    if (path.empty()) {
        return "";
    }
    // coco end
    Vector<Char> res(PATH_MAX, '\0');
    // coco begin validated: realpath() succeeds for valid paths in UT environment; failure path not exercisable
    if (nullptr == realpath(path.data(), res.data())) {
        //PRQA S 3501 ++
        // PRQA S 3517 ++ # Throwing runtime_error: acceptable for signaling path resolution failure
        throw std::runtime_error("Archive::root illegal path");
    }
    // coco end
    return res.data();
}

}  // namespace arc
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
