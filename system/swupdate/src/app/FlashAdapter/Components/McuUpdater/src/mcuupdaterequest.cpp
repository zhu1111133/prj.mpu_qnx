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

/// @file         src/app/FlashAdapter/McuUpdater/src/mcuupdaterequest.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       hhi2sgh
/// @version
/// @remarks

#include "mcuupdaterequest.hpp"

#include <iomanip>

#include "fileUtility.hpp"
#include "hexfileparse.hpp"
#include "hexfileparseintel.hpp"
#include "mcuupdaterparameters.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::hexparse::FileLoader;
using bosch::bsw::swupdate::hexparse::HexFileParser_Intel;

/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
McuUpdateRequest::McuUpdateRequest(ComponentParameterRef& paraRef,
                                   UInt16 srcLogicalAddress,
                                   UInt16 dstLogicalAddress,
                                   String dstIpAddress,
                                   String printTag)
    : m_paraRef(paraRef), m_srcLogicalAddress(std::move(srcLogicalAddress)), m_dstLogicalAddress(std::move(dstLogicalAddress)), m_dstIpAddress(std::move(dstIpAddress)), m_printTag(std::move(printTag)), m_sendDataPackagesCounter(TRANSFER_DATA_SEQUENCE_INITIAL_VALUE), m_sendDataSeqCounter(TRANSFER_DATA_SEQUENCE_INITIAL_VALUE), m_updateCounter(0), m_curUpdateStatus(McuUpdateStatus::MCU_UPDATE_SESSION_CONTROL_TIMEOUT)
{
    // Log_Debug(m_paraRef.log) << m_printTag << "McuUpdateRequest: src logical address: " << std::hex << Int32(m_srcLogicalAddress)
    //                          << ", dst logical address: " << Int32(m_dstLogicalAddress) << ", dst ip address: " << m_dstIpAddress;
}

McuUpdateRequest::~McuUpdateRequest()
{
    getUpdateMsgRequest()->disConnectUds();
};

Int32 McuUpdateRequest::initialize()
{
    return getUpdateMsgRequest()->connectUds();
}

/* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
McuUpdateRequest::UpdateMsgReqPtr& McuUpdateRequest::getUpdateMsgRequest()
{
    if (m_updateMsgReqPtr == nullptr) {
        m_updateMsgReqPtr = std::make_unique<McuUpdateMessageRequest>(
            m_paraRef, m_srcLogicalAddress, m_dstLogicalAddress, m_dstIpAddress, m_printTag);
    }
    return m_updateMsgReqPtr;
}

UdsResponseType McuUpdateRequest::getResponse(Vector<UInt8> expectData, const String& strTag, Vector<UInt8>& vGetData)
{
    UdsResponseType ret{UdsResponseType::UDS_RESP_NEGATIVE};
    Bool bWaitAckTimeOut{false};
    Bool bPositiveAck{false};
    Vector<UInt8> recvData{0};
    recvData.resize(UDS_REPONSE_EXPECT_DATA_LEN);
    UInt32 timeOutValue = P2_CLIENT_TIMEOUT;

    auto beginTime = std::chrono::high_resolution_clock::now();
    while (!bWaitAckTimeOut && !bPositiveAck) {
        recvData.clear();
        Int32 len = getUpdateMsgRequest()->getUdsMsg(recvData);
        if (len > 0) {
            // std::stringstream sstreamRecv;
            // for (Int32 i = 0; i < len; i++) {
            //   sstreamRecv << std::hex << std::setw(2) << std::setfill('0')
            //               << Int32(recvData[i]) << " ";
            // }
            // Log_Debug(m_paraRef.log) << m_printTag << " " << strTag << ": getResponse: recv data: " << sstreamRecv.str()
            //                          << ", expect data len: " << expectData.size();

            Vector<UInt8> reTimerData{UDS_NEGATIVE_RESP_ID};
            UInt8 sendSID = static_cast<UInt8>(expectData[0] - 0x40);
            /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
            reTimerData.emplace_back(sendSID);
            reTimerData.emplace_back(
                UDS_NEGATIVE_RESP_ENHANCED_RESP_TIME);  // eg. 7f 31 78

            // judge the response is qual to 7f xx 78, to recalucate the waiting time
            if (std::equal(std::cbegin(reTimerData), std::cend(reTimerData), std::cbegin(recvData))) {
                // Log_Debug(m_paraRef.log)<< m_printTag << " " << strTag << ": recalculate timer";
                timeOutValue = P2_CLIENT_NEGATIVE_TIMEOUT;
                beginTime = std::chrono::high_resolution_clock::now();
            }

            if (std::equal(std::cbegin(expectData), std::cend(expectData), std::cbegin(recvData))) {
                // Log_Debug(m_paraRef.log) << m_printTag << " " << strTag << ": recv expect response";
                bPositiveAck = true;
                ret = UdsResponseType::UDS_RESP_POSITIVE;
                vGetData.clear();
                /* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000 */
                std::ignore = vGetData.insert(vGetData.begin(), recvData.begin() + expectData.size(), recvData.end());
            }
        }

        if (!bPositiveAck) {
            auto currentTime = std::chrono::high_resolution_clock::now();
            std::chrono::duration<Double, std::milli> duration = currentTime - beginTime; /* PRQA S 3016 EOF #RB_DEVIATION_PJ-W3_qacpp_3016 */
            if (static_cast<UInt32>(duration.count()) > timeOutValue) {
                bWaitAckTimeOut = true;
                ret = UdsResponseType::UDS_RESP_TIMEOUT;
                Log_Debug(m_paraRef.log) << m_printTag << strTag << ": getResponse: duration: " << duration.count();
            }
        }
    }  //end of while()
    return ret;
}

