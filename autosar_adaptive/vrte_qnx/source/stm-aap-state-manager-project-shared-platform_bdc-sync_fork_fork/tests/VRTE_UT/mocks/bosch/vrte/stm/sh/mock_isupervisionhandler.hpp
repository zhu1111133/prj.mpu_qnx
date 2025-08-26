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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/sh/mock_isupervisionhandler.hpp
/// @brief     Mock for CISupervisionHandler
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_ISUPERVISIONHANDLER_HPP_INCLUDED
#define MOCK_ISUPERVISIONHANDLER_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/sh/isupervisionhandler.hpp"
#include "bosch/vrte/stm/types.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sh
{

class Mock_CISupervisionHandler
{
public:
    MOCK_METHOD0(reportAliveSupervisionHeartbeat, void());
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const bosch::vrte::stm::String& f_data));
};

Mock_CISupervisionHandler* g_mockCISupervisionHandler = nullptr;
CREATE_MOCK_INSTANCE(Mock_CISupervisionHandler, g_mockCISupervisionHandler);
class CISupervisionHandlerMockDelegatee : public sh::CISupervisionHandler
{
public:
    void reportAliveSupervisionHeartbeat()
    {
        g_mockCISupervisionHandler->reportAliveSupervisionHeartbeat();
    }

    void acceptEvent(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
    {
        g_mockCISupervisionHandler->acceptEvent(f_event, f_data);
    }
};

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_ISUPERVISIONHANDLER_HPP_INCLUDED
