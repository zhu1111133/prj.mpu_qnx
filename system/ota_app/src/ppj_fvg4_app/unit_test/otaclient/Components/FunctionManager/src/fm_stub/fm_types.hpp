#pragma once

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <tuple>
#include <vector>
#include <array>

#ifndef UNIT_TEST
#define UNIT_TEST
#endif

#define STUB

namespace Poco {
namespace JSON {
class Object {
public:
    class Ptr : public std::shared_ptr<Object> {
    public:
        using std::shared_ptr<Object>::shared_ptr;
        Ptr() : std::shared_ptr<Object>() {}
        Ptr(std::shared_ptr<Object> sp) : std::shared_ptr<Object>(std::move(sp)) {}
        bool isNull() const { return !(*this); }
    };
};
}  // namespace JSON
}  // namespace Poco

using Object = Poco::JSON::Object;

namespace bosch {
namespace bsw {

using Bool = bool;
using Char = char;
using UInt8 = std::uint8_t;
using UInt16 = std::uint16_t;
using UInt32 = std::uint32_t;
using UInt64 = std::uint64_t;
using Int16 = std::int16_t;
using Int32 = std::int32_t;
using String = std::string;
using FLoat = float;
using Double = double;
using Mutex = std::mutex;
using Thread = std::thread;
template <typename K, typename V>
using Map = std::map<K, V>;
template <typename T>
using Vector = std::vector<T>;
template <typename T, std::size_t N>
using Array = std::array<T, N>;

namespace swupdate {
namespace com {

using SeqId = UInt16;
using Percent = UInt8;
constexpr SeqId kNewSeqId = 0;

enum MsgId : UInt16 {
    kError = 0,
    kDaUpgradeStart,
    kDiagUpgradeStart,
    kDaGetInfo,
    kDaNotifyFininsh,
    kDaNotifyResult,
    kDiagVerifyCheck,
    kDiagRequestFile,
    kDiagRequestFileResume,
    kDiagRequestDownload,
    kDiagTransferData,
    kDiagTransferExit,
    kDiagVehicleStatusCheck,
    kStmEnterUpdateMode,
    kStmExitUpdateMode,
    kFuncClearDTC,
    kFuncResetInd,
    kFuncGetActiveBootChain,
    kFuncGetVariantInfo,
    kFuncGetCampaignHistory,
    kFuncStartQueryVehicleStatus,
    kFuncStopQueryVehicleStatus,
    kFuncSystemReboot,
    kUcmmReset,
    kSecurityCheck,
    kFuncGetVehicleStatus,
    kSecurityLifeCycle,
    kFuncChangeSystemMode,
    kFuncStartVehiclePackage,
    kFuncTransferVehiclePackage,
    kUcmmVehiclePackageTransfer,
    kFuncTransferVehiclePackageData,
    kUcmmSoftwarePackageTransfer,
    kFuncTransferSoftwarePackageData,
    kUcmmStartUpdating,
    kFuncStartUpdating,
    kUcmmCancellingUpdate,
    kUcmmUpdateFinish,
    kUcmmCancelAsRevert,
    kFuncStartActivating,
    kFuncActivate,
    kFuncStartFinishing,
    kFuncFinish,
    kDaFinishAndReboot,
    kDaChangeBootChain,
    kFuncStartRollbacking,
    kFuncStartReverting,
    kFuncCancelAsRollback,
    kFuncCancelAsRevert,
    kFuncUpdateResult,
    kFuncSwProcessProgressInd,
    kFuncCheckMode,
    kFuncGetParameterVersionNumber,
    kFuncGetCampaignState,
    kFuncGetMCUInfo,
    kFuncChangeBootChain,
    kFuncRestoreBootChain,
    kDiagGetResultInd,
    kDiagSlaveFileTransferUpload,
    kDiagSlaveFileTransferDelete,
    kDiagSlaveFileTransferData,
    kDiagSlaveFileTransferExit,
    kDiagGetActiveBootChain,
};

inline std::ostringstream& operator<<(std::ostringstream& out, const MsgId&) { return out; }

enum class MsgType : UInt8 {
    kPrcReq = 0,
    kPrcRes,
    kEvtInd,
};

inline std::ostringstream& operator<<(std::ostringstream& out, const MsgType&) { return out; }

enum class EventId : UInt16 {
    EventError = 0U,
    EventTest = 1U,
    EventComponent2 = 2U,
    EventFunctionManager = 3U,
    EventDaProvider = 4U,
    EventStmRequester = 5U,
    EventUcmmRequester = 6U,
    EventVariantRequester = 7U,
    EventVehicleDataRequester = 8U,
    EventMCUInfoRequester = 9U,
    EventVdaRequester = 10U,
    EventVsmRequester = 11U,
    EventDiagRequester = 12U,
    EventUcmmProvider = 13U,
    EventVsmProvider = 14U,
    EventVdaProvider = 15U,
    EventUcmProvider = 16U,
    EventUcmRequesterMgr = 17U,
    EventDiagProvider = 18U,
    EventSecurityRequester = 19U,
    EventDriveUpdaterProvider = 20U,
    EventMasterMCUUpdaterProvider = 21U,
    EventSlaveMCUUpdaterProvider = 22U,
    EventETHUpdaterProvider = 23U,
    EventEsmRequester = 24U,
    EventBootChainRequester = 31U,
    EventBootChainProvider = 37U,
    EventMcuCanFlash = 38U,
    EventSecRequester = 39U,
};

inline std::ostringstream& operator<<(std::ostringstream& out, const EventId&) { return out; }

enum class ErrorCode : std::uint16_t {
    Ok = 0x0000,
    InsufficientMemory = 1,
    IncorrectBlock = 2,
    IncorrectSize = 3,
    InvalidTransferId = 4,
    OperationNotPermitted = 5,
    InsufficientData = 6,
    PackageInconsistent = 7,
    AuthenticationFailed = 8,
    OldVersion = 9,
    GeneralReject = 10,
    GeneralMemoryError = 11,
    ServiceBusy = 12,
    InvalidPackageManifest = 13,
    NothingToRevert = 14,
    NotAbleToRevertPackages = 15,
    CancelFailed = 16,
    NothingToRollback = 17,
    NotAbleToRollback = 18,
    PreActivationFailed = 19,
    ErrorNoValidProcessing = 20,
    MissingDependencies = 21,
    ProcessSwPackageCancelled = 22,
    ProcessedSoftwarePackageInconsistent = 23,
    IncompatiblePackageVersion = 24,
    BlockInconsistent = 25,
    TransferInterrupted = 26,
    VerificationFailed = 27,
    IncompatibleDelta = 29,
    IncorrectBlockSize = 30,
    NewCampaignDisabled = 31,
    UnexpectedPackage = 32,
    UpdateSessionRejected = 33,
    BusyWithCampaign = 34,
    InvalidChecksumDescription = 35,
    SoftwareClusterMissing = 37,
    TransferFailed = 38,
    RequestToVariantFailed = 1001,
    RequestToStmEnterFailed = 1002,
    WrongMessageType = 1003,
    PkgInfoNull = 1004,
    ProxyNotReady = 1005,
    UpgradeTimeout = 1006,
    SecuritySignatureValueError = 1007,
    PackageNotExist = 1008,
    VehiclePackageManifestMissing = 1009,
    InsufficientSpace = 1010,
    RequestToStmRebootFailed = 1011,
    RequestToStmExitFailed = 1012,
    FileNotOpen = 1013,
    FilePathInvalid = 1014,
    VehicleConditionNotMatch = 1015,
    CreateFolderFailed = 1016,
    ExtractPackageFailed = 1017,
    VehiclePackageMissing = 1018,
    VersionCheckFailed = 1019,
    ActivationFailed = 2000,
    DeployFailed = 2001,
    CloneFailed = 2002,
    RevertFailed = 2003,
    RevertSucceed = 2004,
    RollbackFailed = 2005,
    SetNextBootChainFailed = 2006,
    SetDefaultBootChainFailed = 2007,
    ExchangeBootChainFailed = 2008,
    HashVerifyFailed = 2009,
    ParameterBackupFailed = 2010,
    ProxyCallTimeout = 3000,
    ServiceNotReady = 3001,
    ConnectionRefused = 3002,
    InitFailed = 4000,
};

inline std::ostream& operator<<(std::ostream& os, const ErrorCode&) { return os; }
inline std::ostringstream& operator<<(std::ostringstream& out, const ErrorCode&) { return out; }

enum class UpgradeResultType : uint8_t {
    kIdle = 0x00,
    kTransferring = 0x01,
    kTransferSucceed = 0x02,
    kTransferFailed = 0x03,
    kPreInstalling = 0x04,
    kPreInstallSucceed = 0x05,
    kPreInstallFailed = 0x06,
    kInstalling = 0x07,
    kInstallSucceed = 0x08,
    kInstallFailed = 0x09,
    kVerifying = 0x0a,
    kVerifySucceed = 0x0b,
    kVerifyFailed = 0x0c,
    kActivating = 0x0d,
    kActivateSucceed = 0x0e,
    kActivateFailed = 0x0f,
    kCloning = 0x10,
    kCloneSucceed = 0x11,
    kCloneFailed = 0x12,
    kReverting = 0x13,
    kRevertSucceed = 0x14,
    kRevertFailed = 0x15,
    kRollbacking = 0x16,
    kRollbackSucceed = 0x17,
    kRollbackFailed = 0x18,
    kOtherFailures = 0x19,
    kFinalSucceed = 0x1a,
    kInvalid = 0xff,
};

inline std::ostream& operator<<(std::ostream& os, const UpgradeResultType&) { return os; }
inline std::ostringstream& operator<<(std::ostringstream& out, const UpgradeResultType&) { return out; }

struct OTACampaignHistoryType {
    struct HistoryVectorType {
        struct HistoryEntry { uint16_t FailureError{0}; };
        Vector<HistoryEntry> HistoryVector;
    } HistoryVector;
};

struct MessageInfo {
    MsgType type;
    MsgId id;
    MessageInfo() : type(MsgType::kPrcReq), id(MsgId::kError) {}
    MessageInfo(MsgType t, MsgId i) : type(t), id(i) {}
};

struct EventInfo {};

class Message {
public:
    using Result = ErrorCode;

