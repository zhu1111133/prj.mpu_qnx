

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/funcidle.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef FUNCIDLE_HPP
#define FUNCIDLE_HPP
#include "functionbase.hpp"
#include "typesdefine.hpp"
#include "message.hpp"
#include "messageinfo.hpp"
#include "message_fun.hpp"
#include "componentParameterRef.hpp"
#include "pkgmgr.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2442, 2502, 2524, 4055, 4151, 4212, 4283, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MsgId;
using swupdate::log::Logger;

class FuncIdle : public FunctionBase
{
public:
    using Ptr = std::shared_ptr<FuncIdle>;

    /// Explicit parameterized constructor
    /* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
    /* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
    FuncIdle(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
        : FunctionBase{paraRef, FuncId::kIdle, event}
        , m_pkgMgr{pkgMgr}
    {
        Log_Debug(m_paraRef.log) << "create FuncIdle";
        resetResource();
    };
    /// Copy Semantics
    FuncIdle(const FuncIdle&) = delete;
    /// Move Semantics
    FuncIdle(FuncIdle&& that) noexcept = delete;
    /// Copy Semantics
    FuncIdle& operator=(const FuncIdle& that) = delete;
    /// Move Semantics
    FuncIdle& operator=(FuncIdle&&) = delete;

    /// Virtual destructor
    ~FuncIdle() override = default; /*PRQA S 0204 EOF*/

    FuncId proc(Message& msg) override;

private:
    FuncId diagVerifyCheck(const Message& msg);
    FuncId daGetInfo(const Message& msg);
    FuncId daUpgradeStart(Message& msg) const;
    FuncId diagUpgradeStart(Message& msg) const;
    FuncId daNotifyFinish(Message& msg) const;
    FuncId stmEnterUpdateMode(Message& msg) const;
    FuncId stmExitUpdateMode(Message& msg) const;
    FuncId ucmmReset(const Message& msg) const;
    FuncId diagRequestFile(const Message& msg) const;
    FuncId diagRequestFileResume(const Message& msg) const;
    FuncId diagRequestDownload(const Message& msg) const;
    FuncId clearDtcRes(const Message& msg) const;
    FuncId daNotifyResult(Message& msg) const;
    FuncId diagVehicleStatusCheck(Message& msg) const;

    void resetResource() const;
    void updateFinish() const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "FuncIdle"; }

private:
    Map<MsgId, std::function<FuncId(Message&)>> m_funcMap{
        {MsgId::kError, std::bind(&FuncIdle::Error, this, std::placeholders::_1)},  /// function map kError: FuncIdle::Error
        {MsgId::kDiagVerifyCheck, std::bind(&FuncIdle::diagVerifyCheck, this, std::placeholders::_1)},
        {MsgId::kDaUpgradeStart, std::bind(&FuncIdle::daUpgradeStart, this, std::placeholders::_1)},
        {MsgId::kDiagUpgradeStart, std::bind(&FuncIdle::diagUpgradeStart, this, std::placeholders::_1)},
        {MsgId::kStmEnterUpdateMode, std::bind(&FuncIdle::stmEnterUpdateMode, this, std::placeholders::_1)},
        {MsgId::kStmExitUpdateMode, std::bind(&FuncIdle::stmExitUpdateMode, this, std::placeholders::_1)},
        {MsgId::kDaNotifyFininsh, std::bind(&FuncIdle::daNotifyFinish, this, std::placeholders::_1)},
        {MsgId::kFuncClearDTC, std::bind(&FuncIdle::clearDtcRes, this, std::placeholders::_1)},
        {MsgId::kDaGetInfo, std::bind(&FuncIdle::daGetInfo, this, std::placeholders::_1)},
        {MsgId::kUcmmReset, std::bind(&FuncIdle::ucmmReset, this, std::placeholders::_1)},
        {MsgId::kDiagRequestFile, std::bind(&FuncIdle::diagRequestFile, this, std::placeholders::_1)},
        {MsgId::kDiagRequestFileResume, std::bind(&FuncIdle::diagRequestFileResume, this, std::placeholders::_1)},
        {MsgId::kDiagRequestDownload, std::bind(&FuncIdle::diagRequestDownload, this, std::placeholders::_1)},
        {MsgId::kDaNotifyResult, std::bind(&FuncIdle::daNotifyResult, this, std::placeholders::_1)},
        {MsgId::kDiagVehicleStatusCheck, std::bind(&FuncIdle::diagVehicleStatusCheck, this, std::placeholders::_1)},
    };

    PkgMgr::Ptr m_pkgMgr;  /// package manager object
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCIDLE_HPP
