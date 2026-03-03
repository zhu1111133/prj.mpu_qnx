

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/FunctionManager/inc/funcdownload.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef FUNCDOWNLOAD_HPP
#define FUNCDOWNLOAD_HPP
#include "functionbase.hpp"
#include "typesdefine.hpp"
#include "message.hpp"
#include "messageinfo.hpp"
#include "message_fun.hpp"
#include "componentParameterRef.hpp"
#include "pkgmgr.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 4212, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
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

class FuncDownload : public FunctionBase
{
public:
    using Ptr = std::unique_ptr<FuncDownload>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,          ///< enum value 0 kIdle
        kDataTransfer = 1U,  ///< enum value 1 kDataTransfer
        kTransferExit = 2U,  ///< enum value 2 kTransferExit
    };
    enum class BlockSeqCheckedResult : UInt8
    {
        kExpected = 0U,       // Ok
        kDuplicated = 1U,     // OK
        kNotContinuous = 2U,  // Not OK
    };

    /// Constructor
    FuncDownload(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);
    /// Copy Semantics
    FuncDownload(const FuncDownload&) = delete;
    /// Move Semantics
    FuncDownload(FuncDownload&& that) noexcept = delete;
    /// Copy Semantics
    FuncDownload& operator=(const FuncDownload& that) = delete;
    /// Move Semantics
    FuncDownload& operator=(FuncDownload&&) = delete;

    /// Virtual destructor
    ~FuncDownload() override = default; /*PRQA S 0204 EOF*/

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "FuncDownload"; }

    FuncId proc(Message& msg) override;

private:
    FuncId changeSts(const StsId stsId);
    FuncId diagCreateFile(Message& msg);
    FuncId diagFileResume(Message& msg);
    FuncId diagRequestDownloadFile(Message& msg);
    FuncId diagTransferData(Message& msg);
    FuncId diagTransferExit(Message& msg);
    void incExpectedTransferDataSeq();
    BlockSeqCheckedResult judgeDiagTransmittingDataSequence(UInt8 seq) const;
    UInt64 getFileSize(const String& filePath);

private:
    Map<MsgId, std::function<FuncId(Message&)>> m_idleMap{
        {MsgId::kError, std::bind(&FuncDownload::Error, this, std::placeholders::_1)},  /// function map kError: FuncIdle::Error
        {MsgId::kDiagRequestFile, std::bind(&FuncDownload::diagCreateFile, this, std::placeholders::_1)},
        {MsgId::kDiagRequestFileResume, std::bind(&FuncDownload::diagFileResume, this, std::placeholders::_1)},
        {MsgId::kDiagRequestDownload, std::bind(&FuncDownload::diagRequestDownloadFile, this, std::placeholders::_1)},
    };

    Map<MsgId, std::function<FuncId(Message&)>> m_transferDataMap{
        {MsgId::kError, std::bind(&FuncDownload::Error, this, std::placeholders::_1)},  /// function map kError: FuncIdle::Error
        {MsgId::kDiagTransferData, std::bind(&FuncDownload::diagTransferData, this, std::placeholders::_1)},
        {MsgId::kDiagTransferExit, std::bind(&FuncDownload::diagTransferExit, this, std::placeholders::_1)},
        {MsgId::kDiagRequestFile, std::bind(&FuncDownload::diagCreateFile, this, std::placeholders::_1)},
        {MsgId::kDiagRequestFileResume, std::bind(&FuncDownload::diagFileResume, this, std::placeholders::_1)},
        {MsgId::kDiagRequestDownload, std::bind(&FuncDownload::diagRequestDownloadFile, this, std::placeholders::_1)},
    };

    Map<MsgId, std::function<FuncId(Message&)>> m_transferExitMap{
        {MsgId::kError, std::bind(&FuncDownload::Error, this, std::placeholders::_1)},  /// function map kError: FuncIdle::Error
    };

    Map<StsId, Map<MsgId, std::function<FuncId(Message&)>>> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kDataTransfer, m_transferDataMap},
        {StsId::kTransferExit, m_transferExitMap},
    };

    PkgMgr::Ptr m_pkgMgr;                // package manager object
    StsId m_stsId{StsId::kIdle};         // variable that holds the status id
    std::unique_ptr<std::fstream> m_fs;  // Looks like std::fstream has performance issue in qnx to close a file and open a new file to write again with the same std::fstream object,
                                         // even we call clear() after close(), while it has no performance issue in Linux. As a workaround, we create new fstream object while we need to write new file.
    UInt8 m_expectedTransferDataSeq;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCDOWNLOAD_HPP