    Message() = default;
    Message(const MessageInfo& msgInfo)
        : m_msgInfo{msgInfo} {}
    Message(const MessageInfo& msgInfo, const ErrorCode errCode)
        : m_msgInfo{msgInfo} { setErrCode(errCode); }
    Message(const MessageInfo& msgInfo, SeqId seqId, bool flag)
        : m_seqId{seqId}, m_msgInfo{msgInfo}, m_errFlag{flag} {}
    Message(const MessageInfo& msgInfo, const ErrorCode errCode, SeqId seqId, bool flag)
        : m_seqId{seqId}, m_msgInfo{msgInfo}, m_errFlag{flag} { setErrCode(errCode); }

    Message(const Message&) = default;
    Message(Message&&) noexcept = default;
    Message& operator=(const Message&) = default;
    Message& operator=(Message&&) = default;
    virtual ~Message() = default;

    void setErrCode(const ErrorCode errCode) {
        m_result = errCode;
        if (errCode != ErrorCode::Ok) { m_errFlag = true; }
    }
    ErrorCode getErrCode() const { return m_result; }

    virtual bool isError() const { return m_errFlag; }
    virtual SeqId getSeqId() const { return m_seqId; }
    void setSeqId(SeqId id) { m_seqId = id; }

    MsgId getMsgId() const { return m_msgInfo.id; }
    MsgType getMsgType() const { return m_msgInfo.type; }
    EventId getSrcId() const { return m_srcId; }
    void setSrcId(EventId id) { m_srcId = id; }
    ErrorCode getErrorCode() const { return m_result; }

