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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/mock_timeout.hpp
/// @brief     Mock for class "CTimeout"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_TIMEOUT_HPP_INCLUDED
#define MOCK_TIMEOUT_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/timeout.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

class Mock_CTimeout
{
public:
    MOCK_METHOD2(start, bool(const std::chrono::milliseconds&, const std::function<void()>&));
    MOCK_METHOD0(abort, void());
    MOCK_CONST_METHOD0(isRunning, bool());

    std::function<void()> m_callback;
    void                  expire()
    {
        if (m_callback)
        {
            m_callback();
        }
    }
};

Mock_CTimeout* g_mockCTimeout = nullptr;

CREATE_MOCK_INSTANCE(Mock_CTimeout, g_mockCTimeout);

CTimeout::CTimeout(const String&, bool) {}

CTimeout::~CTimeout() {}

bool CTimeout::start(const std::chrono::milliseconds& f_timeout, const std::function<void()>& f_callback)
{
    auto result = g_mockCTimeout->start(f_timeout, f_callback);
    if (result)
    {
        g_mockCTimeout->m_callback = f_callback;
    }
    else
    {
        g_mockCTimeout->m_callback = nullptr;
    }
    return result;
}

void CTimeout::abort()
{
    g_mockCTimeout->abort();
}

bool CTimeout::isRunning() const
{
    return g_mockCTimeout->isRunning();
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // #ifdef MOCK_TIMEOUT_HPP_INCLUDED
