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

#include "SecurityUtils.hpp"

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/* PRQA S 1060 ++ */
/* PRQA S 5186 ++ */
/* PRQA S 1014 ++ */
/* PRQA S 5188 ++ */
/* PRQA S 1060 ++ */
/******************************************************************************/
/* PRQA S 1060 ++ */
/* PRQA S 1014 ++ */
#include <sys/time.h>
/* PRQA S 1061 ++ */
/* PRQA S 1060 ++ */
/* PRQA S 1061 ++ */
/* PRQA S 1014 ++ */
/* PRQA S 5188 ++ */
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


/******************************************************************************/
/* PRQA S 2313 ++ */
/* PRQA S 2300 ++ */
/*-----------------------------------Macros-----------------------------------*/
/* PRQA S 2400 ++ */
/* PRQA S 2427 ++ */
/******************************************************************************/
/* PRQA S 1800 ++ */
#define SMP_1KB_LEN		     (1024)/**< sample send and recv data length*/    /* PRQA S 1026 ++ */
#define SMP_4KB_LEN          (1024*4)/**< sample send and recv data length*/  /* PRQA S 1026 ++ */
/* PRQA S 2400 ++ */
#define PAYLOAD_LENGTH       4
#define SMP_TIMEOUT_VAL		 (1000)/**< sample recv timeout value*/ /* PRQA S 1026 ++ */
#define SMP_SLEEP_1S		 (1u)/**< sample sleep 1s*/
#define SMP_SLEEP_10S        (10u)/**< sample sleep 10s*/  /* PRQA S 1026 ++ */
/* PRQA S 2313 ++ */
/* PRQA S 2300 ++ */
#define SMP_100CNT           (100u)/**< sample 100 counts*/  /* PRQA S 1026 ++ */
#define SMP_CHAN_NUM         (2)/**< sample channel number*/  /* PRQA S 1026 ++ */
#define SMP_THREAD_NUM_IPC   (2)/**< sample thread number*/   /* PRQA S 1026 ++ */
/* PRQA S 4102 ++ */
/* PRQA S 2313 ++ */
/* PRQA S 4102 ++ */
/* PRQA S 2313 ++ */
/* PRQA S 2300 ++ */
#define SMP_THREAD_NUM_MAX   (2)/**< sample thread number*/
#define SMP_ROLL_POS		 (4)/**< sample rolling count position*/ /* PRQA S 1026 ++ */
#define SMP_CFG_FILE         "/opt/app/ota_app/ota_client/etc/ota_ipcfhal_config.json"  // need to be checked 
#define RES_TIMEOUT_VAL      (1000)/**< recv timeout value*/  /* PRQA S 1026 ++ */

static std::atomic<std::uint8_t> g_reply_received{0};
//Maximum Response buffer size
constexpr size_t MAX_RESP_BUFFER_SIZE = 4096;

// definition for the global IPC status flag.
// It is declared with 'extern' in diag_app_ipc.h to be made visible to other source files.
static std::atomic<bool> g_ipc_is_ready{false};

/*thread arg*/
struct th_arg_t {
    int num; // thread number
    bool is_running; // running status
	const char *device; // ShareMeM or IPC device name
};

struct service_context_t {
    uint32_t package_size; /* Max package size*/
/* PRQA S 4269 ++ */
/* PRQA S 4051 ++ */
/* PRQA S 4050 ++ */
/* PRQA S 4207 ++ */
    const char* ipcfhal_config; /* ipcfhal json config file */
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
};

static struct service_context_t g_ctx {
    SMP_4KB_LEN,
    SMP_CFG_FILE,
};

static ipcfhal_chan_t ipcf_generic_ch;
static bool flag_initialized = false;
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
static ipcfhal_chan_t ipcf_generic_ch_tx;
static bool flag_initialized_tx = false;


namespace
{
inline std::string toString(const bosch::bsw::Vector<uint8_t>& data)
/* PRQA S 3840 ++ */
{
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
/* PRQA S 3082 ++ */
    std::ostringstream out;
    out << "Data= ";
    // PRQA S 1724++ # RB_DEVIATION_PJ-W3_rcma_1724
    std::ignore = std::for_each(data.begin(), data.end(), [&out](bosch::bsw::Vector<uint8_t>::value_type v) { out << std::hex << static_cast<bosch::bsw::UInt32>(v) << " "; }); /*PRQA S 3133 ++*/
    return out.str();
}
}  // namespace
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
/* PRQA S 2442 ++ */
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MsgId;

