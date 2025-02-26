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
/// @file      extras/plugins/fgm/fsmdefaultfg/fsmdefaultfgimpl.hpp
/// @brief     State Management subcomponent FunctionGroupManager
///            FunctionGroup state machine.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FSMDEFAULTFGIMPL_HPP_INCLUDED
#define FSMDEFAULTFGIMPL_HPP_INCLUDED

#include "fsmdefaultfg.h"

#include "bosch/vrte/stm/utilitymacros.hpp"

#include <cstdint>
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

class CFsmDefaultFgImpl : public fsmdefaultfg::FsmBehaviour
{
public:
    CFsmDefaultFgImpl(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg);
    ~CFsmDefaultFgImpl() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFsmDefaultFgImpl);

    // CIPluginFsmBase implementation
    const char* getCurrentState() const;
    void        acceptEvent(const uint64_t f_event, const std::string& f_data);

protected:
    eh::CIEventHandler&                m_eh;
    CIFunctionGroup&                   m_fg;
    std::unique_ptr<fsmdefaultfg::Fsm> m_fsm{nullptr};

    // fsmdefaultfg::FsmBehaviour implementation
    void entryDefaultFunctionGroupCalibrate(void* pArg) override;
    void entryDefaultFunctionGroupVerify(void* pArg) override;
    void entryDefaultFunctionGroupOff(void* pArg) override;
    void entryDefaultFunctionGroupOn(void* pArg) override;
    void entryErrorState(void* pArg) override;
    void exitDefaultFunctionGroupCalibrate(void* pArg) override;
    void exitDefaultFunctionGroupVerify(void* pArg) override;
    void exitDefaultFunctionGroupOff(void* pArg) override;
    void exitDefaultFunctionGroupOn(void* pArg) override;
    void exitErrorState(void* pArg) override;
    void requestSetStateCalibrate(void* pArg) override;
    void requestSetStateVerify(void* pArg) override;
    void requestSetStateOff(void* pArg) override;
    void requestSetStateOn(void* pArg) override;

private:
    // Registering the DefaultFG monitor instance
    void registerToMonitorInstance();

    std::string m_monitorInstanceIdentifier;
};

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // FSMDEFAULTFGIMPL_HPP_INCLUDED