void McuUpdateRequest::sessionControlReq()
{
    Log_Debug(m_paraRef.log) << m_printTag << "sessionControlReq";
    std::ignore = getUpdateMsgRequest()->sendUdsMsg(kDiagSessionControlReqData.data(),
                                                    static_cast<UInt32>(kDiagSessionControlReqData.size()));
}

UdsResponseType McuUpdateRequest::sessionControlRes()
{
    const String printTag{"sessionControlRes"};
    Vector<UInt8> vGetData;
    auto ret = getResponse(kDiagSessionControlAckData, printTag, vGetData);
    printResCodeString(ret, printTag);
    return ret;
}

void McuUpdateRequest::securityAccessReq_2711()
{
    Log_Debug(m_paraRef.log) << m_printTag << "securityAccessReq_2711";
    std::ignore = getUpdateMsgRequest()->sendUdsMsg(kSecurityAccessReqData_2711.data(),
                                                    static_cast<UInt32>(kSecurityAccessReqData_2711.size()));
}

UdsResponseType McuUpdateRequest::securityAccessRes_2711()
{
    const String printTag{"securityAccessRes_2711"};
    Vector<UInt8> vGetData;
    auto ret = getResponse(kSecurityAccessAckData_2711, printTag, vGetData);
    printResCodeString(ret, printTag);
    return ret;
}

void McuUpdateRequest::securityAccessReq_2712(Vector<UInt8> secKey)
{
    Log_Debug(m_paraRef.log) << m_printTag << "securityAccessReq_2712";
    auto vSendData = kSecurityAccessReqData_2712;

    Vector<UInt8> secData(SECURITY_ACCESS_2712_SECKEY_LEN, 0x00);
    if (secKey.size() < SECURITY_ACCESS_2712_SECKEY_LEN) {
        std::ignore = secData.erase(secData.begin(), secData.begin() + secKey.size());
        std::ignore = secData.insert(secData.begin(), secKey.begin(), secKey.end());
    }
    else {
        secData.clear();
        std::ignore = secData.insert(secData.begin(), secKey.begin(), secKey.begin() + SECURITY_ACCESS_2712_SECKEY_LEN);
    }

    std::ignore = vSendData.insert(vSendData.end(), secData.begin(), secData.end());
    std::ignore = getUpdateMsgRequest()->sendUdsMsg(vSendData.data(), static_cast<UInt32>(vSendData.size()));
}

UdsResponseType McuUpdateRequest::securityAccessRes_2712()
{
    const String printTag{"securityAccessRes_2712"};
    Vector<UInt8> vGetData;
    auto ret = getResponse(kSecurityAccessAckData_2712, printTag, vGetData);
    printResCodeString(ret, printTag);
    return ret;
}

void McuUpdateRequest::writeFingPrintReq(UInt8 year, UInt8 month, UInt8 day, String fingerPrint)
{
    Log_Debug(m_paraRef.log) << m_printTag << "writeFingPrintReq: " << static_cast<Int32>(year)
                             << " " << static_cast<Int32>(month) << " " << static_cast<Int32>(day);
    auto vSendData = kWriteFingerPrintReqData;
    vSendData.emplace_back(year);
    vSendData.emplace_back(month);
    vSendData.emplace_back(day);

    Vector<UInt8> fpData(FINGERPRINT_DATA_SN_STRINGS_LEN, 0x20);
    if (fingerPrint.size() < FINGERPRINT_DATA_SN_STRINGS_LEN) {
        std::ignore = fpData.erase(fpData.begin(), fpData.begin() + fingerPrint.size());
        std::ignore = fpData.insert(fpData.begin(), fingerPrint.begin(), fingerPrint.end());
    }
    else {
        fpData.clear();
        std::ignore = fpData.insert(fpData.begin(), fingerPrint.begin(), fingerPrint.begin() + FINGERPRINT_DATA_SN_STRINGS_LEN);
    }
    std::ignore = vSendData.insert(vSendData.end(), fpData.begin(), fpData.end());
    std::ignore = getUpdateMsgRequest()->sendUdsMsg(vSendData.data(), static_cast<UInt32>(vSendData.size()));
}

UdsResponseType McuUpdateRequest::writeFingPrintRes()
{
    const String printTag{"writeFingPrintRes"};
    Vector<UInt8> vGetData;
    auto ret = getResponse(kWriteFingerPrintAckData, printTag, vGetData);
    printResCodeString(ret, printTag);
    return ret;
}

