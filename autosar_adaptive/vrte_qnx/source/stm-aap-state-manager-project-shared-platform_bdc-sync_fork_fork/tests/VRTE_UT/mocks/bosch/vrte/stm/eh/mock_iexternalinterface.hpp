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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/eh/mock_iexternalinterface.hpp
/// @brief     Mock for class "CIExternalInterface"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_IEXTERNALINTERFACE_HPP_INCLUDED
#define MOCK_IEXTERNALINTERFACE_HPP_INCLUDED

#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/mock_base.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class Mock_CIExternalInterface
{
public:
    MOCK_METHOD2(acceptEventFromEh, void(const uint64_t, const bosch::vrte::stm::String&));
};

Mock_CIExternalInterface* g_mockCIExternalInterface = nullptr;
CREATE_MOCK_INSTANCE(Mock_CIExternalInterface, g_mockCIExternalInterface);

class CIExternalInterfaceMockDelegate : public CIExternalInterface
{
public:
    void acceptEventFromEh(const uint64_t f_event, const bosch::vrte::stm::String& f_data = bosch::vrte::stm::String())
    {
        g_mockCIExternalInterface->acceptEventFromEh(f_event, f_data);
    }
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_IEXTERNALINTERFACE_HPP_INCLUDED
