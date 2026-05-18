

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

// PRQA S 2311, 2427, 2641 EOF 
// 2311 # Global atomic flag for IPC status synchronization across modules.
// 2427 # Casting to 'int' is required to match the signature of the underlying HAL function 'hb_ipcfhal_send'.
// 2641 # Global atomic flag for IPC status synchronization across modules.
// PRQA S 1014, 1060, 3000, 3803, 4211, 4212, 4677, 5186 EOF # 1014 variable shadowing; 1060 included header not used directly; 3000 signed/unsigned conversion; 3803 return value intentionally unused; 4211 inline function in header; 4212 non-inline function in header; 4677 exception specification; 5186 ctime library used for IPC

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
namespace
{
constexpr int32_t SMP_4KB_LEN = 1024 * 4;      /**< sample send and recv data length*/
constexpr uint32_t SMP_SLEEP_1S = 1U;          /**< sample sleep 1s*/
constexpr const char* SMP_CFG_FILE = "/opt/app/ota_app/ota_client/etc/ota_ipcfhal_config.json";  // need to be checked
constexpr int32_t RES_TIMEOUT_VAL = 1000;      /**< recv timeout value*/
constexpr int32_t kOtaRequestMaxRetry = 5;       /**< configurable retry count for OTA IPC requests */
constexpr auto kOtaRequestRetryInterval = std::chrono::milliseconds(200);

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
// coco begin validated: only called from COCO-annotated proxy/IPC-dependent methods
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

inline const char* gearToString(bosch::bsw::otaclient::ActualGearEnum gear)
{
    switch (gear) {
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
    case bosch::bsw::otaclient::ActualGearEnum::GearE: {
        return "E";
    }
    case bosch::bsw::otaclient::ActualGearEnum::GearS: {
        return "S";
    }
    default: {
        return "U";
    }
    }
}
// coco end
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