void McuUpdateRequest::eraseMemoryReq(UInt32 memoryAddress, UInt32 memorySize)
{
    Log_Debug(m_paraRef.log) << m_printTag << "eraseMemoryReq: begin: address: " << std::hex
                             << memoryAddress << ", size: " << memorySize;
    auto vSendData = kEraseMemoryReqData;

    Vector<UInt8> memAddress{GET_BYTE3(memoryAddress), GET_BYTE2(memoryAddress), GET_BYTE1(memoryAddress), GET_BYTE0(memoryAddress)};
    Vector<UInt8> memSize{GET_BYTE3(memorySize), GET_BYTE2(memorySize), GET_BYTE1(memorySize), GET_BYTE0(memorySize)};
    std::ignore = vSendData.insert(vSendData.end(), memAddress.begin(), memAddress.end());
    std::ignore = vSendData.insert(vSendData.end(), memSize.begin(), memSize.end());
    std::ignore = getUpdateMsgRequest()->sendUdsMsg(vSendData.data(), static_cast<UInt32>(vSendData.size()));
}

UdsResponseType McuUpdateRequest::eraseMemoryRes()
{
    const String printTag{"eraseMemoryRes"};
    Vector<UInt8> vGetData;
    auto ret = getResponse(kEraseMemoryAckData, printTag, vGetData);
    if (ret == UdsResponseType::UDS_RESP_POSITIVE) {
        if (vGetData[0] != static_cast<UInt8>(ErasingMemoryRes::EM_SUCCESSED)) {
            Log_Error(m_paraRef.log) << m_printTag << "eraseMemoryRes: NRC code: " << static_cast<UInt32>(vGetData[0]);
            ret = UdsResponseType::UDS_RESP_NEGATIVE;
        }
    }
    printResCodeString(ret, printTag);
    return ret;
}

void McuUpdateRequest::requestDownloadReq(UInt64 memoryAddress,
                                          UInt64 memorySize)
{
    Log_Debug(m_paraRef.log) << m_printTag << "requestDownloadReq";
    auto vSendData = kRequestDownloadReqData;

    Vector<UInt8> memAddress{GET_BYTE3(memoryAddress), GET_BYTE2(memoryAddress), GET_BYTE1(memoryAddress), GET_BYTE0(memoryAddress)};
    Vector<UInt8> memSize{GET_BYTE3(memorySize), GET_BYTE2(memorySize), GET_BYTE1(memorySize), GET_BYTE0(memorySize)};
    std::ignore = vSendData.insert(vSendData.end(), memAddress.begin(), memAddress.end());
    std::ignore = vSendData.insert(vSendData.end(), memSize.begin(), memSize.end());
    std::ignore = getUpdateMsgRequest()->sendUdsMsg(vSendData.data(), static_cast<UInt32>(vSendData.size()));
}

UdsResponseType McuUpdateRequest::requestDownloadRes()
{
    const String printTag{"requestDownloadRes"};
    Vector<UInt8> vGetData;
    auto ret = getResponse(kRequestDownloadAckData, printTag, vGetData);
    printResCodeString(ret, printTag);
    return ret;
}

void McuUpdateRequest::setSendDataPackagesCounter(UInt64 counter)
{
    m_sendDataPackagesCounter = counter;
}

UInt64 McuUpdateRequest::getSendDataPackagesCounter() const
{
    return m_sendDataPackagesCounter;
}

void McuUpdateRequest::setSendDataSeqCounter(UInt16 counter)
{
    m_sendDataSeqCounter = counter;
}

UInt16 McuUpdateRequest::getSendDataSeqCounter() const
{
    return m_sendDataSeqCounter;
}

/*PRQA S 2755 EOF*/
UdsResponseType McuUpdateRequest::requestTransferDataReq(Vector<UInt8> buffer,
                                                         Int32 sendSize)
{
    UInt64 totalPackages = getSendDataPackagesCounter();
    UInt16 seqCounter = getSendDataSeqCounter();

    if (seqCounter > 0xFF) {
        setSendDataSeqCounter(TRANSFER_DATA_SEQUENCE_RESET_VALUE);
        seqCounter = getSendDataSeqCounter();
    }

    auto vSendData = kRequestTransferDataReqData; /* PRQA S 3080 EOF #RB_DEVIATION_PJ-W3_qacpp_3080 */
    vSendData.emplace_back(static_cast<UInt8>(seqCounter));
    if (sendSize < static_cast<Int32>(MCU_UPDATE_TRANSFER_DATA_MAX_LEN)) {
        std::ignore = vSendData.insert(vSendData.end(), buffer.begin(), buffer.begin() + sendSize);
    }
    else {
        std::ignore = vSendData.insert(vSendData.end(), buffer.begin(), buffer.end());
    }
    // Log_Debug(m_paraRef.log) << m_printTag << "send data size: " << vSendData.size() << " senddata: "<<std::endl; std::stringstream sstream;
    // for(Int32 i=0; i<32; i++){
    //     sstream << std::hex << Int32(vSendData[i]) << " ";
    // }
    // Log_Debug(m_paraRef.log) << m_printTag << sstream.str();

    std::ignore = getUpdateMsgRequest()->sendUdsMsg(vSendData.data(), static_cast<UInt32>(vSendData.size()));
    UInt8 retryCount = 0;
    auto ret = requestTransferDataRes();
    while (ret != UdsResponseType::UDS_RESP_POSITIVE && retryCount < UDS_TRANSFER_DATA_RETRY_COUNT) {
        retryCount++;
        Log_Debug(m_paraRef.log) << m_printTag << "requestTransferDataReq: timout, resend data: " << static_cast<Int32>(retryCount) << " times";
        Log_Debug(m_paraRef.log) << m_printTag << "requestTransferDataReq: total packages: 0x" << std::hex
                                 << totalPackages << ", seq counter: 0x" << seqCounter;
        std::ignore = getUpdateMsgRequest()->sendUdsMsg(vSendData.data(), static_cast<UInt32>(vSendData.size()));
        ret = requestTransferDataRes();
    }

    if (retryCount >= UDS_TRANSFER_DATA_RETRY_COUNT) {
        ret = UdsResponseType::UDS_RESP_TIMEOUT;
        Log_Error(m_paraRef.log) << m_printTag << "requestTransferDataReq: retry 5 times, transfer data failed!";
    }
    else {
        ret = UdsResponseType::UDS_RESP_POSITIVE;
    }

    setSendDataSeqCounter(++seqCounter); /* PRQA S 3360 EOF #RB_DEVIATION_PJ-W3_qacpp_3360 */
    setSendDataPackagesCounter(++totalPackages);
    return ret;
}

