//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/src/bosch/vrte/stm/timeout.cpp
/// @brief     Timeout implementation.
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT ALL
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/timeout.hpp"
#include "bosch/vrte/stm/timeoutmain.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

CTimeout::CTimeout(const String& f_name, bool f_doLogging)
    : m_aborted(true)
    , m_doLogging(f_doLogging)
    , m_timeoutHandle()
    , m_name(f_name)
{
}

CTimeout::~CTimeout()
{
    abort();
}

bool CTimeout::start(const std::chrono::milliseconds& f_timeout, const std::function<void()>& f_callback)
{
    bool ret{true};
    auto timeoutmain {CTimeoutMain::getSingleton()};
    if (timeoutmain)
    {
        if (!m_aborted)
        {
            // remove still pending timeout
            abort();
        }
        CTimeoutCallback callback{m_name, f_callback, m_doLogging};
        m_timeoutHandle = timeoutmain->start(f_timeout, callback);
        if (m_doLogging)
        {
            LOG_DEBUG() << "Timeout started (timeout: " << f_timeout.count() << " ms, name: " << quote(m_name) << ").";
        }
        m_aborted = false;
    }
    else
    {
        LOG_ERROR() << "mainthread for callback is not started yet (while starting timeout " << quote(m_name) << ").";
        ret = false;
    }
    return ret;
}

void CTimeout::abort()
{
    if (!m_aborted)
    {
        auto timeoutmain{CTimeoutMain::getSingleton()};
        if (timeoutmain)
        {
            timeoutmain->abort(m_timeoutHandle);
            if (m_doLogging)
            {
                LOG_DEBUG() << "Timeout aborted (name: " << quote(m_name) << ").";
            }
        }
        else
        {
            LOG_ERROR() << "mainthread for callback is not started yet (while aborting timeout " << quote(m_name)
                        << ").";
        }
    }
    else
    {
        if (m_doLogging)
        {
            LOG_DEBUG() << "Timeout not started (name: " << quote(m_name) << ").";
        }
    }
    m_aborted = true;
}

bool CTimeout::isRunning() const
{
    return !m_aborted;
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
