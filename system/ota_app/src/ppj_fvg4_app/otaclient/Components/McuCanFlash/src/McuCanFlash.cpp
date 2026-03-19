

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
constexpr size_t kMcuCanFlashMaxRespBufferSize = 4096;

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

static struct service_context_t g_mcuCanFlashCtx {
    SMP_4KB_LEN,
    SMP_CFG_FILE,
};

static ipcfhal_chan_t g_ipcfGenericCh;
static bool g_flagInitialized = false;
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
static ipcfhal_chan_t g_ipcfGenericChTx;
static bool g_flagInitializedTx = false;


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
}

void McuCanFlash::start()
/* PRQA S 4066 ++ */
{
    try {
        EventService::start();
/* PRQA S 4066 ++ */
        Log_Debug(m_paraRef.log) << "start";
        init();
/* PRQA S 4066 ++ */
        m_queryThread = Thread(&McuCanFlash::ReadIPCdataPerEachcycle, this);
    }
    catch (...) {
        Log_Error(m_paraRef.log) << "start unexpected exception";
    }
}
/* PRQA S 4066 ++ */

void McuCanFlash::ReadIPCdataPerEachcycle(void){
/* PRQA S 4066 ++ */
    try {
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
    catch (...) {
        Log_Error(m_paraRef.log) << "ReadIPCdataPerEachcycle unexpected exception";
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
    try {
        EventService::stop();
        Log_Debug(m_paraRef.log) << "stop";
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
        cleanup_ipc();
        m_endflag = true;
        stopQueryThread();
    }
    catch (...) {
        m_endflag = true;
        try {
            Log_Error(m_paraRef.log) << "stop unexpected exception";
            stopQueryThread();
        }
        catch (...) {
        }
    }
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
    msgPtr->setFilepath(ota_paths::SW_PACKAGE_PATH);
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
    try {
        const DiagRequestDownloadRes* const diagRequestDownloadRes = dynamic_cast<DiagRequestDownloadRes*>(&msg);
        Log_Debug(m_paraRef.log) << "McudiagRequestingtoDownloadRes";

        if (diagRequestDownloadRes == nullptr) {
            m_Service34_res.nrc = uint8_t(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
            Log_Warn(m_paraRef.log) << "not DiagRequestDownloadRes msg";
        }
        else if(diagRequestDownloadRes->isError() == true){
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
           m_Service34_res.nrc =ConvertToCustomerError(diagRequestDownloadRes->getErrCode());
           Log_Debug(m_paraRef.log) << "McudiagRequestingtoDownloadRes NRC error code ="<<int(m_Service34_res.nrc);
           m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;

/* PRQA S 4070 ++ */
        }
        ipc_Mcu_response((uint8_t *) &m_Service34_res, sizeof(m_Service34_res));
    }
    catch (...) {
        m_Service34_res.nrc = uint8_t(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        try {
            Log_Error(m_paraRef.log) << "McudiagRequestingtoDownloadRes unexpected exception";
            ipc_Mcu_response((uint8_t *) &m_Service34_res, sizeof(m_Service34_res));
        }
        catch (...) {
        }
    }
}

void McuCanFlash::McudiagTransmittingDataRes(Message& msg){
    try {
        const DiagTransferDataRes* const diagTransferDataRes = dynamic_cast<DiagTransferDataRes*>(&msg);
        if (diagTransferDataRes == nullptr) {
            m_Service36_res.nrc = uint8_t(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
            Log_Warn(m_paraRef.log) << "not DiagTransferDataRes msg";
        }
        else {
            m_Service36_res.blockSize = diagTransferDataRes->blockCounter();
/* PRQA S 4117 ++ */
/* PRQA S 2427 ++ */
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
            Log_Debug(m_paraRef.log) << "McudiagTransmittingDataRes Block Number ="<<int(m_Service36_res.blockSize);
            if(diagTransferDataRes->isError() == true){
               m_Service36_res.nrc = ConvertToCustomerError(diagTransferDataRes->getErrCode());
               Log_Debug(m_paraRef.log) << "McudiagTransmittingDataRes NRC error code ="<<int(m_Service36_res.nrc);
            }
        }
        ipc_Mcu_response((uint8_t*) &m_Service36_res, sizeof(m_Service36_res));
/* PRQA S 2427 ++ */
/* PRQA S 4211 ++ */
/* PRQA S 2427 ++ */
    }
    catch (...) {
        m_Service36_res.nrc = uint8_t(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        try {
            Log_Error(m_paraRef.log) << "McudiagTransmittingDataRes unexpected exception";
            ipc_Mcu_response((uint8_t*) &m_Service36_res, sizeof(m_Service36_res));
        }
        catch (...) {
        }
    }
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

    try {
        Log_Debug(m_paraRef.log) << "McudiagRequestingtoExitDownloadingModeRes";
        const DiagTransferExitRes* const diagTransferExitRes = dynamic_cast<DiagTransferExitRes*>(&msg);
        if (diagTransferExitRes == nullptr) {
            m_Service37_res.nrc = uint8_t(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
            Log_Warn(m_paraRef.log) << "not DiagTransferExitRes msg";
        }
        else if(diagTransferExitRes->isError() == true){
           m_Service37_res.nrc = ConvertToCustomerError (diagTransferExitRes->getErrCode());

           Log_Debug(m_paraRef.log) << "McudiagRequestingtoExitDownloadingModeRes NRC error code ="<<int(m_Service37_res.nrc);
        }
        ipc_Mcu_response((uint8_t *) &m_Service37_res, sizeof(m_Service37_res));
    }
    catch (...) {
        m_Service37_res.nrc = uint8_t(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        try {
            Log_Error(m_paraRef.log) << "McudiagRequestingtoExitDownloadingModeRes unexpected exception";
            ipc_Mcu_response((uint8_t *) &m_Service37_res, sizeof(m_Service37_res));
        }
        catch (...) {
        }
    }
}

uint8_t McuCanFlash::ConvertToCustomerError(ErrorCode errorCode){

    return uint8_t((uint16_t(errorCode)%1000) +0x81);
}

//================testing RID DDO3==================================
 void McuCanFlash::McuProcessRID(void){    
    Service31_req l_Service31_req;
    memcpy(&l_Service31_req,&McuUDSpayload[0],IPCRecivedDataLength); 
    if(l_Service31_req.RID==0xdd03){
        Log_Debug(m_paraRef.log) << "diagVersionInstallation";
        auto msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, ota_paths::SW_PACKAGE_PATH);
        m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
        m_errorIntsallation = ErrorCode::Ok;

    }
    else{           
        ServiceDefault_res l_ServiceDefault_res;
        l_ServiceDefault_res.sid_res=McuUDSpayload[0];
        l_ServiceDefault_res.results=0x22;
        ipc_Mcu_response((uint8_t*) &l_ServiceDefault_res, sizeof(l_ServiceDefault_res));
    }
    
 }

void McuCanFlash::McuResponseRID([[maybe_unused]] Message& msg){ 
    try {
        Log_Debug(m_paraRef.log) << "McuResponseRID";
        m_Service31_res.results =0;
        m_event.sendEvent(EventId::EventFunctionManager, std::make_unique<StmEnterUpdateModeReq>());
        ipc_Mcu_response((uint8_t *) &m_Service31_res, sizeof(m_Service31_res));
    }
    catch (...) {
        Log_Error(m_paraRef.log) << "McuResponseRID unexpected exception";
    }
}

void McuCanFlash::McuProcessDID(void){

    static UInt32 installProgress{0}; 
    Service22_req l_Service22_req; 
    memcpy(&l_Service22_req,&McuUDSpayload[0],sizeof(l_Service22_req));
    if(l_Service22_req.did != 0xf0f2){  
        ServiceDefault_res l_ServiceDefault_res;
        l_ServiceDefault_res.sid_res=McuUDSpayload[0];
        l_ServiceDefault_res.results=0x22;
        ipc_Mcu_response((uint8_t*) &l_ServiceDefault_res, sizeof(l_ServiceDefault_res));  
    }
    else{
        if (installProgress != static_cast<UInt32>(m_installProgress)) {
             Log_Debug(m_paraRef.log) << "diagInstallationProgressandResultObtaining "
                                 << static_cast<UInt32>(m_installProgress) << "% "
                                 << uint8_t(m_installStatus);
             installProgress = static_cast<UInt32>(m_installProgress);
		
        }
        Log_Debug(m_paraRef.log) << "McuResponseRID";
        if(m_errorIntsallation ==ErrorCode::Ok){
            m_Service22_res.progress = m_installProgress;
            m_Service22_res.status = (uint8_t)m_installStatus;            
        }
        else{
            m_Service22_res.progress =ConvertToCustomerError(m_errorIntsallation);           
            m_Service22_res.status = uint8_t(McuDiagGetResultDef::kOtherFailures);
        }
        ipc_Mcu_response((uint8_t *) &m_Service22_res, sizeof(m_Service22_res));  
    }
}

void McuCanFlash:: McuResponseDID(Message& msg){
    try {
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
    catch (...) {
        Log_Error(m_paraRef.log) << "McuResponseDID unexpected exception";
    }
    }  



Bool McuCanFlash::initialize_ipc()
{
    bool is_ok = true; 
    const char *json_path = g_mcuCanFlashCtx.ipcfhal_config;
    Int32 ret = 0;

    // --- Initialize RX channel ---
    if (!g_flagInitialized)
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch4", &g_ipcfGenericCh, json_path);
        if (ret < 0)
        {
            Log_Debug(m_paraRef.log) << "[ERROR] RX channel getchan failed!";
            is_ok = false; // On failure, set the flag to false.
        }

        if (is_ok) // Only proceed if the previous step was successful.
        {
            ret = hb_ipcfhal_init(&g_ipcfGenericCh);
            if (ret < 0) {
                Log_Debug(m_paraRef.log) << "[ERROR] RX channel init failed!";
                is_ok = false;
            }
        }

        if (is_ok)
        {
           ret = hb_ipcfhal_config(&g_ipcfGenericCh);
           if (ret < 0) {
                Log_Debug(m_paraRef.log) << "[ERROR] RX channel config failed!";
                is_ok = false;
           }
        }

        if(is_ok) {
            g_flagInitialized = true;
        }
    }

    // --- Initialize TX channel ---
    if (!g_flagInitializedTx && is_ok) // Only proceed if everything is still ok.
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch5", &g_ipcfGenericChTx, json_path);
        if (ret < 0)
        {
            Log_Debug(m_paraRef.log) << "[ERROR] TX channel getchan failed!";
            is_ok = false;
        }

        if (is_ok) 
        {
             ret = hb_ipcfhal_init(&g_ipcfGenericChTx);
            if (ret < 0) { 
            Log_Debug(m_paraRef.log) << " Channel[] failed with hb_ipcfhal_init!"; 
             is_ok = false;
            }
        }

        if(is_ok)
        {
          ret = hb_ipcfhal_config(&g_ipcfGenericChTx);
          if (ret < 0)
          {
            Log_Debug(m_paraRef.log) << "Channel failed with hb_ipcfhal_config!";
             is_ok = false;
           
           }  
        }

        if(is_ok) {
            g_flagInitializedTx = true;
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
    if (g_flagInitialized)
    {
        hb_ipcfhal_deinit(&g_ipcfGenericCh);
    }
    if (g_flagInitializedTx)
    {
        hb_ipcfhal_deinit(&g_ipcfGenericChTx);
    }
}

Int32 McuCanFlash::ipc_request_response(uint8_t data[]) {
    
    // 1. Send the request to MCU
    // 2. Wait for the response from MCU
    Int32 timeout_ms = RES_TIMEOUT_VAL;
    Int32 recv_ret = hb_ipcfhal_recv(data, kMcuCanFlashMaxRespBufferSize, timeout_ms, &g_ipcfGenericCh);
  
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
    int send_ret = ipcfhal_send(&g_ipcfGenericChTx, request_msg, size);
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