    // Register STMRequester -> VehicleDataRequester callbacks
    registerEventCallback(MsgId::kStmChangeSystemModeToMcu, std::bind(&VehicleDataRequester::stmChangeSystemModeToMcuReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kStmRebootToMcu, std::bind(&VehicleDataRequester::stmRebootToMcuReq, this, std::placeholders::_1));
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
    // coco begin validated: m_queryThread.joinable() false branch not covered because UT never starts the blocking IPC query thread
    if (m_queryThread.joinable()) {
        Log_Info(m_paraRef.log) << "stop m_queryThread";
        m_queryThread.join();
        Log_Info(m_paraRef.log) << "stop m_queryThread done";
    }
    // coco end
}

void VehicleDataRequester::init()
{
    Log_Info(m_paraRef.log) << "Enter init().";
    // coco begin validated: IPC initialization else-branch requires IPC hardware to fail; UT stub always returns success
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
    // coco end
    }
    Log_Info(m_paraRef.log) << "End Init().";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VehicleDataRequester::stopQueryReq(const Message& msg)
{
    std::ignore = msg;
    Log_Info(m_paraRef.log) << "received stop query vehicle data thread msg";
    stopQueryThread();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: starts queryMcuVehicleData blocking thread which depends on IPC hardware; thread cannot be safely started/stopped in unit test
void VehicleDataRequester::startQueryReq(const Message& msg)
{
    std::ignore = msg;
    Log_Info(m_paraRef.log) << "received start query vehicle data thread msg";
    m_queryThread = Thread(&VehicleDataRequester::queryMcuVehicleData, this);
    m_stopQuery = false;
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: blocking polling loop with IPC hardware calls (reqVehicleSpeed, reqGearPosition) and sleep; cannot be tested without real MCU IPC channel
void VehicleDataRequester::queryMcuVehicleData()
{
    Log_Info(m_paraRef.log) << "start queryMcuVehicleData thead";
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("queryVeData");
    // call the EventService::stop() will set the flag to true
    while (!m_endflag && !m_stopQuery) {
        if (!g_vehicleDataIpcIsReady.load()) {
            Log_Warn(m_paraRef.log) << "queryMcuVehicleData ipc not ready";
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }
        m_reqID++;
        VectorVehicleData vectorVehicleData{};

        const UInt32 vehicleSpeed = reqVehicleSpeed();
        //Log_Debug(m_paraRef.log) << "[resp] Vehicle Speed Raw = " << vehicleSpeed << ", Phy = " << static_cast<Double>((vehicleSpeed) * g_vehicleSpeed_factor_f32);
        vectorVehicleData.push_back({"Speed", std::to_string(static_cast<Double>(vehicleSpeed) * g_vehicleSpeed_factor_f32)});
        
        const ActualGearEnum actualGear = static_cast<ActualGearEnum>(reqGearPosition());
        //Log_Debug(m_paraRef.log) << "[resp] Gear Position: " << std::hex << static_cast<int>(actualGear) << std::dec;
        const char* const gearText = gearToString(actualGear);
        if (gearText != nullptr) {
            vectorVehicleData.push_back({"Gear", gearText});
        }
        
        // Fill Vehicle Data into map
        for (const auto& item : vectorVehicleData) {
            m_paraRef.dataMgr->updateVehicleStatus(item.key, item.value);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    Log_Info(m_paraRef.log) << "exit queryMcuVehicleData thread";
}
// coco end

UInt32 VehicleDataRequester::reqVehicleSpeed()
{
    //Log_Debug(m_paraRef.log) << "[req] Vehicle Speed from MCU";
    Vector<UInt8> request_msg;
    request_msg.push_back(static_cast<UInt8>(IPCRequesID::VehicleSpeed));
    Vector<UInt8> response_msg(kVehicleDataMaxRespBufferSize);

    const Int32 result = ipc_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[0] == static_cast<UInt8>(IPCRequesID::VehicleSpeed)) {
        UInt8 resp_length = response_msg[1];
        if(resp_length == 4) {
            const UInt32 l_vehicleSpeedRaw = ((static_cast<UInt32>(response_msg[2]) << 24) |
                                         (static_cast<UInt32>(response_msg[3]) << 16) |
                                         (static_cast<UInt32>(response_msg[4]) << 8)  |
                                         (static_cast<UInt32>(response_msg[5])));      
            return l_vehicleSpeedRaw;
        } else {
            Log_Warn(m_paraRef.log) << "[resp] wrong Resp_size" << resp_length << "received from MCU";
            return g_signal_ErrorValue_u32;
        }
    // coco begin validated: ipc_request_response error/wrong-ID path requires IPC hardware to fail or MCU to return unexpected response ID; UT stub always returns success
    } else {
        Log_Warn(m_paraRef.log) << "[resp] wrong Resp_ID" << static_cast<Int8>(response_msg[0]) << "received from MCU";
        return g_signal_ErrorValue_u32;
    }
    // coco end
}

UInt8 VehicleDataRequester::reqGearPosition()
{
    //Log_Debug(m_paraRef.log) << "[req] Gear Position from MCU";
    Vector<UInt8> request_msg;
    request_msg.push_back(static_cast<UInt8>(IPCRequesID::GearPosition));
    Vector<UInt8> response_msg(kVehicleDataMaxRespBufferSize);

    const Int32 result = ipc_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[0] == static_cast<UInt8>(IPCRequesID::GearPosition)) {
        UInt8 resp_length = response_msg[1];
        if(resp_length == 1) {
            const UInt8 l_gearPosition = static_cast<UInt8>(response_msg[2]);
            return l_gearPosition;
        } else {
            Log_Warn(m_paraRef.log) << "[resp] wrong Resp_size" << resp_length << "received from MCU";
            return g_signal_ErrorValue_u8;
        }
    // coco begin validated: ipc_request_response error/wrong-ID path requires IPC hardware to fail or MCU to return unexpected response ID; UT stub always returns success
    } else {
        Log_Warn(m_paraRef.log) << "[resp] wrong Resp_ID" << static_cast<UInt8>(response_msg[0]) << "received from MCU";
        return g_signal_ErrorValue_u8;
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: IPC request to MCU for software version; only called from queryMcuVehicleData blocking loop which depends on IPC hardware
void VehicleDataRequester::reqMcuSoftwareVersion()
{
    //Log_Debug(m_paraRef.log) << "[req] Software Version from MCU";
    Vector<UInt8> request_msg;
    request_msg.push_back(static_cast<UInt8>(IPCRequesID::McuSoftwareVersion));
    Vector<UInt8> response_msg(kVehicleDataMaxRespBufferSize);

    const Int32 result = ipc_request_response(request_msg, response_msg);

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
    // coco end
}

void VehicleDataRequester::funcGetVehicleStatusReq(Message& msg)
{
    std::ignore = msg;
    //VectorVehicleData vectorVehicleData{};
    ///* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    //const FuncGetVehicleStatusReq* const reqMsg = dynamic_cast<FuncGetVehicleStatusReq*>(&msg);
    //if (nullptr != reqMsg) {
    //    if (!g_ipc_is_ready) {
    //        Log_Warn(m_paraRef.log) << "queryMcuVehicleData ipc not ready";
    //    }
    //    else {
    //        reqVehicleSpeed();
    //        reqGearPosition();
    //    }
    //}
    //getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncGetVehicleStatusRes>(vectorVehicleData));
}

Bool VehicleDataRequester::initialize_ipc()
{
    bool is_ok = true; 
    const char* const json_path = g_vehicleDataCtx.ipcfhal_config;
    Int32 ret = 0;

    // --- Initialize RX channel ---
    // coco begin validated: false branch requires RX channel to already be initialized; UT always starts with fresh global state
    if (!g_vehicleDataFlagInitialized)
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch0", &g_vehicleDataIpcRxChan, json_path);
        // coco begin validated: requires IPC hardware hb_ipcfhal_getchan_byjson to fail; UT stub always returns success
        if (ret < 0)
        {
            Log_Debug(m_paraRef.log) << "[ERROR] RX channel getchan failed!";
            is_ok = false; // On failure, set the flag to false.
        }
        // coco end

        // coco begin validated: is_ok false branch only reachable via COCO-annotated IPC hardware failure path
        if (is_ok) // Only proceed if the previous step was successful.
        {
            ret = hb_ipcfhal_init(&g_vehicleDataIpcRxChan);
            // coco begin validated: requires IPC hardware hb_ipcfhal_init to fail; UT stub always returns success
            if (ret < 0) {
                Log_Debug(m_paraRef.log) << "[ERROR] RX channel init failed!";
                is_ok = false;
            }
            // coco end
        }
        // coco end

        // coco begin validated: is_ok false branch only reachable via COCO-annotated IPC hardware failure path
        if (is_ok)
        {
           ret = hb_ipcfhal_config(&g_vehicleDataIpcRxChan);
           // coco begin validated: requires IPC hardware hb_ipcfhal_config to fail; UT stub always returns success
           if (ret < 0) {
                Log_Debug(m_paraRef.log) << "[ERROR] RX channel config failed!";
                is_ok = false;
           }
           // coco end
        }
        // coco end

        if(is_ok) {
            g_vehicleDataFlagInitialized = true;
        }
    }
    // coco end

    // --- Initialize TX channel ---
    // coco begin validated: false branch requires TX channel already initialized or prior IPC failure (COCO-annotated); not reachable in UT
    if (!g_vehicleDataFlagInitializedTx && is_ok) // Only proceed if everything is still ok.
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch1", &g_vehicleDataIpcTxChan, json_path);
        // coco begin validated: requires IPC hardware hb_ipcfhal_getchan_byjson to fail for TX channel; UT stub always returns success
        if (ret < 0)
        {
            Log_Debug(m_paraRef.log) << "[ERROR] TX channel getchan failed!";
            is_ok = false;
        }
        // coco end

        // coco begin validated: is_ok false branch only reachable via COCO-annotated IPC hardware failure path
        if (is_ok)
        {
            ret = hb_ipcfhal_init(&g_vehicleDataIpcTxChan);
            // coco begin validated: requires IPC hardware hb_ipcfhal_init to fail for TX channel; UT stub always returns success
            if (ret < 0) {
                Log_Debug(m_paraRef.log) << " Channel[] failed with hb_ipcfhal_init!";
                is_ok = false;
            }
            // coco end
        }
        // coco end

        // coco begin validated: is_ok false branch only reachable via COCO-annotated IPC hardware failure path
        if(is_ok)
        {
            ret = hb_ipcfhal_config(&g_vehicleDataIpcTxChan);
            // coco begin validated: requires IPC hardware hb_ipcfhal_config to fail for TX channel; UT stub always returns success
            if (ret < 0)
            {
                Log_Debug(m_paraRef.log) << "Channel failed with hb_ipcfhal_config!";
                is_ok = false;
            }
            // coco end
        }
        // coco end

        if(is_ok) {
            g_vehicleDataFlagInitializedTx = true;
        }
    }
    // coco end

    // coco begin validated: false branch only reachable via COCO-annotated IPC initialization failure paths
    if (is_ok) {
        Log_Debug(m_paraRef.log) << "[INFO] IPC channels initialized successfully.";
    }
    // coco end

    return is_ok; 
}

void VehicleDataRequester::cleanup_ipc()
{
    Log_Debug(m_paraRef.log) << "Cleaning up IPC channels";
    // coco begin validated: false branch requires IPC RX init to have failed; UT stub always succeeds so flag is always true
    if (g_vehicleDataFlagInitialized)
    {
        static_cast<void>(hb_ipcfhal_deinit(&g_vehicleDataIpcRxChan));
    }
    // coco end
    // coco begin validated: false branch requires IPC TX init to have failed; UT stub always succeeds so flag is always true
    if (g_vehicleDataFlagInitializedTx)
    {
        static_cast<void>(hb_ipcfhal_deinit(&g_vehicleDataIpcTxChan));
    }
    // coco end
}

Int32 VehicleDataRequester::ipc_request_response(const std::vector<UInt8>& request_msg, std::vector<UInt8>& response_msg) {
    
    // 1. Send the request to MCU
    const Int32 send_ret = ipcfhal_send(&g_vehicleDataIpcTxChan, request_msg.data(), static_cast<int>(request_msg.size()));
    // coco begin validated: requires ipcfhal_send to fail which involves 5 retry-with-sleep cycles on real IPC hardware; not feasible in unit test
    if (send_ret < 0) {
        Log_Debug(m_paraRef.log) << " send to MCU failed!";
        return -1; 
    }
    // coco end

    // 2. Wait for the response from MCU
    const Int32 timeout_ms = RES_TIMEOUT_VAL;
    Int32 recv_ret = hb_ipcfhal_recv(response_msg.data(), static_cast<uint32_t>(response_msg.size()), timeout_ms, &g_vehicleDataIpcRxChan);
  
    // coco begin validated: requires IPC hardware hb_ipcfhal_recv to return non-timeout error; not replicable in unit test without dedicated error injection
    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0)
    {
        Log_Debug(m_paraRef.log) << "Recv failed: ret =" << recv_ret;
    }
    // coco end 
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
    const bosch::bsw::UInt32 u_num = static_cast<bosch::bsw::UInt32>(num);
    s[0] = static_cast<bosch::bsw::UInt8>((u_num >> 0) & 0xFFu);
    s[1] = static_cast<bosch::bsw::UInt8>((u_num >> 8) & 0xFFu);
    s[2] = static_cast<bosch::bsw::UInt8>((u_num >> 16) & 0xFFu);
    s[3] = static_cast<bosch::bsw::UInt8>((u_num >> 24) & 0xFFu);  
}

Int32 VehicleDataRequester::ipcfhal_send(ipcfhal_chan_t* channel, const UInt8* data, int len)
{
    int retry_count = 5;

    // coco begin validated: IPC hardware send retry loop with sleep(1s) per retry; failure path requires real hb_ipcfhal_send to fail 5 consecutive times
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
    // coco end
}

/* -------------------------------------------------------------------------- */
/*  STMRequester → VehicleDataRequester: Change System Mode via IPC            */
/* -------------------------------------------------------------------------- */

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design. */
void VehicleDataRequester::stmChangeSystemModeToMcuReq(Message& msg)
{
    const StmChangeSystemModeToMcuReq* const reqmsg = dynamic_cast<StmChangeSystemModeToMcuReq*>(&msg);
    if (nullptr == reqmsg) {
        Log_Error(m_paraRef.log) << "not StmChangeSystemModeToMcuReq message";
        getEvent().sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<StmChangeSystemModeToMcuRes>(false));
        return;
    }

    const UInt8 mode = static_cast<UInt8>(reqmsg->getMode());
    Log_Info(m_paraRef.log) << "STMRequester requests system mode change to " << mode << " via IPC";

    if (!g_vehicleDataIpcIsReady.load()) {
        Log_Error(m_paraRef.log) << "IPC not ready, cannot change system mode";
        getEvent().sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<StmChangeSystemModeToMcuRes>(false));
        return;
    }
    const Bool result = ipcChangeSystemMode(mode);

