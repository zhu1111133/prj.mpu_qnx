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
#include "messageid.hpp"
/* PRQA S 1060 ++ */
#include "commonconst.hpp"
#include "typesdefine.hpp"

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
/* PRQA S 4823 ++ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MsgId;

McuCanFlash::McuCanFlash(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "McuCanFlash"}
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
    , std::enable_shared_from_this<McuCanFlash>{}
    , m_paraRef{paraRef}
{

    Log_Debug(m_paraRef.log) << "create McuCanFlash";
    registerEventCallback(MsgId::kDiagRequestDownload,std::bind(&McuCanFlash::McudiagRequestingtoDownloadRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagTransferData,std::bind(&McuCanFlash::McudiagTransmittingDataRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagTransferExit,std::bind(&McuCanFlash::McudiagRequestingtoExitDownloadingModeRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagUpgradeStart,std::bind(&McuCanFlash::McuResponseRID, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagGetResultInd,std::bind(&McuCanFlash::McuResponseDID, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagSecurityVerify,[this]( Message& msg){
        // Proper dynamic cast for msg
        auto diagResult = dynamic_cast<DiagSecurityVerifyRes*>(&msg);
        {
            if (diagResult) {
                Log_Debug(m_paraRef.log) << "Received security verify event, processing result.";
                // Use DiagSecurityVerifyRes result to set secResult and error code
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
/* PRQA S 4066 ++ */
    Log_Debug(m_paraRef.log) << "start";
    init();
    m_queryThread = Thread(&McuCanFlash::ReadIPCdataPerEachcycle, this);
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

    // Lambda for sending default response
    auto sendDefaultResponseLambda = [this](uint8_t sid, uint8_t result = 0) {
          ServiceDefault_res l_ServiceDefault_res;
          l_ServiceDefault_res.sid_res = sid;
          l_ServiceDefault_res.results = result;
          ipc_Mcu_response((uint8_t*) &l_ServiceDefault_res, sizeof(l_ServiceDefault_res));
    };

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
     default :
         sendDefaultResponseLambda(McuUDSpayload[0]);
         break;
    }
    Log_Warn(m_paraRef.log) << "exit test_diag ";
}
/* PRQA S 4117 ++ */
void McuCanFlash::processService34(void){
    Service34_req Service34_req_data;
    m_Service34_res.nrc =0;
    memcpy(&Service34_req_data, &McuUDSpayload[0],IPCRecivedDataLength);
    Log_Debug(m_paraRef.log) << "Service 34 file size"<<Service34_req_data.FileSize;
    auto msgPtr = std::make_unique<DiagRequestDownloadReq>();
    const UInt8 SecureBootMode = OtaPersistence::getSecureBootMode(m_paraRef.persistence, 0U);
    if(SecureBootMode == 0U)
    {
        msgPtr->setFilepath(ota_paths::SW_PACKAGE_PATH);
        Log_Debug(m_paraRef.log) << "Download req by 34, use the default path:" << ota_paths::SW_PACKAGE_PATH;

    } else {
        msgPtr->setFilepath(ota_paths::SECURE_CONTAINER_PATH);
        Log_Debug(m_paraRef.log) << "Download req by 34, use the default path:" << ota_paths::SECURE_CONTAINER_PATH;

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
    switch (errorCode) {
        case ErrorCode::Ok:
            return 0x00;
        case ErrorCode::InsufficientMemory:
            return 0x81;
        case ErrorCode::IncorrectBlock:
            return 0x82;
        case ErrorCode::IncorrectSize:
            return 0x83;
        case ErrorCode::InvalidTransferId:
            return 0x84;
        case ErrorCode::OperationNotPermitted:
            return 0x85;
        case ErrorCode::InsufficientData:
            return 0x86;
        case ErrorCode::PackageInconsistent:
            return 0x87;
        case ErrorCode::AuthenticationFailed:
            return 0x88;
        case ErrorCode::OldVersion:
            return 0x89;
        case ErrorCode::GeneralReject:
            return 0x8A;
        case ErrorCode::GeneralMemoryError:
            return 0x8B;
        case ErrorCode::ServiceBusy:
            return 0x8C;
        case ErrorCode::InvalidPackageManifest:
            return 0x8D;
        case ErrorCode::NothingToRevert:
            return 0x8E;
        case ErrorCode::NotAbleToRevertPackages:
            return 0x8F;
        case ErrorCode::CancelFailed:
            return 0x90;
        case ErrorCode::NothingToRollback:
            return 0x91;
        case ErrorCode::NotAbleToRollback:
            return 0x92;
        case ErrorCode::PreActivationFailed:
            return 0x93;
        case ErrorCode::ErrorNoValidProcessing:
            return 0x94;
        case ErrorCode::MissingDependencies:
            return 0x95;
        case ErrorCode::ProcessSwPackageCancelled:
            return 0x96;
        case ErrorCode::ProcessedSoftwarePackageInconsistent:
            return 0x97;
        case ErrorCode::IncompatiblePackageVersion:
            return 0x98;
        case ErrorCode::BlockInconsistent:
            return 0x99;
        case ErrorCode::TransferInterrupted:
            return 0x9A;
        case ErrorCode::VerificationFailed:
            return 0x9B;
        case ErrorCode::IncompatibleDelta:
            return 0x9C;
        case ErrorCode::IncorrectBlockSize:
            return 0x9D;
        case ErrorCode::NewCampaignDisabled:
            return 0x9E;
        case ErrorCode::UnexpectedPackage:
            return 0x9F;
        case ErrorCode::UpdateSessionRejected:
            return 0xA0;
        case ErrorCode::BusyWithCampaign:
            return 0xA1;
        case ErrorCode::InvalidChecksumDescription:
            return 0xA2;
        case ErrorCode::SoftwareClusterMissing:
            return 0xA3;
        case ErrorCode::TransferFailed:
            return 0xA4;
        // Add more mappings as needed
        default:
            return 0xFF; // Unknown error
    }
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

    // Lambda for negative response to MCU
    auto sendNegativeResponseLambda = [this](ErrorCode errorCode) {
        Service31_res l_Service31_res;
        l_Service31_res.results = ConvertToCustomerError(errorCode);
        ipc_Mcu_response((uint8_t *) &l_Service31_res, sizeof(l_Service31_res));
    };
    auto sendDefaultResponseLambda = [this](uint8_t sid, uint8_t result) {
                ServiceDefault_res l_ServiceDefault_res;
                l_ServiceDefault_res.sid_res = sid;
                l_ServiceDefault_res.results = result;
                ipc_Mcu_response((uint8_t*) &l_ServiceDefault_res, sizeof(l_ServiceDefault_res));
    };
    switch (l_Service31_req.RID) {
        case RID_DD03: {
            const UInt8 SecureBootMode = OtaPersistence::getSecureBootMode(m_paraRef.persistence, 0U);
            if (SecureBootMode == 0U) {
                // Send event to SecRequester
                auto msgPtr = std::make_unique<DiagSecurityVerifyReq>();
                m_event.sendEvent(EventId::EventSecRequester, std::move(msgPtr));
                std::unique_lock<std::mutex> lock(secRequesterMutex);
                secRequesterConditionVariable.wait(lock, [this]{ return secRequesterResponseReceived; });
                if(secResult == 0) {
                    secureContainerLambda(ota_paths::SECURE_DECRYPT_CONTAINER_PATH);
                    m_errorIntsallation = ErrorCode::Ok;
                } else {
                    m_errorIntsallation = ErrorCode::SecuritySignatureValueError;
                    Log_Warn(m_paraRef.log) << "Security verification failed, cannot start upgrade.";
                    sendNegativeResponseLambda(m_errorIntsallation);
                }
            } else {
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

void McuCanFlash::McuResponseRID([[maybe_unused]] Message& msg){ 
    Log_Debug(m_paraRef.log) << "McuResponseRID";
    m_Service31_res.results =0;
    m_event.sendEvent(EventId::EventFunctionManager, std::make_unique<StmEnterUpdateModeReq>());
    ipc_Mcu_response((uint8_t *) &m_Service31_res, sizeof(m_Service31_res));  
}

void McuCanFlash::McuProcessDID(void){

        static UInt32 installProgress{0};
        Service22_req l_Service22_req;
        memcpy(&l_Service22_req, &McuUDSpayload[0], sizeof(l_Service22_req));
        auto sendDefaultResponseLambda = [this](uint8_t sid, uint8_t result) {
            ServiceDefault_res l_ServiceDefault_res;
            l_ServiceDefault_res.sid_res = sid;
            l_ServiceDefault_res.results = result;
            ipc_Mcu_response((uint8_t*) &l_ServiceDefault_res, sizeof(l_ServiceDefault_res));
        };
        switch (l_Service22_req.did) {
            case DID_F0F2: {
                Log_Debug(m_paraRef.log) << "McuResponseRID";
                m_Service22_res.status = (uint8_t)m_installStatus;
                if (m_errorIntsallation == ErrorCode::Ok) {
                    m_Service22_res.progress = m_installProgress;
                } else {
                    m_Service22_res.progress = ConvertToCustomerError(m_errorIntsallation);
                }
                ipc_Mcu_response((uint8_t*)&m_Service22_res, sizeof(m_Service22_res));
                break;
            }
            default: {
                sendDefaultResponseLambda(McuUDSpayload[0], 0x22);
                break;
            }
        }
}

void McuCanFlash:: McuResponseDID(Message& msg){
  
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagGetResultInd* const diagGetResultInd = dynamic_cast<DiagGetResultInd*>(&msg);
    if (diagGetResultInd != nullptr) {
        m_installProgress = diagGetResultInd->installProgress();
        m_installStatus =McuDiagGetResultDef(diagGetResultInd->installStatus());
        if(diagGetResultInd->isError() == true){

            m_errorIntsallation = diagGetResultInd->getErrCode();
            
        }

        Log_Debug(m_paraRef.log) << "Progress:" << static_cast<UInt32>(m_installProgress);
        Log_Debug(m_paraRef.log) << "Status:" << int(m_installStatus);
        Log_Debug(m_paraRef.log) << "ErrorCode:" << int(m_errorIntsallation);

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