UdsResponseType McuUpdateRequest::requestTransferDataRes()
{
    String printTag = "requestTransferDataRes";
    Vector<UInt8> vGetData;
    auto ret = getResponse(kRequestTransferDataAckData, std::move(printTag), vGetData);
    return ret;
}

void McuUpdateRequest::requestTransferExitReq()
{
    Log_Debug(m_paraRef.log) << m_printTag << "requestTransferExitReq";
    std::ignore = getUpdateMsgRequest()->sendUdsMsg(kRequestExitTransferReqData.data(),
                                                    static_cast<UInt32>(kRequestExitTransferReqData.size()));
}

UdsResponseType McuUpdateRequest::requestTransferExitRes()
{
    const String printTag{"requestTransferExitRes"};
    Vector<UInt8> vGetData;
    auto ret = getResponse(kRequestExitTransferAckData, printTag, vGetData);
    printResCodeString(ret, printTag);
    return ret;
}

void McuUpdateRequest::securitySignVerifyReq()
{
    Log_Debug(m_paraRef.log) << m_printTag << "securitySignVerifyReq";
    std::ignore = getUpdateMsgRequest()->sendUdsMsg(kSecuritySignagureVerifyReqData.data(), static_cast<UInt32>(kSecuritySignagureVerifyReqData.size()));
}

UdsResponseType McuUpdateRequest::securitySignVerifyRes()
{
    const String printTag{"securitySignVerifyRes"};
    Vector<UInt8> vGetData;
    auto ret = getResponse(kSecuritySignagureVerifyAckData, printTag, vGetData);
    if (ret == UdsResponseType::UDS_RESP_POSITIVE) {
        if (vGetData[0] != static_cast<UInt8>(SecuritySignVerifyRes::SSV_SUCCESSED)) {
            Log_Error(m_paraRef.log) << m_printTag << "securitySignVerifyRes: NRC code: " << static_cast<UInt32>(vGetData[0]);
            ret = UdsResponseType::UDS_RESP_NEGATIVE;
        }
    }

    printResCodeString(ret, printTag);
    return ret;
}

void McuUpdateRequest::programDependencyCheckReq()
{
    Log_Debug(m_paraRef.log) << m_printTag << "programDependencyCheckReq";
    std::ignore = getUpdateMsgRequest()->sendUdsMsg(
        kProgramDependencyCheckReqData.data(),
        static_cast<UInt32>(kProgramDependencyCheckReqData.size()));
}

UdsResponseType McuUpdateRequest::programDependencyCheckRes()
{
    const String printTag{"programDependencyCheckRes"};
    Vector<UInt8> vGetData;
    auto ret = getResponse(kProgramDependencyCheckAckData, printTag, vGetData);
    if (ret == UdsResponseType::UDS_RESP_POSITIVE) {
        if (vGetData[0] != static_cast<UInt8>(ProgramDependencyCheckRes::PDC_SUCCESSED)) {
            Log_Error(m_paraRef.log) << m_printTag << "programDependencyCheckRes: NRC code: " << static_cast<UInt32>(vGetData[0]);
            ret = UdsResponseType::UDS_RESP_NEGATIVE;
        }
    }
    printResCodeString(ret, printTag);
    return ret;
}

