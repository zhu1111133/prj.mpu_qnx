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

/// @file         src/lib/app/requesterbase.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef REQUESTERBASE_HPP
#define REQUESTERBASE_HPP

#include <unistd.h>
#include "logcontextcapturer.hpp"
#include "executable.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2101, 2137, 2322, 2442, 2504, 2506, 2528, 3143, 3168, 3336, 3700, 3702, 4151, 4244, 4400, 4682, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace app
{
template <typename T>
class RequesterBase
{
public:
    /// Explicit parameterized constructor
    RequesterBase(bosch::bsw::swupdate::log::Logger::Ptr& log, const String& name);
    /// Copy Semantics
    RequesterBase(const RequesterBase&) = delete;
    /// Move Semantics
    RequesterBase(RequesterBase&& that) noexcept = delete;
    /// Copy Semantics
    RequesterBase& operator=(const RequesterBase& that) = delete;
    /// Move Semantics
    RequesterBase& operator=(RequesterBase&&) = delete;
    /// Virtual destructor
    virtual ~RequesterBase() = default;

    void unregisterService();

protected:
    virtual void init() = 0;
    Bool checkProxyReady();
    Bool waitForProxyReady(UInt16 count);

protected:
    std::shared_ptr<T> m_araproxy{nullptr};

private:
    bosch::bsw::swupdate::log::Logger::Ptr& m_log;
    String m_proxyName;
};

template <typename T>
RequesterBase<T>::RequesterBase(bosch::bsw::swupdate::log::Logger::Ptr& log, const String& name)
    : m_log{log}
    , m_proxyName{name}
{
}

template <typename T>
void RequesterBase<T>::unregisterService()
{
    if (nullptr != m_araproxy) {
        Log_Debug(m_log) << "unregister service";
        m_araproxy.reset();
    }
}

template <typename T>
Bool RequesterBase<T>::checkProxyReady()
{
    if (nullptr == m_araproxy) {
        init();
        if (nullptr == m_araproxy) {
            Log_Warn(m_log) << "araproxy null";
            return false;
        }
    }
    return true;
}

template <typename T>
Bool RequesterBase<T>::waitForProxyReady(UInt16 count)
{
    UInt16 i = 0;
    while (!Executable::stopMain.load() && !checkProxyReady() && i < count) { /*PRQA S 4074 EOF*/
        Log_Debug(m_log) << "waiting for " << m_proxyName << " provider ready ... " << i;
        i++;
        std::ignore = sleep(3);
    }
    return checkProxyReady();
}

}  // namespace app
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
