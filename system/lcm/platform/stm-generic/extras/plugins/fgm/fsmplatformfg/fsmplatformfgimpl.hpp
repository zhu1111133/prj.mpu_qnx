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
/// @file      extras/plugins/fgm/fsmplatformfg/fsmplatformfgimpl.hpp
/// @brief     State Management subcomponent FunctionGroupManager
///            FunctionGroup state machine.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FSMPLATFORMFGIMPL_HPP_INCLUDED
#define FSMPLATFORMFGIMPL_HPP_INCLUDED

#include "fsmplatformfg.h"

#include "utilitymacros.hpp"
#include "EventHelper.hpp"
#include <memory>  //std::unique_ptr
#include <string>


namespace stm
{

namespace fgm
{

class CIFunctionGroup;

class CFsmPlatformFgImpl : public fsmplatformfg::FsmBehaviour
{
public:
    CFsmPlatformFgImpl(msg_loop::EventHelper &event_helper, CIFunctionGroup& f_fg);
    ~CFsmPlatformFgImpl() noexcept = default;   /*PRQA S 2135*/

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFsmPlatformFgImpl);

    // CIPluginFsmBase implementation
    const char* getCurrentState() const;
    void        acceptEvent(const uint64_t f_event, const std::string& f_data) const;

    static const std::map<std::string, fsmplatformfg::FsmEvent>& getRequestEventMap() {
        return m_state2requestEvent;
    }

    static const std::map<std::string, std::array<fsmplatformfg::FsmEvent, 2>>& getResultEventMap() {
        return m_state2resultEvent;
    }
protected:
    msg_loop::EventHelper &_event_helper;
    CIFunctionGroup&                    m_fg;
    std::unique_ptr<fsmplatformfg::Fsm> m_fsm{nullptr};
    
    void requestSetStateVerify(void* pArg) override;
    void requestSetStateOff(void* pArg) override;
    void requestSetStateOn(void* pArg) override;

private:
    static const std::map<std::string, fsmplatformfg::FsmEvent> m_state2requestEvent;
    static const std::map<std::string, std::array<fsmplatformfg::FsmEvent, 2>> m_state2resultEvent;
};

}  // namespace fgm
}  // namespace stm


#endif  // FSMPLATFORMFGIMPL_HPP_INCLUDED
