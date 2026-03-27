#ifndef MCUCANFLASH_HPP
#define MCUCANFLASH_HPP

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <tuple>
#include <variant>
#include <vector>

#define STUB ((void)0)
#define Log_Debug(logger) if (false) std::cerr
#define Log_Info(logger)  if (false) std::cerr
#define Log_Error(logger) if (false) std::cerr
#define Log_Warn(logger)  if (false) std::cerr

// ============================================================================
// IPC HAL types and function declarations
// ============================================================================
#ifndef HB_IPCFHAL_INTERFACE_H
#define HB_IPCFHAL_INTERFACE_H
#ifdef __cplusplus
extern "C" {
#endif

#define IPCFHAL_CHANNEL_PACKAGE_SIZE_MIN (0u)
#define IPCFHAL_CHANNEL_ID_UNUSED (1)

struct dev_info_t {
    int32_t fd;
    unsigned char users = 0;
    char dev_path[128] = {0};
    char dev_name[128] = {0};
    bool vaild_state = false;
};

struct hal_info_t {
    bool init_state = false;
    bool vaild_state = false;
    uint32_t pkg_size_max;
};

struct IPCFHAL_Channel {
    int32_t instance = 0;
    int32_t id = -IPCFHAL_CHANNEL_ID_UNUSED;
    char name[64] = {0};
    int32_t fifo_size = 0;
    int32_t fifo_type = 0;
    struct dev_info_t ipcf_dev;
    struct hal_info_t ipcf_hal;
};

typedef struct IPCFHAL_Channel ipcfhal_chan_t;

int32_t hb_ipcfhal_init(ipcfhal_chan_t *channel);
int32_t hb_ipcfhal_getchan_byjson(const char *name,
                                  ipcfhal_chan_t *channel,
                                  const char *json_file);
int32_t hb_ipcfhal_config(ipcfhal_chan_t *channel);
int32_t hb_ipcfhal_send(const uint8_t *data, uint32_t length,
                        ipcfhal_chan_t *channel);
int32_t hb_ipcfhal_recv(uint8_t *data, uint32_t length, int32_t timeout,
                        ipcfhal_chan_t *channel);
int32_t hb_ipcfhal_deinit(ipcfhal_chan_t *channel);

#ifdef __cplusplus
}
#endif
#endif /* HB_IPCFHAL_INTERFACE_H */

// ============================================================================
// ara::diag
// ============================================================================
namespace ara {
namespace diag {

enum class DiagUdsNrcErrc : std::uint8_t {
    kGeneralReject = 0x10,
    kServiceNotSupported = 0x11,
    kSubfunctionNotSupported = 0x12,
    kIncorrectMessageLengthOrInvalidFormat = 0x13,
    kConditionsNotCorrect = 0x22,
    kRequestSequenceError = 0x24,
    kRequestOutOfRange = 0x31,
    kSecurityAccessDenied = 0x33,
    kUploadDownloadNotAccepted = 0x70,
    kTransferDataSuspended = 0x71,
    kGeneralProgrammingFailure = 0x72,
    kWrongBlockSequenceCounter = 0x73,
    kServiceNotSupportedInActiveSession = 0x7F,
};

}  // namespace diag
}  // namespace ara

