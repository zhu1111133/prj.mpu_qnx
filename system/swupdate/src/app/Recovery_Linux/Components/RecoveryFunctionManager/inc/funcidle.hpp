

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

namespace bosch
{
namespace bsw
{
namespace recovery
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
    FuncIdle(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
        : FunctionBase(paraRef, FuncId::kIdle, event)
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
    virtual ~FuncIdle() override = default;

private:
    FuncId proc(Message& msg) override;

    FuncId daUpgradeStart(Message& msg);

    void resetResource();
    void updateFinish();

    inline const Char* logComponentName() const { return "FuncIdle"; }

private:
    Map<MsgId, std::function<FuncId(Message&)>> m_funcMap = {
        {MsgId::kError, [this](Message& m) -> FuncId { return Error(m); }},  /// function map kError: FuncIdle::Error
        {MsgId::kDaUpgradeStart, [this](Message& m) -> FuncId { return daUpgradeStart(m); }},
    };
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCIDLE_HPP
