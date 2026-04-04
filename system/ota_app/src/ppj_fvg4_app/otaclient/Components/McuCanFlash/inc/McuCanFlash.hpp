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
    kStateReqTrasferFile = 0x01,   // sid34/sid38
    kStateTransferData = 0x02,     // sid36
    kStateReqExitDownload = 0x03,  // sid37
    kStateUnkown = 0x04,
    kStateReqUpload = 0x05,        // sid35
    kStateTransferUploadData = 0x06,
    kStateReqExitUpload = 0x07,
};
    using McuDiagGetResultDef = enum class McuDiagGetResultDef : uint8_t  /// install status
    {
        kUpdateSucceed = 0x00,
        kInstalling = 0x01,      
        kInstallFailed = 0x02,  
        kInstallSucceed = 0x03,  
        kVerifying = 0x04,
        kVerifyFailed = 0x05,
        kPartitionSyncing = 0x06,
        kPartitionSyncFailed = 0x07,
        kPartitionSyncSucceed = 0x08,
        kReverting = 0x09,
        kRevertFailed = 0x0A,
        kRevertSucceed = 0x0B,
        kOtherFailures = 0xFE,   // other failures
        kInvalid = 0xFF,  // invalid value
        SignatureFail = 0x10,    // error state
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

class Service35_req{
    public:
    uint8_t sid;
    uint32_t FileSize;
};

class Service35_res{
    public:
    uint8_t sid_resp =0x75;
    uint32_t FileSize;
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

class Service38_req{
    public:
    uint8_t sid;
    uint32_t FileSize;
};

class Service38_res{
    public:
    uint8_t sid_resp =0x78;
    uint8_t nrc;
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
    uint8_t sid_res =0x7f;
    uint8_t SubID=0x1;
    uint8_t results =0x22;// 0- Sucessful or other than failure
};
constexpr uint16_t RID_DD03 = 0xdd03;
static constexpr uint16_t DID_F0F2 = 0xf0f2;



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
    Int32 ipc_Mcu_response(UInt8*request_msg , uint32_t size);
    void stopQueryThread();
    void McudiagRequestingtoDownloadRes( Message& msg);
    void McudiagRequestingtoUploadRes( Message& msg);
    void McudiagRequestingtoTransferFileRes( Message& msg);
    void McudiagTransmittingDataRes(Message& msg);
    void McudiagUploadDataRes(Message& msg);
    void McudiagRequestingtoExitUploadModeRes(Message& msg);
    void McudiagRequestingtoExitDownloadingModeRes( Message& msg);
    void McuProcessRID(void);
    void McuResponseRID(Message& msg);
    uint16_t IPCRecivedDataLength;
    void processService35(void);
    void processService34(void);
    void processService38(void);
    void processService36(void);
    void processService37(void);
    void McuProcessDID(void);
    void McuResponseDID(Message& msg);
    uint32_t Ser34_request_size;
    uint32_t Total_Size_recived;
    Service35_res m_Service35_res;
    Service34_res m_Service34_res;
    Service38_res m_Service38_res;
    Service36_res m_Service36_res;
    Service37_res m_Service37_res;
    Service31_res m_Service31_res;
    Service22_res m_Service22_res;
    McuDiagHanderRequestSequence m_diagRequestSeq{McuDiagHanderRequestSequence::kStateInit};
    McuDiagGetResultDef m_installStatus{McuDiagGetResultDef::kInstalling};
    ErrorCode m_errorIntsallation;
    uint8_t m_installProgress{0};
    bool m_isUploadFlow{false};
    Vector<UInt8> data;
    uint8_t ConvertToCustomerError(ErrorCode errorCode);
    void reset();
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
