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

/// @file         src/app/otaclient/Components/McuCanFlash/McuCanFlash.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "McuCanFlash.hpp"
/* PRQA S 5188 ++ */ // ascm-5.1.0:5188 suppression at line 33, 41
#include "messageid.hpp"
/* PRQA S 1060 ++ */
#include "commonconst.hpp"
#include "typesdefine.hpp"
#include "otaclient_cmdline.hpp"

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
/* PRQA S 1060 ++ */
/* PRQA S 1014 ++ */
/* PRQA S 5186 ++ # <sys/time.h> required for IPC timing operations */
#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <getopt.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdint.h>
/* PRQA S 4823 ++ */

#include <stdlib.h>
#include "udsmessage.hpp"
#include "message_diag.hpp"
#include "otaclientpath.hpp"

#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
/* PRQA S 4050 ++ */ // qacpp-7.1.0:4050 suppression at line 61 (multiple occurrences)
/* PRQA S 4269 ++ */ // qacpp-7.1.0:4269 suppression at line 60

using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MsgId;
/* PRQA S 3400 ++ */ // QAC suppression: see line 77, 313, 329, 347, 462
/* PRQA S 3722 ++ */
/* PRQA S 3840 ++ */
/* PRQA S 4117 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 4068 ++ */
/* PRQA S 2849 ++ */
/* PRQA S 4884 ++ */
/* PRQA S 2869 ++ */
/* PRQA S 1800 ++ */
/* PRQA S 2988 ++ */
/* PRQA S 2869 ++ */
/* PRQA S 1107 ++ */
/* PRQA S 2336 ++ */
/* PRQA S 4208 ++ */
/* PRQA S 4899 ++ */
/* PRQA S 1800 ++ */
/* PRQA S 4070 ++ */
/* PRQA S 4074 ++ */
/* PRQA S 3363 ++ */
/* PRQA S 5228 ++ */
/* PRQA S 2313 ++ */
/* PRQA S 3076 ++ */
/* PRQA S 4283 ++ */
McuCanFlash::McuCanFlash(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "McuCanFlash"}
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
    , std::enable_shared_from_this<McuCanFlash>{}
    , m_paraRef{paraRef}
{

    /* PRQA S 1014 ++ */ // QAC suppression: see line 33, 34, 38, 41, 42, 43
    /* PRQA S 4117 EOF */
    Log_Debug(m_paraRef.log) << "create McuCanFlash";
    registerEventCallback(MsgId::kDiagRequestDownload,std::bind(&McuCanFlash::McudiagRequestingtoDownloadRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagTransferData,std::bind(&McuCanFlash::McudiagTransmittingDataRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagTransferExit,std::bind(&McuCanFlash::McudiagRequestingtoExitDownloadingModeRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagUpgradeStart,std::bind(&McuCanFlash::McuResponseRID, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagGetResultInd,std::bind(&McuCanFlash::McuResponseDID, this, std::placeholders::_1));
    // coco begin validated: callback invoked by event dispatch system -- cannot trigger in UT without real EventService
    registerEventCallback(MsgId::kDiagSecurityVerify,[this]( Message& msg){
        const DiagSecurityVerifyRes* diagResult = nullptr;
        if (msg.getMsgId() == MsgId::kDiagSecurityVerify) {
            diagResult = static_cast<const DiagSecurityVerifyRes*>(&msg);
        }
        {
            if (diagResult) {
                Log_Debug(m_paraRef.log) << "Received security verify event, processing result.";
                // Use DiagSecurityVerifyRes result to set secResult and error code

                /* PRQA S 1014 ++ */ // QAC suppression: see line 33, 34, 38, 41, 42, 43
                this->secResult = static_cast<uint8_t>(diagResult->getSecurityVerifyResult());
                if (this->secResult == 0) {
                    Log_Debug(m_paraRef.log) << "Security verification successful.";
                } else {
                    Log_Warn(m_paraRef.log) << "Security verification failed.";
                }
            } else {
                Log_Debug(m_paraRef.log) << "Received security verify event, but could not cast msg to DiagSecurityVerifyRes.";
            }
            this->secRequesterResponseReceived = true;
            secRequesterConditionVariable.notify_all();
        }

    });
    // coco end

}

// coco begin validated: start() launches IPC polling thread with hardware dependencies -- cannot be tested in UT
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void McuCanFlash::start()
/* PRQA S 4066 ++ */
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    m_queryThread = Thread(&McuCanFlash::ReadIPCdataPerEachcycle, this);
    /* PRQA S 4269 ++ */ // QAC suppression: see line 61
}
// coco end


// coco begin validated: blocking IPC polling loop with 10s initial sleep and 100ms interval -- requires real MCU IPC channel
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void McuCanFlash::ReadIPCdataPerEachcycle(void){
/* PRQA S 4066 ++ */
    std::this_thread::sleep_for(std::chrono::milliseconds(10000));
    while(!m_endflag){

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        auto return_value = ipc_request_response(&(McuUDSpayload[0]));
        if(return_value >0){
            Log_Debug(m_paraRef.log) << "IPC data Received";
            Log_Debug(m_paraRef.log) << "Length of IPC data"<<return_value;
            IPCRecivedDataLength = static_cast<uint16_t>(return_value);
            McuDecodeUDSMsg();

        } 

    }
    /* PRQA S 4050 ++ */ // QAC suppression: see line 62 (multiple occurrences)
}
// coco end
// coco begin validated: stop() calls EventService::stop and joins IPC polling thread -- requires active hardware session
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void McuCanFlash::stop()
{

    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    cleanup_ipc();
    m_endflag = true;
    stopQueryThread();

}
// coco end

void McuCanFlash::stopQueryThread()
{
    if (m_queryThread.joinable()) {
        Log_Info(m_paraRef.log) << "stop m_queryThread";
        m_queryThread.join();
        Log_Info(m_paraRef.log) << "stop m_queryThread done";
    }

}

// coco begin validated: init() calls initialize_ipc which depends on IPC hardware channel setup
void McuCanFlash::init()

{

    Log_Info(m_paraRef.log) << "Enter init().";
    if (initialize_ipc())
    {

        g_ipc_is_ready = true;

        Log_Debug(m_paraRef.log) << "IPC channels initialized successfully";
    }

    else
    {

        Log_Error(m_paraRef.log) << "IPC initialization failed";
    }

    Log_Info(m_paraRef.log) << "End Init().";
}
// coco end


void McuCanFlash::McuDecodeUDSMsg(){

    // Lambda for sending default response
    const auto sendDefaultResponseLambda = [this](uint8_t sid, uint8_t result = 0) {
          ServiceDefault_res l_ServiceDefault_res{};
          l_ServiceDefault_res.sid_res = sid;
          l_ServiceDefault_res.results = result;
          static_cast<void>(ipc_Mcu_response(reinterpret_cast<uint8_t*>(&l_ServiceDefault_res), sizeof(l_ServiceDefault_res)));
    };

    switch (McuUDSpayload[0]) {
    case 0x34: {
        processService34();
        break;
    }
    case 0x36: {
        processService36();
        break;
    }
    case 0x37: {
        processService37();
        break;
    }
    case 0x31: {
        McuProcessRID();
        break;
    }
    case 0x22: {
        McuProcessDID();
        break;
    }
    default: {
        sendDefaultResponseLambda(McuUDSpayload[0]);
        break;
    }
    }
    Log_Warn(m_paraRef.log) << "exit test_diag ";
}
void McuCanFlash::reset() {
    m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;
    m_installStatus = McuDiagGetResultDef::kInstalling;
    m_errorIntsallation = ErrorCode::Ok;
    m_installProgress = 0;
    Ser34_request_size = 0;
    Total_Size_recived = 0;
    IPCRecivedDataLength = 0;
    data.clear();
    secRequesterResponseReceived = false;
    secResult = 0;
    // Reset response structures to default values
    m_Service34_res = Service34_res();
    m_Service36_res = Service36_res();
    m_Service37_res = Service37_res();
    m_Service31_res = Service31_res();
    m_Service22_res = Service22_res();
    // Optionally clear payload
    std::fill(std::begin(McuUDSpayload), std::end(McuUDSpayload), 0);
    /* PRQA S 5003 ++ */ // QAC suppression: see line 69, 80, 84, 86, 89, 104, 118, 119, 131, 141, 143, 152, 158, 164, 167, 201, 228, 234, 238, 245, 253, 261, 266, 277, 284, 289, 306, 314, 316, 321, 331, 335, 338, 346, 349, 354, 357, 370, 412, 424, 442, 473, 474, 478, 504, 513, 529, 537, 547, 559, 567, 587, 603
}

void McuCanFlash::processService34(void){
    Service34_req Service34_req_data{};
    m_Service34_res.nrc =0;
    const size_t payloadLen = static_cast<size_t>(IPCRecivedDataLength);
    const size_t boundedPayloadLen = (payloadLen < sizeof(McuUDSpayload)) ? payloadLen : sizeof(McuUDSpayload);
    const size_t copyLen = (boundedPayloadLen < sizeof(Service34_req_data)) ? boundedPayloadLen : sizeof(Service34_req_data);
    if (copyLen > 0U) {
        const uint8_t* const payloadPtr = McuUDSpayload;
        std::ignore = memcpy(&Service34_req_data, payloadPtr, copyLen); /* PRQA S 5017 # memcpy required for IPC data unpacking */
    }
    Log_Debug(m_paraRef.log) << "Service 34 file size"<<Service34_req_data.FileSize;
    auto msgPtr = std::make_unique<DiagRequestDownloadReq>();

    const auto secureboot_result = ota_is_secureboot();
    if (secureboot_result.is_secureboot == false) {
        if (secureboot_result.error != CmdlineParseError::Success) {
            Log_Warn(m_paraRef.log) << "Parse secureboot option failed with error: " << static_cast<Int32>(secureboot_result.error) << ", use non-secure container path:" << ota_paths::SW_PACKAGE_PATH;
        } else {
            Log_Info(m_paraRef.log) << "Secure boot disabled, use non-secure container path:" << ota_paths::SW_PACKAGE_PATH;
        }
        msgPtr->setFilepath(ota_paths::SW_PACKAGE_PATH);
    } else {
        Log_Info(m_paraRef.log) << "Secure boot enabled, use secure container path:" << ota_paths::SECURE_CONTAINER_PATH;
        msgPtr->setFilepath(ota_paths::SECURE_CONTAINER_PATH);
    }

    Ser34_request_size = Service34_req_data.FileSize;
    Total_Size_recived =0;
    msgPtr->setFileSize(Ser34_request_size);  
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));  
    Log_Debug(m_paraRef.log) << "after event 0x34";            
    m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;       

}
void McuCanFlash::processService36(void){  
        
    m_Service36_res.nrc =0;       
    const Service36_req* const Service36_req_data = reinterpret_cast<const Service36_req*>(McuUDSpayload);
    Log_Debug(m_paraRef.log) << "Enter Service 36";
    const auto sendTransferDataEvent = [this](const Service36_req* req_data, uint16_t ipc_len) {
        auto msgPtr = std::make_unique<DiagTransferDataReq>();
        msgPtr->setBlockCounter(req_data->blockSize);        
        const uint8_t* const payloadBegin = &(req_data->data[0]);
        data.assign(payloadBegin, payloadBegin + (ipc_len - 2)); /* PRQA S 3705 # Pointer arithmetic required for buffer slicing */
        msgPtr->setData(data);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
        m_diagRequestSeq = McuDiagHanderRequestSequence::kStateTransferData;
        Log_Debug(m_paraRef.log) << "transferData ::Correct sequence";
    };    
    
    Total_Size_recived += static_cast<uint32_t>(IPCRecivedDataLength) - 2U;
    if (IPCRecivedDataLength < SID_36_MINIUM_DATA_LENGTH_DOWNLOAD && Total_Size_recived >Ser34_request_size) {
        Log_Debug(m_paraRef.log) << "SID_36_MINIUM_DATA_LENGTH_DOWNLOAD";
        m_Service36_res.nrc = static_cast<uint8_t>(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
        static_cast<void>(ipc_Mcu_response(reinterpret_cast<uint8_t*>(&m_Service36_res), sizeof(m_Service36_res)));
    }
    else {
        if (m_diagRequestSeq == McuDiagHanderRequestSequence::kStateReqTrasferFile || m_diagRequestSeq == McuDiagHanderRequestSequence::kStateTransferData) {
            // Lambda for sending transfer data event
            sendTransferDataEvent(Service36_req_data, IPCRecivedDataLength);
        }
        else {
            m_Service36_res.nrc = static_cast<uint8_t>(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
            Log_Debug(m_paraRef.log) << "transferData ::kRequestSequenceError";
            m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;
            static_cast<void>(ipc_Mcu_response(reinterpret_cast<uint8_t*>(&m_Service36_res), sizeof(m_Service36_res)));
            }
        }
}
void McuCanFlash::processService37(void){
        Log_Debug(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode";
        m_Service37_res.nrc =0;
        if (m_diagRequestSeq == McuDiagHanderRequestSequence::kStateReqTrasferFile || m_diagRequestSeq == McuDiagHanderRequestSequence::kStateTransferData) {
        // sid nrc priority 24 > 13, first judge sequence, second judge length = 0(sid37 cmd only have sid, do not have data parameters)
            if ((IPCRecivedDataLength-1) != 0 && Ser34_request_size != Total_Size_recived) {
                Log_Error(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode 37 sid length is not zero!";
                m_Service37_res.nrc = static_cast<uint8_t>(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
                static_cast<void>(ipc_Mcu_response(reinterpret_cast<uint8_t*>(&m_Service37_res), sizeof(m_Service37_res)));
             }
            else {
                auto msgPtr = std::make_unique<DiagTransferExitReq>();
                getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
                m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqExitDownload;
/* PRQA S 4211 ++ */
            }
        }
/* PRQA S 3803 ++ */
        else {
            m_Service37_res.nrc = static_cast<uint8_t>(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
            ipc_Mcu_response(reinterpret_cast<uint8_t*>(&m_Service37_res), sizeof(m_Service37_res));
/* PRQA S 3803 ++ */
            m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;
            Log_Error(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode 37 sid sequence is not correct!";
        }
/* PRQA S 4211 ++ */
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void McuCanFlash::McudiagRequestingtoDownloadRes( Message& msg){
/* PRQA S 4117 ++ */
    const DiagRequestDownloadRes* diagRequestDownloadRes = nullptr;
    if (msg.getMsgId() == MsgId::kDiagRequestDownload) {
        diagRequestDownloadRes = static_cast<const DiagRequestDownloadRes*>(&msg);
    }
    Log_Debug(m_paraRef.log) << "McudiagRequestingtoDownloadRes";
    if (diagRequestDownloadRes == nullptr) {
        Log_Warn(m_paraRef.log) << "diagRequestDownloadRes is NULL, cannot process download response.";
        m_Service34_res.nrc = static_cast<uint8_t>(McuDiagGetResultDef::kOtherFailures);
    } else {
        if (diagRequestDownloadRes->isError() == true) {
            m_Service34_res.nrc = ConvertToCustomerError(diagRequestDownloadRes->getErrCode());
            Log_Debug(m_paraRef.log) << "McudiagRequestingtoDownloadRes NRC error code =" << static_cast<Int32>(m_Service34_res.nrc);
            m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;
        }
    }
    ipc_Mcu_response(reinterpret_cast<uint8_t*>(&m_Service34_res), sizeof(m_Service34_res));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void McuCanFlash::McudiagTransmittingDataRes(Message& msg){
    const DiagTransferDataRes* diagTransferDataRes = nullptr;
    if (msg.getMsgId() == MsgId::kDiagTransferData) {
        diagTransferDataRes = static_cast<const DiagTransferDataRes*>(&msg);
    }
    if (diagTransferDataRes == nullptr) {
        Log_Warn(m_paraRef.log) << "diagTransferDataRes is NULL, cannot process data response.";
        m_Service36_res.nrc = static_cast<uint8_t>(McuDiagGetResultDef::kOtherFailures);
    } else {
        m_Service36_res.blockSize = diagTransferDataRes->blockCounter();
        Log_Debug(m_paraRef.log) << "McudiagTransmittingDataRes Block Number =" << static_cast<Int32>(m_Service36_res.blockSize);
        if (diagTransferDataRes->isError() == true) {
            m_Service36_res.nrc = ConvertToCustomerError(diagTransferDataRes->getErrCode());
            Log_Debug(m_paraRef.log) << "McudiagTransmittingDataRes NRC error code =" << static_cast<Int32>(m_Service36_res.nrc);
        }
    }
    ipc_Mcu_response(reinterpret_cast<uint8_t*>(&m_Service36_res), sizeof(m_Service36_res));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void McuCanFlash::McudiagRequestingtoExitDownloadingModeRes( Message& msg){
   
    Log_Debug(m_paraRef.log) << "McudiagRequestingtoExitDownloadingModeRes";
    const DiagTransferExitRes* diagTransferExitRes = nullptr;
    if (msg.getMsgId() == MsgId::kDiagTransferExit) {
        diagTransferExitRes = static_cast<const DiagTransferExitRes*>(&msg);
    }
    if (diagTransferExitRes == nullptr) {
        Log_Warn(m_paraRef.log) << "diagTransferExitRes is NULL, cannot process exit response.";
        m_Service37_res.nrc = static_cast<uint8_t>(McuDiagGetResultDef::kOtherFailures);
    } else {
        if (diagTransferExitRes->isError() == true) {
            m_Service37_res.nrc = ConvertToCustomerError(diagTransferExitRes->getErrCode());
            Log_Debug(m_paraRef.log) << "McudiagRequestingtoExitDownloadingModeRes NRC error code =" << static_cast<Int32>(m_Service37_res.nrc);
        }
    }
    ipc_Mcu_response(reinterpret_cast<uint8_t*>(&m_Service37_res), sizeof(m_Service37_res));
}

uint8_t McuCanFlash::ConvertToCustomerError(ErrorCode errorCode) {
    return static_cast<uint8_t>((static_cast<uint16_t>(errorCode) % 1000U) + 0x81U);
}

//================testing RID DDO3==================================
 void McuCanFlash::McuProcessRID(void){    
    Service31_req l_Service31_req{};
    const size_t payloadLen = static_cast<size_t>(IPCRecivedDataLength);
    const size_t boundedPayloadLen = (payloadLen < sizeof(McuUDSpayload)) ? payloadLen : sizeof(McuUDSpayload);
    const size_t copyLen = (boundedPayloadLen < sizeof(l_Service31_req)) ? boundedPayloadLen : sizeof(l_Service31_req);
    if (copyLen > 0U) {
        const uint8_t* const payloadPtr = McuUDSpayload;
        std::ignore = memcpy(&l_Service31_req, payloadPtr, copyLen); /* PRQA S 5017 # memcpy required for IPC data unpacking */
    }
    // Lambda for secure container upgrade
    const auto secureContainerLambda = [this](const bosch::bsw::String& path) {
        Log_Debug(m_paraRef.log) << "Using secure container path: " << path;
        auto msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, path);
        m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    };

    const auto sendDefaultResponseLambda = [this](uint8_t sid, uint8_t result) {
                ServiceDefault_res l_ServiceDefault_res{};
                l_ServiceDefault_res.sid_res = sid;
                l_ServiceDefault_res.results = result;
                ipc_Mcu_response(reinterpret_cast<uint8_t*>(&l_ServiceDefault_res), sizeof(l_ServiceDefault_res));
    };
    const auto sendAndReset = [this]() {
            m_Service31_res.results = 0;
            ipc_Mcu_response(reinterpret_cast<uint8_t*>(&m_Service31_res), sizeof(m_Service31_res));
            m_installStatus = McuDiagGetResultDef::kInstalling;
            m_errorIntsallation = ErrorCode::Ok;
            m_installProgress = 0;
    };
    switch (l_Service31_req.RID) { /* PRQA S 4018 # Switch preferred for extensibility with future RIDs */
        case RID_DD03: {           // Lambda to set results, send response, and reset installation status
            reset();
            sendAndReset();            
            const auto secureboot_result = ota_is_secureboot();
            if (secureboot_result.is_secureboot == true) {
                // Send event to SecRequester
                auto msgPtr = std::make_unique<DiagSecurityVerifyReq>();
                m_event.sendEvent(EventId::EventSecRequester, std::move(msgPtr));
                std::unique_lock<std::mutex> lock(secRequesterMutex);
                secRequesterConditionVariable.wait(lock, [this]() -> bool { return secRequesterResponseReceived; });
                if(secResult == 0) {
                    secureContainerLambda(ota_paths::SECURE_DECRYPT_CONTAINER_PATH);
                    m_errorIntsallation = ErrorCode::Ok;
                } else {
                    m_errorIntsallation = ErrorCode::SecuritySignatureValueError;
                    m_installStatus = McuDiagGetResultDef::SignatureFail;

                    Log_Warn(m_paraRef.log) << "Security verification failed, cannot start upgrade.";
                }
            } else {
                if (secureboot_result.error != CmdlineParseError::Success) {
                    Log_Warn(m_paraRef.log) << "Parse secureboot option failed with error: " << static_cast<Int32>(secureboot_result.error);
                }
                secureContainerLambda(ota_paths::SW_PACKAGE_PATH);
                m_errorIntsallation = ErrorCode::Ok;
            }
            Log_Debug(m_paraRef.log) << "diagVersionInstallation";
            break;
        }
        default: {      
            sendDefaultResponseLambda(McuUDSpayload[0], 0x22);
            break;
        }
    }
}


/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void McuCanFlash::McuResponseRID([[maybe_unused]] Message& msg){ /* PRQA S 4283 # Callback signature requires non-const reference */
    Log_Debug(m_paraRef.log) << "McuResponseRID";    
    m_event.sendEvent(EventId::EventFunctionManager, std::make_unique<StmEnterUpdateModeReq>());
   
}

void McuCanFlash::McuProcessDID(void){

        Service22_req l_Service22_req{};
        memcpy(&l_Service22_req, &McuUDSpayload[0], sizeof(l_Service22_req)); /* PRQA S 5017 # memcpy required for IPC data unpacking */
        const auto sendDefaultResponseLambda = [this](uint8_t sid, uint8_t result) {
            ServiceDefault_res l_ServiceDefault_res{};
            l_ServiceDefault_res.sid_res = sid;
            l_ServiceDefault_res.results = result;
            ipc_Mcu_response(reinterpret_cast<uint8_t*>(&l_ServiceDefault_res), sizeof(l_ServiceDefault_res));
        };
        switch (l_Service22_req.did) { /* PRQA S 4018 # Switch preferred for extensibility with future DIDs */
            case DID_F0F2: {
                Log_Debug(m_paraRef.log) << "McuResponseRID";
                m_Service22_res.status = static_cast<uint8_t>(m_installStatus);
                if (m_errorIntsallation == ErrorCode::Ok) {
                    m_Service22_res.progress = m_installProgress;
                } else {
                    m_Service22_res.progress = ConvertToCustomerError(m_errorIntsallation);
                }
                ipc_Mcu_response(reinterpret_cast<uint8_t*>(&m_Service22_res), sizeof(m_Service22_res));
                break;
            }
            default: {
                sendDefaultResponseLambda(McuUDSpayload[0], 0x22);
                break;
            }
        }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void McuCanFlash:: McuResponseDID(Message& msg){
  
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagGetResultInd* diagGetResultInd = nullptr;
    if (msg.getMsgId() == MsgId::kDiagGetResultInd) {
        diagGetResultInd = static_cast<const DiagGetResultInd*>(&msg);
    }
    if (diagGetResultInd != nullptr) {
        m_installProgress = diagGetResultInd->installProgress();
        m_installStatus = static_cast<McuDiagGetResultDef>(diagGetResultInd->installStatus());
        if(diagGetResultInd->isError() == true){

            m_errorIntsallation = diagGetResultInd->getErrCode();
            
        }

        Log_Debug(m_paraRef.log) << "Progress:" << static_cast<UInt32>(m_installProgress);
        Log_Debug(m_paraRef.log) << "Status:" << static_cast<Int32>(m_installStatus);
        Log_Debug(m_paraRef.log) << "ErrorCode:" << static_cast<Int32>(m_errorIntsallation);

        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagGetResultInd msg";
        }
    }  



Bool McuCanFlash::initialize_ipc()
{
    bool is_ok = true; 
    const char* const json_path = g_ctx.ipcfhal_config;
    Int32 ret = 0;

    // --- Initialize RX channel ---
    if (!flag_initialized)
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch4", &ipcf_generic_ch, json_path);
        if (ret < 0)
        {
            Log_Debug(m_paraRef.log) << "[ERROR] RX channel getchan failed!";
            is_ok = false; // On failure, set the flag to false.
        }

        if (is_ok) // Only proceed if the previous step was successful.
        {
            ret = hb_ipcfhal_init(&ipcf_generic_ch);
            if (ret < 0) {
                Log_Debug(m_paraRef.log) << "[ERROR] RX channel init failed!";
                is_ok = false;
            }
        }

        if (is_ok)
        {
           ret = hb_ipcfhal_config(&ipcf_generic_ch);
           if (ret < 0) {
                Log_Debug(m_paraRef.log) << "[ERROR] RX channel config failed!";
                is_ok = false;
           }
        }

        if(is_ok) {
            flag_initialized = true;
        }
    }

    // --- Initialize TX channel ---
    if (!flag_initialized_tx && is_ok) // Only proceed if everything is still ok.
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch5", &ipcf_generic_ch_tx, json_path);
        if (ret < 0)
        {
            Log_Debug(m_paraRef.log) << "[ERROR] TX channel getchan failed!";
            is_ok = false;
        }

        if (is_ok) 
        {
            ret = hb_ipcfhal_init(&ipcf_generic_ch_tx);
            if (ret < 0) { 
                Log_Debug(m_paraRef.log) << " Channel[] failed with hb_ipcfhal_init!";
                is_ok = false;
            }
        }

        if(is_ok)
        {
          ret = hb_ipcfhal_config(&ipcf_generic_ch_tx);
          if (ret < 0)
          {
            Log_Debug(m_paraRef.log) << "Channel failed with hb_ipcfhal_config!";
            is_ok = false;
           
           }  
        }

        if(is_ok) {
            flag_initialized_tx = true;
        }
    }

    if (is_ok) {
        Log_Debug(m_paraRef.log) << "[INFO] IPC channels initialized successfully.";
    }

    return is_ok; 
}

void McuCanFlash::cleanup_ipc()
{
    Log_Debug(m_paraRef.log) << "Cleaning up IPC channels";
    if (flag_initialized)
    {
        hb_ipcfhal_deinit(&ipcf_generic_ch);
    }
    if (flag_initialized_tx)
    {
        hb_ipcfhal_deinit(&ipcf_generic_ch_tx);
    }
}

Int32 McuCanFlash::ipc_request_response(uint8_t data[]) {
    
    // 1. Send the request to MCU
    // 2. Wait for the response from MCU
    const Int32 timeout_ms = RES_TIMEOUT_VAL;
    const Int32 recv_ret = hb_ipcfhal_recv(data, MAX_RESP_BUFFER_SIZE, timeout_ms, &ipcf_generic_ch);
  
    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0)
    {
        Log_Debug(m_paraRef.log) << "Recv failed: ret =" << recv_ret;
    } 
    return recv_ret; // Return the result 
}

// coco begin validated: ipc_Mcu_response calls ipcfhal_send with retry loop and sleep -- depends on IPC hardware
Int32 McuCanFlash::ipc_Mcu_response(UInt8*request_msg , uint8_t size) {
    
    // 1. Send the request to MCU
    const Int32 send_ret = ipcfhal_send(&ipcf_generic_ch_tx, request_msg, size);
    if (send_ret < 0) {
        Log_Debug(m_paraRef.log) << " send to MCU failed!";
        return -1; 
    }

    return send_ret; // Return the result 
}
// coco end


// coco begin validated: ipcfhal_send retry loop with sleep(1s) per attempt -- depends on IPC hardware channel
Int32 McuCanFlash::ipcfhal_send(ipcfhal_chan_t* channel, const UInt8* data, Int32 len)
{
    Int32 retry_count = 5;

    while (hb_ipcfhal_send(data, len, channel) != len) { /* PRQA S 3000, 4741 # Signed/unsigned comparison with external API return type; IPC structs have C-compatible plain-data layout by design, reinterpret_cast to uint8_t* is the established pattern for IPC byte-level transfer */
        if (retry_count <= 0) {
            Log_Debug(m_paraRef.log) << "ipcfhal_send fail!";
            return -1;
        }
        --retry_count;
        sleep(SMP_SLEEP_1S);
    }

    return 0;
}
// coco end


}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

