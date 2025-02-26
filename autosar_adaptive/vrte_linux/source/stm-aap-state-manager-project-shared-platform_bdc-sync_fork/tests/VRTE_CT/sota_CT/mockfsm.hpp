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
/// @file      tests/VRTE_CT/sota_CT/mockfsm.hpp
/// @brief     A mock for state machine plugin of a function group.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCKFSM_HPP_INCLUDED
#define MOCKFSM_HPP_INCLUDED

#include "bosch/vrte/stm/fgm/ifunctiongroupplugin.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace eh
{
class CIEventHandler;
}  // namespace eh

namespace fgm
{

class CIFunctionGroup;

class CStateMachineMock : public pluginmanager::CPlugin, public CIFunctionGroupPlugin
{
public:
    CStateMachineMock();

    // See documentation in CIFunctionGroupPlugin
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;
    void create(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg) override;
    void destroy() override;

private:
    CIFunctionGroup* m_fg = nullptr;
};

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCKFSM_HPP_INCLUDED
