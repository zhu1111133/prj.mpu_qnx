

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
  //  registerEventCallback(MsgId::kFuncGetVehicleStatus, std::bind(&VehicleDataRequester::funcGetVehicleStatusReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncMcuDiagRequest, std::bind(&VehicleDataRequester::prepareMcuUDSmsg, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncStopQueryVehicleStatus, std::bind(&VehicleDataRequester::stopQueryReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncMcuDiagRequest, std::bind(&VehicleDataRequester::McuSendUDSMsg, this, std::placeholders::_1));
}
void VehicleDataRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    ReadIPCdataPerEachcycle();
}

void VehicleDataRequester::ReadIPCdataPerEachcycle(void){

   while(1){
    if(Programing_session == false ){
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        reqMcuHandshake();
    }
    else if(Programing_session == true){
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        
    }
    else {
      ;
    }


   }

}
void VehicleDataRequester::prepareMcuUDSmsg(Message& msg){

}
void VehicleDataRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    stopQueryThread();
    cleanup_ipc();
}

void VehicleDataRequester::stopQueryThread()
{
    m_stopQuery = true;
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

void VehicleDataRequester::processVehicleData(const Vector<UInt8>& data)
{
//    if (data.size() < sizeof(st_McuVehicle_type)) {
//        Log_Error(m_paraRef.log) << "invalid data size " << data.size();
//        return;
//    }
//
//    // little endian
//    const ActualGearEnum actualGear = static_cast<ActualGearEnum>(data[0]);
//    const ActualGearValidEnum actualGearValid = static_cast<ActualGearValidEnum>((data[2] << 8) | data[1]);
//    const UInt16 vehicleSpeedVSOSig = static_cast<UInt16>((data[4] << 8) | data[3]);
//    const VehicleSpeedVSOSigValidEnum vehicleSpeedVSOSigValid = static_cast<VehicleSpeedVSOSigValidEnum>((data[6] << 8) | data[5]);
//
//    VectorVehicleData out{};
//
//    if (vehicleSpeedVSOSigValid == VehicleSpeedVSOSigValidEnum::Vaild) {
//        if (isPrintCycle()) {
//            Log_Info(m_paraRef.log) << "origin speed " << vehicleSpeedVSOSig << ", real speed " << static_cast<Double>(vehicleSpeedVSOSig) * 0.0625;
//        }
//        out.push_back({"Speed", std::to_string(static_cast<Double>(vehicleSpeedVSOSig) * 0.0625)});
//    }
//    else {
//        if (isPrintCycle()) {
//            Log_Warn(m_paraRef.log) << "invalid speed";
//        }
//    }
//    if (actualGearValid == ActualGearValidEnum::Vaild) {
//        /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
//        static Map<ActualGearEnum, String> sActualGearMap{
//            {ActualGearEnum::GearP, "P"},
//            {ActualGearEnum::GearR, "R"},
//            {ActualGearEnum::GearN, "N"},
//            {ActualGearEnum::GearD, "D"},
//        };
//        if (isPrintCycle()) {
//            Log_Info(m_paraRef.log) << "Gear " << static_cast<uint16_t>(actualGear);
//        }
//        if (sActualGearMap.count(actualGear) != 0) {
//            if (isPrintCycle()) {
//                Log_Info(m_paraRef.log) << "Gear " << sActualGearMap.at(actualGear);
//            }
//            out.push_back({"Gear", sActualGearMap.at(actualGear)});
//        }
//    }
//    else {
//        if (isPrintCycle()) {
//            Log_Warn(m_paraRef.log) << "invalid gear";
//        }
//    }
//
//    // if the data is requested by otaclient msg
//    if (m_promiseMap.count(m_outsideReqID.load()) > 0 && m_reqByOutside.load()) {
//        auto pr = safeMapAt(m_outsideReqID.load());
//        Promise<VectorVehicleData>* const p = pr.get<Promise<VectorVehicleData>>();
//        if (nullptr != p) {
//            p->set_value(out);
//            safeMapErase(m_outsideReqID.load());
//        }
//        m_reqByOutside.store(false);
//    }
//    else if (m_promiseMap.count(m_reqID.load()) > 0) {  // requested by inside thread query
//        auto pr = safeMapAt(m_reqID.load());
//        Promise<VectorVehicleData>* const p = pr.get<Promise<VectorVehicleData>>();
//        if (nullptr != p) {
//            p->set_value(out);
//            safeMapErase(m_reqID.load());
//        }
//    }
//    else {
//        // if the id is not in the map, it means this message is not otaclient requests.
//        Log_Info(m_paraRef.log) << "there is event from MCU that not requested by otaclient ";
//    }
//
}

void VehicleDataRequester::stopQueryReq(const Message& msg)
{
    std::ignore = msg;
    Log_Info(m_paraRef.log) << "received stop query vehicle data thread msg";
    stopQueryThread();
}

void VehicleDataRequester::startQueryReq(const Message& msg)
{
    std::ignore = msg;
    Log_Info(m_paraRef.log) << "received start query vehicle data thread msg";
    m_queryThread = Thread(&VehicleDataRequester::queryMcuVehicleData, this);
    m_stopQuery = false;
}

void VehicleDataRequester::queryMcuVehicleData()
{
    Log_Info(m_paraRef.log) << "start queryMcuVehicleData thead";
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("queryVeData");
    // call the EventService::stop() will set the flag to true
    while (!m_endflag && !m_stopQuery) {
        if (!g_ipc_is_ready) {
            Log_Warn(m_paraRef.log) << __func__ << " ipc not ready";
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }
        m_reqID++;
        VectorVehicleData vectorVehicleData{};

        const UInt32 vehicleSpeed = reqVehicleSpeed();
        //Log_Debug(m_paraRef.log) << "[resp] Vehicle Speed Raw = " << vehicleSpeed << ", Phy = " << static_cast<Double>((vehicleSpeed) * g_vehicleSpeed_factor_f32);
        vectorVehicleData.push_back({"Speed", std::to_string(static_cast<Double>(vehicleSpeed) * g_vehicleSpeed_factor_f32)});
        
        const ActualGearEnum actualGear = static_cast<ActualGearEnum>(reqPowerMode());
        //Log_Debug(m_paraRef.log) << "[resp] Power Mode: " << std::hex << static_cast<int>(actualGear) << std::dec;
        static Map<ActualGearEnum, String> sActualGearMap{
            {ActualGearEnum::GearP, "P"},
            {ActualGearEnum::GearR, "R"},
            {ActualGearEnum::GearN, "N"},
            {ActualGearEnum::GearD, "D"},
        };
        if (sActualGearMap.count(actualGear) != 0) {
            vectorVehicleData.push_back({"Gear", sActualGearMap.at(actualGear)});
        }
        
        // Fill Vehicle Data into map
        for (const auto& item : vectorVehicleData) {
            m_paraRef.dataMgr->updateVehicleStatus(item.key, item.value);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    Log_Info(m_paraRef.log) << "exit queryMcuVehicleData thread";
}

UInt32 VehicleDataRequester::reqVehicleSpeed()
{
    //Log_Debug(m_paraRef.log) << "[req] Vehicle Speed from MCU";
    Vector<UInt8> request_msg;
    request_msg.push_back(static_cast<UInt8>(IPCRequesID::VehicleSpeed));
    Vector<UInt8> response_msg(MAX_RESP_BUFFER_SIZE); 

    Int32 result = ipc_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[0] == static_cast<UInt8>(IPCRequesID::VehicleSpeed)) {
        UInt8 resp_length = response_msg[1];
        if(resp_length == 4) {
            UInt32 l_vehicleSpeedRaw = ((static_cast<UInt32>(response_msg[2]) << 24) |
                                         (static_cast<UInt32>(response_msg[3]) << 16) |
                                         (static_cast<UInt32>(response_msg[4]) << 8)  |
                                         (static_cast<UInt32>(response_msg[5])));      
            return l_vehicleSpeedRaw;
        } else {
            Log_Warn(m_paraRef.log) << "[resp] wrong Resp_size" << resp_length << "received from MCU";
            return g_signal_ErrorValue_u32;
        }
    } else {
        Log_Warn(m_paraRef.log) << "[resp] wrong Resp_ID" << static_cast<Int8>(response_msg[0]) << "received from MCU";
        return g_signal_ErrorValue_u32;
    }
}

UInt8 VehicleDataRequester::reqPowerMode()
{
    //Log_Debug(m_paraRef.log) << "[req] Power Mode from MCU";
    Vector<UInt8> request_msg;
    request_msg.push_back(static_cast<UInt8>(IPCRequesID::PowerMode));
    Vector<UInt8> response_msg(MAX_RESP_BUFFER_SIZE); 

    Int32 result = ipc_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[0] == static_cast<UInt8>(IPCRequesID::PowerMode)) {
        UInt8 resp_length = response_msg[1];
        if(resp_length == 1) {
            UInt8 l_PowerMode = static_cast<UInt8>(response_msg[2]);
            return l_PowerMode;
        } else {
            Log_Warn(m_paraRef.log) << "[resp] wrong Resp_size" << resp_length << "received from MCU";
            return g_signal_ErrorValue_u8;
        }
    } else {
        Log_Warn(m_paraRef.log) << "[resp] wrong Resp_ID" << static_cast<UInt8>(response_msg[0]) << "received from MCU";
        return g_signal_ErrorValue_u8;
    }
}

void VehicleDataRequester::reqMcuHandshake()
{
    //Log_Debug(m_paraRef.log) << "[req] Software Version from MCU";
    Vector<UInt8> request_msg;
    request_msg.push_back(static_cast<UInt8>(IPCRequesID::Handshake));
    Vector<UInt8> response_msg(MAX_RESP_BUFFER_SIZE); 

    Int32 result = ipc_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[0] == static_cast<UInt8>(IPCRequesID::Handshake)) {
        UInt8 resp_length = response_msg[1];
        if(resp_length == 15) {
            //Log_Debug(m_paraRef.log) << "[resp] MCU SW Version = "<< std::string(response_msg.begin()+2, response_msg.end());
        } else {
           // Log_Warn(m_paraRef.log) << "[resp] wrong Resp_size" << resp_length << "received from MCU";
        }
    } else {
        //Log_Warn(m_paraRef.log) << "[resp] wrong Resp_ID" << static_cast<UInt8>(response_msg[0]) << "received from MCU";
    }
}

