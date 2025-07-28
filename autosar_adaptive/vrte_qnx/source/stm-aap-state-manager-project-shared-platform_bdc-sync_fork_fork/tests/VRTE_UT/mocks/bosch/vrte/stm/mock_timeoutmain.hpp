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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/mock_timeoutmain.hpp
/// @brief     Mock for class "CTimeoutMain"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_TIMEOUTMAIN_HPP_INCLUDED
#define MOCK_TIMEOUTMAIN_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_thread.hpp"
#include "bosch/vrte/stm/timeoutmain.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

class Mock_CTimeoutMain
{
public:
    MOCK_METHOD3(init, void(const String&, const String&, bool));
    MOCK_METHOD0(finish, void());
    MOCK_METHOD0(getSingleton, std::shared_ptr<CTimeoutMain>());
    MOCK_METHOD2(start, CTimeoutHandle(const std::chrono::milliseconds&, const CTimeoutCallback&));
    MOCK_METHOD1(abort, void(const CTimeoutHandle&));
    MOCK_METHOD0(getUniqueKey, uint32_t());
};

Mock_CTimeoutMain* g_mockCTimeoutMain = nullptr;

CREATE_MOCK_INSTANCE(Mock_CTimeoutMain, g_mockCTimeoutMain);

CTimeoutMain::CTimeoutMain(const String& f_ref, const String& f_name, bool f_doLogging)
    : m_thread(f_ref, f_name, f_doLogging)
{
}

void CTimeoutMain::init(const String& f_ref, const String& f_name, bool f_doLogging)
{
    g_mockCTimeoutMain->init(f_ref, f_name, f_doLogging);
}

void CTimeoutMain::finish()
{
    g_mockCTimeoutMain->finish();
}

std::shared_ptr<CTimeoutMain> CTimeoutMain::getSingleton()
{
    return g_mockCTimeoutMain->getSingleton();
}

CTimeoutHandle CTimeoutMain::start(const std::chrono::milliseconds& f_timeout, const CTimeoutCallback& f_callback)
{
    return g_mockCTimeoutMain->start(f_timeout, f_callback);
}

void CTimeoutMain::abort(const CTimeoutHandle& f_timeoutHandle)
{
    return g_mockCTimeoutMain->abort(f_timeoutHandle);
}

uint32_t CTimeoutMain::getUniqueKey()
{
    return g_mockCTimeoutMain->getUniqueKey();
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // #ifdef MOCK_TIMEOUTMAIN_HPP_INCLUDED
