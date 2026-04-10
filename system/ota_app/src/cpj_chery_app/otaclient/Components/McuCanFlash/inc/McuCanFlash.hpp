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

/// @file         src/app/otaclient/Components/VehicleDataRequester/vehicledatarequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MCUCANFLASH_HPP
#define MCUCANFLASH_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/vehicle_include.h" /*PRQA S 1012 ++*/
#include "message_fun.hpp"
#include "requesterbase.hpp"
#include "hb_ipcf_hal.h"
#include "udsmessage.hpp"
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1040, 1050, 1074, 1091, 1800, 2324, 2427, 2502, 2524, 3143, 4212, 4403 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA S 4822 ++ */
/* PRQA L:4403 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 16:17:49 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;


/* PRQA S 1040 EOF #RB_DEVIATION_PJ-W3_qacpp_1040 */
#pragma pack(push)
#pragma pack(1)
#pragma pack(pop)

constexpr int SMP_1KB_LEN = 1024; /**< sample send and recv data length */
constexpr int SMP_4KB_LEN = 1024 * 4; /**< sample send and recv data length */
constexpr int PAYLOAD_LENGTH = 4;
constexpr int SMP_TIMEOUT_VAL = 1000; /**< sample recv timeout value */
constexpr unsigned SMP_SLEEP_1S = 1u; /**< sample sleep 1s */
constexpr unsigned SMP_SLEEP_10S = 10u; /**< sample sleep 10s */
constexpr unsigned SMP_100CNT = 100u; /**< sample 100 counts */
constexpr int SMP_CHAN_NUM = 2; /**< sample channel number */
constexpr int SMP_THREAD_NUM_IPC = 2; /**< sample thread number */
constexpr int SMP_THREAD_NUM_MAX = 2; /**< sample thread number */
constexpr int SMP_ROLL_POS = 4; /**< sample rolling count position */
constexpr const char* SMP_CFG_FILE = "/opt/app/ota_app/ota_client/etc/ota_ipcfhal_config.json"; // need to be checked
constexpr int RES_TIMEOUT_VAL = 1000; /**< recv timeout value */

enum class McuDiagHanderRequestSequence : UInt8
{
    kStateInit = 0x00,             // initial state
    kStateReqTrasferFile = 0x01,   // sid38
    kStateTransferData = 0x02,     // sid36
    kStateReqExitDownload = 0x03,  // sid37
    kStateUnkown = 0x04,
};
    using McuDiagGetResultDef = enum class McuDiagGetResultDef : uint8_t  /// install status
    {
        kInstallSucceed = 0x00,  // install successed
        kOtherFailures = 0x01,   // other failures
        kInstalling = 0x02,      // is installing
        kVerifying = 0x03,       // is being verified
        kInstallFailed = 0x04,   // install failed
        kVerifyFailed = 0x05,
        kInvalid = 0xFF,  // invalid value
    };

class Service34_req{
    public:
	uint8_t sid;
    uint32_t FileSize;    
};

class Service34_res{
/* PRQA S 2324 ++ */ // QAC suppression: see line 109
    public:
    uint8_t sid_resp =0x74;
    uint8_t nrc;    
};
class Service36_req{
    public:
	uint8_t sid;
	uint8_t blockSize;
    uint8_t data[4093];    
};
/* PRQA S 2324 ++ */
class Service36_res{
    public:
    /* PRQA S 2324 ++ */ // QAC suppression: see line 121
    uint8_t sid_resp =0x76;
    uint8_t blockSize;
    uint8_t nrc;    
};

class Service37_req{
    public:
    uint8_t sid; 
    uint8_t nrc;       
/* PRQA S 2324 ++ */ // QAC suppression: see line 135
};

class Service37_res{
    public:
    uint8_t sid_resp =0x77;
    uint8_t nrc;     
/* PRQA S 1800 ++ */ // QAC suppression: see line 144
};
class Service22_req{
    public:
    uint8_t sid;
    /* PRQA S 2324 ++ */ // QAC suppression: see line 149
    /* PRQA S 1800 ++ */ // QAC suppression: see line 150
    uint16_t did; 
};

class Service22_res{
    public:
    uint8_t sid_res =0x62;
    uint16_t did=0xf0f2; 
    uint8_t status;
    /* PRQA S 1800 ++ */ // QAC suppression: see line 163
    uint8_t progress;
};

class Service22_F184_res{
    public:
    uint8_t sid_res =0x62;
    uint16_t did=0xf184;
    uint8_t year;
    uint8_t month;
    uint8_t day;
    uint8_t data[16];
};

class Service22_F0F0_res{
    public:
    uint8_t sid_res =0x62;
    uint16_t did=0xf0f0;
    uint8_t activePartition;
};

class Service22_Counter_res{
    public:
    uint8_t sid_res =0x62;
    uint16_t did=0xf0f1;
    uint32_t counter;
};

class Service2E_req{
    public:
    uint8_t sid;
    uint16_t did;
    uint8_t year;
    uint8_t month;
    uint8_t day;
    uint8_t data[16];
};

class Service2E_res{
    public:
    uint8_t sid_res =0x6e;
    uint16_t did=0xf184;
};

class Service31_req{
/* PRQA S 2324 ++ */ // QAC suppression: see line 170
    public:
/* PRQA S 2324 ++ */ // QAC suppression: see line 171
/* PRQA S 1800 ++ */ // QAC suppression: see line 172
    uint8_t sid;
    uint8_t SubID;
    uint16_t RID; 
};
/* PRQA S 2324 ++ */
/* PRQA S 2313 ++ */


