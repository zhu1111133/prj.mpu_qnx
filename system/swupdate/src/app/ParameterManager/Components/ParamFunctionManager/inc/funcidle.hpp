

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

/// @file         src/app/Ucm/Components/FunctionManager/inc/funcidle.hpp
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
#include "componentParameterRef.hpp"
#include "pkgmgr.hpp"

namespace bosch
{
namespace bsw
{
namespace param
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
        : FunctionBase(paraRef, FuncId::kIdle, event)
        , m_pkgMgr{pkgMgr}
    {
        Log_Debug(m_paraRef.log) << "create FuncIdle";
    }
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

    FuncId startupCheck(const Message& msg) const;
    FuncId installPkgReq(Message& msg) const;
    FuncId checkFinish(Message& msg) const;
    FuncId rollback(const Message& msg) const;
    FuncId finish(const Message& msg) const;

    FuncId rollbackRes(Message& msg) const;
    FuncId finishRes(Message& msg) const;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "FuncIdle"; }

private:
    Map<MsgId, std::function<FuncId(Message&)>> m_funcMap = {
        {MsgId::kError, std::bind(&FuncIdle::Error, this, std::placeholders::_1)},  /// function map kError: FuncIdle::Error
        {MsgId::kParameterFuncStartupCheck, std::bind(&FuncIdle::startupCheck, this, std::placeholders::_1)},
        {MsgId::kParameterInstall, std::bind(&FuncIdle::installPkgReq, this, std::placeholders::_1)},
        {MsgId::kParameterFuncCheckFinish, std::bind(&FuncIdle::checkFinish, this, std::placeholders::_1)},
        {MsgId::kParameterRollback, std::bind(&FuncIdle::rollback, this, std::placeholders::_1)},
        {MsgId::kParameterFinish, std::bind(&FuncIdle::finish, this, std::placeholders::_1)},

        {MsgId::kParameterFuncRollback, std::bind(&FuncIdle::rollbackRes, this, std::placeholders::_1)},
        {MsgId::kParameterFuncFinish, std::bind(&FuncIdle::finishRes, this, std::placeholders::_1)},
    };
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
};

}  // namespace param
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCIDLE_HPP