// ============================================================================
// bosch::bsw framework types
// ============================================================================
namespace bosch {
namespace bsw {

using Bool = bool;
using Char = char;
using Int8 = std::int8_t;
using UInt8 = std::uint8_t;
using UInt16 = std::uint16_t;
using UInt32 = std::uint32_t;
using UInt64 = std::uint64_t;
using Int32 = std::int32_t;
using String = std::string;
template <typename T> using Vector = std::vector<T>;
template <typename K, typename V> using Map = std::map<K, V>;
using Thread = std::thread;
template <typename... Ts> using Variant = std::variant<Ts...>;
template <typename T, typename E = void> class Promise {};
template <typename T, typename E = void> class Future {};

namespace swupdate {
namespace log {

class Logger {
public:
    using Ptr = std::shared_ptr<Logger>;
};

}  // namespace log

namespace per {

class Persistence {
public:
    using Ptr = std::shared_ptr<Persistence>;
    template <typename T>
    T GetValue(const String&, T defaultValue) const { return defaultValue; }
    template <typename T>
    bool StoreValue(const String&, T) { return true; }
};

}  // namespace per

namespace com {

using SeqId = UInt32;

enum class EventId : UInt32 {
    EventFunctionManager = 1,
    EventDiagProvider = 2,
    EventStmRequester = 3,
    EventSecRequester = 4,
    EventMcuCanFlash = 10
};

enum class MsgId : UInt16 {
    kError = 0,
    kDiagRequestDownload = 0x0034,
    kDiagTransferData = 0x0036,
    kDiagTransferExit = 0x0037,
    kDiagUpgradeStart = 0x0060,
    kDiagGetResultInd = 0x0061,
    kStmEnterUpdateMode = 0x0050,
    kDiagSecurityVerify = 0x0063,
};

enum class MsgType : UInt8 {
    kPrcReq = 0,
    kPrcRes = 1,
    kPrcInd = 2,
    kEvtInd = 3
};

enum class ErrorCode : UInt16 {
    Ok = 0x0000,
    InsufficientMemory = 1,
    IncorrectBlock = 2,
    IncorrectSize = 3,
    InvalidTransferId = 4,
    OperationNotPermitted = 5,
    InsufficientData = 6,
    PackageInconsistent = 7,
    AuthenticationFailed = 8,
    NotImplement = 1000,
    RequestToVariantFailed = 1001,
    RequestToStmEnterFailed = 1002,
    UpgradeTimeout = 1006,
    ActivationFailed = 2000,
    DeployFailed = 2001,
    SecuritySignatureValueError = 3000,
};

struct MessageInfo {
    MessageInfo(MsgType type, MsgId id) : msgType{type}, msgId{id} {}
    MsgType msgType;
    MsgId msgId;
};

class Message {
public:
    Message() = default;
    explicit Message(const MessageInfo& info, ErrorCode errCode = ErrorCode::Ok)
        : m_info{info}, m_errCode{errCode} {}
    virtual ~Message() = default;
    SeqId getSeqId() const { return m_seqId; }
    MsgId getMsgId() const { return m_info.msgId; }
    UInt32 getSrcId() const { return m_srcId; }
    bool isError() const { return m_isError; }
    ErrorCode getErrCode() const { return m_errCode; }
    void setIsError(bool e) { m_isError = e; }
    void setErrCode(ErrorCode c) { m_errCode = c; }

protected:
    MessageInfo m_info{MsgType::kPrcReq, MsgId::kError};
    SeqId m_seqId{0};
    UInt32 m_srcId{0};
    bool m_isError{false};
    ErrorCode m_errCode{ErrorCode::Ok};
};

class Event {
public:
    using Ptr = std::shared_ptr<Event>;
    bool setMsgId(const Message&) { return true; }
    void sendEvent(EventId, std::unique_ptr<Message>) {}
    void sendEvent(SeqId, UInt32, std::unique_ptr<Message>) {}
};

}  // namespace com

namespace app {

class EventService {
public:
    EventService(com::Event::Ptr ptr, const char*) : m_event(*ptr), m_eventPtr(ptr) {}
    virtual ~EventService() = default;
    virtual void start() {}
    virtual void stop() { m_endflag = true; }
    using Callback = std::function<void(com::Message&)>;
    void registerEventCallback(com::MsgId, Callback) {}
    com::Event& getEvent() { return m_event; }

protected:
    com::Event& m_event;
    com::Event::Ptr m_eventPtr;
    bool m_endflag{false};
};

}  // namespace app
}  // namespace swupdate

// ============================================================================
// ota_paths
// ============================================================================
namespace ota_paths {
const String BASE_DIR = "/tmp/ota_test";
const String SW_PACKAGE_PATH = BASE_DIR + "/update.zip";
const String SECURE_CONTAINER_PATH = BASE_DIR + "/update_enc_signed.zip";
const String SECURE_DECRYPT_CONTAINER_PATH = BASE_DIR + "/update_dec.zip";
}  // namespace ota_paths

// ============================================================================
// otaclient namespace
// ============================================================================
namespace otaclient {

using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::com::ErrorCode;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class DataMgr {
public:
    using Ptr = std::shared_ptr<DataMgr>;
};

struct ComponentParameterRef {
    ComponentParameterRef(Logger::Ptr& log, Persistence::Ptr& per, DataMgr::Ptr& dm)
        : log{log}, persistence{per}, dataMgr{dm} {}
    Logger::Ptr& log;
    Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};

// Diagnostic message types
class MessageDiag : public Message {
public:
    explicit MessageDiag(const MessageInfo& msgInfo) : Message{msgInfo} {}
};

class DiagRequestDownloadReq : public MessageDiag {
public:
    DiagRequestDownloadReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestDownload)} {}
    void setFilepath(const String& fp) { m_filepath = fp; }
    void setFileSize(UInt64 sz) { m_fileSize = sz; }
private:
    UInt64 m_fileSize{0};
    String m_filepath;
};

class DiagRequestDownloadRes : public MessageDiag {
public:
    DiagRequestDownloadRes()
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestDownload)} {}
};

