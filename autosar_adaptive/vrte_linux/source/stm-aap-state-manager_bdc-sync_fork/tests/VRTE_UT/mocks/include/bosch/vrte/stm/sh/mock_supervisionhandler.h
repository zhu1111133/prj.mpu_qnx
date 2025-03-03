//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/include/bosch/vrte/stm/sh/mock_supervisionhandler.h
/// @brief     Mock for CISupervisionHandler
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SH_MOCK_SUPERVISIONHANDLER_H_INCLUDED
#define BOSCH_VRTE_STM_SH_MOCK_SUPERVISIONHANDLER_H_INCLUDED

#include "bosch/vrte/stm/sh/isupervisionhandler.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

class CMockSupervisionHandler : public sh::CISupervisionHandler
{
public:
    MOCK_METHOD0(reportAliveSupervisionHeartbeat, void());
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
};

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SH_MOCK_SUPERVISIONHANDLER_H_INCLUDED
