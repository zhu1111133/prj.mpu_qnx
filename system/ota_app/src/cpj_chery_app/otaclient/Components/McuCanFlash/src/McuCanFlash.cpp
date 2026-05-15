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
#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <getopt.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdint.h>
#include <cctype>
/* PRQA S 4823 ++ */
/* PRQA S 1061 ++ */ // qacpp-7.1.0:1061 suppression at line 41, 43

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cstring>
#include <tuple>
#include "udsmessage.hpp"
#include "message_diag.hpp"
#include "otaclientpath.hpp"
#include "dup/api_drive.h"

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
    registerEventCallback(MsgId::kDiagReadDidByMcu,std::bind(&McuCanFlash::McuReadDidReqFromDiagProvider, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagSecurityVerify,[this]( Message& msg){
        // Proper dynamic cast for msg
        const auto diagResult = dynamic_cast<DiagSecurityVerifyRes*>(&msg);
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

}

void McuCanFlash::start()
/* PRQA S 4066 ++ */
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    m_queryThread = Thread(&McuCanFlash::ReadIPCdataPerEachcycle, this);
    /* PRQA S 4269 ++ */ // QAC suppression: see line 61
}


void McuCanFlash::ReadIPCdataPerEachcycle(void){
/* PRQA S 4066 ++ */
    std::this_thread::sleep_for(std::chrono::milliseconds(10000));
    while(!m_endflag){

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        auto return_value = ipc_request_response(McuUDSpayload); 
        if(return_value >0){
            Log_Debug(m_paraRef.log) << "IPC data Received";
            Log_Debug(m_paraRef.log) << "Length of IPC data"<<return_value;
            IPCRecivedDataLength = uint16_t( return_value);
            McuDecodeUDSMsg();

        } 

    }
    /* PRQA S 4050 ++ */ // QAC suppression: see line 62 (multiple occurrences)
}
void McuCanFlash::stop()
{

    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    cleanup_ipc();
    m_endflag = true;
    stopQueryThread();

}

void McuCanFlash::stopQueryThread()
{
    if (m_queryThread.joinable()) {
        Log_Info(m_paraRef.log) << "stop m_queryThread";
        m_queryThread.join();
        Log_Info(m_paraRef.log) << "stop m_queryThread done";
    }

}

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


void McuCanFlash::McuDecodeUDSMsg(){
    switch (McuUDSpayload[0]) {
     case 0x34 :
         processService34();
         break;
     case 0x36 :
         processService36();
         break;
     case 0x37 :
         processService37();
         break;
     case 0x31 :
         McuProcessRID();
         break;
     case 0x22 :
         McuProcessDID();
         break;
     case 0x2e :
         McuProcessWriteDID();
         break;
     case 0x62 :
         McuProcessDIDResponse();
         break;
     default :
         break;
    }
    Log_Warn(m_paraRef.log) << "exit test_diag ";
}
void McuCanFlash::reset() {
    m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;
    m_installStatus = McuDiagGetResultDef::kInstalling;
    m_errorInstallation = ErrorCode::Ok;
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
    Service34_req Service34_req_data;
    m_Service34_res.nrc =0;
    memcpy(&Service34_req_data, &McuUDSpayload[0],IPCRecivedDataLength);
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
    /* PRQA S 4117 ++ */ // QAC suppression: see line 77, 174, 254, 375, 381, 487
    Total_Size_recived =0;
    msgPtr->setFileSize(Ser34_request_size);  
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));  
    Log_Debug(m_paraRef.log) << "after event 0x34";            
    m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;       

}
void McuCanFlash::processService36(void){  
        
    m_Service36_res.nrc =0;       
    const Service36_req* Service36_req_data = reinterpret_cast<const Service36_req*>(McuUDSpayload); 
	Log_Debug(m_paraRef.log) << "Enter Service 36";   
    auto sendTransferDataEvent = [this](const Service36_req* req_data, uint16_t ipc_len) {
        auto msgPtr = std::make_unique<DiagTransferDataReq>();
        msgPtr->setBlockCounter(req_data->blockSize);
        data.assign(req_data->data, req_data->data + (ipc_len - 2));
        msgPtr->setData(data);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
        m_diagRequestSeq = McuDiagHanderRequestSequence::kStateTransferData;
        Log_Debug(m_paraRef.log) << "transferData ::Correct sequence";
    };    
    
    Total_Size_recived += IPCRecivedDataLength-2;
    if (IPCRecivedDataLength < SID_36_MINIUM_DATA_LENGTH_DOWNLOAD && Total_Size_recived >Ser34_request_size) {
        Log_Debug(m_paraRef.log) << "SID_36_MINIUM_DATA_LENGTH_DOWNLOAD";
        m_Service36_res.nrc= uint8_t(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
        ipc_Mcu_response((uint8_t*) &m_Service36_res, sizeof(m_Service36_res));
    }
    else {
        if (m_diagRequestSeq == McuDiagHanderRequestSequence::kStateReqTrasferFile || m_diagRequestSeq == McuDiagHanderRequestSequence::kStateTransferData) {
            // Lambda for sending transfer data event
            sendTransferDataEvent(Service36_req_data, IPCRecivedDataLength);
        }
        else {
            m_Service36_res.nrc= uint8_t(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
            Log_Debug(m_paraRef.log) << "transferData ::kRequestSequenceError";
            m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;
            ipc_Mcu_response((uint8_t*) &m_Service36_res, sizeof(m_Service36_res));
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
                m_Service37_res.nrc= uint8_t(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
                ipc_Mcu_response((uint8_t*) &m_Service37_res, sizeof(m_Service37_res));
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
            m_Service37_res.nrc= uint8_t(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
            ipc_Mcu_response((uint8_t*) &m_Service37_res, sizeof(m_Service37_res));
/* PRQA S 3803 ++ */
            m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;
            Log_Error(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode 37 sid sequence is not correct!";
        }
/* PRQA S 4211 ++ */
    }

void McuCanFlash::McudiagRequestingtoDownloadRes( Message& msg){
/* PRQA S 4117 ++ */
    const DiagRequestDownloadRes* const diagRequestDownloadRes = dynamic_cast<DiagRequestDownloadRes*>(&msg);
    Log_Debug(m_paraRef.log) << "McudiagRequestingtoDownloadRes";
    if (diagRequestDownloadRes == nullptr) {
        Log_Warn(m_paraRef.log) << "diagRequestDownloadRes is NULL, cannot process download response.";
        m_Service34_res.nrc = uint8_t(McuDiagGetResultDef::kOtherFailures);
    } else {
        if (diagRequestDownloadRes->isError() == true) {
            m_Service34_res.nrc = ConvertToCustomerError(diagRequestDownloadRes->getErrCode());
            Log_Debug(m_paraRef.log) << "McudiagRequestingtoDownloadRes NRC error code =" << int(m_Service34_res.nrc);
            m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;
        }
    }
    ipc_Mcu_response((uint8_t*)&m_Service34_res, sizeof(m_Service34_res));
}

void McuCanFlash::McudiagTransmittingDataRes(Message& msg){
    const DiagTransferDataRes* const diagTransferDataRes = dynamic_cast<DiagTransferDataRes*>(&msg);
    if (diagTransferDataRes == nullptr) {
        Log_Warn(m_paraRef.log) << "diagTransferDataRes is NULL, cannot process data response.";
        m_Service36_res.nrc = uint8_t(McuDiagGetResultDef::kOtherFailures);
    } else {
        m_Service36_res.blockSize = diagTransferDataRes->blockCounter();
        Log_Debug(m_paraRef.log) << "McudiagTransmittingDataRes Block Number =" << int(m_Service36_res.blockSize);
        if (diagTransferDataRes->isError() == true) {
            m_Service36_res.nrc = ConvertToCustomerError(diagTransferDataRes->getErrCode());
            Log_Debug(m_paraRef.log) << "McudiagTransmittingDataRes NRC error code =" << int(m_Service36_res.nrc);
        }
    }
    ipc_Mcu_response((uint8_t*)&m_Service36_res, sizeof(m_Service36_res));
}

void McuCanFlash::McudiagRequestingtoExitDownloadingModeRes( Message& msg){
   
    Log_Debug(m_paraRef.log) << "McudiagRequestingtoExitDownloadingModeRes";
    const DiagTransferExitRes* const diagTransferExitRes = dynamic_cast<DiagTransferExitRes*>(&msg);
    if (diagTransferExitRes == nullptr) {
        Log_Warn(m_paraRef.log) << "diagTransferExitRes is NULL, cannot process exit response.";
        m_Service37_res.nrc = uint8_t(McuDiagGetResultDef::kOtherFailures);
    } else {
        if (diagTransferExitRes->isError() == true) {
            m_Service37_res.nrc = ConvertToCustomerError(diagTransferExitRes->getErrCode());
            Log_Debug(m_paraRef.log) << "McudiagRequestingtoExitDownloadingModeRes NRC error code =" << int(m_Service37_res.nrc);
        }
    }
    ipc_Mcu_response((uint8_t*)&m_Service37_res, sizeof(m_Service37_res));
}

uint8_t McuCanFlash::ConvertToCustomerError(ErrorCode errorCode) {
    return uint8_t((uint16_t(errorCode)%1000) +0x81);
}

//================testing RID DDO3==================================
 void McuCanFlash::McuProcessRID(void){    
    Service31_req l_Service31_req;
    memcpy(&l_Service31_req, &McuUDSpayload[0], IPCRecivedDataLength);
    // Lambda for secure container upgrade
    auto secureContainerLambda = [this](const bosch::bsw::String& path) {
        Log_Debug(m_paraRef.log) << "Using secure container path: " << path;
        auto msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, path);
        m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    };

    auto sendDefaultResponseLambda = [this](uint8_t sid, uint8_t result) {
                ServiceDefault_res l_ServiceDefault_res;
                l_ServiceDefault_res.sid_res = sid;
                l_ServiceDefault_res.results = result;
                ipc_Mcu_response((uint8_t*) &l_ServiceDefault_res, sizeof(l_ServiceDefault_res));
    };
    auto sendAndReset = [this]() {
            m_Service31_res.results = 0;
            ipc_Mcu_response((uint8_t *) &m_Service31_res, sizeof(m_Service31_res));
            m_installStatus = McuDiagGetResultDef::kInstalling;
            m_errorInstallation = ErrorCode::Ok;
            m_installProgress = 0;
    };
    switch (l_Service31_req.RID) {
        case RID_DD03: {           // Lambda to set results, send response, and reset installation status
            reset();
            sendAndReset();            
            secureContainerLambda(ota_paths::SW_PACKAGE_PATH);
            m_errorInstallation = ErrorCode::Ok;
            Log_Debug(m_paraRef.log) << "diagVersionInstallation";
            break;
        }
        case RID_FF01:
        case RID_DD02:
        case RID_DD04:
        case RID_DD0F: {
            m_Service31_res.sid_res = 0x71u;
            m_Service31_res.SubID = l_Service31_req.SubID;
            m_Service31_res.RID = l_Service31_req.RID;
            m_Service31_res.results = 0;
            ipc_Mcu_response((uint8_t *) &m_Service31_res, sizeof(m_Service31_res));
            Log_Debug(m_paraRef.log) << "diagVersionInstallation";
            break;
        }
        default: {      
            sendDefaultResponseLambda(McuUDSpayload[0], 0x22);
            break;
        }
    }
}


void McuCanFlash::McuResponseRID([[maybe_unused]] Message& msg){ 
    Log_Debug(m_paraRef.log) << "McuResponseRID";    
    m_event.sendEvent(EventId::EventFunctionManager, std::make_unique<StmEnterUpdateModeReq>());
   
}

void McuCanFlash::McuProcessDID(void){

        Service22_req l_Service22_req;
        memcpy(&l_Service22_req, &McuUDSpayload[0], sizeof(l_Service22_req));
        auto sendDefaultResponseLambda = [this](uint8_t sid, uint8_t result) {
            ServiceDefault_res l_ServiceDefault_res;
            l_ServiceDefault_res.sid_res = sid;
            l_ServiceDefault_res.results = result;
            ipc_Mcu_response((uint8_t*) &l_ServiceDefault_res, sizeof(l_ServiceDefault_res));
        };
        switch (l_Service22_req.did) {
            case DID_F0F0: {
                UInt8 active = 0;
                Int32 ret_i = -1;
                Bool ret = false;
                for (UInt32 retryCount = 0; retryCount < 3; retryCount++) {
                    ret_i = otaGetPartition(&active);
                    ret = (ret_i == 0);
                    if (ret) {
                        break;
                    }
                    Log_Error(m_paraRef.log) << "otaGetPartition failed: " << ret_i;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                }

                if (!ret || (active != 0U && active != 1U)) {
                    Log_Error(m_paraRef.log) << "Read DID_F0F0 failed, active=" << static_cast<UInt32>(active);
                    sendDefaultResponseLambda(McuUDSpayload[0], 0x22);
                    break;
                }

                Service22_F0F0_res l_Service22_F0F0_res{};
                l_Service22_F0F0_res.activePartition = (active == 0U) ? static_cast<UInt8>('A') : static_cast<UInt8>('B');
                ipc_Mcu_response((uint8_t*)&l_Service22_F0F0_res, sizeof(l_Service22_F0F0_res));
                break;
            }
            case DID_F0F1: {
                UInt32 counter = OtaPersistence::getProgrammingAttemptsCounter(m_paraRef.persistence, 0x00);
                Service22_Counter_res l_Service22_Counter_res{};
                l_Service22_Counter_res.did = DID_F0F1;
                l_Service22_Counter_res.counter = counter;
                Log_Debug(m_paraRef.log) << "Read DID_F0F1 counter=" << counter;
                ipc_Mcu_response((uint8_t*)&l_Service22_Counter_res, sizeof(l_Service22_Counter_res));
                break;
            }
            case DID_F0F2: {
                Log_Debug(m_paraRef.log) << "McuResponseRID";
                m_Service22_res.status = (uint8_t)m_installStatus;
                if (m_errorInstallation == ErrorCode::Ok) {
                    m_Service22_res.progress = m_installProgress;
                } else {
                    m_Service22_res.progress = ConvertToCustomerError(m_errorInstallation);
                }
                ipc_Mcu_response((uint8_t*)&m_Service22_res, sizeof(m_Service22_res));
                break;
            }
            case DID_F0F3: {
                UInt32 counter = OtaPersistence::getProgrammingDependencyCheckCounter(m_paraRef.persistence, 0x00);
                Service22_Counter_res l_Service22_Counter_res{};
                l_Service22_Counter_res.did = DID_F0F3;
                l_Service22_Counter_res.counter = counter;
                Log_Debug(m_paraRef.log) << "Read DID_F0F3 counter=" << counter;
                ipc_Mcu_response((uint8_t*)&l_Service22_Counter_res, sizeof(l_Service22_Counter_res));
                break;
            }
            case DID_F184: {
                UInt8 readYear = 0;
                UInt8 readMonth = 0;
                UInt8 readDay = 0;
                String strData{};
                constexpr UInt8 UDS_F184CMD_YEARS_DEFAULT_VALUE = 0;
                constexpr UInt8 UDS_F184CMD_MONTHS_DEFAULT_VALUE = 1;
                constexpr UInt8 UDS_F184CMD_DAYS_DEFAULT_VALUE = 1;
                constexpr size_t UDS_F184CMD_FINGERPRINT_TOTAL_LEN = 16;

                readYear = OtaPersistence::getFingerPrintYear(m_paraRef.persistence, readYear);
                readMonth = OtaPersistence::getFingerPrintMonth(m_paraRef.persistence, readMonth);
                readDay = OtaPersistence::getFingerPrintDay(m_paraRef.persistence, readDay);
                strData = OtaPersistence::getFingerprintData(m_paraRef.persistence, strData);

                if (readYear == 0U) {
                    readYear = UDS_F184CMD_YEARS_DEFAULT_VALUE;
                }
                if (readMonth == 0U) {
                    readMonth = UDS_F184CMD_MONTHS_DEFAULT_VALUE;
                }
                if (readDay == 0U) {
                    readDay = UDS_F184CMD_DAYS_DEFAULT_VALUE;
                }
                if (strData.empty()) {
                    strData = String(UDS_F184CMD_FINGERPRINT_TOTAL_LEN, ' ');
                }

                Service22_F184_res l_Service22_F184_res{};

                l_Service22_F184_res.year = readYear;
                l_Service22_F184_res.month = readMonth;
                l_Service22_F184_res.day = readDay;
                std::ignore = std::memset(&l_Service22_F184_res.data[0], static_cast<Int32>(' '), sizeof(l_Service22_F184_res.data));

                const size_t copyLen = (strData.size() < UDS_F184CMD_FINGERPRINT_TOTAL_LEN) ? strData.size() : UDS_F184CMD_FINGERPRINT_TOTAL_LEN;
                std::ignore = std::memcpy(&l_Service22_F184_res.data[0], strData.data(), copyLen);

                Log_Debug(m_paraRef.log) << "Read DID_F184 fingerprint, len=" << copyLen;
                ipc_Mcu_response((uint8_t*)&l_Service22_F184_res, sizeof(l_Service22_F184_res));
                break;
            }
            default: {
                sendDefaultResponseLambda(McuUDSpayload[0], 0x22);
                break;
            }
        }
}

void McuCanFlash::McuProcessDIDResponse(void)
{
    if (IPCRecivedDataLength < sizeof(Service22_req)) {
        Log_Error(m_paraRef.log) << "IPC 0x62 response length invalid: " << IPCRecivedDataLength;
        return;
    }

    Service22_req didResp{};
    std::ignore = std::memcpy(&didResp, &McuUDSpayload[0], sizeof(didResp));

    SeqId pendingSeqId = 0;
    Bool hasPending = false;
    {
        const std::lock_guard<std::mutex> lock(m_mcuDidReqMutex);
        if (m_mcuDidReqPending && (m_mcuDidReqDid == didResp.did)) {
            hasPending = true;
            pendingSeqId = m_mcuDidReqSeqId;
            Log_Debug(m_paraRef.log) << "McuProcessDIDResponse matched pending SeqId(m_mcuDidReqSeqId): "
                                     << static_cast<UInt32>(m_mcuDidReqSeqId)
                                     << ", did: 0x" << std::hex << static_cast<UInt32>(didResp.did) << std::dec;
            m_mcuDidReqPending = false;
        }
    }

    if (!hasPending) {
        Log_Warn(m_paraRef.log) << "No pending DID request for IPC 0x62, did: " << std::hex << didResp.did;
        return;
    }

    const UInt16 payloadLen = static_cast<UInt16>(IPCRecivedDataLength - sizeof(Service22_req));
    Log_Debug(m_paraRef.log) << "McuProcessDIDResponse payloadLen: " << static_cast<UInt32>(payloadLen)
                             << ", SeqId: " << static_cast<UInt32>(pendingSeqId);
    Vector<UInt8> payloadData{};
    payloadData.assign(&McuUDSpayload[sizeof(Service22_req)], &McuUDSpayload[sizeof(Service22_req) + payloadLen]);

    auto msgPtr = std::make_unique<DiagReadDidByMcuRes>(didResp.did, payloadData);
    m_event.sendEvent(pendingSeqId, EventId::EventDiagProvider, std::move(msgPtr));
}

Bool McuCanFlash::JudgeFingerPrintWriteData(UInt8 month, UInt8 day, String data) const
{
    Bool ret{false};
    constexpr UInt8 UDS_F184CMD_MONTHS_MIN_VALUE = 1;
    constexpr UInt8 UDS_F184CMD_MONTHS_MAX_VALUE = 12;
    constexpr UInt8 UDS_F184CMD_DAYS_MIN_VALUE = 1;
    constexpr UInt8 UDS_F184CMD_DAYS_MAX_VALUE = 31;

    if (month < UDS_F184CMD_MONTHS_MIN_VALUE || month > UDS_F184CMD_MONTHS_MAX_VALUE) {
        Log_Error(m_paraRef.log) << "Fingerprint month is illegal! : " << static_cast<UInt32>(month);
        return ret;
    }
    if (day < UDS_F184CMD_DAYS_MIN_VALUE || day > UDS_F184CMD_DAYS_MAX_VALUE) {
        Log_Error(m_paraRef.log) << "Fingerprint day is illegal! : " << static_cast<UInt32>(day);
        return ret;
    }

    for (const auto item : data) {
        const int isPrintable = std::isprint(static_cast<unsigned char>(item)); // PRQA S 5404 EOF 
        const int isWhitespace = std::isspace(static_cast<unsigned char>(item)); // PRQA S 5404 EOF 
        if ((isPrintable != 0) || (isWhitespace != 0)) {
            ret = true;
        }
        else {
            ret = false;
            Log_Error(m_paraRef.log) << "Finger print data is illegal!";
            break;
        }
    }
    return ret;
}

void McuCanFlash::McuProcessWriteDID(void)
{
    Service2E_req l_Service2E_req{};
    if (IPCRecivedDataLength < sizeof(Service2E_req)) {
        Log_Error(m_paraRef.log) << "Write DID request length is invalid!";
        ServiceDefault_res l_ServiceDefault_res;
        l_ServiceDefault_res.sid_res = McuUDSpayload[0];
        l_ServiceDefault_res.results = uint8_t(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
        ipc_Mcu_response((uint8_t*) &l_ServiceDefault_res, sizeof(l_ServiceDefault_res));
        return;
    }
    memcpy(&l_Service2E_req, &McuUDSpayload[0], sizeof(l_Service2E_req));

    auto sendDefaultResponseLambda = [this](uint8_t sid, uint8_t result) {
        ServiceDefault_res l_ServiceDefault_res;
        l_ServiceDefault_res.sid_res = sid;
        l_ServiceDefault_res.results = result;
        ipc_Mcu_response((uint8_t*) &l_ServiceDefault_res, sizeof(l_ServiceDefault_res));
    };

    switch (l_Service2E_req.did) {
        case DID_F184: {
            const UInt32 counter = OtaPersistence::getProgrammingAttemptsCounter(m_paraRef.persistence, 0x00);
            if (counter == 3000) {
                Log_Error(m_paraRef.log) << "Max Programming Attempts Counter";
                sendDefaultResponseLambda(McuUDSpayload[0], uint8_t(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                break;
            }

            OtaPersistence::setProgrammingAttemptsCounter(m_paraRef.persistence, counter + 1);

            Vector<UInt8> fpData{};
            fpData.assign(std::begin(l_Service2E_req.data), std::end(l_Service2E_req.data));
            const String writeData{fpData.begin(), fpData.end()};
            if (!JudgeFingerPrintWriteData(l_Service2E_req.month, l_Service2E_req.day, writeData)) {
                Log_Error(m_paraRef.log) << "Write fingerprint: writing data is illegal!";
                sendDefaultResponseLambda(McuUDSpayload[0], uint8_t(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
                break;
            }

            OtaPersistence::setFingerPrintYear(m_paraRef.persistence, l_Service2E_req.year);
            OtaPersistence::setFingerPrintMonth(m_paraRef.persistence, l_Service2E_req.month);
            OtaPersistence::setFingerPrintDay(m_paraRef.persistence, l_Service2E_req.day);
            OtaPersistence::setFingerprintData(m_paraRef.persistence, writeData);

            Service2E_res l_Service2E_res;
            l_Service2E_res.did = DID_F184;
            ipc_Mcu_response((uint8_t*)&l_Service2E_res, sizeof(l_Service2E_res));
            break;
        }
        default: {
            sendDefaultResponseLambda(McuUDSpayload[0], 0x22);
            break;
        }
    }
}

void McuCanFlash::McuReadDidReqFromDiagProvider(Message& msg)
{
    const DiagReadDidByMcuReq* const req = dynamic_cast<DiagReadDidByMcuReq*>(&msg);
    if (req == nullptr) {
        Log_Warn(m_paraRef.log) << "not DiagReadDidByMcuReq msg";
        return;
    }

    Log_Debug(m_paraRef.log) << "McuReadDidReqFromDiagProvider request, did: 0x" << std::hex
                             << static_cast<UInt32>(req->did()) << std::dec
                             << ", SeqId: " << static_cast<UInt32>(msg.getSeqId());

    {
        const std::lock_guard<std::mutex> lock(m_mcuDidReqMutex);

        // Mark pending before IPC send to avoid race with fast MCU response.
        m_mcuDidReqPending = true;
        m_mcuDidReqDid = req->did();
        m_mcuDidReqSeqId = msg.getSeqId();
    }

    Service22_req didReq{};
    didReq.sid = 0x22;
    didReq.did = req->did();

    const Int32 ipcRet = ipc_Mcu_response(reinterpret_cast<UInt8*>(&didReq), sizeof(didReq));
    Log_Debug(m_paraRef.log) << "McuReadDidReqFromDiagProvider ipc_Mcu_response ret: "
                             << ipcRet
                             << ", did: 0x" << std::hex << static_cast<UInt32>(didReq.did)
                             << std::dec << ", SeqId: " << static_cast<UInt32>(msg.getSeqId());
}

void McuCanFlash:: McuResponseDID(Message& msg){
  
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagGetResultInd* const diagGetResultInd = dynamic_cast<DiagGetResultInd*>(&msg);
    if (diagGetResultInd != nullptr) {
        m_installProgress = diagGetResultInd->installProgress();
        m_installStatus =McuDiagGetResultDef(diagGetResultInd->installStatus());
        if(diagGetResultInd->isError() == true){

            m_errorInstallation = diagGetResultInd->getErrCode();
            
        }

        Log_Debug(m_paraRef.log) << "Progress:" << static_cast<UInt32>(m_installProgress);
        Log_Debug(m_paraRef.log) << "Status:" << int(m_installStatus);
        Log_Debug(m_paraRef.log) << "ErrorCode:" << int(m_errorInstallation);

        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagGetResultInd msg";
        }
    }  



Bool McuCanFlash::initialize_ipc()
{
    bool is_ok = true; 
    const char *json_path = g_ctx.ipcfhal_config;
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
    Int32 timeout_ms = RES_TIMEOUT_VAL;
    Int32 recv_ret = hb_ipcfhal_recv(data, MAX_RESP_BUFFER_SIZE, timeout_ms, &ipcf_generic_ch);
  
    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0)
    {
        Log_Debug(m_paraRef.log) << "Recv failed: ret =" << recv_ret;
    } 
    else if (recv_ret == -IPCF_HAL_E_TIMEOUT)
    {
      //  Log_Debug(m_paraRef.log) << "Recv timeout: ret= " << recv_ret;

    }

    return recv_ret; // Return the result 
}

Int32 McuCanFlash::ipc_Mcu_response(UInt8*request_msg , uint8_t size) {
    
    // 1. Send the request to MCU
    int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, request_msg, size);
    if (send_ret < 0) {
        Log_Debug(m_paraRef.log) << " send to MCU failed!";
        return -1; 
    }

    return send_ret; // Return the result 
}


Int32 McuCanFlash::ipcfhal_send(ipcfhal_chan_t* channel, const UInt8* data, int len)
{
    int retry_count = 5;

    while((hb_ipcfhal_send(data, len, channel) != len) && (retry_count-- > 0))
    {
        sleep(SMP_SLEEP_1S);
    }

    if (retry_count == 0)
    {
        printf("ipcfhal_send fail!\n");
        Log_Debug(m_paraRef.log) << "ipcfhal_send fail!";
        return -1;
    }

    return 0;
}


}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
