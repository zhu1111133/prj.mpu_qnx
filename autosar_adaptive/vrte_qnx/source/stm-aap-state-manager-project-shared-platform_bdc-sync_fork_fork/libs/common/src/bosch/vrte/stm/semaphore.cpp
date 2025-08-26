//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/src/bosch/vrte/stm/semaphore.cpp
/// @brief     stm semaphore implementation
/// @copyright Robert Bosch GmbH 2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/semaphore.hpp"
#include "ara/core/steady_clock.h"

namespace bosch
{
namespace vrte
{
namespace stm
{

Semaphore::Semaphore(int32_t f_count)
    : m_mutex()
    , m_condition()
    , m_count(f_count)
{
}

void Semaphore::release()
{
    std::unique_lock<std::mutex> lock{m_mutex};
    // coverity[autosar_cpp14_a4_7_1_violation] atomic incrementation cannot be checked against overrun
    ++m_count;
    m_condition.notify_one();
}

void Semaphore::acquire()
{
    std::unique_lock<std::mutex> lock{m_mutex};

    while (0 == m_count)
    {
        m_condition.wait(lock);
    }
    --m_count;
}

bool Semaphore::acquire(const std::chrono::milliseconds& f_timeout)
{
    std::unique_lock<std::mutex> lock{m_mutex};

    if (m_count > 0 || m_condition.wait_for(lock, f_timeout, [this] { return m_count > 0; }))
    {
        --m_count;
        return true;
    }
    else
    {
        return false;
    }
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