void VehicleDataRequester::McuDecodeUDSMsg(void){

    auto msgPtr = std::make_unique<McuDiagReq>();
    msgPtr->m_ptrpayload = McuUDSpayload;
    const SeqId id = getEvent().setMsgId(*msgPtr.get());
    getEvent().sendEvent(EventId::EventDiagProvider, std::move(msgPtr));

}
//Message& msg
void VehicleDataRequester::McuSendUDSMsg(Message& msg){

    const McuDiagRes* const rmsg = dynamic_cast<McuDiagRes*>(&msg);
   // msgPtr->m_ptrpayload = McuUDSpayload;
    McuUdsResponse[0] =rmsg->m_ptrpayload[0];
    McuUdsResponse[1] =rmsg->m_ptrpayload[1];
    //   Int32 ipc_Mcu_response(const std::vector<UInt8>& request_msg);
    //std::vector<UInt8> request_msg;

    ipc_Mcu_response(rmsg->m_ptrpayload);

}


void VehicleDataRequester::reqMcuSoftwareVersion()
{
    //Log_Debug(m_paraRef.log) << "[req] Software Version from MCU";
    Vector<UInt8> request_msg;
    request_msg.push_back(static_cast<UInt8>(IPCRequesID::McuSoftwareVersion));
    Vector<UInt8> response_msg(MAX_RESP_BUFFER_SIZE); 

    Int32 result = ipc_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[0] == static_cast<UInt8>(IPCRequesID::McuSoftwareVersion)) {
        UInt8 resp_length = response_msg[1];
        if(resp_length == 15) {
            Log_Debug(m_paraRef.log) << "[resp] MCU SW Version = " 
                         << std::string(response_msg.begin()+2, response_msg.end());
        } else {
            Log_Warn(m_paraRef.log) << "[resp] wrong Resp_size" << resp_length << "received from MCU";
        }
    } else {
        Log_Warn(m_paraRef.log) << "[resp] wrong Resp_ID" << static_cast<UInt8>(response_msg[0]) << "received from MCU";
    }
}

