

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
    };

class Service34_req{
    public:
	uint8_t sid;
    uint32_t FileSize;    
};

class Service34_res{
/* PRQA S 2324 ++ */
    public:
	uint8_t sid_resp =0x74;
    uint8_t nrc = 0;    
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
	uint8_t sid_resp =0x76;
    uint8_t blockSize = 0;
    uint8_t nrc = 0;    
};

class Service37_req{
    public:
	uint8_t sid; 
    uint8_t nrc;       
};
/* PRQA S 2324 ++ */

class Service37_res{
    public:
	uint8_t sid_resp =0x77;
    uint8_t nrc = 0;     
/* PRQA S 1800 ++ */
};
class Service22_req{
    public:
    uint8_t sid;
/* PRQA S 2324 ++ */
/* PRQA S 1800 ++ */
	uint16_t did; 
};

class Service22_res{
    public:
    uint8_t sid_res =0x62;
	uint16_t did=0xf0f2; 
    uint8_t status = 0;
/* PRQA S 1800 ++ */
    uint8_t progress = 0;
};

class Service31_req{
/* PRQA S 2324 ++ */
    public:
/* PRQA S 2324 ++ */
/* PRQA S 1800 ++ */
    uint8_t sid;
    uint8_t SubID;
	uint16_t RID; 
};
/* PRQA S 2324 ++ */

/* PRQA S 2324 ++ */
class Service31_res{
    public:
    uint8_t sid_res =0x71;
    uint8_t SubID=0x1;
	uint16_t RID=0xdd03; 
    uint8_t results = 0;// 0- Sucessful or other than failure
};

class ServiceDefault_res{
    public:
    uint8_t sid_res =0x7f;
    uint8_t SubID=0x1;
    uint8_t results =0x22;// 0- Sucessful or other than failure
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
    uint8_t McuUDSpayload[4096];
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
    void McuResponseDID(Message& msg);
    uint32_t Ser34_request_size;
    uint32_t Total_Size_recived;
    Service34_res m_Service34_res;
    Service36_res m_Service36_res;
    Service37_res m_Service37_res;
    Service31_res m_Service31_res;
    Service22_res m_Service22_res;
    McuDiagHanderRequestSequence m_diagRequestSeq{McuDiagHanderRequestSequence::kStateInit};
    McuDiagGetResultDef m_installStatus{McuDiagGetResultDef::kInstalling};
    ErrorCode m_errorIntsallation{ErrorCode::Ok};
    uint8_t m_installProgress{0};
    Vector<UInt8> data;
    uint8_t ConvertToCustomerError(ErrorCode errorCode);
  
private:
    //using Lock = std::lock_guard<std::mutex>;// not required, shall be check with Xiangyu
    ComponentParameterRef& m_paraRef;
    //std::atomic<UInt16> m_reqID{0};// not required, shall be check with Xiangyu
    Bool m_stopQuery{false};
    //std::atomic<Bool> m_reqByOutside{false};// not required, shall be check with Xiangyu
    //std::atomic<UInt16> m_outsideReqID{0};// not required, shall be check with Xiangyu
    std::thread m_queryThread{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //MCUCANFLASH_HPP
