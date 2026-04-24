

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
#include "typesdefine.hpp"

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <unistd.h>


#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"

/* PRQA S 2442,5003 EOF */

// PRQA S 2311, 2427, 2641, 4117 EOF 
// 2311 # Global atomic flag for IPC status synchronization across modules.
// 2427 # Casting to 'int' is required to match the signature of the underlying HAL function 'hb_ipcfhal_send'.
// 2641 # Global atomic flag for IPC status synchronization across modules.
// 4117 # variable is intentionally immutable. It serves as a safe unsigned intermediate
// PRQA S 1014, 1060, 3000, 3803, 4211, 4212, 4677, 5186 EOF # 1014 variable shadowing; 1060 included header not used directly; 3000 signed/unsigned conversion; 3803 return value intentionally unused; 4211 inline function in header; 4212 non-inline function in header; 4677 exception specification; 5186 ctime library used for IPC

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
namespace
{
constexpr int32_t SMP_1KB_LEN = 1024;          /**< sample send and recv data length*/
constexpr int32_t SMP_4KB_LEN = 1024 * 4;      /**< sample send and recv data length*/
constexpr int32_t PAYLOAD_LENGTH = 4;
constexpr int32_t SMP_TIMEOUT_VAL = 1000;      /**< sample recv timeout value*/
constexpr uint32_t SMP_SLEEP_1S = 1U;          /**< sample sleep 1s*/
constexpr uint32_t SMP_SLEEP_10S = 10U;        /**< sample sleep 10s*/
constexpr uint32_t SMP_100CNT = 100U;          /**< sample 100 counts*/
constexpr int32_t SMP_CHAN_NUM = 2;            /**< sample channel number*/
constexpr int32_t SMP_THREAD_NUM_IPC = 2;      /**< sample thread number*/
constexpr int32_t SMP_THREAD_NUM_MAX = 2;      /**< sample thread number*/
constexpr int32_t SMP_ROLL_POS = 4;            /**< sample rolling count position*/
constexpr const char* SMP_CFG_FILE = "/opt/app/ota_app/ota_client/etc/ota_ipcfhal_config.json";  // need to be checked
constexpr int32_t RES_TIMEOUT_VAL = 1000;      /**< recv timeout value*/

constexpr size_t kVehicleDataMaxRespBufferSize = 4096;

std::atomic<bool> g_vehicleDataIpcIsReady{false};

struct th_arg_t {
    int num;
    bool is_running;
    const char *device;
};

struct service_context_t {
    uint32_t package_size;
    const char* ipcfhal_config;
};

struct service_context_t g_vehicleDataCtx = {
    SMP_4KB_LEN,    // package_size
    SMP_CFG_FILE    // ipcfhal_config
};

ipcfhal_chan_t g_vehicleDataIpcRxChan{};
bool g_vehicleDataFlagInitialized = false;
ipcfhal_chan_t g_vehicleDataIpcTxChan{};
bool g_vehicleDataFlagInitializedTx = false;
}  // namespace


