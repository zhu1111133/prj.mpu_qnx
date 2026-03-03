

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/funcsync.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef FUNCSYNC_HPP
#define FUNCSYNC_HPP
#include "functionbase.hpp"
#include "typesdefine.hpp"
#include "message.hpp"
#include "messageinfo.hpp"
#include "componentParameterRef.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2442, 2502, 2524, 4055, 4151, 4212, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::MsgId;
using swupdate::log::Logger;

class FuncSync : public FunctionBase
{
public:
    using Ptr = std::shared_ptr<FuncSync>;
    using SeqIdDidKeyMap = Map<swupdate::com::SeqId, UInt16>;

    /// Explicit parameterized constructor
    /* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
    FuncSync(ComponentParameterRef& paraRef, Event& event)
        : FunctionBase{paraRef, FuncId::kSync, event}
    {
        Log_Debug(m_paraRef.log) << "create FuncSync";
    }

    /// Copy Semantics
    FuncSync(const FuncSync&) = delete;
    /// Move Semantics
    FuncSync(FuncSync&& that) noexcept = delete;
    /// Copy Semantics
    FuncSync& operator=(const FuncSync& that) = delete;
    /// Move Semantics
    FuncSync& operator=(FuncSync&&) = delete;

    ~FuncSync() override = default; /*PRQA S 0204 EOF*/
    FuncId proc(Message& msg) override;

private:
    FuncId daGetInfo(Message& msg);
    void getActiveBootChain(swupdate::com::SeqId seqId) const;
    void getVariantInfo(swupdate::com::SeqId seqId, UInt16 didKey) const;
    FuncId getActiveBootChainRes(Message& msg);
    FuncId getVariantInfoRes(Message& msg);
    FuncId ucmmReset(const Message& msg);
    void setSeqIdDidKey(swupdate::com::SeqId seqId, UInt16 didKey);
    UInt16 getSeqIdDidKey(swupdate::com::SeqId seqId);

    // FuncId getStmCheckModeRes(Message& msg) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "FuncSync"; }

private:
    String m_softwareVersionNumber{"00.10.00"};         // DID: 0xF189 Variant service
    String m_hardwareNumber{"0.0.1"};                   // DID: 0xF089 board id Mapping
    String m_bootSoftwareIdentification{"FF"};          // DID: 0xF180 MCU
    String m_serialNumber{"FF"};                        // DID: 0xF18C Persistency
    String m_sparePartNumber{"702000045AA"};            // DID: 0xF187 persistency
    String m_supplierIdentifier{"1ME"};                 // DID: 0xF18A Variant service
    String m_logisticSoftwarePartNumber{"FF"};          // DID: 0xF013 logistic software part number
    String m_vinDataIdentifier{"FF"};                   // DID: 0xF190 vin
    String m_hash{"FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"};  // DID: 0xF162
    SeqIdDidKeyMap m_seqIdDidKeyMap{};

    Map<MsgId, std::function<FuncId(Message&)>> m_funcMap{
        {MsgId::kError, std::bind(&FuncSync::Error, this, std::placeholders::_1)},  /// function map kError: FuncIdle::Error
        {MsgId::kUcmmReset, std::bind(&FuncSync::ucmmReset, this, std::placeholders::_1)},
        {MsgId::kDaGetInfo, std::bind(&FuncSync::daGetInfo, this, std::placeholders::_1)},
        {MsgId::kFuncGetActiveBootChain, std::bind(&FuncSync::getActiveBootChainRes, this, std::placeholders::_1)},
        {MsgId::kFuncGetVariantInfo, std::bind(&FuncSync::getVariantInfoRes, this, std::placeholders::_1)},
    };
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCSYNC_HPP
