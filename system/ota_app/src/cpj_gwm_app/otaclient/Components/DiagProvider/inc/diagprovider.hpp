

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

/// @file         src/app/otaclient/Components/DiagProvider/diagprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DIAGPROVIDER_HPP
#define DIAGPROVIDER_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "diagdownloadrequester.hpp"
#include "diagdownloaddid.hpp"
#include "diagdownloadrid.hpp"
#include "udsmessage.hpp"
#include "ridmessage.hpp"
#include "didmessage.hpp"
#include "message.hpp"
#include "message_diag.hpp"

#include <array>

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class DiagDownloadRequester;
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

// 10 * 1024 * 1024 KB / 64 KB = 10240, 10240 / 255 = 642
constexpr UInt8 UDS_36CMD_INIT_SEQUENCE_ID = 1;
constexpr UInt8 UDS_36CMD_MAX_SEQUENCE_ID = 0xFF;
constexpr UInt16 UDS_36CMD_MAX_RESET_COUNTERS = 642;
constexpr UInt8 UDS_36CMD_MAX_RETRY_COUNTERS = 2;  // 2 reties + first 1 send/receive, total 3 times

struct FileReadContext {
    UInt64 readOffset{0};
    UInt64 totalReadSize{0};
};

class DiagProvider : public EventService, public std::enable_shared_from_this<DiagProvider>
{
public:
    using Ptr = std::shared_ptr<DiagProvider>;

    using DoPromiseType = Variant<
        Promise<DID_F0F2_InstallProgressObtainingReadAck>,
        Promise<RID_FF01_ProgramDepedenceCheckStartAck>,
        Promise<RID_DD02_SecuritySignatureVerifyStartAck>,
        Promise<SecurityVerifyStartAck>,
        Promise<RID_DD03_VersionInstallationStartAck>,
        Promise<DiagGetActiveBootChainOutput>,
        Promise<RID_0211_CRCCheckAck>,
        Promise<void>>;  /// using ara::core::Variant

    /// Explicit parameterized constructor
    explicit DiagProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    DiagProvider(const DiagProvider&) = delete;
    /// Move Semantics
    DiagProvider(DiagProvider&& that) noexcept = delete;
    /// Copy Semantics
    DiagProvider& operator=(const DiagProvider& that) = delete;
    /// Move Semantics
    DiagProvider& operator=(DiagProvider&&) = delete;

    void start() override;
    void stop() override;
    /// Virtual destructor
    ~DiagProvider() override = default;

    void startServer();

    UDS_34_RequestingtoDownloadAck handlerDiagRequestingtoDownload(const Vector<UInt8>& payload);
    UDS_38_RequestingtoTransferFileAck handlerDiagRequestingtoTransferFile(const Vector<UInt8>& payload);
    UDS_36_TransmittingDataAck handlerDiagTransmittingData(const Vector<UInt8>& payload);
    UDS_36_TransmittingDataAck handlerDiagTransmittingUploadData(const Vector<UInt8>& payload,UInt8 up_file_kd);
    UDS_37_RequestingtoExitDownloadingModeAck handlerDiagRequestingtoExitDownloadingMode(UInt64 size) const;
    Future<RID_FF01_ProgramDepedenceCheckStartAck> diagProgramDepedenceCheck(const Vector<UInt8>& payload);
    Future<RID_DD03_VersionInstallationStartAck> diagVersionInstallation(const Vector<UInt8>& payload);
    Future<RID_DD02_SecuritySignatureVerifyStartAck> diagSecuritySignatureVerify(const Vector<UInt8>& payload);

    Future<DID_F0F2_InstallProgressObtainingReadAck> diagInstallationProgressandResultObtaining();
    Future<RID_0211_CRCCheckAck> diagFileMd5Validation(const Vector<UInt8>& payload, const std::string& filePath);

    void requestSystemReboot();
    
    void diagVersionInstallationRes(const Message& msg);
    void diagSecuritySignatureVerifyRes(Message& msg);
     /// @brief Callback function to handle the MD5 validation result.
     /// This function is called when an MD5 validation result message is received. It parses the message,
     /// compares the actual file MD5 value with the expected value, and sets the validation status accordingly.
     /// The validation result is returned via a Promise.
     /// @param[in] msg The input message object containing the MD5 validation result.
     /// @param [out] none
    void diagFileMd5ValidationRes(Message& msg);
    void resetTransferDataCounter();
    void diagInstallationProgressandResultObtainingInd(Message& msg);
    Future<DiagGetActiveBootChainOutput> diagGetActiveBootChainReq();
    void diagGetActiveBootChainRes(Message& msg);
    void diagGetVehicleStatusRes(Message& msg);
    bool readFileData(const std::string& filePath, FileReadContext& ctx, UInt64 readLen, Vector<UInt8>& outData);
    bool judgecounter(UInt8 counter);
    UInt8  getCRCdContext();
    void  setCRCdContext(UInt8 crc_file_kd);
    void set_expectedUploadCounter(UInt8 counter);
    void resetFileReadContext(UInt8 up_file_kd);
	Future<SecurityVerifyStartAck> diagSecurityVerify();
    void diagSecurityVerifyRes(Message& msg);
private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DiagProvider"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

    UInt8 getExpectedTransferDataSeq() const;
    void incExpectedTransferDataSeq();
    UInt8 getTransferDataRetryCounter() const;
    void resetTransferDataRetryCounter();
    void incTransferDataRetryCounter();
    UInt16 getTransferDataTotalResetCounter() const;
    void incTransferDataTotalResetCounter();
    Bool judgeDiagTransmittingDataSequence(UInt8 seq);
    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

private:
    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    std::mutex m_promiseMapMutex{};            /// protects m_promiseMap
    ComponentParameterRef& m_paraRef;
    DiagDownloadRequester::Ptr m_diagDownloadRequest;
    UInt8 m_expectedTransferDataSeq;
    UInt16 m_transferDataTotalResetCounter;
    UInt8 m_transferDataRetryCounter;
    Vector<DiagDownloadRid::Ptr> m_diagDownloadRidVector{};
    Vector<DiagDownloadDid::Ptr> m_diagDownloadDidVector{};

    DiagGetResultInd::DiagGetResultDef m_installStatus{DiagGetResultInd::DiagGetResultDef::kInstalling};
    UInt8 m_installProgress{0};
    Vector<UInt8> m_fileMD5ValueDiagReq{};

private:
    std::shared_ptr<DiagHandlerBase> m_diagHandler{nullptr};
    Bool m_firstFrameDataFlag{true};
    UInt64 m_totalReceivedSize{0};
    UInt8 m_expectedUploadCounter{1};
    UInt32 m_lastInstallProgress{0};
    UInt8 m_crc_file_kd{4};
    std::array<FileReadContext, 4> m_fileCtxs{}; // 0: otaclient.log, 1: pkg_manager.log, 2: vpkg_manager.log
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DIAGPROVIDER_HPP