namespace
{
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coverity[unclassified_parse_warning] : Reserved for future diagnostic logging enhancements.
inline std::string toString(const bosch::bsw::Vector<uint8_t>& data)
{
    std::ostringstream out;
    out << "Data= ";
    // PRQA S 1724++ # RB_DEVIATION_PJ-W3_rcma_1724
    std::ignore = std::for_each(data.begin(), data.end(), [&out](bosch::bsw::Vector<uint8_t>::value_type v) { out << std::hex << static_cast<bosch::bsw::UInt32>(v) << " "; }); /*PRQA S 3133 ++*/
    return out.str();
}

inline const char* gearToString(const bosch::bsw::otaclient::ActualGearEnum gear) noexcept
{
    switch (gear) {
        case bosch::bsw::otaclient::ActualGearEnum::UNDEFINED: {
            return "UNDEFINED";
        }
        case bosch::bsw::otaclient::ActualGearEnum::GearP: {
            return "P";
        }
        case bosch::bsw::otaclient::ActualGearEnum::GearR: {
            return "R";
        }
        case bosch::bsw::otaclient::ActualGearEnum::GearN: {
            return "N";
        }
        case bosch::bsw::otaclient::ActualGearEnum::GearD: {
            return "D";
        }
        default: {
            return "UNDEFINED";
        }
    }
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
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VehicleDataRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
        g_vehicleDataIpcIsReady.store(true);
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
    std::ignore = data;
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VehicleDataRequester::stopQueryReq(const Message& msg)
{
    std::ignore = msg;
    Log_Info(m_paraRef.log) << "received stop query vehicle data thread msg";
    stopQueryThread();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VehicleDataRequester::startQueryReq(const Message& msg)
{
    std::ignore = msg;
    Log_Info(m_paraRef.log) << "received start query vehicle data thread msg";
    m_queryThread = Thread(&VehicleDataRequester::queryMcuVehicleData, this);
    m_stopQuery = false;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VehicleDataRequester::queryMcuVehicleData()
{
    Log_Info(m_paraRef.log) << "start queryMcuVehicleData thead";
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("queryVeData");
    // call the EventService::stop() will set the flag to true
    while (!m_endflag && !m_stopQuery) {
        if (!g_vehicleDataIpcIsReady.load()) {
            Log_Warn(m_paraRef.log) << __func__ << " ipc not ready";
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }
        m_reqID++;
        VectorVehicleData vectorVehicleData{};

        const UInt32 vehicleSpeed = reqVehicleSpeed();
        const Double vehicleSpeedPhy = static_cast<Double>(vehicleSpeed) * g_vehicleSpeed_factor_f32;
        Log_Debug(m_paraRef.log) << "[resp] Vehicle Speed Raw = " << vehicleSpeed << ", Phy = " << vehicleSpeedPhy;
        vectorVehicleData.push_back({"Speed", std::to_string(vehicleSpeedPhy)});
        
        const ActualGearEnum actualGear = static_cast<ActualGearEnum>(reqGearPosition());
        Log_Debug(m_paraRef.log) << "[resp] GearPosition: " << std::hex << static_cast<int>(actualGear) << std::dec;
        vectorVehicleData.push_back({"Gear", String{gearToString(actualGear)}});
        
        const UInt16 voltage = reqVoltage();
        Log_Debug(m_paraRef.log) << "[resp] Voltage = " << static_cast<UInt16>(voltage);
        vectorVehicleData.push_back({"Voltage", std::to_string(static_cast<UInt16>(voltage) )});

        // Fill Vehicle Data into map
        for (const auto& item : vectorVehicleData) {
            m_paraRef.dataMgr->updateVehicleStatus(item.key, item.value);
            //Log_Debug(m_paraRef.log) << "update vehicle data: " << item.key << " = " << item.value;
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
    Vector<UInt8> response_msg(kVehicleDataMaxRespBufferSize);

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

UInt8 VehicleDataRequester::reqGearPosition()
{
    //Log_Debug(m_paraRef.log) << "[req] Gear Position from MCU";
    Vector<UInt8> request_msg;
    request_msg.push_back(static_cast<UInt8>(IPCRequesID::GearPosition));
    Vector<UInt8> response_msg(kVehicleDataMaxRespBufferSize); 

    Int32 result = ipc_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[0] == static_cast<UInt8>(IPCRequesID::GearPosition)) {
        UInt8 resp_length = response_msg[1];
        if(resp_length == 1) {
            UInt8 l_GearPosition = static_cast<UInt8>(response_msg[2]);
            return l_GearPosition;
        } else {
            Log_Warn(m_paraRef.log) << "[resp] wrong Resp_size" << resp_length << "received from MCU";
            return g_signal_ErrorValue_u8;
        }
    } else {
        Log_Warn(m_paraRef.log) << "[resp] wrong Resp_ID" << static_cast<UInt8>(response_msg[0]) << "received from MCU";
        return g_signal_ErrorValue_u8;
    }
}

UInt16 VehicleDataRequester::reqVoltage()
{
    //Log_Debug(m_paraRef.log) << "[req] ECU Voltage from MCU";
    Vector<UInt8> request_msg;
    request_msg.push_back(static_cast<UInt8>(IPCRequesID::Voltage));
    Vector<UInt8> response_msg(kVehicleDataMaxRespBufferSize); 

    Int32 result = ipc_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[0] == static_cast<UInt8>(IPCRequesID::Voltage)) {
        UInt8 resp_length = response_msg[1];
        if(resp_length == 2) {
            UInt16 l_voltageRaw = static_cast<UInt16>((static_cast<UInt32>(response_msg[2]) << 8U) |
                                         static_cast<UInt32>(response_msg[3]));
            return l_voltageRaw;
        } else {
            Log_Warn(m_paraRef.log) << "[resp] wrong Resp_size" << resp_length << "received from MCU";
            return g_signal_ErrorValue_u16;
        }
    } else {
        Log_Warn(m_paraRef.log) << "[resp] wrong Resp_ID" << static_cast<Int8>(response_msg[0]) << "received from MCU";
        return g_signal_ErrorValue_u16;
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VehicleDataRequester::reqMcuSoftwareVersion()
{
    //Log_Debug(m_paraRef.log) << "[req] Software Version from MCU";
    Vector<UInt8> request_msg;
    request_msg.push_back(static_cast<UInt8>(IPCRequesID::McuSoftwareVersion));
    Vector<UInt8> response_msg(kVehicleDataMaxRespBufferSize);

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
    std::ignore = msg;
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
    const char *json_path = g_vehicleDataCtx.ipcfhal_config;
    Int32 ret = 0;

    // --- Initialize RX channel ---
    if (!g_vehicleDataFlagInitialized)
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch0", &g_vehicleDataIpcRxChan, json_path);
        if (ret < 0)
        {
            Log_Debug(m_paraRef.log) << "[ERROR] RX channel getchan failed!";
            is_ok = false; // On failure, set the flag to false.
        }

        if (is_ok) // Only proceed if the previous step was successful.
        {
            ret = hb_ipcfhal_init(&g_vehicleDataIpcRxChan);
            if (ret < 0) {
                Log_Debug(m_paraRef.log) << "[ERROR] RX channel init failed!";
                is_ok = false;
            }
        }

        if (is_ok)
        {
           ret = hb_ipcfhal_config(&g_vehicleDataIpcRxChan);
           if (ret < 0) {
                Log_Debug(m_paraRef.log) << "[ERROR] RX channel config failed!";
                is_ok = false;
           }
        }

        if(is_ok) {
            g_vehicleDataFlagInitialized = true;
        }
    }

    // --- Initialize TX channel ---
    if (!g_vehicleDataFlagInitializedTx && is_ok) // Only proceed if everything is still ok.
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch1", &g_vehicleDataIpcTxChan, json_path);
        if (ret < 0)
        {
            Log_Debug(m_paraRef.log) << "[ERROR] TX channel getchan failed!";
            is_ok = false;
        }

        if (is_ok)
        {
            ret = hb_ipcfhal_init(&g_vehicleDataIpcTxChan);
            if (ret < 0) {
                Log_Debug(m_paraRef.log) << " Channel[] failed with hb_ipcfhal_init!";
                is_ok = false;
            }
        }

        if(is_ok)
        {
            ret = hb_ipcfhal_config(&g_vehicleDataIpcTxChan);
            if (ret < 0)
            {
                Log_Debug(m_paraRef.log) << "Channel failed with hb_ipcfhal_config!";
                is_ok = false;
            }
        }

        if(is_ok) {
            g_vehicleDataFlagInitializedTx = true;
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
    if (g_vehicleDataFlagInitialized)
    {
        static_cast<void>(hb_ipcfhal_deinit(&g_vehicleDataIpcRxChan));
    }
    if (g_vehicleDataFlagInitializedTx)
    {
        static_cast<void>(hb_ipcfhal_deinit(&g_vehicleDataIpcTxChan));
    }
}

Int32 VehicleDataRequester::ipc_request_response(const std::vector<UInt8>& request_msg, std::vector<UInt8>& response_msg) {
    
    // 1. Send the request to MCU
    Int32 send_ret = ipcfhal_send(&g_vehicleDataIpcTxChan, request_msg.data(), static_cast<int>(request_msg.size()));
    if (send_ret < 0) {
        Log_Debug(m_paraRef.log) << " send to MCU failed!";
        return -1; 
    }

    // 2. Wait for the response from MCU
    Int32 timeout_ms = RES_TIMEOUT_VAL;
    Int32 recv_ret = hb_ipcfhal_recv(response_msg.data(), static_cast<uint32_t>(response_msg.size()), timeout_ms, &g_vehicleDataIpcRxChan);
  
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

void VehicleDataRequester::write_int32(UInt8 * s, int num)
{
    bosch::bsw::UInt32 u_num = static_cast<bosch::bsw::UInt32>(num);
    s[0] = static_cast<bosch::bsw::UInt8>((u_num >> 0) & 0xFFu);
    s[1] = static_cast<bosch::bsw::UInt8>((u_num >> 8) & 0xFFu);
    s[2] = static_cast<bosch::bsw::UInt8>((u_num >> 16) & 0xFFu);
    s[3] = static_cast<bosch::bsw::UInt8>((u_num >> 24) & 0xFFu);  
}

Int32 VehicleDataRequester::ipcfhal_send(ipcfhal_chan_t* channel, const UInt8* data, int len)
{
    int retry_count = 5;

    while (retry_count > 0)
    {
        if (hb_ipcfhal_send(data, static_cast<uint32_t>(len), channel) == static_cast<int32_t>(len)) {
            return 0;
        }
        --retry_count;
        sleep(SMP_SLEEP_1S);
    }

    Log_Debug(m_paraRef.log) << "ipcfhal_send fail!";
    return -1;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
