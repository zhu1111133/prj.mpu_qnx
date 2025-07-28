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
/// @file      libs/common/src/bosch/vrte/stm/thread_exm.cpp
/// @brief     EXM thread wrapper implementation.
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT ALL
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/thread.hpp"

#include <bosch/vrte/exm/Thread.hpp>

namespace bosch
{
namespace vrte
{
namespace stm
{

/* RULECHECKER_comment(2, 1, check_class_inconsistent_definitions,
"intentionally redefine ThreadData in 2 source file, use seperately by cmake", true_no_defect);*/
struct CThread::ThreadData
{
    UniquePtr<exm::Thread> m_thread;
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
    m_pimpl           = stm_make_shared<ThreadData>();
    m_pimpl->m_thread = stm_make_unique<exm::Thread>(m_ref.c_str(), m_name.c_str(), f_fnc);
    return m_pimpl->m_thread->assertion() == ::exm::StdReturnType::OK;
}

bool CThread::isRunning() const
{
    return (m_pimpl != nullptr) && (m_pimpl->m_thread != nullptr);
}

/* RULECHECKER_comment(2,1, check_member_function_missing_const,
"Member variable is modified", false);*/
void CThread::join()
{
    if (m_pimpl != nullptr)
    {
        if (m_pimpl->m_thread != nullptr)
        {
            if (m_pimpl->m_thread->join() != ::exm::StdReturnType::OK)
            {
                LOG_ERROR() << "Thread " << quote(m_name) << " was not joined by exm::Thread.";
            }
            m_pimpl->m_thread.reset();
        }
    }
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