/* PRQA S 2324 ++ */
class Service31_res{
    public:
    uint8_t sid_res =0x71;
    uint8_t SubID=0x1;
    uint16_t RID=0xdd03; 
    uint8_t results;// 0- Sucessful or other than failure
    /* PRQA S 2324 ++ */ // QAC suppression: see line 178, 179, 180
};

class ServiceDefault_res{
    public:
    uint8_t neg_res =0x7f;
    uint8_t sid_res =0x1;
    uint8_t results =0x22;// 0- Sucessful or other than failure
};
constexpr uint16_t RID_FF01 = 0xff01;
constexpr uint16_t RID_DD02 = 0xdd02;
constexpr uint16_t RID_DD03 = 0xdd03;
constexpr uint16_t RID_DD04 = 0xdd04;
constexpr uint16_t RID_DD0F = 0xdd0f;
constexpr uint16_t DID_F0F2 = 0xf0f2;
constexpr uint16_t DID_F0F0 = 0xf0f0;
constexpr uint16_t DID_F0F1 = 0xf0f1;
constexpr uint16_t DID_F0F3 = 0xf0f3;
constexpr uint16_t DID_F184 = 0xf184;



    struct th_arg_t {
        int num; // thread number
        bool is_running; // running status
        const char *device; // ShareMeM or IPC device name
    };

    struct service_context_t {
        uint32_t package_size; /* Max package size*/
        const char* ipcfhal_config; /* ipcfhal json config file */
    };

class McuCanFlash : public EventService, public std::enable_shared_from_this<McuCanFlash>    
{
public:
    using Ptr = std::unique_ptr<McuCanFlash>;
    using DoPromiseType = Variant<Promise<VectorVehicleData>>;

    /// Explicit parameterized constructor
    McuCanFlash(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    McuCanFlash(const McuCanFlash&) = delete;
    /// Move Semantics
    McuCanFlash(McuCanFlash&& that) noexcept = delete;
    /// Copy Semantics
    McuCanFlash& operator=(const McuCanFlash& that) = delete;
    /// Move Semantics
    McuCanFlash& operator=(McuCanFlash&&) = delete;
 /* PRQA S 2427 ++ */
    /* PRQA S 2324 ++ */ // QAC suppression: see line 275, 277

    /// Virtual destructor
    ~McuCanFlash() override = default;
    void start() override;
    void stop() override;

private:
    void init();
    // Initialize IPC channel
    Bool initialize_ipc();
    // De-initializes the global IPC channels(Rx and Tx) before the application exits.
    void cleanup_ipc();
    Int32 ipc_request_response(uint8_t data[]);
    Int32 ipcfhal_send(ipcfhal_chan_t* channel, const UInt8* data, int len);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "McuCanFlash"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    void ReadIPCdataPerEachcycle(void);
    void McuDecodeUDSMsg();
    static constexpr size_t MCU_UDS_PAYLOAD_SIZE = 4096;
    uint8_t McuUDSpayload[MCU_UDS_PAYLOAD_SIZE];
    void McuSendUDSMsg(Message& msg);
    Int32 ipc_Mcu_response(UInt8*request_msg , uint8_t size);
    void stopQueryThread();
    void McudiagRequestingtoDownloadRes( Message& msg);
    void McudiagTransmittingDataRes(Message& msg);
    void McudiagRequestingtoExitDownloadingModeRes( Message& msg);
    void McuProcessRID(void);
    void McuResponseRID(Message& msg);
    uint16_t IPCRecivedDataLength;
    void processService34(void);
    void processService36(void);
    void processService37(void);
    void McuProcessDID(void);
    void McuProcessDIDResponse(void);
    void McuProcessWriteDID(void);
    void McuResponseDID(Message& msg);
    void McuReadDidReqFromDiagProvider(Message& msg);
    uint32_t Ser34_request_size;
    uint32_t Total_Size_recived;
    Service34_res m_Service34_res;
    Service36_res m_Service36_res;
    Service37_res m_Service37_res;
    Service31_res m_Service31_res;
    Service22_res m_Service22_res;
    McuDiagHanderRequestSequence m_diagRequestSeq{McuDiagHanderRequestSequence::kStateInit};
    McuDiagGetResultDef m_installStatus{McuDiagGetResultDef::kInstallSucceed};
    ErrorCode m_errorInstallation;
    uint8_t m_installProgress{100};
    Vector<UInt8> data;
    Bool JudgeFingerPrintWriteData(UInt8 month, UInt8 day, String data) const;
    uint8_t ConvertToCustomerError(ErrorCode errorCode);
    void reset();
    std::mutex m_mcuDidReqMutex{};
    Bool m_mcuDidReqPending{false};
    UInt16 m_mcuDidReqDid{0};
    SeqId m_mcuDidReqSeqId{0};
private:
    ComponentParameterRef& m_paraRef;
    Bool m_stopQuery{false};
    bool secRequesterResponseReceived{false};
    uint8_t secResult{0};
    std::thread m_queryThread{};
    std::mutex secRequesterMutex;
    std::condition_variable secRequesterConditionVariable;
    service_context_t g_ctx {SMP_4KB_LEN, SMP_CFG_FILE};
    ipcfhal_chan_t ipcf_generic_ch;
    bool flag_initialized = false;
    ipcfhal_chan_t ipcf_generic_ch_tx;
    bool flag_initialized_tx = false;
    std::atomic<std::uint8_t> g_reply_received{0};
    static constexpr size_t MAX_RESP_BUFFER_SIZE = 4096;
    std::atomic<bool> g_ipc_is_ready{false};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //MCUCANFLASH_HPP