    friend std::ostream& operator<<(std::ostream& os, const Message&) { return os; }

private:
    SeqId m_seqId{0};
    EventInfo m_eventInfo;
    MessageInfo m_msgInfo;
    bool m_errFlag{false};
    Result m_result{ErrorCode::Ok};
    EventId m_srcId{EventId::EventFunctionManager};
};

inline bool& g_stub_file_exists_ref() { static bool v = true; return v; }
inline UInt64& g_stub_disk_space_ref() { static UInt64 v = 1000000000ULL; return v; }
inline bool& g_stub_create_dir_ref() { static bool v = true; return v; }
inline bool& g_stub_decompress_ref() { static bool v = true; return v; }
inline bool& g_stub_dir_exists_ref() { static bool v = true; return v; }

class Event {
public:
    using Ptr = std::shared_ptr<Event>;
    Event() = default;
    virtual ~Event() = default;
    virtual void sendEvent(EventId eventId, std::unique_ptr<Message>) { sentEvents.push_back({0, eventId}); }
    virtual void sendEvent(SeqId, EventId, std::unique_ptr<Message>) {}
    SeqId setMsgId(Message&) { return seqCounter_++; }
    virtual std::unique_ptr<Message> recv() { return nullptr; }
    struct SendRecord { SeqId seqId; EventId eventId; };
    std::vector<SendRecord> sentEvents;

private:
    SeqId seqCounter_{1};
};

class StubEvent : public Event {
public:
    void sendEvent(SeqId s, EventId e, std::unique_ptr<Message> m) override {
        sentEvents.push_back({s, e});
        lastMsg = std::move(m);
    }
    std::unique_ptr<Message> recv() override {
        if (!recvQueue.empty()) {
            auto msg = std::move(recvQueue.front());
            recvQueue.erase(recvQueue.begin());
            return msg;
        }
        if (endFlagPtr) *endFlagPtr = true;
        return nullptr;
    }
    std::unique_ptr<Message> lastMsg;
    std::vector<std::unique_ptr<Message>> recvQueue;
    std::atomic<bool>* endFlagPtr{nullptr};
};

}  // namespace com

namespace log {

class LogContextCapturer {
public:
    template <typename T>
    LogContextCapturer& operator<<(const T&) { return *this; }
};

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
    void setValue(const std::string&, T) {}
    template <typename T>
    T getValue(const std::string&, T def) const { return def; }
};

}  // namespace per

namespace utl {

inline std::vector<bool>& g_stub_file_exists_seq() { static std::vector<bool> v; return v; }
inline bool fileExists(const std::string&) {
    auto& seq = g_stub_file_exists_seq();
    if (!seq.empty()) { bool r = seq.front(); seq.erase(seq.begin()); return r; }
    return com::g_stub_file_exists_ref();
}
inline std::vector<bool>& g_stub_dir_exists_seq() { static std::vector<bool> v; return v; }
inline bool dirExists(const std::string&) {
    auto& seq = g_stub_dir_exists_seq();
    if (!seq.empty()) { bool r = seq.front(); seq.erase(seq.begin()); return r; }
    return com::g_stub_dir_exists_ref();
}
inline std::vector<bool>& g_stub_create_dir_seq() { static std::vector<bool> v; return v; }
inline bool createDir(const std::string&) {
    auto& seq = g_stub_create_dir_seq();
    if (!seq.empty()) { bool r = seq.front(); seq.erase(seq.begin()); return r; }
    return com::g_stub_create_dir_ref();
}
inline void deleteFile(const std::string&) {}
inline void deleteAllFiles(const std::string&) {}
inline void renameFile(const std::string&, const std::string&) {}

inline std::string fileGetName(const std::string& path) {
    auto pos = path.find_last_of('/');
    return pos != std::string::npos ? path.substr(pos + 1) : path;
}

inline std::string fileGetDir(const std::string& path) {
    auto pos = path.find_last_of('/');
    return pos != std::string::npos ? path.substr(0, pos) : ".";
}

inline UInt64 getDiskSpace(const std::string&) { return com::g_stub_disk_space_ref(); }
inline std::size_t dirGetSize(const std::string&) { return 0; }
inline UInt64 fileGetSize(const std::string&) { return 0; }
inline void printFile(std::ostream&, const std::string&) {}

struct File {
    std::string path_;
    bool isDir_;
    bool isDirectory() const { return isDir_; }
    bool isFile() const { return !isDir_; }
    std::string getPath() const { return path_; }
};

inline Vector<File>& g_stub_files_and_dirs_ref() { static Vector<File> v; return v; }
inline Vector<File> getAllFilesAndDirs(const std::string&) { return g_stub_files_and_dirs_ref(); }

class ThreadHelper {
public:
    static void setThreadName(const char*) {}
};

class TimeHelper {
public:
    using Ptr = std::shared_ptr<TimeHelper>;
    static TimeHelper& Instance() {
        static TimeHelper sInst{};
        return sInst;
    }
    static UInt64 getTimeSinceEpochMs() { return 0; }
    std::string getCurrentSecond() const { return "0"; }
    std::string getCurrentMillisecond() const { return "0"; }
    std::string getTimeStr() const { return "2024-01-01"; }
    std::string getTimeStr(const char*) const { return "01"; }
    std::string getYearOffsetString() const { return "00"; }
};

}  // namespace utl

namespace zip {
class DecompressHandler {
public:
    DecompressHandler(const std::string&, const std::string&) {}
    bool decompress(const std::string& = "") { return com::g_stub_decompress_ref(); }
    std::string getInfo() const { return ""; }
};
}  // namespace zip

namespace arc {
class TarWrapper {
public:
    static void extractGlob(const std::string&, const std::string&, const std::string&) {}
};
}  // namespace arc

namespace util {
namespace json {

inline bool& g_stub_json_null_ref() { static bool v = false; return v; }
inline Poco::JSON::Object::Ptr parse(std::istream&) {
    return g_stub_json_null_ref() ? Poco::JSON::Object::Ptr() : std::make_shared<Poco::JSON::Object>();
}
inline Poco::JSON::Object::Ptr parse(const char*) { return std::make_shared<Poco::JSON::Object>(); }
inline Poco::JSON::Object::Ptr extract(Poco::JSON::Object::Ptr p) { return p; }
inline std::string get(Poco::JSON::Object::Ptr, const std::string&) { return ""; }
inline UInt64& g_stub_json_uint64_ref() { static UInt64 v = 0; return v; }
inline UInt64 getUInt64(Poco::JSON::Object::Ptr, const std::string&) { return g_stub_json_uint64_ref(); }
inline Poco::JSON::Object::Ptr getObject(Poco::JSON::Object::Ptr, const std::string&) {
    return std::make_shared<Poco::JSON::Object>();
}

}  // namespace json
}  // namespace util

namespace app {

class EventService {
public:
    EventService(com::Event::Ptr ep, const std::string&) : m_eventPtr(std::move(ep)), m_event(*m_eventPtr) {}
    virtual ~EventService() = default;
    virtual void start() {}
    virtual void stop() {}
    virtual void init() {}
    virtual void Recv() {}
    template <typename F>
    void registerEventCallback(com::MsgId, F) {}

protected:
    com::Event::Ptr m_eventPtr;
    com::Event& m_event;
    std::atomic<bool> m_endflag{false};
};

}  // namespace app
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#define Log_Debug(x) bosch::bsw::swupdate::log::LogContextCapturer()
#define Log_Info(x) bosch::bsw::swupdate::log::LogContextCapturer()
#define Log_Warn(x) bosch::bsw::swupdate::log::LogContextCapturer()
#define Log_Error(x) bosch::bsw::swupdate::log::LogContextCapturer()
#define Log_Trace(x) bosch::bsw::swupdate::log::LogContextCapturer()
#define Log_Fatal(x) bosch::bsw::swupdate::log::LogContextCapturer()

// --- OtaPersistence ---
namespace bosch {
namespace bsw {
namespace otaclient {

inline std::map<std::string, bool>& g_ota_bool_overrides() { static std::map<std::string, bool> m; return m; }
inline std::map<std::string, std::string>& g_ota_str_overrides() { static std::map<std::string, std::string> m; return m; }
inline void g_ota_reset_overrides() { g_ota_bool_overrides().clear(); g_ota_str_overrides().clear(); }

inline Bool g_ota_get_bool(const std::string& key, Bool def) {
    auto& m = g_ota_bool_overrides();
    auto it = m.find(key);
    return it != m.end() ? it->second : def;
}
inline String g_ota_get_str(const std::string& key, const String& def) {
    auto& m = g_ota_str_overrides();
    auto it = m.find(key);
    return it != m.end() ? it->second : def;
}

class OtaPersistence {
public:
    static UInt16 getLogLevel(const swupdate::per::Persistence::Ptr&, UInt16 def) { return def; }
    static String getHost(const swupdate::per::Persistence::Ptr&, const String& def) { return def; }
    static UInt16 getPort(const swupdate::per::Persistence::Ptr&, UInt16 def) { return def; }
    static void setStartUpdateFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getStartUpdateFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("startUpdate", def); }
    static void setStartRevertFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getStartRevertFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("startRevert", def); }
    static void setStartActivateFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getStartActivateFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("startActivate", def); }
    static void setActivatingFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getActivatingFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("activating", def); }
    static void setOTAState(const swupdate::per::Persistence::Ptr&, UInt16) {}
    static UInt16 getOTAState(const swupdate::per::Persistence::Ptr&, UInt16 def) { return def; }
    static void setOTAErrorCode(const swupdate::per::Persistence::Ptr&, UInt16) {}
    static UInt16 getOTAErrorCode(const swupdate::per::Persistence::Ptr&, UInt16 def) { return def; }
    static void setDoingCampaignFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getDoingCampaignFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("doingCampaign", def); }
    static String getPackagePath(const swupdate::per::Persistence::Ptr&, const String& def) { return g_ota_get_str("packagePath", def); }
    static void setPackagePath(const swupdate::per::Persistence::Ptr&, const String&) {}
    static Bool getSecurityCheckSwitchFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("securityCheckSwitch", def); }
    static void setSecurityCheckSwitchFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getVersionCheckSwitchFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("versionCheckSwitch", def); }
    static void setVersionCheckSwitchFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getSkipCheckVehicleConditionForTestFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("skipCheckVehicleCondition", def); }
    static Bool getSkipUpdateModeCheckForTestFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("skipUpdateModeCheck", def); }
    static Bool getCheckVehicleConditionIndependentlyFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("checkVehicleConditionIndependently", def); }
    static void setCheckVehicleConditionIndependentlyFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getVerifySignIndependentlyFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("verifySignIndependently", def); }
    static void setVerifySignIndependentlyFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getRebootIndependentlyAfterUpdateFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("rebootIndependentlyAfterUpdate", def); }
    static void setRebootIndependentlyAfterUpdateFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getRebootAfterActivateFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("rebootAfterActivate", def); }
    static void setRebootAfterActivateFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getAutoFinishFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("autoFinish", def); }
    static void setAutoFinishFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getReportFinalSucceedFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("reportFinalSucceed", def); }
    static void setReportFinalSucceedFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getEnableRollbackFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("enableRollback", def); }
    static void setEnableRollbackFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getNeedNotifyResultFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("needNotifyResult", def); }
    static void setNeedNotifyResultFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getBlockPartitionSwitchFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("blockPartitionSwitch", def); }
    static void setBlockPartitionSwitchFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static void setProgrammingDependencyCheckCounter(const swupdate::per::Persistence::Ptr&, UInt32) {}
    static UInt32 getProgrammingDependencyCheckCounter(const swupdate::per::Persistence::Ptr&, UInt32 def) { return def; }
    static void setProgrammingAttemptsCounter(const swupdate::per::Persistence::Ptr&, UInt32) {}
    static UInt32 getProgrammingAttemptsCounter(const swupdate::per::Persistence::Ptr&, UInt32 def) { return def; }
    static void setFingerPrintYear(const swupdate::per::Persistence::Ptr&, UInt8) {}
    static UInt8 getFingerPrintYear(const swupdate::per::Persistence::Ptr&, UInt8 def) { return def; }
    static void setFingerPrintMonth(const swupdate::per::Persistence::Ptr&, UInt8) {}
    static UInt8 getFingerPrintMonth(const swupdate::per::Persistence::Ptr&, UInt8 def) { return def; }
    static void setFingerPrintDay(const swupdate::per::Persistence::Ptr&, UInt8) {}
    static UInt8 getFingerPrintDay(const swupdate::per::Persistence::Ptr&, UInt8 def) { return def; }
    static String getFingerprintData(const swupdate::per::Persistence::Ptr&, const String& def) { return def; }
    static void setFingerprintData(const swupdate::per::Persistence::Ptr&, const String&) {}
    static String getPackageHashTemp(const swupdate::per::Persistence::Ptr&, const String& def) { return g_ota_get_str("packageHashTemp", def); }
    static void setPackageHashTemp(const swupdate::per::Persistence::Ptr&, const String&) {}
    static String getPackageHashA(const swupdate::per::Persistence::Ptr&, const String& def) { return g_ota_get_str("packageHashA", def); }
    static void setPackageHashA(const swupdate::per::Persistence::Ptr&, const String&) {}
    static String getPackageHashB(const swupdate::per::Persistence::Ptr&, const String& def) { return g_ota_get_str("packageHashB", def); }
    static void setPackageHashB(const swupdate::per::Persistence::Ptr&, const String&) {}
    static Bool getEnableOTAAutoReset(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("enableOTAAutoReset", def); }
    static void setEnableOTAAutoReset(const swupdate::per::Persistence::Ptr&, const Bool&) {}
    static Bool getAutoDeletePackage(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("autoDeletePackage", def); }
    static void setFileDownloadFlag(const swupdate::per::Persistence::Ptr&, Bool) {}
    static Bool getFileDownloadFlag(const swupdate::per::Persistence::Ptr&, Bool def) { return g_ota_get_bool("fileDownload", def); }
    static void setFileDownloadedSize(const swupdate::per::Persistence::Ptr&, UInt64) {}
    static UInt64 getFileDownloadedSize(const swupdate::per::Persistence::Ptr&, UInt64 def) { return def; }
    static void setSystemMode(const swupdate::per::Persistence::Ptr&, UInt8) {}
    static UInt8 getSystemMode(const swupdate::per::Persistence::Ptr&, UInt8 def) { return def; }
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

