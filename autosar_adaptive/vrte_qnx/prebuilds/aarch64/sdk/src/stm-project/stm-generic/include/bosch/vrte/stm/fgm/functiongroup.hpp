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
/// @file      libs/fgm/include/bosch/vrte/stm/fgm/functiongroup.hpp
/// @brief     State Management subcomponent FunctionGroupManager
///            provides:
///              + information of a specific Function Group
///              + APIs to FGM to invoke remote call SetStat/GetState and handle
///                asynchronous result from ExM
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_FGM_FUNCTIONGROUP_HPP_INCLUDED
#define BOSCH_VRTE_STM_FGM_FUNCTIONGROUP_HPP_INCLUDED

#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/fgm/ifunctiongroup.hpp"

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

class CIFunctionGroupManager;

/// @brief This class acts as a proxy to the FSM plugin of a function group.
class CFunctionGroup : public CIFunctionGroup
{
public:
    /// @brief Constructor
    ///
    /// @param [in] f_name             Function group name
    /// @param [in] f_eh               Reference to EventHandler
    /// @param [in] f_fgm              Reference to FunctionGroupManager
    CFunctionGroup(const String& f_name, eh::CIEventHandler& f_eh, CIFunctionGroupManager& f_fgm);

    /// @brief Destructor
    virtual ~CFunctionGroup();

    /// @brief See documentation in CIFunctionGroup
    void acceptEvent(const uint64_t f_event, const String& f_data) override;

    /// @brief See documentation in CIFunctionGroup
    const String& getName() const override;

protected:
    virtual void handleEvent(const uint64_t f_event, const String& f_data);

    String                  m_name;
    CEventLoop              m_events;
    eh::CIEventHandler&     m_eh;
    CIFunctionGroupManager& m_fgm;
};  // class CFunctionGroup

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_FGM_FUNCTIONGROUP_HPP_INCLUDED
