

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
#include "commonconst.hpp"
#include "typesdefine.hpp"

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <getopt.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "udsmessage.hpp"
#include "message_diag.hpp"
#include "otaclientpath.hpp"

#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"


/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define SMP_1KB_LEN		     (1024)/**< sample send and recv data length*/
#define SMP_4KB_LEN          (1024*4)/**< sample send and recv data length*/
#define PAYLOAD_LENGTH       4
#define SMP_TIMEOUT_VAL		 (1000)/**< sample recv timeout value*/
#define SMP_SLEEP_1S		 (1u)/**< sample sleep 1s*/
#define SMP_SLEEP_10S        (10u)/**< sample sleep 10s*/
#define SMP_100CNT           (100u)/**< sample 100 counts*/
#define SMP_CHAN_NUM         (2)/**< sample channel number*/
#define SMP_THREAD_NUM_IPC   (2)/**< sample thread number*/
#define SMP_THREAD_NUM_MAX   (2)/**< sample thread number*/
#define SMP_ROLL_POS		 (4)/**< sample rolling count position*/
#define SMP_CFG_FILE         "/opt/app/ota_app/ota_client/etc/ota_ipcfhal_config.json"  // need to be checked 
#define RES_TIMEOUT_VAL      (1000)/**< recv timeout value*/

static bool g_thread_running = false;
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
    const char* ipcfhal_config; /* ipcfhal json config file */
};

static struct service_context_t g_ctx {
    .package_size=SMP_4KB_LEN,
    .ipcfhal_config=SMP_CFG_FILE,
};

static th_arg_t g_thread_arg[SMP_THREAD_NUM_MAX];
static pthread_t g_thread_tid[SMP_THREAD_NUM_IPC];
static ipcfhal_chan_t ipcf_generic_ch;
static bool flag_initialized = false;
static ipcfhal_chan_t ipcf_generic_ch_tx;
static bool flag_initialized_tx = false;


