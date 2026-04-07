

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

/// @file         src/lib/utl/threadhelper.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "threadhelper.hpp"
#include <cassert>
#include <sstream>
#include <thread>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
void ThreadHelper::setThreadName(const String& name)
{
    // on linux platform, thread name max length is 16
    assert(name.length() < 16);
    std::ignore = pthread_setname_np(pthread_self(), name.c_str());
}

String ThreadHelper::getThreadName()
{
    Char buff[32] = {0}; /*PRQA S 3137 ++*/
    const auto tid = pthread_self();
    std::ignore = pthread_getname_np(tid, buff, 31); /*PRQA S 3840 ++*/
    String ret{buff};                                /*PRQA S 3840 ++*/
    // coco begin validated: thread always has a name in UT, empty-name fallback path not exercised
    if (!ret.empty()) {
        return ret;
    }
    return std::to_string(static_cast<uint64_t>(tid));
    // coco end
}
UInt64 ThreadHelper::getCurrentThreadId()
{
    return static_cast<UInt64>(pthread_self());
}

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
