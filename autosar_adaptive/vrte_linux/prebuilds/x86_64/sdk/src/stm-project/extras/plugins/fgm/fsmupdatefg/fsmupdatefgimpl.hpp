//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/fgm/fsmupdatefg/fsmupdatefgimpl.hpp
/// @brief     State Management subcomponent FunctionGroupManager
///            This class represents the implementation of the UpdateFG
///            FunctionGroup state machine.
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM PiNTeam Team
//
//=============================================================================

#ifndef FSMUPDATEFGIMPL_HPP_INCLUDED
#define FSMUPDATEFGIMPL_HPP_INCLUDED

#include "fsmupdatefg.h"

#include "bosch/vrte/stm/utilitymacros.hpp"

#include <memory>  //std::unique_ptr
#include <string>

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

class CFsmUpdateFgImpl : public fsmupdatefg::FsmBehaviour
{
public:
    CFsmUpdateFgImpl(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg);

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFsmUpdateFgImpl);

    // CIPluginFsmBase implementation
    const char* getCurrentState() const;
    void        acceptEvent(const uint64_t f_event, const std::string& f_data);

protected:
    eh::CIEventHandler&               m_eh;
    CIFunctionGroup&                  m_fg;
    std::unique_ptr<fsmupdatefg::Fsm> m_fsm{nullptr};

    // fsmplatformfg::FsmBehaviour implementation
    void entryErrorState(void* pArg) override;
    void entryOff(void* pArg) override;
    void entryOn(void* pArg) override;
    void entryVerify(void* pArg) override;
    void exitErrorState(void* pArg) override;
    void exitOff(void* pArg) override;
    void exitOn(void* pArg) override;
    void exitVerify(void* pArg) override;
    void requestSetStateOff(void* pArg) override;
    void requestSetStateOn(void* pArg) override;
    void requestSetStateVerify(void* pArg) override;
};

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // FSMUPDATEFGIMPL_HPP_INCLUDED
