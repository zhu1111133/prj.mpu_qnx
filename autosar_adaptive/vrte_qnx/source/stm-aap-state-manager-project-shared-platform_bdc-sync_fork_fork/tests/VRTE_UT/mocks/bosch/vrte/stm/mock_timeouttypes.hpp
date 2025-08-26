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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/mock_timeouttypes.hpp
/// @brief     Mock for classes "CtimeoutCallback" and "CTimeoutHandle"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_TIMEOUTTYPES_HPP_INCLUDED
#define MOCK_TIMEOUTTYPES_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/timeouttypes.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

class Mock_CTimeoutCallback
{
public:
    MOCK_CONST_METHOD0(getName, const String&());
    MOCK_CONST_METHOD0(getCallBack, std::function<void()>());
    MOCK_CONST_METHOD0(doLogging, bool());
};

Mock_CTimeoutCallback* g_mock_CtimeoutCallback = nullptr;

CREATE_MOCK_INSTANCE(Mock_CTimeoutCallback, g_mock_CtimeoutCallback);

CTimeoutCallback::CTimeoutCallback(const String&, const std::function<void()>&, bool) {}

const String& CTimeoutCallback::getName() const
{
    return g_mock_CtimeoutCallback->getName();
}

std::function<void()> CTimeoutCallback::getCallBack() const
{
    return g_mock_CtimeoutCallback->getCallBack();
}

bool CTimeoutCallback::doLogging() const
{
    return g_mock_CtimeoutCallback->doLogging();
}

class Mock_CTimeoutHandle
{
public:
    MOCK_CONST_METHOD1(cmp, int(const CTimeoutHandle&));
    MOCK_CONST_METHOD0(getAbsTimePoint, ara::core::SteadyClock::time_point());
};

Mock_CTimeoutHandle* g_mock_CtimeoutHandle = nullptr;

CREATE_MOCK_INSTANCE(Mock_CTimeoutHandle, g_mock_CtimeoutHandle);

CTimeoutHandle::CTimeoutHandle(const std::chrono::milliseconds) {}

CTimeoutHandle::CTimeoutHandle() {}

int CTimeoutHandle::cmp(const CTimeoutHandle& f_handle) const
{
    return g_mock_CtimeoutHandle->cmp(f_handle);
}

ara::core::SteadyClock::time_point CTimeoutHandle::getAbsTimePoint() const
{
    return g_mock_CtimeoutHandle->getAbsTimePoint();
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // #ifdef MOCK_TIMEOUTTYPES_HPP_INCLUDED