// --- Path constants ---
namespace ota_paths {
inline const std::string SW_PACKAGE_PATH = "/tmp/ut_sw_pkg";
inline const std::string SECURE_CONTAINER_PATH = "/tmp/ut_update_enc_signed.zip";
inline const std::string SECURE_DECRYPT_CONTAINER_PATH = "/tmp/ut_update_dec.zip";
inline const std::string RSA_PATH = "/tmp/ut_rsa";
inline const std::string SIGNATURE_PATH = "/tmp/ut_sig";
inline const std::string OTACLIENT_WORK_DIR = "/tmp/ut_work";
inline const std::string VIHICLE_PACKAGE_NAME = "vehiclepkg";
inline const std::string OTACLIENT_MANIFEST_NAME = "manifest.json";
inline const std::string BASE_DIR = "/tmp/ut_base";
inline const std::string OTACLIENT_DIR = "/tmp/ut_otaclient";
}  // namespace ota_paths

namespace ota_const {
inline const std::string VEHICLE_SPEED = "vehicle_speed";
inline const std::string VEHICLE_GEAR = "vehicle_gear";
inline const bosch::bsw::UInt64 EXTRA_SPACE = 1024 * 1024;
}  // namespace ota_const

// --- DID constants ---
namespace bosch {
namespace bsw {
namespace otaclient {

static constexpr UInt16 DID_INVALID_DID = 0x0000;
static constexpr UInt16 DID_BOOT_SOFTWARE_IDENTIFIER = 0xF180;
static constexpr UInt16 DID_SPARE_PART_NUMBER = 0xF187;
static constexpr UInt16 DID_ECU_SOFTWARE_VERION_NUMBER = 0xF189;
static constexpr UInt16 DID_ECU_HARDWARE_VERSION_NUMBER = 0xF089;
static constexpr UInt16 DID_LOGISTIC_SOFTWARE_PART_NUMBER = 0xF013;

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

// --- SecurityUpdateType ---
namespace bosch {
namespace bsw {
namespace otaclient {

using SecurityUpdateType = enum class UpdateType : uint8_t {
    kOTA = 0x00U,
    kDOIP = 0x01U,
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

// --- Forward declarations for message types ---
namespace bosch {
namespace bsw {
namespace otaclient {
class PkgInfo;
}
}
}

// --- Message subtypes ---
namespace bosch {
namespace bsw {
namespace swupdate {
namespace com {

// MessageDiag base
class MessageDiag : public Message {
public:
    explicit MessageDiag(const MessageInfo& msgInfo) : Message{msgInfo} {}
};

// MessageFunc base
class MessageFunc : public Message {
public:
    explicit MessageFunc(const MessageInfo& msgInfo) : Message{msgInfo} {}
    MessageFunc(const MessageFunc&) = default;
    MessageFunc& operator=(const MessageFunc&) = default;
    ~MessageFunc() override = default;
};

// MessageUcmm base
class MessageUcmm : public Message {
public:
    explicit MessageUcmm(const MessageInfo& msgInfo) : Message{msgInfo} {}
};

// MessageSecurity base
class MessageSecurity : public Message {
public:
    explicit MessageSecurity(const MessageInfo& msgInfo) : Message{msgInfo} {}
};

// MessageSubDa base
class MessageSubDa : public Message {
public:
    explicit MessageSubDa(const MessageInfo& msgInfo) : Message{msgInfo} {}
};

}  // namespace com
}  // namespace swupdate

namespace otaclient {

using swupdate::com::ErrorCode;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::MessageDiag;
using swupdate::com::MessageFunc;
using swupdate::com::MessageInfo;
using swupdate::com::MessageSecurity;
using swupdate::com::MessageSubDa;
using swupdate::com::MessageUcmm;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::com::UpgradeResultType;

// ============== DA Messages ==============

class DaGetResultInd : public Message {
public:
    enum class DaGetResultDef : Int16 {
        kIdle = 0, kTransferring, kInstalling, kWriteDone, kSucceed, kFailed, kActivating, kReverting,
    };
    enum class DaInstallErrorCode : Int16 { kNoError = 0, kGeneralError };
    DaGetResultInd() : Message(MessageInfo(MsgType::kEvtInd, MsgId::kDaNotifyResult)) {}
    DaGetResultInd(DaGetResultDef, UInt8) : Message(MessageInfo(MsgType::kEvtInd, MsgId::kDaNotifyResult)) {}
    static const char* str(DaGetResultDef) { return ""; }
    static const char* str(DaInstallErrorCode) { return ""; }
};

class DaUpgradeStartReq : public Message {
public:
    DaUpgradeStartReq() : Message(MessageInfo(MsgType::kPrcReq, MsgId::kDaUpgradeStart)) {}
    bool getCheckVehicleConditionIndependentlyFlag() const { return false; }
    bool getVerifySignIndependentlyFlag() const { return false; }
    bool getRebootIndependentlyAfterUpdateFlag() const { return false; }
    bool getRebootAfterActivateFlag() const { return false; }
    bool getAutoFinishFlag() const { return false; }
    String getJsonStr() const { return "{}"; }
};

class DaUpgradeStartRes : public Message {
public:
    DaUpgradeStartRes() : Message(MessageInfo(MsgType::kPrcRes, MsgId::kDaUpgradeStart)) {}
};

class DaGetInfoReq : public Message {
public:
    DaGetInfoReq(UInt16 dk = 0) : Message(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo)), m_didKey(dk) {}
    UInt16 getDidKey() const { return m_didKey; }
private:
    UInt16 m_didKey;
};

class DaGetInfoRes : public Message {
public:
    DaGetInfoRes(UInt16, const String&, const String&, const String&, const String&,
                 const String&, const String&, const String&, const String&, const String&)
        : Message(MessageInfo(MsgType::kPrcRes, MsgId::kDaGetInfo)) {}
};

class DaNotifyFinishReq : public Message {
public:
    enum class FinishAction { kCleanDTC };
    DaNotifyFinishReq() : Message(MessageInfo(MsgType::kPrcReq, MsgId::kDaNotifyFininsh)) {}
    const Vector<FinishAction>& getActionList() const { return m_actions; }
    Vector<FinishAction> m_actions;
};
using FinishAction = DaNotifyFinishReq::FinishAction;

class DaNotifyFinishRes : public Message {
public:
    DaNotifyFinishRes() : Message(MessageInfo(MsgType::kPrcRes, MsgId::kDaNotifyFininsh)) {}
};

class DaNotifyResultReq : public Message {
public:
    DaNotifyResultReq() : Message(MessageInfo(MsgType::kPrcReq, MsgId::kDaNotifyResult)) {}
    DaGetResultInd::DaInstallErrorCode getResult() const { return m_result; }
    DaGetResultInd::DaInstallErrorCode m_result{DaGetResultInd::DaInstallErrorCode::kNoError};
};

class DaNotifyResultRes : public Message {
public:
    DaNotifyResultRes() : Message(MessageInfo(MsgType::kPrcRes, MsgId::kDaNotifyResult)) {}
};

class DaFinishAndRebootReq : public Message {
public:
    DaFinishAndRebootReq() : Message(MessageInfo(MsgType::kPrcReq, MsgId::kDaFinishAndReboot)) {}
};

class DaFinishAndRebootRes : public MessageSubDa {
public:
    DaFinishAndRebootRes() : MessageSubDa{MessageInfo(MsgType::kPrcRes, MsgId::kDaFinishAndReboot)} {}
};

class DaChangeBootChainReq : public Message {
public:
    DaChangeBootChainReq() : Message(MessageInfo(MsgType::kPrcReq, MsgId::kDaChangeBootChain)) {}
};

// ============== Diag Messages ==============

class DiagUpgradeStartReq : public MessageDiag {
public:
    DiagUpgradeStartReq(Bool = false, Bool = false, Bool = false, Bool = false, Bool = false, String = "")
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagUpgradeStart)} {}
    Bool getCheckVehicleConditionIndependentlyFlag() const { return false; }
    Bool getVerifySignIndependentlyFlag() const { return false; }
    Bool getRebootIndependentlyAfterUpdateFlag() const { return false; }
    Bool getRebootAfterActivateFlag() const { return false; }
    Bool getAutoFinishFlag() const { return false; }
    String getPackagePath() const { return "/tmp/pkg"; }
};

class DiagUpgradeStartRes : public MessageDiag {
public:
    DiagUpgradeStartRes() : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagUpgradeStart)} {}
};

class DiagGetVehicleStatusReq : public MessageDiag {
public:
    DiagGetVehicleStatusReq() : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagVehicleStatusCheck)} {}
};

class DiagGetVehicleStatusRes : public MessageDiag {
public:
    explicit DiagGetVehicleStatusRes(Bool vs = false) : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagVehicleStatusCheck)}, m_vs(vs) {}
    Bool getVehicleStatus() const { return m_vs; }
private:
    Bool m_vs;
};

class DiagRequestFileReq : public MessageDiag {
public:
    DiagRequestFileReq() : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestFile)} {}
    String filepath() const { return m_filepath; }
    void setFilepath(const String& f) { m_filepath = f; }
    UInt64 fileSize() const { return m_fileSize; }
    void setFileSize(UInt64 s) { m_fileSize = s; }
    UInt16 workMode() const { return m_workMode; }
    void setWorkMode(UInt16 m) { m_workMode = m; }
    UInt8 dataFormat() const { return m_dataFormat; }
    void setdataFormat(UInt8 d) { m_dataFormat = d; }
    String getFileName() const { return "test.bin"; }
