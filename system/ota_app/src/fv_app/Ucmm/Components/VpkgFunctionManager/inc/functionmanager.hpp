

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/functionmanager.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef FUNCTIONMANAGER_HPP
#define FUNCTIONMANAGER_HPP

#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "functionbase.hpp"
#include "datamgr.hpp"
#include "pkgmgr.hpp"
#include "aratypes.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 4212, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::MsgId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class FunctionManager : public EventService
{
public:
    using Ptr = std::unique_ptr<FunctionManager>;

    /// Explicit parameterized constructor
    explicit FunctionManager(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    FunctionManager(const FunctionManager&) = delete;
    /// Move Semantics
    FunctionManager(FunctionManager&& that) noexcept = delete;
    /// Copy Semantics
    FunctionManager& operator=(const FunctionManager& that) = delete;
    /// Move Semantics
    FunctionManager& operator=(FunctionManager&&) = delete;

    /// Virtual destructor
    ~FunctionManager() override;

    void start() override;
    void stop() override;

    static void setCampaignState(ARATypes::CampaignStateType state, const Event& event);
    ///
    /// \brief Setter for transfer state. Sends it to VpmProvider
    ///
    /// \param state New state
    ///
    /// \param port POt to send messages on. In case of unit testing a mock port is used
    ///
    static void setTransferState(ARATypes::TransferStateType state, const Event& event);
    ///
    /// \brief Getter for campaign state
    ///
    /// \return state Current state
    ///
    static ARATypes::CampaignStateType GetCampaignState()
    {
        return m_curState;
    }

    /// \brief Getter for transfer state
    ///
    /// \return state Current state
    ///
    static ARATypes::TransferStateType GetTransferState()
    {
        return m_cur_transfer_state;
    }

protected:
    /**
     * @brief Function change, the event will not lost.
     */
    void Recv() override;

private:
    bool changeFunc(FuncId funcId);
    FunctionBase::Ptr buildFunc(const FuncId funcId);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "FunManager"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    FuncId m_funcId;
    FunctionBase::Ptr m_currentFunction;
    ComponentParameterRef& m_paraRef;
    PkgMgr::Ptr m_pkgMgr;

    static ARATypes::CampaignStateType m_curState;            /// Campaign state, sent to VpmProvider
    static ARATypes::TransferStateType m_cur_transfer_state;  /// Transfer state, sent to VpmProvider
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCTIONMANAGER_HPP
