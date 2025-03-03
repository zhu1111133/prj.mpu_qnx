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

#ifndef MOCK_CTHREAD_H_INCLUDED
#define MOCK_CTHREAD_H_INCLUDED

#include <bosch/vrte/exm/Thread.hpp>

#include <memory>
#include <string>

extern bool startThreadReturn;

namespace bosch
{
namespace vrte
{
namespace stm
{

class MockCThread
{
public:
    MockCThread(const std::string& f_ref, const std::string& f_name, bool f_doLogging = true)
        : m_thread(f_ref, f_name, f_doLogging)
    {
    }

    ~MockCThread()
    {
        m_thread.join();
    }

    template <typename Function, typename... Args> bool start(Function&& f_fnc, Args&&... f_args);

    bool isRunning() const
    {
        return m_thread.isRunning();
    }

    void join();

protected:
    CThread m_thread;
};

template <typename Function, typename... Args> inline bool MockCThread::start(Function&& f_fnc, Args&&... f_args)
{
    if (!startThreadReturn)
    {
        return false;
    }

    return m_thread.start(std::forward<Function&&>(f_fnc), std::forward<Args&&>(f_args)...);
}

inline void MockCThread::join()
{
    m_thread.join();
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // #ifndef MOCK_CTHREAD_H_INCLUDED
