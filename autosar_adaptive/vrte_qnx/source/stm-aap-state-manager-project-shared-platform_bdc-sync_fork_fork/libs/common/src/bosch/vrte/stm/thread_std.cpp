//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/src/bosch/vrte/stm/thread_std.cpp
/// @brief     std::thread wrapper implementation.
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT ALL
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/thread.hpp"

#include <cstring>
#include <thread>

namespace bosch
{
namespace vrte
{
namespace stm
{

struct CThread::ThreadData
{
    std::thread m_thread;
};

CThread::CThread(const String& f_ref, const String& f_name, bool f_doLogging)
    : m_ref(f_ref)
    , m_name(f_name)
    , m_doLogging(f_doLogging)
{
}

CThread::~CThread()
{
    join();
}

bool CThread::start(std::function<void()> f_fnc)
{
    if (m_doLogging)
    {
        LOG_VERBOSE() << "Start thread name " << quote(m_name) << " by exm::Thread";
    }
    if (m_pimpl == nullptr)
    {
        m_pimpl = std::make_shared<ThreadData>();
    }
    m_pimpl->m_thread = std::thread(f_fnc);
    int ret{-1};
    ret = pthread_setname_np(m_pimpl->m_thread.native_handle(), m_name.c_str());
    if (0 != ret)
    {
        LOG_WARN() << "Unable to set thread name: " << std::strerror(ret);
    }
    return true;
}

bool CThread::isRunning() const
{
    return (m_pimpl != nullptr) && (m_pimpl->m_thread.joinable());
}

void CThread::join()
{
    if (m_pimpl != nullptr)
    {
        if (m_pimpl->m_thread.joinable())
        {
            m_pimpl->m_thread.join();
        }
    }
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