McuUpdateResult McuUpdateRequest::handleUpgradeResult(McuUpdateStatus result)
{
    McuUpdateResult ret{McuUpdateResult::MCU_UPDATE_RESULT_UNKOWN};

    switch (result) {
    // upgrade failed, retry
    case McuUpdateStatus::MCU_UPDATE_SESSION_CONTROL_TIMEOUT:
    case McuUpdateStatus::MCU_UPDATE_SESSION_CONTROL_FAILED:
    case McuUpdateStatus::MCU_UPDATE_SECURITY_ACCESS_2711_TIMEOUT:
    case McuUpdateStatus::MCU_UPDATE_SECURITY_ACCESS_2712_TIMEOUT:
    case McuUpdateStatus::MCU_UPDATE_WRITE_FINGERPRINT_TIMEOUT:
    case McuUpdateStatus::MCU_UPDATE_GET_PKG_FILE_FAILED:
    case McuUpdateStatus::MCU_UPDATE_ERASE_MEMORY_FAILED_TIMEOUT:
    case McuUpdateStatus::MCU_UPDATE_ERASE_MEMORY_FAILED:
    case McuUpdateStatus::MCU_UPDATE_REQUEST_DOWNLOAD_TIMEOUT:
    case McuUpdateStatus::MCU_UPDATE_REQUEST_DOWNLOAD_FAILED:
    case McuUpdateStatus::MCU_UPDATE_TRANSFER_DATA_TIMEOUT:
    case McuUpdateStatus::MCU_UPDATE_TRANSFER_DATA_FAILED:
    case McuUpdateStatus::MCU_UPDATE_REQUEST_EXIT_TIMEOUT:
    case McuUpdateStatus::MCU_UPDATE_REQUEST_EXIT_FAILED:
    case McuUpdateStatus::MCU_UPDATE_SIGN_VERIFY_TIMEOUT:
    case McuUpdateStatus::MCU_UPDATE_SIGN_VERIFY_FAILED: {
        UInt8 counter = getUpdateCounter();
        if (counter <= MCU_UPDATE_PRE_PROCES_MAX_RETRY_COUNTER) {
            counter++;
            setUpdateCounter(counter);
            ret = McuUpdateResult::MCU_UPDATE_RESULT_RETRY;
            Log_Warn(m_paraRef.log) << m_printTag << "handleUpgradeResult: do upgrade again!";
        }
        else {
            ret = McuUpdateResult::MCU_UPDATE_RESULT_FAILED;
            Log_Error(m_paraRef.log) << m_printTag << "handleUpgradeResult: counter >= 1, do upgrade failed!";
        }
        Log_Warn(m_paraRef.log) << m_printTag << "handleUpgradeResult: retry counter: " << static_cast<UInt32>(getUpdateCounter());
        break;
    }

    // upgrade failed, do not retry
    case McuUpdateStatus::MCU_UPDATE_SECURITY_ACCESS_2711_FAILED:
    case McuUpdateStatus::MCU_UPDATE_SECURITY_ACCESS_2712_FAILED:
    case McuUpdateStatus::MCU_UPDATE_PROGRAM_DEPEND_CHECK_FAILED: {
        ret = McuUpdateResult::MCU_UPDATE_RESULT_FAILED;
        Log_Debug(m_paraRef.log) << "handleUpgradeResult: 2711 or 2712 failed";
        break;
    }

    // upgrade successed
    case McuUpdateStatus::MCU_UPDATE_SUCCESSED: {
        ret = McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED;
        setUpdateCounter(0);  // reset the retry counter
        Log_Debug(m_paraRef.log) << m_printTag << "handleUpgradeResult: update successed";
        break;
    }
    default:
        break;
    }
    return ret;
}

McuUpdateStatus McuUpdateRequest::mcuUpgradePreProcessInner(const McuUpdateParameters& updateParas)
{
    sessionControlReq();
    UdsResponseType udsRet{UdsResponseType::UDS_RESP_NEGATIVE};
    udsRet = sessionControlRes();
    if (udsRet == UdsResponseType::UDS_RESP_NEGATIVE) {
        return McuUpdateStatus::MCU_UPDATE_SESSION_CONTROL_FAILED;
    }
    else if (udsRet == UdsResponseType::UDS_RESP_TIMEOUT) {
        return McuUpdateStatus::MCU_UPDATE_SESSION_CONTROL_TIMEOUT;
    }
    else {
    }

    securityAccessReq_2711();
    udsRet = securityAccessRes_2711();
    if (udsRet == UdsResponseType::UDS_RESP_NEGATIVE) {
        return McuUpdateStatus::MCU_UPDATE_SECURITY_ACCESS_2711_FAILED;
    }
    else if (udsRet == UdsResponseType::UDS_RESP_TIMEOUT) {
        return McuUpdateStatus::MCU_UPDATE_SECURITY_ACCESS_2711_TIMEOUT;
    }
    else {
    }

    Vector<UInt8> secKey{};
    if (updateParas.getSecKeys(secKey)) {
        securityAccessReq_2712(secKey);
        udsRet = securityAccessRes_2712();
        if (udsRet == UdsResponseType::UDS_RESP_NEGATIVE) {
            return McuUpdateStatus::MCU_UPDATE_SECURITY_ACCESS_2712_FAILED;
        }
        else if (udsRet == UdsResponseType::UDS_RESP_TIMEOUT) {
            return McuUpdateStatus::MCU_UPDATE_SECURITY_ACCESS_2712_TIMEOUT;
        }
        else {
        }
    }
    else {
        Log_Error(m_paraRef.log)
            << m_printTag << "security access get security keys failed";
        return McuUpdateStatus::MCU_UPDATE_SECURITY_ACCESS_2712_FAILED;
    }

    UInt8 programYear{0};
    updateParas.getProgramingYear(programYear);
    UInt8 programMonth{0};
    UInt8 programDay{0};
    String fingerPrint{}; /* PRQA S 3230 EOF #RB_DEVIATION_PJ-W3_qacpp_3230 */
    if (updateParas.getProgramingMonth(programMonth) &&
        updateParas.getProgramingDay(programDay) &&
        updateParas.getFingerPrint(fingerPrint)) {
        writeFingPrintReq(programYear, programMonth, programDay, fingerPrint);
        udsRet = writeFingPrintRes();
        if (udsRet == UdsResponseType::UDS_RESP_NEGATIVE) {
            return McuUpdateStatus::MCU_UPDATE_WRITE_FINGERPRINT_FAILED;
        }
        else if (udsRet == UdsResponseType::UDS_RESP_TIMEOUT) {
            return McuUpdateStatus::MCU_UPDATE_WRITE_FINGERPRINT_TIMEOUT;
        }
        else {
        }
    }
    else {
        Log_Error(m_paraRef.log)
            << m_printTag << "write fingerprint get month or day failed";
        return McuUpdateStatus::MCU_UPDATE_WRITE_FINGERPRINT_FAILED;
    }

    return McuUpdateStatus::MCU_UPDATE_SUCCESSED;
}

