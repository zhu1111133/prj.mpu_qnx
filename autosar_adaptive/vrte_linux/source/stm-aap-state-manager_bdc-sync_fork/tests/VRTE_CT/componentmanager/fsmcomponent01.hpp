//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/componentmanager/fsmcomponent01.hpp
/// @brief     Dummy component01 plugin for testing
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FSMCOMPONENT01_HPP_INCLUDED
#define FSMCOMPONENT01_HPP_INCLUDED

#include "bosch/vrte/stm/cm/componentpluginbase.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

class CFsmComponent01 : public cm::CComponentPluginBase
{

public:
    CFsmComponent01();

    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;
};

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // FSMCOMPONENT01_HPP_INCLUDED
