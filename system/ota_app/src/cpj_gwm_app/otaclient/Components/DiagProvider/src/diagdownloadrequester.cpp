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

/// @file         src/app/otaclient/Components/DiagProvider/diagdownloadrequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       mse1sgh
/// @version
/// @remarks
#include "diagdownloadrequester.hpp"
#include "ara/diag/diag_uds_nrc_error_domain.h" /*PRQA S 1012 ++*/
#include <memory>
#include "diagprovider.hpp"
#include "typesdefine.hpp"

// PRQA S 5003, 2442 EOF
// PRQA S 2442, 5003 EOF
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # STUB and ErrorL macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace
{
inline std::string toString(const bosch::bsw::Vector<bosch::bsw::UInt8>& payload)
{
    std::ostringstream out{};
    //std::ios::fmtflags ostFlag(out.flags());
    for (auto& byte : payload) {
        out << std::hex << std::setfill('0') << std::setw(2) << static_cast<bosch::bsw::UInt32>(byte) << " ";
    }
    //std::ignore = out.flags(ostFlag);
    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_dataflow_2976 */
    return out.str();
}
}  // namespace

namespace bosch
{
namespace bsw
{
namespace otaclient
{
/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
DiagDownloadRequester::DiagDownloadRequester(ComponentParameterRef& paraRef, ara::core::InstanceSpecifier insSpecifier, DiagProvider::Ptr providerPtr)
    : ara::diag::GenericUDSService{std::move(insSpecifier)}
    , m_paraRef{paraRef}
    , m_providerPtr{providerPtr}

{
    Log_Debug(m_paraRef.log) << "DiagDownloadRequester Called";
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput>
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
DiagDownloadRequester::HandleMessage(std::uint8_t sid,
                                     ara::core::Span<const std::uint8_t> requestData,
                                     const ara::diag::MetaInfo& metaInfo,
                                     ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
        // Log_Info(m_paraRef.log) << "[DiagDownloadRequester] message received sid = " << std::hex << UInt32(sid);
        // Log_Info(m_paraRef.log) << "[DiagDownloadRequester] request data size = " << requestData.size();
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;
    // Response data of positive respone message
    ara::diag::GenericUDSService::OperationOutput operationOutput{};

    const Vector<UInt8> reqData{requestData.begin(), requestData.end()};
    if (nullptr != m_providerPtr) {
        if (SID_REQ_TRANSFER_FILE_38 == sid) {
            // Reset m_upOrDown to prevent stale state from previous transfer session
            m_upOrDown = 0;
            // sid38 nrc 13 > 31, minium len >= 5
            // length check:
            // requestData not include sid, while SID_38_MINIUM_DATA_LENGTH including complete message length.
            // minum data length = SID_36_MINIUM_DATA_LENGTH_DOWNLOAD - sid length(1byte)
            if (reqData.size() < SID_38_MINIUM_DATA_LENGTH - 1) {
                promise.SetError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
            }
            else {
                auto diagRequestingtoTransferFileAck = m_providerPtr->handlerDiagRequestingtoTransferFile(reqData);
                Vector<UInt8> data{diagRequestingtoTransferFileAck.getPayload()};
                Log_Debug(m_paraRef.log) << toString(data);
                if (not diagRequestingtoTransferFileAck.hasError()) {
                    const UInt64 maxBlockLen = diagRequestingtoTransferFileAck.getMaxNumberOfBlockLength();
                    setMaxNumberOfBlockLength(maxBlockLen);
                    operationOutput.responseData.assign(data.begin(), data.end());
                    promise.set_value(operationOutput);
                    // Only set m_upOrDown for 38 03 (ReplaceFile) flow
                    if (reqData[0] == static_cast<UInt8>(WorkMode::ReplaceFile)) {
                        m_upOrDown = SID_REQ_TRANSFER_FILE_38;
                        Log_Info(m_paraRef.log) << "[DiagDownloadRequester] 38 03 ReplaceFile flow activated";
                    }
                }
                else {
                    ara::diag::DiagUdsNrcErrc udsNrcErrc{ara::diag::DiagUdsNrcErrc::kGeneralReject};
                    if (diagRequestingtoTransferFileAck.getUdsNrcError(udsNrcErrc)) {
                        Log_Info(m_paraRef.log) << "SID_REQ_TRANSFER_FILE_38 HandleMessage failed!";
                        promise.SetError(udsNrcErrc);
                    }
                    else {
                        promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
                    }
                }

                m_providerPtr->resetTransferDataCounter();
                Log_Info(m_paraRef.log) << "[DiagDownloadRequester] request transfer file - 38";
            }
        }
        else if (SID_REQ_DOWNLOAD_34 == sid) {
            //XBE3SZH - 20251028
            //need implement 34 service condition check here

            Log_Info(m_paraRef.log) << "[DiagDownloadRequester] request download - 34";
            if (reqData.size() < SID_34_MINIUM_DATA_LENGTH - 1) {
                promise.SetError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
            }
            else {
                Log_Info(m_paraRef.log) << "[DiagDownloadRequester] start handle - 34";
                auto diagRequestingtoDownloadAck = m_providerPtr->handlerDiagRequestingtoDownload(reqData);
                Log_Info(m_paraRef.log) << "[DiagDownloadRequester] start getPayload - 34";
                Vector<UInt8> data{diagRequestingtoDownloadAck.getPayload()};
                Log_Trace(m_paraRef.log) << toString(data);
                if (not diagRequestingtoDownloadAck.hasError()) {
                    m_upOrDown = SID_REQ_DOWNLOAD_34;
                    const UInt64 maxBlockLen = diagRequestingtoDownloadAck.getMaxNumberOfBlockLength();
                    setMaxNumberOfBlockLength(maxBlockLen);
                    Log_Info(m_paraRef.log) << "[DiagDownloadRequester] maxBlockLen is "<< maxBlockLen ;
                    operationOutput.responseData.assign(data.begin(), data.end());
                    promise.set_value(operationOutput);
                }
                else {
                    ara::diag::DiagUdsNrcErrc udsNrcErrc{ara::diag::DiagUdsNrcErrc::kGeneralReject};
                    if (diagRequestingtoDownloadAck.getUdsNrcError(udsNrcErrc)) {
                        Log_Info(m_paraRef.log) << "SID_REQ_TRANSFER_FILE_34 HandleMessage failed!";
                        promise.SetError(udsNrcErrc);
                    }
                    else {
                        promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
                    }
                }

                m_providerPtr->resetTransferDataCounter();
                Log_Info(m_paraRef.log) << "[DiagDownloadRequester] request transfer file";
            }
        }
        else if(SID_REQ_UPLOAD_35 == sid)
        {
            UDS_35_Requestingtoupload udsuploadreq{};
            if (udsuploadreq.deserialzeMsg(reqData)) {
                    Log_Info(m_paraRef.log) << "[DiagUpload] 35 memoryAddress is "<< (int)udsuploadreq.memoryAddress[0]<<" "<<(int)udsuploadreq.memoryAddress[1]<<" "<<(int)udsuploadreq.memoryAddress[2]<<" "<<(int)udsuploadreq.memoryAddress[3];
                    if(udsuploadreq.memoryAddress[1]==0x0)
                    {
                        m_upFileKd = 0;
                    }
                    else if(udsuploadreq.memoryAddress[1]==0x01)
                    {
                        m_upFileKd = 1;
                    }
                    else if(udsuploadreq.memoryAddress[1]==0x02)
                    {
                        m_upFileKd = 2;
                    }
                    else if(udsuploadreq.memoryAddress[1]==0x03)
                    {
                        m_upFileKd = 3;
                    }
                    else
                    {
                        m_upFileKd = 4;
                    }
                    // Log_Info(m_paraRef.log) << "[DiagUpload] set up_file_kd "<<(int)m_upFileKd;
            } else {
                // qac fix
            }
            m_providerPtr->setCRCdContext(m_upFileKd);
            m_providerPtr->resetFileReadContext(m_upFileKd);
            UDS_35_RequestingtouploadAck diagRequestingtouploadAck{};
            Log_Info(m_paraRef.log) << "[DiagUpload] request UPload - 35";

            // Log_Info(m_paraRef.log) << "[DiagDownloadRequester] start getPayload - 35";
            Vector<UInt8> data{diagRequestingtouploadAck.getPayload()};
            Log_Trace(m_paraRef.log) << toString(data);
            if (not diagRequestingtouploadAck.hasError()) {
                m_upOrDown = SID_REQ_UPLOAD_35;
                const UInt64 maxBlockLen = diagRequestingtouploadAck.getMaxNumberOfBlockLength();
                setMaxNumberOfBlockLength(maxBlockLen);
                Log_Info(m_paraRef.log) << "[DiagUpload] 35 maxBlockLen is "<< maxBlockLen ;
                operationOutput.responseData.assign(data.begin(), data.end());
                promise.set_value(operationOutput);
                m_providerPtr->set_expectedUploadCounter(1);
            }
            // else {
            //     ara::diag::DiagUdsNrcErrc udsNrcErrc{ara::diag::DiagUdsNrcErrc::kGeneralReject};
            //     if (diagRequestingtoDownloadAck.getUdsNrcError(udsNrcErrc)) {
            //         Log_Info(m_paraRef.log) << "SID_REQ_TRANSFER_FILE_34 HandleMessage failed!";
            //         promise.SetError(udsNrcErrc);
            //     }
            //     else {
            //         promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
            //     }
            // }

            // m_providerPtr->resetTransferDataCounter();
            Log_Info(m_paraRef.log) << "[DiagDownloadRequester] request transfer file";

        }
        else if (SID_TRANS_DATA_36 == sid) {
            if((m_upOrDown == SID_REQ_DOWNLOAD_34)||(m_upOrDown == SID_REQ_TRANSFER_FILE_38))
            {
                // sid36 nrc 13 > 24 > 73 > 31, previous state should be sid36 or sid38
                UInt64 maxBlockLen = getMaxNumberOfBlockLength();
                if (maxBlockLen == 0) {
                    promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
                    Log_Warn(m_paraRef.log) << "max block len is 0, request sequence error, should call 38 service first";
                    return promise.get_future();
                }
                // nrc13 will returned, if minium or max len check failed
                // length check:
                // requestData not include sid, while getMaxNumberOfBlockLength() including complete message length.
                // max data length = getMaxNumberOfBlockLength() - sid length(1byte)
                if (reqData.size() > maxBlockLen - 1) {
                    promise.SetError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
                    Log_Warn(m_paraRef.log) << "sid 36 block length is wrong! req block length: " << reqData.size() << ", max block length: " << maxBlockLen;
                    return promise.get_future();
                }

                auto diagTransmittingDataAck = m_providerPtr->handlerDiagTransmittingData(reqData);
                Vector<UInt8> data{diagTransmittingDataAck.getPayload()};
                if (not diagTransmittingDataAck.hasError()) {
                    operationOutput.responseData.assign(data.begin(), data.end());
                    promise.set_value(operationOutput);
                }
                else {
                    ara::diag::DiagUdsNrcErrc udsNrcErrc{ara::diag::DiagUdsNrcErrc::kGeneralReject};
                    if (diagTransmittingDataAck.getUdsNrcError(udsNrcErrc)) {
                        Log_Warn(m_paraRef.log) << "SID_TRANS_DATA_36 HandleMessage failed!";
                        promise.SetError(udsNrcErrc);
                    }
                    else {
                        promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
                    }
                }
            }else if(m_upOrDown == SID_REQ_UPLOAD_35)
            {
                const UInt64 maxBlockLen = getMaxNumberOfBlockLength();
                if (maxBlockLen == 0) {
                    promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
                    Log_Warn(m_paraRef.log) << "[UPLOAD_35]max block len is 0, request sequence error, should call 38 service first";
                    return promise.get_future();
                }
                auto diagTransmittingDataAck = m_providerPtr->handlerDiagTransmittingUploadData(reqData, m_upFileKd);
                
                Vector<UInt8> data{diagTransmittingDataAck.getPayload()};
                if (not diagTransmittingDataAck.hasError()) {
                    operationOutput.responseData.assign(data.begin(), data.end());
                    promise.set_value(operationOutput);
                }

            }
            else {
                promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
                Log_Warn(m_paraRef.log) << "SID_TRANS_DATA_36 request sequence error, m_upOrDown: " << std::hex << static_cast<UInt32>(m_upOrDown);
            }
        }
        else if (SID_REQ_EXIT_DOWNLOAD_37 == sid) {
            // sid nrc priority 24 > 13, first judge sequence
            UDS_37_RequestingtoExitDownloadingModeAck diagRequestingtoExitDownloadingModeAck{};
            if((m_upOrDown == SID_REQ_DOWNLOAD_34)||(m_upOrDown == SID_REQ_TRANSFER_FILE_38))
            {
                diagRequestingtoExitDownloadingModeAck = m_providerPtr->handlerDiagRequestingtoExitDownloadingMode(reqData.size());
            }
            Vector<UInt8> data{diagRequestingtoExitDownloadingModeAck.getPayload()};
            Log_Trace(m_paraRef.log) << toString(data);
            if (not diagRequestingtoExitDownloadingModeAck.hasError()) {
                setMaxNumberOfBlockLength(0);
                m_upOrDown = 0;
                operationOutput.responseData.assign(data.begin(), data.end());
                promise.set_value(operationOutput);
            }
            else {
                ara::diag::DiagUdsNrcErrc udsNrcErrc{ara::diag::DiagUdsNrcErrc::kGeneralReject};
                if (diagRequestingtoExitDownloadingModeAck.getUdsNrcError(udsNrcErrc)) {
                    Log_Info(m_paraRef.log) << "SID_REQ_EXIT_DOWNLOAD_37 HandleMessage failed! " << static_cast<UInt32>(udsNrcErrc);
                    promise.SetError(udsNrcErrc);
                }
                else {
                    promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
                }
            }
        }
        else {
            Log_Error(m_paraRef.log) << "not support the sid:" << std::hex << static_cast<UInt32>(sid);
        }
    }
    else {
        Log_Error(m_paraRef.log) << "diag provider is null";
    }

    return promise.get_future();
}

void DiagDownloadRequester::setMaxNumberOfBlockLength(UInt64 blockLen)
{
    m_maxNumberBlockLen = blockLen;
}

UInt64 DiagDownloadRequester::getMaxNumberOfBlockLength(void) const
{
    return m_maxNumberBlockLen;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
