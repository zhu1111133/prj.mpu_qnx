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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/cm/mock_component.hpp
/// @brief     Mock of STM class cm::CIComponent
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_COMPONENT_HPP_INCLUDED
#define MOCK_COMPONENT_HPP_INCLUDED

#include "bosch/vrte/stm/cm/icomponent.hpp"

#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{
namespace testing
{

class CMockComponent : public cm::CIComponent
{
public:
    MOCK_CONST_METHOD0(getName, const bosch::vrte::stm::String&(void));
    MOCK_METHOD5(requestState,
                 void(const bosch::vrte::stm::String&, cm::ERequestMode, uint32_t, std::chrono::milliseconds, bool));
    MOCK_METHOD2(onStateChanged, void(const bosch::vrte::stm::String&, uint64_t));
    MOCK_CONST_METHOD0(getState, const bosch::vrte::stm::String&());
    MOCK_CONST_METHOD0(getPlugin, std::weak_ptr<cm::CIComponentPlugin>());
    MOCK_METHOD1(setPlugin, void(std::weak_ptr<cm::CIComponentPlugin>));
};

}  // namespace testing
}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_COMPONENT_HPP_INCLUDED