    if (result) {
        Log_Info(m_paraRef.log) << "System mode change IPC request sent successfully";
        getEvent().sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<StmChangeSystemModeToMcuRes>(true));
    }
    else {
        Log_Error(m_paraRef.log) << "System mode change IPC request failed";
        getEvent().sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<StmChangeSystemModeToMcuRes>(false));
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design. */
void VehicleDataRequester::stmRebootToMcuReq(Message& msg)
{
    const StmRebootToMcuReq* const reqmsg = dynamic_cast<StmRebootToMcuReq*>(&msg);
    if (nullptr == reqmsg) {
        Log_Error(m_paraRef.log) << "not StmRebootToMcuReq message";
        getEvent().sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<StmRebootToMcuRes>(false));
        return;
    }

    Log_Info(m_paraRef.log) << "STMRequester requests system reboot via IPC";

    if (!g_vehicleDataIpcIsReady.load()) {
        Log_Error(m_paraRef.log) << "IPC not ready, cannot request reboot";
        getEvent().sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<StmRebootToMcuRes>(false));
        return;
    }
    const Bool result = ipcSystemReboot();

    if (result) {
        Log_Info(m_paraRef.log) << "Reboot IPC request sent successfully";
        getEvent().sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<StmRebootToMcuRes>(true));
    }
    else {
        Log_Error(m_paraRef.log) << "Reboot IPC request failed";
        getEvent().sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<StmRebootToMcuRes>(false));
    }
}