class DiagTransferDataReq : public MessageDiag {
public:
    DiagTransferDataReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagTransferData)} {}
    void setBlockCounter(UInt8 bc) { m_blockCounter = bc; }
    void setData(const Vector<UInt8>& d) { m_data = d; }
private:
    UInt8 m_blockCounter{0};
    Vector<UInt8> m_data;
};

class DiagTransferDataRes : public MessageDiag {
public:
    explicit DiagTransferDataRes(UInt8 blockCounter = 0)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagTransferData)}
        , m_blockCounter{blockCounter} {}
    UInt8 blockCounter() const { return m_blockCounter; }
private:
    UInt8 m_blockCounter{0};
};

class DiagTransferExitReq : public MessageDiag {
public:
    DiagTransferExitReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagTransferExit)} {}
};

class DiagTransferExitRes : public MessageDiag {
public:
    DiagTransferExitRes()
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagTransferExit)} {}
};

class DiagUpgradeStartReq : public MessageDiag {
public:
    DiagUpgradeStartReq(Bool, Bool, Bool, Bool, Bool, String)
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagUpgradeStart)} {}
};

class DiagGetResultInd : public MessageDiag {
public:
    DiagGetResultInd()
        : MessageDiag{MessageInfo(MsgType::kEvtInd, MsgId::kDiagGetResultInd)} {}
    UInt8 installProgress() const { return m_progress; }
    UInt8 installStatus() const { return m_status; }
    void setInstallProgress(UInt8 p) { m_progress = p; }
    void setInstallStatus(UInt8 s) { m_status = s; }
private:
    UInt8 m_progress{0};
    UInt8 m_status{0};
};

class StmEnterUpdateModeReq : public Message {
public:
    StmEnterUpdateModeReq()
        : Message{MessageInfo(MsgType::kPrcReq, MsgId::kStmEnterUpdateMode)} {}
};

struct VehicleData {
    String key;
    String value;
};
using VectorVehicleData = Vector<VehicleData>;

constexpr std::size_t SID_36_MINIUM_DATA_LENGTH_DOWNLOAD = 3;

// ============================================================================
// McuCanFlash enums and service types (matching real header)
// ============================================================================
enum class McuDiagHanderRequestSequence : UInt8 {
    kStateInit = 0x00,
    kStateReqTrasferFile = 0x01,
    kStateTransferData = 0x02,
    kStateReqExitDownload = 0x03,
    kStateUnkown = 0x04,
};

using McuDiagGetResultDef = enum class McuDiagGetResultDef : uint8_t {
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
    kOtherFailures = 0xFE,
    kInvalid = 0xFF,
    SignatureFail = 0x10,
};

class Service34_req {
public:
    uint8_t sid;
    uint32_t FileSize;
};

class Service34_res {
public:
    uint8_t sid_resp = 0x74;
    uint8_t nrc;
};

class Service36_req {
public:
    uint8_t sid;
    uint8_t blockSize;
    uint8_t data[4093];
};

class Service36_res {
public:
    uint8_t sid_resp = 0x76;
    uint8_t blockSize;
    uint8_t nrc;
};

class Service37_req {
public:
    uint8_t sid;
    uint8_t nrc;
};

class Service37_res {
public:
    uint8_t sid_resp = 0x77;
    uint8_t nrc;
};

class Service22_req {
public:
    uint8_t sid;
    uint16_t did;
};

class Service22_res {
public:
    uint8_t sid_res = 0x62;
    uint16_t did = 0xf0f2;
    uint8_t status;
    uint8_t progress;
};

class Service31_req {
public:
    uint8_t sid;
    uint8_t SubID;
    uint16_t RID;
};

class Service31_res {
public:
    uint8_t sid_res = 0x71;
    uint8_t SubID = 0x1;
    uint16_t RID = 0xdd03;
    uint8_t results;
};

class ServiceDefault_res {
public:
    uint8_t sid_res = 0x7f;
    uint8_t SubID = 0x1;
    uint8_t results = 0x22;
};

constexpr uint16_t RID_DD03 = 0xdd03;
static constexpr uint16_t DID_F0F2 = 0xf0f2;
constexpr int SMP_4KB_LEN = 1024 * 4;
constexpr unsigned SMP_SLEEP_1S = 1u;
constexpr int RES_TIMEOUT_VAL = 1000;
constexpr const char* SMP_CFG_FILE = "/opt/app/ota_app/ota_client/etc/ota_ipcfhal_config.json";

