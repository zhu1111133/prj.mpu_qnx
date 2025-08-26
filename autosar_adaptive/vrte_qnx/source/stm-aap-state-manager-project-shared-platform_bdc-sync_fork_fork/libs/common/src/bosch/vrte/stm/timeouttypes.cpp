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
/// @file      libs/common/src/bosch/vrte/stm/timeoutypes.cpp
/// @brief     Timeout types implementation for "CtimeoutCallback" and "CTimeoutHandle".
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

CTimeoutCallback::CTimeoutCallback(const String& f_name, const std::function<void()>& f_callback, bool f_doLogging)
    : m_name(f_name)
    , m_callback(f_callback)
    , m_doLogging(f_doLogging)
{
}

const String& CTimeoutCallback::getName() const
{
    return m_name;
}

std::function<void()> CTimeoutCallback::getCallBack() const
{
    return m_callback;
}

bool CTimeoutCallback::doLogging() const
{
    return m_doLogging;
}

CTimeoutHandle::CTimeoutHandle(const std::chrono::milliseconds f_timeout)
    : m_absTimepoint(ara::core::SteadyClock::now() + f_timeout)
    , m_unique_key(0U)
{
    auto timeoutmain{CTimeoutMain::getSingleton()};
    if (timeoutmain)
    {
        m_unique_key = timeoutmain->getUniqueKey();
    }
    else
    {
        LOG_ERROR() << "mainthread for callback is not startted yet (while creating timeout handle).";
    }
}

CTimeoutHandle::CTimeoutHandle()
    : m_absTimepoint()
    , m_unique_key(0U)
{
}

int CTimeoutHandle::cmp(const CTimeoutHandle& f_handle) const
{
    if (m_absTimepoint < f_handle.m_absTimepoint)
    {
        return -1;
    }
    if (m_absTimepoint > f_handle.m_absTimepoint)
    {
        return 1;
    }
    if (m_unique_key < f_handle.m_unique_key)
    {
        return -1;
    }
    if (m_unique_key > f_handle.m_unique_key)
    {
        return 1;
    }
    return 0;
}

ara::core::SteadyClock::time_point CTimeoutHandle::getAbsTimePoint() const
{
    return m_absTimepoint;
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