void VehicleDataRequester::funcGetVehicleStatusReq(Message& msg)
{
    //VectorVehicleData vectorVehicleData{};
    ///* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    //const FuncGetVehicleStatusReq* const reqMsg = dynamic_cast<FuncGetVehicleStatusReq*>(&msg);
    //if (nullptr != reqMsg) {
    //    if (!g_ipc_is_ready) {
    //        Log_Warn(m_paraRef.log) << __func__ << " ipc not ready";
    //    }
    //    else {
    //        reqVehicleSpeed();
    //        reqPowerMode();
    //    }
    //}
    //getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncGetVehicleStatusRes>(vectorVehicleData));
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

Int32 VehicleDataRequester::ipc_request_response(const std::vector<UInt8>& request_msg, std::vector<UInt8>& response_msg) {
    
    // 1. Send the request to MCU
    int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, request_msg.data(), request_msg.size());
    if (send_ret < 0) {
        Log_Debug(m_paraRef.log) << " send to MCU failed!";
        return -1; 
    }

    // 2. Wait for the response from MCU
    Int32 timeout_ms = RES_TIMEOUT_VAL;
    Int32 recv_ret = hb_ipcfhal_recv(response_msg.data(), response_msg.size(), timeout_ms, &ipcf_generic_ch);
  
    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0)
    {
        Log_Debug(m_paraRef.log) << "Recv failed: ret =" << recv_ret;
    } 
    else if (recv_ret == -IPCF_HAL_E_TIMEOUT)
    {
        Log_Debug(m_paraRef.log) << "Recv timeout: ret= " << recv_ret;

    }
    else 
    {
        response_msg.resize(recv_ret); 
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