private:
    UInt64 m_fileSize{0};
    String m_filepath;
    UInt16 m_workMode{0};
    UInt8 m_dataFormat{0};
};

class DiagRequestFileRes : public MessageDiag {
public:
    DiagRequestFileRes(UInt16 wm = 0, UInt8 df = 0)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFile)}, m_workmode(wm), m_dataformat(df) {}
    String filepath() const { return m_filepath; }
    void setFilepath(const String& f) { m_filepath = f; }
    UInt16 workmode() const { return m_workmode; }
    UInt8 dataformat() const { return m_dataformat; }
private:
    String m_filepath;
    UInt16 m_workmode;
    UInt8 m_dataformat;
};

class DiagRequestFileResumeReq : public MessageDiag {
public:
    DiagRequestFileResumeReq() : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestFileResume)} {}
    String filepath() const { return m_filepath; }
    void setFilepath(const String& f) { m_filepath = f; }
    UInt64 fileSize() const { return m_fileSize; }
    void setFileSize(UInt64 s) { m_fileSize = s; }
    UInt8 dataFormat() const { return m_dataFormat; }
    void setDataFormat(UInt8 d) { m_dataFormat = d; }
    String getFileName() const { return "test.bin"; }
private:
    UInt64 m_fileSize{0};
    String m_filepath;
    UInt8 m_dataFormat{0};
};

class DiagRequestFileResumeRes : public MessageDiag {
public:
    DiagRequestFileResumeRes(UInt64 fp = 0, UInt8 df = 0)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFileResume)}, m_fileposition(fp), m_dataformat(df) {}
    String filepath() const { return m_filepath; }
    void setFilepath(const String& f) { m_filepath = f; }
    UInt64 fileposition() const { return m_fileposition; }
    UInt8 dataformat() const { return m_dataformat; }