McuUpdateResult McuUpdateRequest::mcuUpgradePreProcess(const McuUpdateParameters& updateParas)
{
    McuUpdateStatus status{McuUpdateStatus::MCU_UPDATE_SESSION_CONTROL_FAILED};

pre_process_label:
    status = mcuUpgradePreProcessInner(updateParas);

    McuUpdateResult result{McuUpdateResult::MCU_UPDATE_RESULT_UNKOWN};
    result = handleUpgradeResult(status);
    if (result == McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED) {
        Log_Debug(m_paraRef.log) << m_printTag << "mcuUpgradePreProcess: mcuUpgradePreProcessInner successed";
    }
    else if (result == McuUpdateResult::MCU_UPDATE_RESULT_RETRY) {
        Log_Debug(m_paraRef.log) << m_printTag << "mcuUpgradePreProcess: mcuUpgradePreProcessInner retry";
        /* PRQA S 4000 EOF # RB_DEVIATION_PJ-W3_qacpp_4000 */
        /* PRQA S 4001 EOF # RB_DEVIATION_PJ-W3_qacpp_4001 */
        goto pre_process_label; /*PRQA S 2752 ++*/
    }
    else if (result == McuUpdateResult::MCU_UPDATE_RESULT_FAILED) {
        Log_Error(m_paraRef.log) << m_printTag << "mcuUpgradePreProcess: mcuUpgradePreProcess failed!";
    }
    else {
    }
    return result;
}

/* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
String McuUpdateRequest::GetFileName(const String& filePath)
{
    size_t lastSlash = filePath.find_last_of("/\\");
    if (lastSlash != std::string::npos) {
        return filePath.substr(lastSlash + 1);
    }
    return filePath;
}

McuUpdateStatus McuUpdateRequest::mcuUpgradeSingleHex(String pkgPath)
{
    UdsResponseType udsRet{UdsResponseType::UDS_RESP_NEGATIVE};

    if (bosch::bsw::swupdate::utl::fileExists(pkgPath)) {
        Bool bNewUpgradeFlow{true};
        FileLoader fileLoader;
        std::ignore = fileLoader.LoadFile(pkgPath.c_str());
        HexFileParser_Intel parser(&fileLoader);
        UInt32 fileAddress = parser.GetAddress();  // read hex start address
        UInt32 fileSize = parser.GetVolume();      // read hex total size
        Log_Info(m_paraRef.log) << m_printTag << "upgrade file: " << pkgPath
                                << ", hex size: " << std::hex << fileSize;
        eraseMemoryReq(fileAddress, fileSize);
        udsRet = eraseMemoryRes();
        if (udsRet == UdsResponseType::UDS_RESP_NEGATIVE) {
            return McuUpdateStatus::MCU_UPDATE_ERASE_MEMORY_FAILED;
        }
        else if (udsRet == UdsResponseType::UDS_RESP_TIMEOUT) {
            return McuUpdateStatus::MCU_UPDATE_ERASE_MEMORY_FAILED_TIMEOUT;
        }
        else {
        }

        requestDownloadReq(fileAddress, fileSize);
        udsRet = requestDownloadRes();
        if (udsRet == UdsResponseType::UDS_RESP_NEGATIVE) {
            return McuUpdateStatus::MCU_UPDATE_REQUEST_DOWNLOAD_FAILED;
        }
        else if (udsRet == UdsResponseType::UDS_RESP_TIMEOUT) {
            return McuUpdateStatus::MCU_UPDATE_REQUEST_DOWNLOAD_TIMEOUT;
        }
        else {
        }

        Vector<UInt8> vSendData;
        vSendData.resize(MCU_UPDATE_TRANSFER_DATA_MAX_LEN);
        uint8_t* pData = reinterpret_cast<uint8_t*>(vSendData.data());
        Int32 readSize = parser.GetDataRecord(
            pData,
            MCU_UPDATE_TRANSFER_DATA_MAX_LEN);
        // read data from hex file, reset total pacakge counter, seq counter to init value(1)
        // the first cycle: 0x01-0xff, next cycle: 0x00->0xff
        setSendDataPackagesCounter(1);
        setSendDataSeqCounter(1);

        String fileName = GetFileName(pkgPath);
        UInt32 pkgSendCounter{0};
        UInt32 totalPkgCounter = (fileSize / MCU_UPDATE_TRANSFER_DATA_MAX_LEN) + 1;
        Double lastPercent{0};
        Double curPercent{0};
        Log_Debug(m_paraRef.log) << m_printTag << "fileName: " << fileName << ",total send pkg: " << totalPkgCounter;
        Log_Debug(m_paraRef.log) << m_printTag << "fileName: " << fileName << ", upgrade progress: " << curPercent << "%";
        while (readSize > 0) {
            curPercent = (static_cast<Double>(pkgSendCounter) / static_cast<Double>(totalPkgCounter)) * 100; /*PRQA S 3015 EOF*/
            if ((static_cast<UInt32>(lastPercent) != static_cast<UInt32>(curPercent)) && static_cast<UInt32>(curPercent) % 5 == 0) {
                lastPercent = curPercent;
                Log_Debug(m_paraRef.log) << m_printTag << "fileName: " << fileName
                                         << ", upgrade progress: " << static_cast<UInt32>(curPercent) << "%";
            }
            udsRet = requestTransferDataReq(vSendData, readSize);
            if (bNewUpgradeFlow) {
                bNewUpgradeFlow = false;
            }
            if (udsRet == UdsResponseType::UDS_RESP_NEGATIVE) {
                return McuUpdateStatus::MCU_UPDATE_TRANSFER_DATA_FAILED;
            }
            else if (udsRet == UdsResponseType::UDS_RESP_TIMEOUT) {
                return McuUpdateStatus::MCU_UPDATE_REQUEST_DOWNLOAD_TIMEOUT;
            }
            else {
            }
            readSize = parser.GetDataRecord(pData, MCU_UPDATE_TRANSFER_DATA_MAX_LEN);
            pkgSendCounter++;
        }

        requestTransferExitReq();
        udsRet = requestTransferExitRes();
        if (udsRet == UdsResponseType::UDS_RESP_NEGATIVE) {
            return McuUpdateStatus::MCU_UPDATE_REQUEST_EXIT_FAILED;
        }
        else if (udsRet == UdsResponseType::UDS_RESP_TIMEOUT) {
            return McuUpdateStatus::MCU_UPDATE_REQUEST_EXIT_TIMEOUT;
        }
        else {
        }

        securitySignVerifyReq();
        udsRet = securitySignVerifyRes();
        if (udsRet == UdsResponseType::UDS_RESP_NEGATIVE) {
            return McuUpdateStatus::MCU_UPDATE_SIGN_VERIFY_FAILED;
        }
        else if (udsRet == UdsResponseType::UDS_RESP_TIMEOUT) {
            return McuUpdateStatus::MCU_UPDATE_SIGN_VERIFY_TIMEOUT;
        }
        else {
        }
    }
    else {
        Log_Error(m_paraRef.log) << m_printTag << "mcuUpgradeSingleHex: get update pkg file failed!";
        return McuUpdateStatus::MCU_UPDATE_GET_PKG_FILE_FAILED;
    }

    Log_Debug(m_paraRef.log) << m_printTag << "mcuUpgradeSingleHex: update successed.";
    return McuUpdateStatus::MCU_UPDATE_SUCCESSED;
}

McuUpdateResult McuUpdateRequest::mcuUpgradeProcessing(const McuUpdateParameters& updateParas)
{
    McuUpdateResult ret{McuUpdateResult::MCU_UPDATE_RESULT_UNKOWN};
    Vector<String> vPkgPath{};
    if (updateParas.getUpdatePkgPath(vPkgPath)) {
        Vector<McuUpdateResult> vResults{};
        for (auto& pkgPath : vPkgPath) {  // upgrade for each hexs
            setUpdateCounter(0);          // reset the update counter to 0 for each pkg
            auto status = mcuUpgradeSingleHex(pkgPath);
            auto result = handleUpgradeResult(status);
            if (result ==
                McuUpdateResult::MCU_UPDATE_RESULT_RETRY) {  // retry 1 time for specical case
                Log_Warn(m_paraRef.log) << m_printTag << "mcuUpgradeProcessing: retry upgrade for pkg: " << pkgPath;
                result = mcuUpgradePreProcess(updateParas);
                if (result != McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED) {
                    Log_Error(m_paraRef.log) << m_printTag << "mcuUpgradeProcessing: mcuUpgradePreProcess failed!";
                    return McuUpdateResult::MCU_UPDATE_RESULT_FAILED;
                }

                status = mcuUpgradeSingleHex(pkgPath);
                result = handleUpgradeResult(status);
                if (result != McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED) {
                    Log_Error(m_paraRef.log) << m_printTag << "mcuUpgradeProcessing: retry mcuUpgradeSingleHex failed!";
                    result = McuUpdateResult::MCU_UPDATE_RESULT_FAILED;
                }
            }
            vResults.emplace_back(result);
        }
        UInt8 updateCounter{0};
        UInt8 updateSuccessedCounter{0};
        for (auto& result : vResults) {
            updateCounter++;
            if (result == McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED) {
                Log_Debug(m_paraRef.log) << m_printTag << "mcuUpgradeProcessing: MCU_UPDATE_RESULT_SUCCESSED";
                updateSuccessedCounter++;
            }
            else if (result == McuUpdateResult::MCU_UPDATE_RESULT_FAILED) {
                Log_Debug(m_paraRef.log) << m_printTag << "mcuUpgradeProcessing: MCU_UPDATE_RESULT_FAILED";
            }
            else if (result == McuUpdateResult::MCU_UPDATE_RESULT_RETRY) {
                Log_Debug(m_paraRef.log) << m_printTag << "mcuUpgradeProcessing: MCU_UPDATE_RESULT_RETRY";
            }
            else {
            }
        }
        Log_Debug(m_paraRef.log) << m_printTag << "mcuUpgradeProcessing: total counter: " << static_cast<UInt32>(updateCounter)
                                 << ", successed counter: " << static_cast<UInt32>(updateSuccessedCounter);
        if (updateCounter == updateSuccessedCounter) {
            ret = McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED;
        }
        else {
            ret = McuUpdateResult::MCU_UPDATE_RESULT_FAILED;
        }
    }
    else {
        Log_Error(m_paraRef.log) << m_printTag << "mcuUpgradeProcessing: get update pkg file failed!";
        return McuUpdateResult::MCU_UPDATE_RESULT_FAILED;
    }

    return ret;
}