struct service_context_t {
    uint32_t package_size;
    const char* ipcfhal_config;
};

class OtaPersistence {
public:
    static UInt8 getSecureBootMode(const Persistence::Ptr&, UInt8 d) { return d; }
};

class DiagSecurityVerifyReq : public Message {};
class DiagSecurityVerifyRes : public Message {
public:
    enum class SecurityVerifyResult : uint8_t {
        E_SUCCESS = 0,
        E_ProcessSecureContainerHeader_FAIL,
        E_VerifySecureHeaderCrc_FAIL,
        E_ExtractSecureHeaderEcdsa_FAIL,
        E_ExtractIvFromSecureHeader_FAIL,
        E_ExtractContainerHashFromSecureHeader_FAIL,
        E_SignatureVerifyResult_FAIL,
        E_AesDecryptResult_FAIL
    };
    explicit DiagSecurityVerifyRes(SecurityVerifyResult = SecurityVerifyResult::E_SUCCESS) {}
    SecurityVerifyResult getSecurityVerifyResult() const { return SecurityVerifyResult::E_SUCCESS; }
};

// ============================================================================
// McuCanFlash class (matching real header layout)
// ============================================================================
class McuCanFlash : public EventService, public std::enable_shared_from_this<McuCanFlash>
{
public:
    using Ptr = std::unique_ptr<McuCanFlash>;
    using DoPromiseType = Variant<Promise<VectorVehicleData>>;

    McuCanFlash(ComponentParameterRef& paraRef, Event::Ptr eventPtr);
    McuCanFlash(const McuCanFlash&) = delete;
    McuCanFlash(McuCanFlash&& that) noexcept = delete;
    McuCanFlash& operator=(const McuCanFlash& that) = delete;
    McuCanFlash& operator=(McuCanFlash&&) = delete;
    ~McuCanFlash() override = default;
    void start() override;
    void stop() override;

private:
    void init();
    Bool initialize_ipc();
    void cleanup_ipc();
    Int32 ipc_request_response(uint8_t data[]);
    Int32 ipcfhal_send(ipcfhal_chan_t* channel, const UInt8* data, int len);
    inline const Char* logComponentName() const { return "McuCanFlash"; }
    void ReadIPCdataPerEachcycle(void);
    void McuDecodeUDSMsg();
    uint8_t McuUDSpayload[4096];
    void McuSendUDSMsg(Message& msg);
    Int32 ipc_Mcu_response(UInt8* request_msg, uint8_t size);
    void stopQueryThread();
    void McudiagRequestingtoDownloadRes(Message& msg);
    void McudiagTransmittingDataRes(Message& msg);
    void McudiagRequestingtoExitDownloadingModeRes(Message& msg);
    void McuProcessRID(void);
    void McuResponseRID(Message& msg);
    uint16_t IPCRecivedDataLength;
    void processService34(void);
    void processService36(void);
    void processService37(void);
    void McuProcessDID(void);
    void McuResponseDID(Message& msg);
    void reset();
    uint32_t Ser34_request_size;
    uint32_t Total_Size_recived;
    Service34_res m_Service34_res;
    Service36_res m_Service36_res;
    Service37_res m_Service37_res;
    Service31_res m_Service31_res;
    Service22_res m_Service22_res;
    McuDiagHanderRequestSequence m_diagRequestSeq{McuDiagHanderRequestSequence::kStateInit};
    McuDiagGetResultDef m_installStatus{McuDiagGetResultDef::kInstalling};
    ErrorCode m_errorIntsallation;
    uint8_t m_installProgress{0};
    Vector<UInt8> data;
    uint8_t ConvertToCustomerError(ErrorCode errorCode);

private:
    ComponentParameterRef& m_paraRef;
    Bool m_stopQuery{false};
    bool secRequesterResponseReceived{false};
    uint8_t secResult{0};
    std::thread m_queryThread{};
    std::mutex secRequesterMutex;
    std::condition_variable secRequesterConditionVariable;
    service_context_t g_ctx{SMP_4KB_LEN, SMP_CFG_FILE};
    ipcfhal_chan_t ipcf_generic_ch;
    bool flag_initialized{false};
    ipcfhal_chan_t ipcf_generic_ch_tx;
    bool flag_initialized_tx{false};
    std::atomic<std::uint8_t> g_reply_received{0};
    static constexpr size_t MAX_RESP_BUFFER_SIZE = 4096;
    std::atomic<bool> g_ipc_is_ready{false};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // MCUCANFLASH_HPP