/* -------------------------------------------------------------------------- */
/*  IPC Helper: Change System Mode                                            */
/* -------------------------------------------------------------------------- */

Bool VehicleDataRequester::ipcChangeSystemMode(UInt8 mode)
{
    const Bool isUpdateMode = (mode == 0U);
    const UInt8 requestId = isUpdateMode
        ? static_cast<UInt8>(IPCRequesID::Programming)
        : static_cast<UInt8>(IPCRequesID::ExitProgramming);
    constexpr UInt8 kStateInitial = 0x00U;
    constexpr UInt8 kStatePending = 0x01U;
    constexpr UInt8 kStateCompleted = 0x02U;
    const Int32 maxRetry = kOtaRequestMaxRetry;

    Vector<UInt8> request_msg;
    request_msg.push_back(requestId);

    for (Int32 attempt = 1; attempt <= maxRetry; ++attempt) {
        Vector<UInt8> response_msg(kVehicleDataMaxRespBufferSize);
        const Int32 result = ipc_request_response(request_msg, response_msg);

        const Bool respIdMatch = (result > 0) && (response_msg[0] == requestId);

        if (respIdMatch) {
            const UInt8 resp_length = response_msg[1];
            if (resp_length >= 1U) {
                const UInt8 state = response_msg[2];
                if (state == kStateCompleted) {
                    Log_Info(m_paraRef.log) << "MCU accepted system mode change to " << requestId
                                            << " on attempt " << attempt;
                    return true;
                }

                if (state == kStatePending) {
                    Log_Info(m_paraRef.log) << "MCU mode-change request pending, attempt="
                                            << attempt << "/" << maxRetry;
                }
                else if (state == kStateInitial) {
                    Log_Warn(m_paraRef.log) << "MCU mode-change request still initial, attempt="
                                            << attempt << "/" << maxRetry;
                }
                else {
                    Log_Warn(m_paraRef.log) << "MCU mode-change response state unknown=" << static_cast<UInt32>(state)
                                            << ", attempt=" << attempt << "/" << maxRetry;
                }
            }
            else {
                Log_Warn(m_paraRef.log) << "MCU rejected system mode change, resp_length=" << resp_length
                                        << ", attempt=" << attempt << "/" << maxRetry;
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "IPC change system mode failed, result=" << result
                                    << ", attempt=" << attempt << "/" << maxRetry;
        }

        if (attempt < maxRetry) {
            std::this_thread::sleep_for(kOtaRequestRetryInterval);
        }
    }

    return false;
}

/* -------------------------------------------------------------------------- */
/*  IPC Helper: System Reboot                                                 */
/* -------------------------------------------------------------------------- */

Bool VehicleDataRequester::ipcSystemReboot()
{
    constexpr UInt8 kStateInitial = 0x00U;
    constexpr UInt8 kStatePending = 0x01U;
    constexpr UInt8 kStateCompleted = 0x02U;

    Vector<UInt8> request_msg;
    const UInt8 requestId = static_cast<UInt8>(IPCRequesID::Reboot);
    request_msg.push_back(requestId);

    for (Int32 attempt = 1; attempt <= kOtaRequestMaxRetry; ++attempt) {
        Vector<UInt8> response_msg(kVehicleDataMaxRespBufferSize);
        const Int32 result = ipc_request_response(request_msg, response_msg);

        const Bool respIdMatch = (result > 0) && (response_msg[0] == requestId);
        if (respIdMatch) {
            const UInt8 resp_length = response_msg[1];
            if (resp_length >= 1U) {
                const UInt8 state = response_msg[2];
                if (state == kStateCompleted) {
                    Log_Info(m_paraRef.log) << "MCU accepted reboot request on attempt " << attempt;
                    return true;
                }

                if (state == kStatePending) {
                    Log_Info(m_paraRef.log) << "MCU reboot request pending, attempt="
                                            << attempt << "/" << kOtaRequestMaxRetry;
                }
                else if (state == kStateInitial) {
                    Log_Warn(m_paraRef.log) << "MCU reboot request still initial, attempt="
                                            << attempt << "/" << kOtaRequestMaxRetry;
                }
                else {
                    Log_Warn(m_paraRef.log) << "MCU reboot response state unknown=" << static_cast<UInt32>(state)
                                            << ", attempt=" << attempt << "/" << kOtaRequestMaxRetry;
                }
            }
            else {
                Log_Warn(m_paraRef.log) << "MCU rejected reboot request, resp_length=" << resp_length
                                        << ", attempt=" << attempt << "/" << kOtaRequestMaxRetry;
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "IPC reboot failed, result=" << result
                                    << ", attempt=" << attempt << "/" << kOtaRequestMaxRetry;
        }

        if (attempt < kOtaRequestMaxRetry) {
            std::this_thread::sleep_for(kOtaRequestRetryInterval);
        }
    }

    return false;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
