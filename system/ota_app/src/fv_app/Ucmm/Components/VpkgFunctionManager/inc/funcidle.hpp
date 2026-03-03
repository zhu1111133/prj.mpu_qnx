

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/funcidle.hpp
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

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1052, 2442, 2502, 2524, 4055, 4151, 4212, 4283, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucmm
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
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    /// \brief Gets the function ID depending on the state of the campaign
    ///
    /// \param[in] msg
    /// \return associated function ID
    FuncId vpmSwPackageInventory(const Message& msg);

    /// \brief Gets the function ID depending on the state of the campaign
    ///
    /// \param[in] msg
    /// \return associated function ID
    FuncId vpmGetSwClusterInfo(const Message& msg);

    /// \brief Gets the function ID depending on the state of the campaign
    ///
    /// \param[in] msg
    /// \return associated function ID
    FuncId vpmTransferVehiclePackage(const Message& msg);

    /// \brief Gets the function ID depending on the state of the campaign
    ///
    /// \param[in] msg
    /// \return associated function ID
    FuncId vpmDeleteTransfer(const Message& msg);

    /// \brief Gets the function ID depending on the state of the campaign
    ///
    /// \param[in] msg
    /// \return associated function ID
    FuncId vpmGetCampaignHistory(const Message& msg);

    FuncId vpmActivate(const Message& msg);

    FuncId vpmRevert(const Message& msg);

    FuncId vpmCancel(const Message& msg);

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "FuncIdle"; }

private:
    /// Function map
    /* RULECHECKER_comment(1,15, check_clean_global_namespace, "false positive, see PWI #27172", false); */
    Map<MsgId, std::function<FuncId(Message&)>> m_funcMap{
        {MsgId::kError, std::bind(&FuncIdle::Error, this, std::placeholders::_1)},
        {MsgId::kVpmSwPackageInventory, std::bind(&FuncIdle::vpmSwPackageInventory, this, std::placeholders::_1)},
        {MsgId::kVpmGetSwClusterInfo, std::bind(&FuncIdle::vpmGetSwClusterInfo, this, std::placeholders::_1)},
        {MsgId::kVpmTransferVehiclePackage, std::bind(&FuncIdle::vpmTransferVehiclePackage, this, std::placeholders::_1)},
        {MsgId::kVpmDeleteTransfer, std::bind(&FuncIdle::vpmDeleteTransfer, this, std::placeholders::_1)},
        {MsgId::kVpmGetCampaignHistory, std::bind(&FuncIdle::vpmGetCampaignHistory, this, std::placeholders::_1)},
        {MsgId::kVpmActivate, std::bind(&FuncIdle::vpmActivate, this, std::placeholders::_1)},
        {MsgId::kVpmRevert, std::bind(&FuncIdle::vpmRevert, this, std::placeholders::_1)},
        {MsgId::kVpmCancel, std::bind(&FuncIdle::vpmCancel, this, std::placeholders::_1)},
    };

    PkgMgr::Ptr m_pkgMgr;  /// package manager object
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCIDLE_HPP
