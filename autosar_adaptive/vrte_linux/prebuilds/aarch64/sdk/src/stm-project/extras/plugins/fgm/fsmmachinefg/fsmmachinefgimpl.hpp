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
/// @file      extras/plugins/fgm/fsmmachinefg/fsmmachinefgimpl.hpp
/// @brief     State Management subcomponent FunctionGroupManager
///            FunctionGroup state machine.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FSMMACHINEFGIMPL_HPP_INCLUDED
#define FSMMACHINEFGIMPL_HPP_INCLUDED

#include "fsmmachinefg.h"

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

class CFsmMachineFgImpl : public fsmmachinefg::FsmBehaviour
{
public:
    CFsmMachineFgImpl(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg);
    ~CFsmMachineFgImpl() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFsmMachineFgImpl);

    // CIPluginFsmBase implementation
    const char* getCurrentState() const;
    void        acceptEvent(const uint64_t f_event, const std::string& f_data);

protected:
    enum class EShutdownTriggerType : uint32_t
    {
        kNone = 0,
        kShutdown,
        kShutdownOS,
        kRestart,
        kRestartOS,
        kShutdownTriggerCount
    };

    eh::CIEventHandler&                m_eh;
    CIFunctionGroup&                   m_fg;
    std::unique_ptr<fsmmachinefg::Fsm> m_fsm{nullptr};
    EShutdownTriggerType               m_shutdownType = EShutdownTriggerType::kNone;

    // fsmmachinefg::FsmBehaviour implementation
    virtual void entryErrorState(void* pArg) override;
    virtual void entryRestart(void* pArg) override;
    virtual void entryRestartOS(void* pArg) override;
    virtual void entryShutdown(void* pArg) override;
    virtual void entryShutdownOS(void* pArg) override;
    virtual void entryStartup(void* pArg) override;
    virtual void exitErrorState(void* pArg) override;
    virtual void exitRestart(void* pArg) override;
    virtual void exitRestartOS(void* pArg) override;
    virtual void exitShutdown(void* pArg) override;
    virtual void exitShutdownOS(void* pArg) override;
    virtual void exitStartup(void* pArg) override;
    virtual void requestShutdown(void* pArg) override;
    virtual void setTriggerRestart(void* pArg) override;
    virtual void setTriggerShutdown(void* pArg) override;

private:
    // Registering the MachineStateFG monitor instance
    void registerToMonitorInstance();

    std::string m_monitorInstanceIdentifier;
};

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // FSMMACHINEFGIMPL_HPP_INCLUDED
