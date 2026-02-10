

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

/// @file         src/app/otaclient/Components/VehicleDataRequester/vehicledatarequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "vehicledatarequester.hpp"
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
std::atomic<bool> g_ipc_is_ready{false};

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

VehicleDataRequester::VehicleDataRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "VehicleDataReq"}
    , std::enable_shared_from_this<VehicleDataRequester>{}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create VehicleDataRequester";
    registerEventCallback(MsgId::kFuncGetVehicleStatus, std::bind(&VehicleDataRequester::funcGetVehicleStatusReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncStartQueryVehicleStatus, std::bind(&VehicleDataRequester::startQueryReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncStopQueryVehicleStatus, std::bind(&VehicleDataRequester::stopQueryReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagRequestDownload,std::bind(&VehicleDataRequester::McudiagRequestingtoDownloadRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagTransferData,std::bind(&VehicleDataRequester::McudiagTransmittingDataRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagTransferExit,std::bind(&VehicleDataRequester::McudiagRequestingtoExitDownloadingModeRes, this, std::placeholders::_1));
}

void VehicleDataRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    m_queryThread = Thread(&VehicleDataRequester::ReadIPCdataPerEachcycle, this);
}

void VehicleDataRequester::ReadIPCdataPerEachcycle(void){
    std::this_thread::sleep_for(std::chrono::milliseconds(10000));

    while(!m_endflag){
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    //auto return_value = ipc_request_response(McuUDSpayload);
        //if(return_value >=0){
             McuDecodeUDSMsg(1);
            // Log_Debug(m_paraRef.log) << "ReadIPCdataPerEachcycle";

        //} 
    }
}

void VehicleDataRequester::funcGetVehicleStatusReq(Message& msg){}
void VehicleDataRequester::stopQueryReq(const Message& msg){}
void VehicleDataRequester::startQueryReq(const Message& msg){}

void VehicleDataRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    cleanup_ipc();
    m_endflag = true;
    stopQueryThread();
}

void VehicleDataRequester::stopQueryThread()
{
    if (m_queryThread.joinable()) {
        Log_Info(m_paraRef.log) << "stop m_queryThread";
        m_queryThread.join();
        Log_Info(m_paraRef.log) << "stop m_queryThread done";
    }
}

void VehicleDataRequester::init()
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
bool Data_sent = false;


bool Conversion :: verifyTheBlockNumber(void){
    for (int i =0; i<15; i++){
       if(ipcBlock[i].blocknumber ==  (ipcBlock[0].blocknumber) +i){
        return true;
       }
       else{
         return false;
       }
    }
}
void Conversion :: updataTotalIpcData(void){
    totallength += lenght;
}

void Conversion :: setTheLengthofDatarecived(uint16_t inputlenth){
    lenght = inputlenth;
}
void Conversion :: settheIPCData(uint8_t *ptr){
    std::copy(ptr, (ptr +lenght), std::back_inserter(UDS_36_TransmittingData_test.data));
    UDS_36_TransmittingData_test.blockSequenceCounter++;

}
void Conversion :: reset(void){
    SID =0;
    memset(&UDS_36_TransmittingData_test,0, sizeof(UDS_36_TransmittingData_test)); 
    memset(ipcBlock,0,sizeof(ipcBlock));
    lenght =0;
    totallength =0;
}


class Conversion Data_36_test;
uint8_t NoCycleCompleted =0;
void VehicleDataRequester::McuDecodeUDSMsg(int16_t length){

    auto msgPtr = std::make_unique<DiagRequestDownloadReq>();
    ///===== Testing Purpose.
   if (Data_sent == false&& NoCycleCompleted ==0 &&McuUDSpayload[0] == 0x34){
        Log_Debug(m_paraRef.log) << "Download req by 34, use the default path:" << ota_paths::SW_PACKAGE_PATH;
        msgPtr->setFilepath(ota_paths::SW_PACKAGE_PATH);
        msgPtr->setFileSize(0x1000);  
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));  
        Data_sent = true;     // std::this_thread::sleep_for(std::chrono::milliseconds(400));
		Log_Debug(m_paraRef.log) << "after event 0x34";
        m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;
   }
   else if (McuUDSpayload[0] == 0x36 && Data_sent == false){
        UDS_36_TransmittingData_MCU.setTheLengthofDatarecived(length);
        UDS_36_TransmittingData_MCU.settheIPCData(&(McuUDSpayload[1]));
        UDS_36_TransmittingData_MCU.updataTotalIpcData();        
        //std::this_thread::sleep_for(std::chrono::milliseconds(400));
	    Log_Debug(m_paraRef.log) << "Enter Service 36";
        UDS_36_TransmittingDataAck ack{};
        Log_Debug(m_paraRef.log) << "transferData";
        auto transmittingData = UDS_36_TransmittingData_MCU.UDS_36_TransmittingData_test;
        if (transmittingData.getPayload().size() < SID_36_MINIUM_DATA_LENGTH_DOWNLOAD) {
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
            ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
            Log_Debug(m_paraRef.log) << "SID_36_MINIUM_DATA_LENGTH_DOWNLOAD";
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
                ack.setError(UDSMessage::UDSErrorDef::UDSNG);
                ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
                Log_Debug(m_paraRef.log) << "transferData ::kRequestSequenceError";
                m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;
             }
        }

    }
    else if (McuUDSpayload[0] == 0x37){
      // std::this_thread::sleep_for(std::chrono::milliseconds(400));
        UDS_37_RequestingtoExitDownloadingModeAck ack{};
        Log_Debug(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode";

        if (m_diagRequestSeq == McuDiagHanderRequestSequence::kStateReqTrasferFile || m_diagRequestSeq == McuDiagHanderRequestSequence::kStateTransferData) {
        // sid nrc priority 24 > 13, first judge sequence, second judge length = 0(sid37 cmd only have sid, do not have data parameters)
            if (length != 0) {
                ack.setError(UDSMessage::UDSErrorDef::UDSNG);
                ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
                Log_Error(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode 37 sid length is not zero!";
             }
            else {
                auto msgPtr = std::make_unique<DiagTransferExitReq>();
                getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
                m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqExitDownload;
            }
        }
        else {
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
            ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
            // m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
            Log_Error(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode 37 sid sequence is not correct!";
        }

	   UDS_36_TransmittingData_MCU.reset();
    }
    Log_Warn(m_paraRef.log) << "exit test_diag ";
   
   }

//Message& msg
void VehicleDataRequester::McuSendUDSMsg(Message &msg){

    const McuDiagRes* const rmsg = dynamic_cast<McuDiagRes*>(&msg);
   // msgPtr->m_ptrpayload = McuUDSpayload;
    McuUdsResponse[0] =rmsg->m_ptrpayload[0];
    McuUdsResponse[1] =rmsg->m_ptrpayload[1];
   // std::this_thread::sleep_for(std::chrono::milliseconds(400));
	Log_Debug(m_paraRef.log) << "McuSendUDSMsg";
   // ipcfhal_send(ipcf_generic_ch_tx, &McuUdsResponse, 2);

    //ipc_Mcu_response(rmsg->m_ptrpayload);
     Data_sent = false;
     NoCycleCompleted ++;
    
}

void VehicleDataRequester::McudiagRequestingtoDownloadRes(const Message& msg){
   // msgPtr->m_ptrpayload = McuUDSpayload;
   // McuUdsResponse[0] =rmsg->m_ptrpayload[0];
   // McuUdsResponse[1] =rmsg->m_ptrpayload[1];
   // std::this_thread::sleep_for(std::chrono::milliseconds(400));
	//Log_Debug(m_paraRef.log) << "McuSendUDSMsg"<<rmsg->m_ptrpayload[0];
    std::vector<UInt8> request_msg;
    request_msg.push_back( 0x74);
    request_msg.push_back( 0);
    ipc_Mcu_response( request_msg);

    //ipc_Mcu_response(rmsg->m_ptrpayload);
     Data_sent = false;
     NoCycleCompleted ++;
}
void VehicleDataRequester::McudiagTransmittingDataRes(const Message& msg){
    McuUdsResponse[0] =0x76;
    McuUdsResponse[1] =0;
   // std::this_thread::sleep_for(std::chrono::milliseconds(400));

    std::vector<UInt8> request_msg;
    request_msg.push_back( McuUdsResponse[0]);
    request_msg.push_back( McuUdsResponse[1]);
    ipc_Mcu_response( request_msg);

    //ipc_Mcu_response(rmsg->m_ptrpayload);
     Data_sent = false;
     NoCycleCompleted ++;
}
void VehicleDataRequester::McudiagRequestingtoExitDownloadingModeRes(const Message& msg){
   
   // msgPtr->m_ptrpayload = McuUDSpayload;
    McuUdsResponse[0] =0x77;
    McuUdsResponse[1] =0;
   // std::this_thread::sleep_for(std::chrono::milliseconds(400));
	Log_Debug(m_paraRef.log) << "McuSendUDSMsg";
    std::vector<UInt8> request_msg;
    request_msg.push_back( McuUdsResponse[0]);
    request_msg.push_back( McuUdsResponse[1]);
    ipc_Mcu_response( request_msg);
     Data_sent = false;
     NoCycleCompleted ++;
}



Bool VehicleDataRequester::initialize_ipc()
{
    bool is_ok = true; 
    const char *json_path = g_ctx.ipcfhal_config;
    Int32 ret = 0;

    // --- Initialize RX channel ---
    if (!flag_initialized)
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch0", &ipcf_generic_ch, json_path);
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
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch1", &ipcf_generic_ch_tx, json_path);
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

void VehicleDataRequester::cleanup_ipc()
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

Int32 VehicleDataRequester::ipc_request_response(uint8_t data[]) {
    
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
        Log_Debug(m_paraRef.log) << "Recv timeout: ret= " << recv_ret;

    }

    return recv_ret; // Return the result 
}

Int32 VehicleDataRequester::ipc_Mcu_response(const std::vector<UInt8>& request_msg) {
    
    // 1. Send the request to MCU
    int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, request_msg.data(), request_msg.size());
    if (send_ret < 0) {
        Log_Debug(m_paraRef.log) << " send to MCU failed!";
        return -1; 
    }
    return send_ret; // Return the result 
}

void VehicleDataRequester::write_int32(UInt8 * s, int num)
{
    s[0] = (num >> 0) & 0xFF;
    s[1] = (num >> 8) & 0xFF;
    s[2] = (num >> 16) & 0xFF;
    s[3] = (num >> 24) & 0xFF;
}

Int32 VehicleDataRequester::ipcfhal_send(ipcfhal_chan_t* channel, const UInt8* data, int len)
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
