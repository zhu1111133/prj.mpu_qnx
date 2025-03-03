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
//=============================================================================

#ifndef MOCK_CTIMEOUTTHREAD_H_INCLUDED
#define MOCK_CTIMEOUTTHREAD_H_INCLUDED

#include "bosch/vrte/stm/timeoutthread.hpp"

#include <memory>
#include <string>

extern bool startTimeoutThreadReturn;

namespace bosch
{
namespace vrte
{
namespace stm
{

class MockCTimeOutThread
{
public:
    MockCTimeOutThread(const std::string& f_ref, const std::string& f_name, bool f_doLogging = true)
        : m_thread(f_ref, f_name, f_doLogging)
    {
    }

    ~MockCTimeOutThread()
    {
        m_thread.abort();
    }

    bool start(std::chrono::milliseconds f_timeout, std::function<void()> f_callback)
    {
        if (!startTimeoutThreadReturn)
        {
            return false;
        }

        return m_thread.start(f_timeout, f_callback);
    }

    bool isRunning() const
    {
        return m_thread.isRunning();
    }

    void abort()
    {
        m_thread.abort();
    }

protected:
    CTimeoutThread m_thread;
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // #ifndef MOCK_CTIMEOUTTHREAD_H_INCLUDED