private:
    String m_filepath;
    UInt64 m_fileposition;
    UInt8 m_dataformat;
};

class DiagRequestDownloadReq : public MessageDiag {
public:
    DiagRequestDownloadReq() : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestDownload)} {}
    String filepath() const { return m_filepath; }
    void setFilepath(const String& f) { m_filepath = f; }
    UInt64 fileSize() const { return m_fileSize; }
    void setFileSize(UInt64 s) { m_fileSize = s; }
    UInt64 getSize() const { return m_fileSize; }
private:
    UInt64 m_fileSize{0};
    String m_filepath;
};

class DiagRequestDownloadRes : public MessageDiag {
public:
    DiagRequestDownloadRes() : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestDownload)} {}
    String filepath() const { return m_filepath; }
    void setFilepath(const String& f) { m_filepath = f; }
private:
    String m_filepath;
};

class DiagTransferDataReq : public MessageDiag {
public:
    DiagTransferDataReq() : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagTransferData)} {}
    const Vector<UInt8>& data() const& { return m_data; }
    void setData(const Vector<UInt8>& d) { m_data = d; }
    UInt8 blockCounter() const { return m_blockCounter; }
    void setBlockCounter(UInt8 c) { m_blockCounter = c; }
    const Vector<UInt8>& getData() const { return m_data; }
    UInt8 getDataBlockSeqCounter() const { return m_blockCounter; }
private:
    UInt8 m_blockCounter{0};
    Vector<UInt8> m_data;
};

class DiagTransferDataRes : public MessageDiag {
public:
    explicit DiagTransferDataRes(UInt8 bc = 0)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagTransferData)}, m_blockCounter(bc) {}
    const Vector<UInt8>& data() const& { return m_data; }
    void setData(const Vector<UInt8>& d) { m_data = d; }
    UInt8 blockCounter() const { return m_blockCounter; }
private:
    Vector<UInt8> m_data;
    UInt8 m_blockCounter{0};
};

class DiagTransferExitReq : public MessageDiag {
public:
    DiagTransferExitReq() : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagTransferExit)} {}
};

class DiagTransferExitRes : public MessageDiag {
public:
    DiagTransferExitRes() : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagTransferExit)} {}
};

class DiagGetResultInd : public MessageDiag {
public:
    using DiagGetResultDef = enum class DiagGetResultDef : UInt8 {
        kUpdateSucceed = 0x00, kInstalling = 0x01, kInstallFailed = 0x02, kInstallSucceed = 0x03,
        kVerifying = 0x04, kVerifyFailed = 0x05, kPartitionSyncing = 0x06, kPartitionSyncFailed = 0x07,
        kPartitionSyncSucceed = 0x08, kReverting = 0x09, kRevertFailed = 0x0A, kRevertSucceed = 0x0B,
        kOtherFailures = 0xFE, kInvalid = 0xFF,
    };
    DiagGetResultInd(DiagGetResultDef s = DiagGetResultDef::kInvalid, UInt8 p = 0)
        : MessageDiag{MessageInfo(MsgType::kEvtInd, MsgId::kDiagGetResultInd)}, m_status(s), m_progress(p) {}
    static String str(DiagGetResultDef) { return ""; }
    DiagGetResultDef installStatus() const { return m_status; }
    UInt8 installProgress() const { return m_progress; }
private:
    DiagGetResultDef m_status;
    UInt8 m_progress;
};

class DiagVerifyReq : public MessageDiag {
public:
    explicit DiagVerifyReq(const Vector<UInt8>& sig = {})
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagVerifyCheck)}, m_sig(sig) {}
    Vector<UInt8>& getSecuritySignatureValue() & { return m_sig; }
private:
    Vector<UInt8> m_sig;
};

class DiagVerifyRes : public MessageDiag {
public:
    explicit DiagVerifyRes(Bool vr = false)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagVerifyCheck)}, m_verifyResult(vr) {}
    Bool getVerifyResult() const { return m_verifyResult; }
    Bool m_verifyResult;
};

// ============== STM Messages ==============

enum class StmSystemMode : UInt8 { kNormal = 0, kUpdate };

class StmEnterUpdateModeReq : public Message {
public:
    StmEnterUpdateModeReq(StmSystemMode m = StmSystemMode::kUpdate)
        : Message(MessageInfo(MsgType::kPrcReq, MsgId::kStmEnterUpdateMode)), m_mode(m) {}
    StmSystemMode getSystemMode() const { return m_mode; }
private:
    StmSystemMode m_mode;
};

class StmExitUpdateModeReq : public Message {
public:
    StmExitUpdateModeReq() : Message(MessageInfo(MsgType::kPrcReq, MsgId::kStmExitUpdateMode)) {}
};

// ============== VehicleData types ==============

struct VehicleData { String key; String value; };
using VectorVehicleData = Vector<VehicleData>;

// ============== Func Messages ==============

class FuncUpdateResultInd : public MessageFunc {
public:
    explicit FuncUpdateResultInd(UpgradeResultType result = UpgradeResultType::kIdle,
                                 String info = {""}, ErrorCode code = ErrorCode::Ok)
        : MessageFunc{MessageInfo(MsgType::kEvtInd, MsgId::kFuncUpdateResult)}
        , m_result{result}, m_info(std::move(info)), m_code{code} {}
    ~FuncUpdateResultInd() override = default;
    UpgradeResultType getResult() const { return m_result; }
    String getInfo() const { return m_info; }
    ErrorCode getCode() const { return m_code; }
private:
    UpgradeResultType m_result;
    String m_info;
    ErrorCode m_code;
};

class FuncGetVariantInfoReq : public MessageFunc {
public:
    explicit FuncGetVariantInfoReq(UInt16 dk = 0)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetVariantInfo)}, m_didKey(dk) {}
    UInt16 getDidKey() const { return m_didKey; }
private:
    UInt16 m_didKey;
};

class FuncGetVariantInfoRes : public MessageFunc {
public:
    explicit FuncGetVariantInfoRes(UInt16 dk = 0, const String& svn = "1.0.0", const String& hn = "HW1",
        const String& bsi = "BSW1", const String& sn = "SN1", const String& spn = "SPN1",
        const String& si = "SUP1", const String& lspn = "LSP1", const String& vdi = "VIN1")
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVariantInfo)}, m_didKey(dk) {}
    UInt16 getDidKey() const { return m_didKey; }
    String getSoftwareVersionNumber() const { return "1.0.0"; }
    String getHardwareNumber() const { return "HW1"; }
    String getBootSoftwareIdentification() const { return "BSW1"; }
    String getSerialNumber() const { return "SN1"; }
    String getSparePartNumber() const { return "SPN1"; }
    String getSupplierIdentifier() const { return "SUP1"; }
    String getLogisticSoftwarePartNumber() const { return "LSP1"; }
    String getVinDataIdentifier() const { return "VIN1"; }
private:
    UInt16 m_didKey;
};

class FuncResetInd : public MessageFunc {
public:
    FuncResetInd() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncResetInd)} {}
};

class FuncClearDTCReq : public MessageFunc {
public:
    FuncClearDTCReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncClearDTC)} {}
};

class FuncSystemRebootReq : public MessageFunc {
public:
    FuncSystemRebootReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncSystemReboot)} {}
};

class FuncStartQueryVehicleStatusReq : public MessageFunc {
public:
    FuncStartQueryVehicleStatusReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartQueryVehicleStatus)} {}
};

class FuncStopQueryVehicleStatusReq : public MessageFunc {
public:
    FuncStopQueryVehicleStatusReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStopQueryVehicleStatus)} {}
};

