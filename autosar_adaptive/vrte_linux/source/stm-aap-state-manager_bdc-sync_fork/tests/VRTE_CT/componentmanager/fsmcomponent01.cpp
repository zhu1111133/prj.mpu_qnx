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
/// @file      tests/VRTE_CT/componentmanager/fsmcomponent01.cpp
/// @brief     Dummy component01 plugin for testing (implementation)
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT PLG
#include "bosch/vrte/stm/logging.hpp"

#include "fsmcomponent01.hpp"

#include <iostream>

STM_PLUGIN(bosch::vrte::stm::testing::CFsmComponent01)

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

CFsmComponent01::CFsmComponent01()
    : CComponentPluginBase("Component01", 3, pluginmanager::EPluginType::stateMachine, pluginmanager::EServerPlugin::cm)
{
}

void CFsmComponent01::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    (void)f_data;
    if (f_event == 42)
    {
        requestState(
            "kOn", cm::ERequestMode::kVoluntary, 0, std::chrono::seconds(1),
            [](const std::string& f_state, EStdReturnType f_return) {
                (void)f_state;
                (void)f_return;
            },
            false);
    }
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