McuUpdateStatus McuUpdateRequest::mcuUpgradePostProcessInner()
{
    UdsResponseType udsRet{UdsResponseType::UDS_RESP_NEGATIVE};
    programDependencyCheckReq();
    udsRet = programDependencyCheckRes();
    if (udsRet == UdsResponseType::UDS_RESP_NEGATIVE) {
        return McuUpdateStatus::MCU_UPDATE_PROGRAM_DEPEND_CHECK_FAILED;
    }
    else if (udsRet == UdsResponseType::UDS_RESP_TIMEOUT) {
        return McuUpdateStatus::MCU_UPDATE_PROGRAM_DEPEND_CHECK_TIMEOUT;
    }
    else {
    }
    return McuUpdateStatus::MCU_UPDATE_SUCCESSED;
}

McuUpdateResult McuUpdateRequest::mcuUpgradePostProcess()
{
    McuUpdateStatus status{McuUpdateStatus::MCU_UPDATE_SESSION_CONTROL_FAILED};
    status = mcuUpgradePostProcessInner();

    McuUpdateResult result{McuUpdateResult::MCU_UPDATE_RESULT_UNKOWN};
    result = handleUpgradeResult(status);
    if (result == McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED) {
        Log_Debug(m_paraRef.log) << m_printTag << "upgrade progress: 100%";
        Log_Info(m_paraRef.log) << m_printTag << "doMcuUpgrade: mcuUpgradePostProcess successed!";
    }
    else {
        Log_Error(m_paraRef.log) << m_printTag << "doMcuUpgrade: mcuUpgradePostProcess failed!";
        result = McuUpdateResult::MCU_UPDATE_RESULT_FAILED;
    }
    return result;
}

McuUpdateResult McuUpdateRequest::doMcuUpgrade(const McuUpdateParameters& updateParas)
{
    McuUpdateResult result{McuUpdateResult::MCU_UPDATE_RESULT_UNKOWN};
    result = mcuUpgradePreProcess(updateParas);
    if (result != McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED) {
        Log_Error(m_paraRef.log) << m_printTag << "doMcuUpgrade: mcuUpgradePreProcess failed!";
        return McuUpdateResult::MCU_UPDATE_RESULT_FAILED;
    }

    result = mcuUpgradeProcessing(updateParas);
    if (result != McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED) {
        Log_Error(m_paraRef.log) << m_printTag << "doMcuUpgrade: mcuUpgradeProcessing failed!";
        return McuUpdateResult::MCU_UPDATE_RESULT_FAILED;
    }

    result = mcuUpgradePostProcess();
    if (result != McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED) {
        Log_Error(m_paraRef.log) << m_printTag << "doMcuUpgrade: mcuUpgradePostProcess failed!";
        return McuUpdateResult::MCU_UPDATE_RESULT_FAILED;
    }

    return McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED;
}

void McuUpdateRequest::printResCodeString(UdsResponseType type, const String& printTag)
{
    const std::lock_guard<std::mutex> lock(m_mutexPrintLog);
    std::stringstream sstream;
    if (UdsResponseType::UDS_RESP_POSITIVE == type) {
        // sstream << m_printTag << " " << printTag << ": positive response";
    }
    else if (UdsResponseType::UDS_RESP_NEGATIVE == type) {
        sstream << m_printTag << " " << printTag << ": negative response";
    }
    else if (UdsResponseType::UDS_RESP_TIMEOUT == type) {
        sstream << m_printTag << " " << printTag << ": get response timeout";
    }
    else {
    }
    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
    Log_Debug(m_paraRef.log) << sstream.str();
}

void McuUpdateRequest::setUpdateCounter(UInt8 num)
{
    const std::lock_guard<std::mutex> lock(m_mutexSetCounter);
    m_updateCounter = num;
}

UInt8 McuUpdateRequest::getUpdateCounter() const { return m_updateCounter; }

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