class FuncGetActiveBootChainReq : public MessageFunc {
public:
    FuncGetActiveBootChainReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetActiveBootChain)} {}
};

class FuncGetActiveBootChainRes : public MessageFunc {
public:
    explicit FuncGetActiveBootChainRes(const String& c = "A")
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetActiveBootChain)}, m_chain(c) {}
    const String& getActiveBootChain() const& { return m_chain; }
private:
    String m_chain;
};

class FuncGetVehicleStatusReq : public MessageFunc {
public:
    FuncGetVehicleStatusReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetVehicleStatus)} {}
};

class FuncGetVehicleStatusRes : public MessageFunc {
public:
    explicit FuncGetVehicleStatusRes(const VectorVehicleData& vd = {})
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVehicleStatus)}, m_vehicleDatas(vd) {}
    VectorVehicleData getVehicleDatas() const { return m_vehicleDatas; }
private:
    VectorVehicleData m_vehicleDatas;
};

class FuncSystemModeChangeReq : public MessageFunc {
public:
    using SystemModeType = enum class SystemModeType : uint8_t {
        kSWUpdate = 0x00U,
        kNormal = 0x01U,
    };
    explicit FuncSystemModeChangeReq(SystemModeType sm)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncChangeSystemMode)}, m_sysMode(sm) {}
    SystemModeType getsysMode() const { return m_sysMode; }
private:
    SystemModeType m_sysMode;
};

class FuncSystemModeChangeRes : public MessageFunc {
public:
    FuncSystemModeChangeRes() : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncChangeSystemMode)} {}
    StmSystemMode getSystemMode() const { return StmSystemMode::kUpdate; }
};

class FuncStartVehiclePackageReq : public MessageFunc {
public:
    FuncStartVehiclePackageReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartVehiclePackage)} {}
};

class FuncTransferVehiclePackageReq : public MessageFunc {
public:
    explicit FuncTransferVehiclePackageReq(std::shared_ptr<PkgInfo> pi, Bool er)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferVehiclePackage)}
        , m_pkgInfoPtr(pi), m_enableRollback(er) {}
    std::shared_ptr<PkgInfo> getPkgInfoPtr() const { return m_pkgInfoPtr; }
    Bool getEnableRollback() const { return m_enableRollback; }
private:
    std::shared_ptr<PkgInfo> m_pkgInfoPtr;
    Bool m_enableRollback;
};

class FuncTransferVehiclePackageRes : public MessageFunc {
public:
    FuncTransferVehiclePackageRes() : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferVehiclePackage)} {}
    explicit FuncTransferVehiclePackageRes(const Array<UInt8, 16>&)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferVehiclePackage)} {}
};

class FuncTransferVehiclePackageDataReq : public MessageFunc {
public:
    explicit FuncTransferVehiclePackageDataReq(std::shared_ptr<PkgInfo> pi)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferVehiclePackageData)}, m_pkgInfoPtr(pi) {}
    std::shared_ptr<PkgInfo> getPkgInfoPtr() const { return m_pkgInfoPtr; }
private:
    std::shared_ptr<PkgInfo> m_pkgInfoPtr;
};

class FuncTransferVehiclePackageDataRes : public MessageFunc {
public:
    FuncTransferVehiclePackageDataRes() : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferVehiclePackageData)} {}
    bool isTransferDone() const { return m_done; }
    bool m_done{false};
};

class FuncTransferSoftwarePackageDataReq : public MessageFunc {
public:
    using Ptr = std::shared_ptr<FuncTransferSoftwarePackageDataReq>;
    explicit FuncTransferSoftwarePackageDataReq(std::shared_ptr<PkgInfo> pi, UInt64 ts)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferSoftwarePackageData)}
        , m_pkgInfoPtr(pi), m_totalSize(ts) {}
    std::shared_ptr<PkgInfo> getPkgInfoPtr() const { return m_pkgInfoPtr; }
    UInt64 getSwpkgTotalSize() const { return m_totalSize; }
private:
    std::shared_ptr<PkgInfo> m_pkgInfoPtr;
    UInt64 m_totalSize;
};

class FuncTransferSoftwarePackageDataRes : public MessageFunc {
public:
    explicit FuncTransferSoftwarePackageDataRes(std::shared_ptr<PkgInfo> pi = nullptr)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferSoftwarePackageData)}, m_pkgInfoPtr(pi) {}
    bool isTransferDone() const { return m_done; }
    std::shared_ptr<PkgInfo> getPkgInfoPtr() const { return m_pkgInfoPtr; }
    bool m_done{false};
private:
    std::shared_ptr<PkgInfo> m_pkgInfoPtr;
};

class FuncStartUpdatingReq : public MessageFunc {
public:
    FuncStartUpdatingReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartUpdating)} {}
};

class FuncStartUpdatingInd : public MessageFunc {
public:
    FuncStartUpdatingInd() : MessageFunc{MessageInfo(MsgType::kEvtInd, MsgId::kFuncStartUpdating)} {}
};

class FuncStartActivatingReq : public MessageFunc {
public:
    FuncStartActivatingReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartActivating)} {}
};

class FuncActivateReq : public MessageFunc {
public:
    FuncActivateReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncActivate)} {}
};

class FuncActivateRes : public MessageFunc {
public:
    enum class ActivateResult : UInt8 { kSucceed = 0, kFailed = 1 };
    explicit FuncActivateRes(ActivateResult r)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncActivate)}, m_activateResult(r) {}
    ActivateResult getActivateResult() const { return m_activateResult; }
private:
    ActivateResult m_activateResult;
};

class FuncStartFinishingReq : public MessageFunc {
public:
    FuncStartFinishingReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartFinishing)} {}
};

class FuncFinishReq : public MessageFunc {
public:
    FuncFinishReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncFinish)} {}
};

class FuncFinishRes : public MessageFunc {
public:
    enum class FinishResult : UInt8 { kSucceed = 0, kFailed = 1 };
    explicit FuncFinishRes(FinishResult r)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncFinish)}, m_finishResult(r) {}
    FinishResult getFinishResult() const { return m_finishResult; }
private:
    FinishResult m_finishResult;
};

class FuncSwProcessProgressInd : public MessageFunc {
public:
    FuncSwProcessProgressInd() : MessageFunc{MessageInfo(MsgType::kEvtInd, MsgId::kFuncSwProcessProgressInd)} {}
};

class FuncStartRevertingReq : public MessageFunc {
public:
    FuncStartRevertingReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartReverting)} {}
};

class FuncCancelAsRevertReq : public MessageFunc {
public:
    FuncCancelAsRevertReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncCancelAsRevert)} {}
};

class FuncCancelAsRevertRes : public MessageFunc {
public:
    explicit FuncCancelAsRevertRes(Bool rr) : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRevert)}, m_revertResult(rr) {}
    Bool getRevertResult() const { return m_revertResult; }
private:
    Bool m_revertResult;
};

class FuncStartRollbackingReq : public MessageFunc {
public:
    FuncStartRollbackingReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartRollbacking)} {}
};

class FuncCancelAsRollbackReq : public MessageFunc {
public:
    FuncCancelAsRollbackReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncCancelAsRollback)} {}
};

class FuncCancelAsRollbackRes : public MessageFunc {
public:
    explicit FuncCancelAsRollbackRes(Bool rr) : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRollback)}, m_rollbackResult(rr) {}
    Bool getRollbackResult() const { return m_rollbackResult; }