namespace
{
inline std::string toString(const bosch::bsw::Vector<uint8_t>& data)
{
    std::ostringstream out;
    out << "Data= ";
    // PRQA S 1724++ # RB_DEVIATION_PJ-W3_rcma_1724
    std::ignore = std::for_each(data.begin(), data.end(), [&out](bosch::bsw::Vector<uint8_t>::value_type v) { out << std::hex << static_cast<bosch::bsw::UInt32>(v) << " "; }); /*PRQA S 3133 ++*/
    return out.str();
}
}  // namespace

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
    , std::enable_shared_from_this<McuCanFlash>{}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create McuCanFlash";
    registerEventCallback(MsgId::kDiagRequestDownload,std::bind(&McuCanFlash::McudiagRequestingtoDownloadRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagTransferData,std::bind(&McuCanFlash::McudiagTransmittingDataRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagTransferExit,std::bind(&McuCanFlash::McudiagRequestingtoExitDownloadingModeRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagUpgradeStart,std::bind(&McuCanFlash::McuResponseRID, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagGetResultInd,std::bind(&McuCanFlash::McuResponseDID, this, std::placeholders::_1));
}

void McuCanFlash::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    m_queryThread = Thread(&McuCanFlash::ReadIPCdataPerEachcycle, this);
}

void McuCanFlash::ReadIPCdataPerEachcycle(void){
    std::this_thread::sleep_for(std::chrono::milliseconds(10000));
    while(!m_endflag){
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    auto return_value = ipc_request_response(McuUDSpayload);    
        if(return_value >0){
            Log_Debug(m_paraRef.log) << "IPC data Received";
            Log_Debug(m_paraRef.log) << "Length of IPC data"<<return_value;
            IPCRecivedDataLength = return_value;
            McuDecodeUDSMsg(return_value);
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
        // Set the global flag to true only on complete success.
        g_ipc_is_ready = true;
        Log_Debug(m_paraRef.log) << "IPC channels initialized successfully";
    }
    else
    {
        // If initialization fails, the application exits.
        Log_Error(m_paraRef.log) << "IPC initialization failed";
    }
    Log_Info(m_paraRef.log) << "End Init().";
}


void McuCanFlash::McuDecodeUDSMsg(int16_t length){

   if (McuUDSpayload[0] == 0x34 ){        
       processService34();
   }
   else if (McuUDSpayload[0] == 0x36){
       processService36();
    }
    else if (McuUDSpayload[0] == 0x37){     
       processService37();	  
    }
    else if(McuUDSpayload[0] == 0x31){
        McuProcessRID();
    }
    else if(McuUDSpayload[0] == 0x22){
        McuProcessDID();
    }
    else{
        ServiceDefualt_res l_ServiceDefualt_res;
        l_ServiceDefualt_res.sid_res=McuUDSpayload[0];
        ipc_Mcu_response((uint8_t*) &l_ServiceDefualt_res, sizeof(l_ServiceDefualt_res));

    }
    Log_Warn(m_paraRef.log) << "exit test_diag ";   
   }
void McuCanFlash::processService34(void){
     //if(m_diagRequestSeq == McuDiagHanderRequestSequence::kStateInit){       
            Service34_req Service34_req_data;
            m_Service34_res.nrc =0;
            memcpy(&Service34_req_data, &McuUDSpayload[0],IPCRecivedDataLength);
            Log_Debug(m_paraRef.log) << "Service 34 file size"<<Service34_req_data.FileSize;
            auto msgPtr = std::make_unique<DiagRequestDownloadReq>();
            Log_Debug(m_paraRef.log) << "Download req by 34, use the default path:" << ota_paths::SW_PACKAGE_PATH;
            msgPtr->setFilepath(ota_paths::SW_PACKAGE_PATH);
            Ser34_request_size = Service34_req_data.FileSize;
            Total_Size_recived =0;
            msgPtr->setFileSize(Ser34_request_size);  
            getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));  
            Log_Debug(m_paraRef.log) << "after event 0x34";            
            m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;         
        #if 0
        }
        else{
            memset(&McuUdsResponse, 0, sizeof( McuUdsResponse));
            McuUdsResponse[0] = 0x74;    
            McuUdsResponse[0] = uint8_t(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);            
        }
        #endif
}
void McuCanFlash::processService36(void){  

        Service36_req Service36_req_data; 
        m_Service36_res.nrc =0;
        memcpy(&Service36_req_data, &McuUDSpayload[0],IPCRecivedDataLength);    
	    Log_Debug(m_paraRef.log) << "Enter Service 36";
        UDS_36_TransmittingData transmittingData;
        transmittingData.blockSequenceCounter = Service36_req_data.blockSize;
        Log_Debug(m_paraRef.log) << "Service36_req_data.blockSize"<<Service36_req_data.blockSize;
        std::copy(&Service36_req_data.data[0], &Service36_req_data.data[IPCRecivedDataLength-2], std::back_inserter(transmittingData.data));
        Total_Size_recived += IPCRecivedDataLength-2;
        if (transmittingData.getPayload().size() < SID_36_MINIUM_DATA_LENGTH_DOWNLOAD) {
            Log_Debug(m_paraRef.log) << "SID_36_MINIUM_DATA_LENGTH_DOWNLOAD";
            m_Service36_res.nrc= uint8_t(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
            ipc_Mcu_response((uint8_t*) &m_Service36_res, sizeof(m_Service36_res));
        }
        else {
            if (m_diagRequestSeq == McuDiagHanderRequestSequence::kStateReqTrasferFile || m_diagRequestSeq == McuDiagHanderRequestSequence::kStateTransferData) {
                auto msgPtr = std::make_unique<DiagTransferDataReq>();
                msgPtr->setBlockCounter(transmittingData.blockSequenceCounter);
                const Vector<UInt8> data{transmittingData.data.begin(), transmittingData.data.end()};
                msgPtr->setData(data);
                getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
                m_diagRequestSeq = McuDiagHanderRequestSequence::kStateTransferData;
                Log_Debug(m_paraRef.log) << "transferData ::Correct sequence";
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
            }
        }
        else {
            m_Service37_res.nrc= uint8_t(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
            ipc_Mcu_response((uint8_t*) &m_Service37_res, sizeof(m_Service37_res));
            m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;
            Log_Error(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode 37 sid sequence is not correct!";
        }
    }

void McuCanFlash::McudiagRequestingtoDownloadRes( Message& msg){
    const DiagRequestDownloadRes* const diagRequestDownloadRes = dynamic_cast<DiagRequestDownloadRes*>(&msg);
    Log_Debug(m_paraRef.log) << "McudiagRequestingtoDownloadRes";     
   
    if(diagRequestDownloadRes->isError() == true){        
       m_Service34_res.nrc =uint8_t(diagRequestDownloadRes->getErrCode());
       Log_Debug(m_paraRef.log) << "McudiagRequestingtoDownloadRes NRC error code ="<<int(m_Service34_res.nrc);
       m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;         

    }
    ipc_Mcu_response((uint8_t *) &m_Service34_res, sizeof(m_Service34_res));   
}

void McuCanFlash::McudiagTransmittingDataRes(Message& msg){
    const DiagTransferDataRes* const diagTransferDataRes = dynamic_cast<DiagTransferDataRes*>(&msg); 
    m_Service36_res.blockSize = diagTransferDataRes->blockCounter();    
    Log_Debug(m_paraRef.log) << "McudiagTransmittingDataRes Block Number ="<<int(m_Service36_res.blockSize);
    if(diagTransferDataRes->isError() == true){
       m_Service36_res.nrc = uint8_t(diagTransferDataRes->getErrCode());
       m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;    

       Log_Debug(m_paraRef.log) << "McudiagTransmittingDataRes NRC error code ="<<int(m_Service36_res.nrc);
    }    
    ipc_Mcu_response((uint8_t*) &m_Service36_res, sizeof(m_Service36_res));
}

void McuCanFlash::McudiagRequestingtoExitDownloadingModeRes( Message& msg){
   
	Log_Debug(m_paraRef.log) << "McudiagRequestingtoExitDownloadingModeRes";
    const DiagTransferExitRes* const diagTransferExitRes = dynamic_cast<DiagTransferExitRes*>(&msg);
    if(diagTransferExitRes->isError() == true){        
       m_Service37_res.nrc =uint8_t(diagTransferExitRes->getErrCode());
       Log_Debug(m_paraRef.log) << "McudiagRequestingtoExitDownloadingModeRes NRC error code ="<<int(m_Service37_res.nrc);
       //m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;         

    }

    ipc_Mcu_response((uint8_t *) &m_Service37_res, sizeof(m_Service37_res));   
}

//================testing RID DDO3==================================
 void McuCanFlash::McuProcessRID(void){    
    if(RID_value==0xdd03){
        Log_Debug(m_paraRef.log) << "diagVersionInstallation";
        auto msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, ota_paths::SW_PACKAGE_PATH);
        m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    }
    else{
           
        ServiceDefualt_res l_ServiceDefualt_res;
        l_ServiceDefualt_res.sid_res=McuUDSpayload[0];
        l_ServiceDefualt_res.results=0x22;
        ipc_Mcu_response((uint8_t*) &l_ServiceDefualt_res, sizeof(l_ServiceDefualt_res));

    }
    
 }

void McuCanFlash::McuResponseRID(Message& msg){ 
    Log_Debug(m_paraRef.log) << "McuResponseRID";
    m_Service31_res.results =0;
    ipc_Mcu_response((uint8_t *) &m_Service31_res, sizeof(m_Service31_res));  
}

void McuCanFlash::McuProcessDID(void){


    static UInt32 installProgress{0}; 
    Service22_req l_Service22_req; 
    memcpy(&l_Service22_req,&McuUDSpayload[0],sizeof(l_Service22_req));
    if(l_Service22_req.did != 0xf0f2){
  
        ServiceDefualt_res l_ServiceDefualt_res;
        l_ServiceDefualt_res.sid_res=McuUDSpayload[0];
        l_ServiceDefualt_res.results=0x22;
        ipc_Mcu_response((uint8_t*) &l_ServiceDefualt_res, sizeof(l_ServiceDefualt_res));  
    }
    else{

        if (installProgress != static_cast<UInt32>(m_installProgress)) {
             Log_Debug(m_paraRef.log) << "diagInstallationProgressandResultObtaining "
                                 << static_cast<UInt32>(m_installProgress) << "% "
                                 << uint8_t(m_installStatus);
             installProgress = static_cast<UInt32>(m_installProgress);
		
        }
    Log_Debug(m_paraRef.log) << "McuResponseRID";
    m_Service22_res.progress = m_installProgress;
    m_Service22_res.status = (uint8_t)m_installStatus;
    ipc_Mcu_response((uint8_t *) &m_Service22_res, sizeof(m_Service22_res));  
    }
}

void McuCanFlash:: McuResponseDID(Message& msg){
  if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagGetResultInd* const diagGetResultInd = dynamic_cast<DiagGetResultInd*>(&msg);
        if (diagGetResultInd != nullptr) {
            m_installProgress = diagGetResultInd->installProgress();
            m_installStatus =McuDiagGetResultDef(diagGetResultInd->installStatus());
            Log_Trace(m_paraRef.log) << "Progress:" << std::hex << static_cast<UInt32>(m_installProgress);
            Log_Trace(m_paraRef.log) << "Status:" << uint8_t(m_installStatus);
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagGetResultInd msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "msg error";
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
    Int32 recv_ret = hb_ipcfhal_recv(data, 4096, timeout_ms, &ipcf_generic_ch);
  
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

void McuCanFlash::write_int32(UInt8 * s, int num)
{
    s[0] = (num >> 0) & 0xFF;
    s[1] = (num >> 8) & 0xFF;
    s[2] = (num >> 16) & 0xFF;
    s[3] = (num >> 24) & 0xFF;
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
