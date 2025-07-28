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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/mock_thread.hpp
/// @brief     Mock for class "CThread"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_THREAD_HPP_INCLUDED
#define MOCK_THREAD_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/thread.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

class Mock_CThread
{
public:
    MOCK_METHOD1(start, bool(std::function<void()>));
    MOCK_CONST_METHOD0(isRunning, bool());
    MOCK_METHOD0(join, void());
};

Mock_CThread* g_mockCThread = nullptr;

CREATE_MOCK_INSTANCE(Mock_CThread, g_mockCThread);

CThread::CThread(const bosch::vrte::stm::String& f_ref, const bosch::vrte::stm::String& f_name, bool f_doLogging)
    : m_ref(f_ref)
    , m_name(f_name)
    , m_doLogging(f_doLogging)
{
}

CThread::~CThread() {}

bool CThread::start(std::function<void()> f_fnc)
{
    auto result = g_mockCThread->start(f_fnc);
    if (result)
    {
        f_fnc();
    }
    return result;
}

bool CThread::isRunning() const
{
    return g_mockCThread->isRunning();
}

void CThread::join()
{
    g_mockCThread->join();
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_THREAD_HPP_INCLUDED