private:
    Bool m_rollbackResult;
};

class FuncGetCampaignHistoryReq : public MessageFunc {
public:
    explicit FuncGetCampaignHistoryReq(UInt64 ge = 0, UInt64 lt = 0)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetCampaignHistory)}, m_ge(ge), m_lt(lt) {}
    UInt64 getTimestampGE() const { return m_ge; }
    UInt64 getTimestampLT() const { return m_lt; }
private:
    UInt64 m_ge;
    UInt64 m_lt;
};

class FuncGetCampaignHistoryRes : public MessageFunc {
public:
    FuncGetCampaignHistoryRes() : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetCampaignHistory)} {}
    explicit FuncGetCampaignHistoryRes(swupdate::com::OTACampaignHistoryType&&)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetCampaignHistory)} {}
    ErrorCode calculateFailureError() const { return m_failureError; }
    ErrorCode m_failureError{ErrorCode::Ok};
};

class FuncChangeBootChainReq : public MessageFunc {
public:
    FuncChangeBootChainReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncChangeBootChain)} {}
};

class FuncRestoreBootChainReq : public MessageFunc {
public:
    FuncRestoreBootChainReq() : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncRestoreBootChain)} {}
};

class FuncRestoreBootChainRes : public MessageFunc {
public:
    explicit FuncRestoreBootChainRes(Bool result = false)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncRestoreBootChain)}, m_result(result) {}
    Bool getResult() const { return m_result; }
private:
    Bool m_result;
};

// ============== UCMM Messages ==============

class UcmmTransferStartReq : public MessageUcmm {
public:
    UcmmTransferStartReq() : MessageUcmm{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartVehiclePackage)} {}
};

class UcmmSoftwarePackageTransferReq : public MessageUcmm {
public:
    explicit UcmmSoftwarePackageTransferReq(const String& name = "")
        : MessageUcmm{MessageInfo(MsgType::kPrcReq, MsgId::kUcmmSoftwarePackageTransfer)}, m_name(name) {}
    String getSoftwarePackageName() const { return m_name; }
    String getSwName() const { return m_name; }
private:
    String m_name;
};

class UcmmVehiclePackageTransferReq : public MessageUcmm {
public:
    UcmmVehiclePackageTransferReq() : MessageUcmm{MessageInfo(MsgType::kPrcReq, MsgId::kUcmmVehiclePackageTransfer)} {}
};

class UcmmUpdateFinishReq : public MessageUcmm {
public:
    explicit UcmmUpdateFinishReq(Bool result = true, Bool needGetErr = false)
        : MessageUcmm{MessageInfo(MsgType::kPrcReq, MsgId::kUcmmUpdateFinish)}
        , m_result(result), m_needGetErrorCode(needGetErr) {}
    Bool getResult() const { return m_result; }
    Bool needGetErrorCode() const { return m_needGetErrorCode; }
private:
    Bool m_result;
    Bool m_needGetErrorCode;
};

class UcmmUpdateFinishInd : public MessageUcmm {
public:
    UcmmUpdateFinishInd() : MessageUcmm{MessageInfo(MsgType::kEvtInd, MsgId::kUcmmUpdateFinish)} {}
    bool getResult() const { return m_result; }
    bool m_result{true};
};

class UcmmCancellingUpdateInd : public MessageUcmm {
public:
    UcmmCancellingUpdateInd() : MessageUcmm{MessageInfo(MsgType::kEvtInd, MsgId::kUcmmCancellingUpdate)} {}
};

class UcmmCancelAsRevertInd : public MessageUcmm {
public:
    UcmmCancelAsRevertInd() : MessageUcmm{MessageInfo(MsgType::kEvtInd, MsgId::kUcmmCancelAsRevert)} {}
};

class UcmmStartUpdatingInd : public MessageUcmm {
public:
    UcmmStartUpdatingInd() : MessageUcmm{MessageInfo(MsgType::kEvtInd, MsgId::kUcmmStartUpdating)} {}
};

// ============== Security Messages ==============

class SecurityCheckReq : public MessageSecurity {
public:
    SecurityCheckReq(String pp = "", Vector<UInt8> sv = {}, SecurityUpdateType t = SecurityUpdateType::kOTA)
        : MessageSecurity{MessageInfo(MsgType::kPrcReq, MsgId::kSecurityCheck)}, m_packagePath(std::move(pp)), m_sigVec(std::move(sv)), m_type(t) {}
    String getPackagePath() const { return m_packagePath; }
    const Vector<UInt8>& getSigVec() const { return m_sigVec; }
    SecurityUpdateType getType() const { return m_type; }
private:
    String m_packagePath;
    Vector<UInt8> m_sigVec;
    SecurityUpdateType m_type;
};

class SecurityCheckRes : public MessageSecurity {
public:
    SecurityCheckRes(Bool r = false, SecurityUpdateType t = SecurityUpdateType::kOTA, const String& h = "")
        : MessageSecurity{MessageInfo(MsgType::kPrcRes, MsgId::kSecurityCheck)}, m_result(r), m_type(t), m_hash(h) {}
    Bool result() const { return m_result; }
    SecurityUpdateType getType() const { return m_type; }
    String getHash() const { return m_hash; }
private:
    Bool m_result;
    SecurityUpdateType m_type;
    String m_hash;
};

class SecurityLifeCycleReq : public MessageSecurity {
public:
    SecurityLifeCycleReq() : MessageSecurity{MessageInfo(MsgType::kPrcReq, MsgId::kSecurityLifeCycle)} {}
};

class SecurityLifeCycleRes : public MessageSecurity {
public:
    explicit SecurityLifeCycleRes(Bool isSeries = false)
        : MessageSecurity{MessageInfo(MsgType::kPrcRes, MsgId::kSecurityLifeCycle)}, m_isSeriesLifeCycle(isSeries) {}
    Bool isSeriesLifeCycle() const { return m_isSeriesLifeCycle; }
private:
    Bool m_isSeriesLifeCycle;
};

class SecurityVerifyCheckReq : public MessageSecurity {
public:
    SecurityVerifyCheckReq() : MessageSecurity{MessageInfo(MsgType::kPrcReq, MsgId::kSecurityCheck)} {}
};

class SecurityVerifyCheckRes : public MessageSecurity {
public:
    SecurityVerifyCheckRes() : MessageSecurity{MessageInfo(MsgType::kPrcRes, MsgId::kSecurityCheck)} {}
    bool isChecked() const { return true; }
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

// --- Type conversion functions ---
namespace bosch {
namespace bsw {
namespace otaclient {

using namespace swupdate::com;

inline DaGetResultInd::DaGetResultDef& g_stub_da_result_ref() {
    static DaGetResultInd::DaGetResultDef v = DaGetResultInd::DaGetResultDef::kIdle;
    return v;
}
inline DaGetResultInd::DaGetResultDef upgradeResultType2DaResult(UpgradeResultType, Bool) {
    return g_stub_da_result_ref();
}

inline DiagGetResultInd::DiagGetResultDef upgradeResultType2DiagResult(UpgradeResultType, Bool, Bool) {
    return DiagGetResultInd::DiagGetResultDef::kInvalid;
}

inline DaGetResultInd::DaInstallErrorCode daResult2InstallErrorCode(DaGetResultInd::DaGetResultDef, ErrorCode) {
    return DaGetResultInd::DaInstallErrorCode::kNoError;
}

class UpgradeHistory {
public:
    using Ptr = std::shared_ptr<UpgradeHistory>;
};

inline std::string hashHelper(const std::string&) { return ""; }

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