McuCanFlash::McuCanFlash(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "McuCanFlash"}
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
    , std::enable_shared_from_this<McuCanFlash>{}
    , m_paraRef{paraRef}
{
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
    Log_Debug(m_paraRef.log) << "create McuCanFlash";
    registerEventCallback(MsgId::kDiagRequestDownload,std::bind(&McuCanFlash::McudiagRequestingtoDownloadRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagTransferData,std::bind(&McuCanFlash::McudiagTransmittingDataRes, this, std::placeholders::_1));
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
/* PRQA S 2442 ++ */
    registerEventCallback(MsgId::kDiagTransferExit,std::bind(&McuCanFlash::McudiagRequestingtoExitDownloadingModeRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagUpgradeStart,std::bind(&McuCanFlash::McuResponseRID, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagGetResultInd,std::bind(&McuCanFlash::McuResponseDID, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagSecurityVerify,[this]( Message& msg){
        // Proper dynamic cast for msg
        auto diagResult = dynamic_cast<DiagSecurityVerifyRes*>(&msg);
        {
            if (diagResult) {
                Log_Debug("McuCanFlash") << "Received security verify event, processing result.";
                // Use DiagSecurityVerifyRes result to set secResult and error code
                this->secResult = static_cast<uint8_t>(diagResult->getSecurityVerifyResult());
                if (this->secResult == 0) {
                    Log_Debug("McuCanFlash") << "Security verification successful.";
                } else {
                    Log_Warn("McuCanFlash") << "Security verification failed.";
                }
            } else {
                Log_Debug("McuCanFlash") << "Received security verify event, but could not cast msg to DiagSecurityVerifyRes.";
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
/* PRQA S 4066 ++ */
    m_queryThread = Thread(&McuCanFlash::ReadIPCdataPerEachcycle, this);
}
/* PRQA S 4066 ++ */

void McuCanFlash::ReadIPCdataPerEachcycle(void){
/* PRQA S 4066 ++ */
    std::this_thread::sleep_for(std::chrono::milliseconds(10000));
    while(!m_endflag){
/* PRQA S 4068 ++ */
/* PRQA S 4102 ++ */
/* PRQA S 1800 ++ */
/* PRQA S 3080 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 3803 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 1800 ++ */
/* PRQA S 5003 ++ */
/* PRQA S 4102 ++ */
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
/* PRQA S 2869 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 4884 ++ */
/* PRQA S 2849 ++ */
/* PRQA S 5017 ++ */
/* PRQA S 3803 ++ */
        auto return_value = ipc_request_response(McuUDSpayload);    
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
        if(return_value >0){
            Log_Debug(m_paraRef.log) << "IPC data Received";
            Log_Debug(m_paraRef.log) << "Length of IPC data"<<return_value;
            IPCRecivedDataLength = uint16_t( return_value);
            McuDecodeUDSMsg();
/* PRQA S 3030 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 3000 ++ */
/* PRQA S 1800 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 3082 ++ */
/* PRQA S 3080 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 3803 ++ */
/* PRQA S 5003 ++ */
/* PRQA S 4117 ++ */
        } 
/* PRQA S 3840 ++ */
/* PRQA S 3705 ++ */
    }
}
void McuCanFlash::stop()
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
{
/* PRQA S 3082 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
/* PRQA S 3080 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 3803 ++ */
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
    cleanup_ipc();
    m_endflag = true;
    stopQueryThread();
/* PRQA S 2442 ++ */
/* PRQA S 3082 ++ */
/* PRQA S 3080 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 3803 ++ */
/* PRQA S 5003 ++ */
}

void McuCanFlash::stopQueryThread()
{
    if (m_queryThread.joinable()) {
/* PRQA S 3082 ++ */
/* PRQA S 3080 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
/* PRQA S 3803 ++ */
        Log_Info(m_paraRef.log) << "stop m_queryThread";
        m_queryThread.join();
/* PRQA S 3400 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
        Log_Info(m_paraRef.log) << "stop m_queryThread done";
    }
/* PRQA S 3082 ++ */
/* PRQA S 2427 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
/* PRQA S 3080 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 3803 ++ */
}
/* PRQA S 3400 ++ */

/* PRQA S 3082 ++ */
/* PRQA S 2427 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 3082 ++ */
/* PRQA S 2427 ++ */
/* PRQA S 3080 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 3803 ++ */
/* PRQA S 5003 ++ */
void McuCanFlash::init()
/* PRQA S 2442 ++ */
/* PRQA S 3400 ++ */
/* PRQA S 1800 ++ */
/* PRQA S 5003 ++ */
{
/* PRQA S 3082 ++ */
/* PRQA S 2427 ++ */
/* PRQA S 3080 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 3803 ++ */
/* PRQA S 4212 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 3082 ++ */
/* PRQA S 5003 ++ */
    Log_Info(m_paraRef.log) << "Enter init().";
    if (initialize_ipc())
    {
/* PRQA S 4102 ++ */
/* PRQA S 2869 ++ */
/* PRQA S 4884 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
/* PRQA S 2849 ++ */
/* PRQA S 5017 ++ */
/* PRQA S 3803 ++ */
        // Set the global flag to true only on complete success.
        g_ipc_is_ready = true;
/* PRQA S 4102 ++ */
        Log_Debug(m_paraRef.log) << "IPC channels initialized successfully";
    }
/* PRQA S 3080 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 3803 ++ */
    else
    {
/* PRQA S 4283 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
        // If initialization fails, the application exits.
/* PRQA S 3080 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 3803 ++ */
        Log_Error(m_paraRef.log) << "IPC initialization failed";
    }
/* PRQA S 2336 ++ */
/* PRQA S 4102 ++ */
/* PRQA S 5017 ++ */
/* PRQA S 3803 ++ */
/* PRQA S 4102 ++ */
    Log_Info(m_paraRef.log) << "End Init().";
}
/* PRQA S 3080 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 3803 ++ */

/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
/* PRQA S 3082 ++ */

void McuCanFlash::McuDecodeUDSMsg(){

/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
   switch (McuUDSpayload[0]) {        
/* PRQA S 3080 ++ */
    case 0x34 :
       processService34();
       break;
/* PRQA S 3082 ++ */
   case 0x36 :   
/* PRQA S 3080 ++ */
/* PRQA S 3030 ++ */
/* PRQA S 3803 ++ */
       processService36();
       break;
    case 0x37 :   
       processService37();
       break;       
    case 0x31 :   
       McuProcessRID();
/* PRQA S 4899 ++ */
/* PRQA S 3082 ++ */
       break; 
    case 0x22 :   
       McuProcessDID();
       break; 
    default :   
/* PRQA S 2442 ++ */
/* PRQA S 3082 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 2427 ++ */
/* PRQA S 5003 ++ */
        ServiceDefault_res l_ServiceDefault_res;
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
        l_ServiceDefault_res.sid_res=McuUDSpayload[0];
        ipc_Mcu_response((uint8_t*) &l_ServiceDefault_res, sizeof(l_ServiceDefault_res));
        break;
    }
/* PRQA S 4211 ++ */
    Log_Warn(m_paraRef.log) << "exit test_diag ";   
   }
/* PRQA S 4117 ++ */
void McuCanFlash::processService34(void){
    Service34_req Service34_req_data;
    m_Service34_res.nrc =0;
    memcpy(&Service34_req_data, &McuUDSpayload[0],IPCRecivedDataLength);
    Log_Debug(m_paraRef.log) << "Service 34 file size"<<Service34_req_data.FileSize;
    auto msgPtr = std::make_unique<DiagRequestDownloadReq>();
    Log_Debug(m_paraRef.log) << "Download req by 34, use the default path:" << ota_paths::SW_PACKAGE_PATH;
    const UInt8 SecureBootMode = OtaPersistence::getSecureBootMode(m_paraRef.persistence, 0U);
    if(SecureBootMode == 0U)
    {
        msgPtr->setFilepath(ota_paths::SW_PACKAGE_PATH);
    } else {
        msgPtr->setFilepath(ota_paths::SECURE_CONTAINER_PATH);
    }
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
    Ser34_request_size = Service34_req_data.FileSize;
    Total_Size_recived =0;
    msgPtr->setFileSize(Ser34_request_size);  
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));  
    Log_Debug(m_paraRef.log) << "after event 0x34";            
    m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;       
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */

}
void McuCanFlash::processService36(void){  
        
    m_Service36_res.nrc =0;       
    const Service36_req* Service36_req_data = reinterpret_cast<const Service36_req*>(McuUDSpayload); 
	Log_Debug(m_paraRef.log) << "Enter Service 36";       
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
    Total_Size_recived += IPCRecivedDataLength-2;
    if (IPCRecivedDataLength < SID_36_MINIUM_DATA_LENGTH_DOWNLOAD && Total_Size_recived >Ser34_request_size) {
        Log_Debug(m_paraRef.log) << "SID_36_MINIUM_DATA_LENGTH_DOWNLOAD";
        m_Service36_res.nrc= uint8_t(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
        ipc_Mcu_response((uint8_t*) &m_Service36_res, sizeof(m_Service36_res));
    }
    else {
        if (m_diagRequestSeq == McuDiagHanderRequestSequence::kStateReqTrasferFile || m_diagRequestSeq == McuDiagHanderRequestSequence::kStateTransferData) {
            auto msgPtr = std::make_unique<DiagTransferDataReq>();
            msgPtr->setBlockCounter(Service36_req_data->blockSize);
            data.assign(Service36_req_data->data,
            Service36_req_data->data + (IPCRecivedDataLength - 2));
            msgPtr->setData(data);
            getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
            m_diagRequestSeq = McuDiagHanderRequestSequence::kStateTransferData;
            Log_Debug(m_paraRef.log) << "transferData ::Correct sequence";
        }
        else {
            m_Service36_res.nrc= uint8_t(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
/* PRQA S 1800 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 1800 ++ */
/* PRQA S 5003 ++ */
            Log_Debug(m_paraRef.log) << "transferData ::kRequestSequenceError";
            m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;
            ipc_Mcu_response((uint8_t*) &m_Service36_res, sizeof(m_Service36_res));
            }
        }
}
void McuCanFlash::processService37(void){
/* PRQA S 2442 ++ */
/* PRQA S 1800 ++ */
/* PRQA S 5003 ++ */
        Log_Debug(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode";
        m_Service37_res.nrc =0;
        if (m_diagRequestSeq == McuDiagHanderRequestSequence::kStateReqTrasferFile || m_diagRequestSeq == McuDiagHanderRequestSequence::kStateTransferData) {
        // sid nrc priority 24 > 13, first judge sequence, second judge length = 0(sid37 cmd only have sid, do not have data parameters)
            if ((IPCRecivedDataLength-1) != 0 && Ser34_request_size != Total_Size_recived) {
                Log_Error(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode 37 sid length is not zero!";
                m_Service37_res.nrc= uint8_t(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
                ipc_Mcu_response((uint8_t*) &m_Service37_res, sizeof(m_Service37_res));
             }
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
            else {
                auto msgPtr = std::make_unique<DiagTransferExitReq>();
                getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
                m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqExitDownload;
/* PRQA S 4211 ++ */
            }
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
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
/* PRQA S 3363 ++ */
/* PRQA S 4074 ++ */
/* PRQA S 3803 ++ */
/* PRQA S 3230 ++ */
/* PRQA S 3000 ++ */
/* PRQA S 4290 ++ */

/* PRQA S 5228 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
/* PRQA S 3804 ++ */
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
        case ErrorCode::SecurityVerificationFailed:
            return 0xA5;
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
    auto secureContainerLambda = [this](const std::string& path) {
        Log_Debug("McuCanFlash") << "Using secure container path: " << path;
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
                secRequesterConditionVariable.wait(lock, []{ return secRequesterResponseReceived; });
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
                // Optionally: Wait for SecRequester response and handle result
            }
            Log_Debug(m_paraRef.log) << "diagVersionInstallation";
            break;
        }
        default: {      
            sendDefaultResponseLambda(McuUDSpayload[0], 0x22);
            break;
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
            case McuCanFlash::DID_F0F2: {
                if (installProgress != static_cast<UInt32>(m_installProgress)) {
                    Log_Debug(m_paraRef.log) << "diagInstallationProgressandResultObtaining "
                        << static_cast<UInt32>(m_installProgress) << "% "
                        << uint8_t(m_installStatus);
                    installProgress = static_cast<UInt32>(m_installProgress);
                }
                Log_Debug(m_paraRef.log) << "McuResponseRID";
                if (m_errorIntsallation == ErrorCode::Ok) {
                    m_Service22_res.progress = m_installProgress;
                    m_Service22_res.status = (uint8_t)m_installStatus;
                } else {
                    m_Service22_res.progress = ConvertToCustomerError(m_errorIntsallation);
                    m_Service22_res.status = uint8_t(McuDiagGetResultDef::kOtherFailures);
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

/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */


// Example invocation:
// auto msgPtr = secureContainerLambda(ota_paths::SECURE_CONTAINER_PATH);

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
