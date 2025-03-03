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

class CFsmPlatformFgImpl : public fsmplatformfg::FsmBehaviour
{
public:
    CFsmPlatformFgImpl(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg);
    ~CFsmPlatformFgImpl() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFsmPlatformFgImpl);

    // CIPluginFsmBase implementation
    const char* getCurrentState() const;
    void        acceptEvent(const uint64_t f_event, const std::string& f_data);

protected:
    eh::CIEventHandler&                 m_eh;
    CIFunctionGroup&                    m_fg;
    std::unique_ptr<fsmplatformfg::Fsm> m_fsm{nullptr};

    // fsmplatformfg::FsmBehaviour implementation
    void entryPlatformFunctionGroupVerify(void* pArg) override;
    void entryPlatformFunctionGroupOff(void* pArg) override;
    void entryPlatformFunctionGroupOn(void* pArg) override;
    void entryErrorState(void* pArg) override;
    void exitPlatformFunctionGroupVerify(void* pArg) override;
    void exitPlatformFunctionGroupOff(void* pArg) override;
    void exitPlatformFunctionGroupOn(void* pArg) override;
    void exitErrorState(void* pArg) override;
    void requestSetStateVerify(void* pArg) override;
    void requestSetStateOff(void* pArg) override;
    void requestSetStateOn(void* pArg) override;

private:
    // Registering the PlatformFGFG monitor instance
    void registerToMonitorInstance();

    std::string m_monitorInstanceIdentifier;
    // Currently Diagnostic is part of PlatformFG so PlatformFG no need to register to DiagnosticMonitor Instance.
    // In future, if Diagnostic is not part of PlatformFG then enable this flag true
    // so that PlatformFG will register to DiagnosticMonitor Instance.
    bool m_registerToMonitorInstance = false;
};

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // FSMPLATFORMFGIMPL_HPP_INCLUDED
