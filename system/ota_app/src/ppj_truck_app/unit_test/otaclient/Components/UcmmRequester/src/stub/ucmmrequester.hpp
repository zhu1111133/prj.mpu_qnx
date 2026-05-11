#ifndef UCMMREQUESTER_HPP
#define UCMMREQUESTER_HPP

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <unistd.h>
#include <vector>

#define Log_Debug(logger) if (false) std::cerr
#define Log_Info(logger)  if (false) std::cerr
#define Log_Error(logger) if (false) std::cerr
#define Log_Warn(logger)  if (false) std::cerr
#define Log_Trace(logger) if (false) std::cerr
#define WarnL              if (false) std::cerr
#define STUB ((void)0)

extern bool g_stub_proxy_ready;

// ── Basic types ─────────────────────────────────────────────────────────
namespace bosch {
namespace bsw {

using Bool   = bool;
using Char   = char;
using UInt8  = std::uint8_t;
using UInt16 = std::uint16_t;
using UInt32 = std::uint32_t;
using UInt64 = std::uint64_t;
using Int32  = std::int32_t;
using Int64  = std::int64_t;
using String = std::string;
template <typename T> using Vector = std::vector<T>;
using Thread = std::thread;
using Percent = UInt8;

// ── ara stubs ───────────────────────────────────────────────────────────
namespace ara {
namespace com {

class InstanceIdentifier {
public:
    explicit InstanceIdentifier(const char*) {}
    std::string ToString() const { return "829"; }
};

template <typename T>
class SamplePtr {
public:
    T* operator->() const { return ptr_; }
    T& operator*() const { return *ptr_; }
    T* ptr_{nullptr};
};

}  // namespace com

namespace core {

enum class future_status { ready, timeout };

class ErrorCode {
public:
    int32_t Value() const { return value_; }
    int32_t value_{0};
    friend std::ostream& operator<<(std::ostream& os, const ErrorCode&) { return os; }
};

template <typename T, typename E = ErrorCode>
class Result {
public:
    bool HasValue() const { return has_value_; }
    const T& Value() const { return value_; }
    const E& Error() const { return error_; }
    bool has_value_{true};
    T value_{};
    E error_{};
};

template <typename T>
class Future {
public:
    future_status wait_for(std::chrono::seconds) { return future_status::ready; }
    Result<T, ErrorCode> GetResult() { return result_; }
    bool valid() const { return true; }
    Result<T, ErrorCode> result_{};
};

}  // namespace core

namespace ucm {
namespace vpkgmgr {

using TransferIdType = std::vector<uint8_t>;
using ByteVectorType = std::vector<uint8_t>;

enum class TransferStateType : uint8_t {
    kIdle = 0, kSyncing = 1, kTransferring = 2, kUpdating = 3, kCancelling = 4
};

enum class ApplicationErrorType : uint8_t { Ok = 0, Failed = 1 };

struct SwNameVersionType { std::string Name; std::string Version; };

struct OutputActivate        { ApplicationErrorType error_code{ApplicationErrorType::Ok}; };
struct OutputFinish          { ApplicationErrorType error_code{ApplicationErrorType::Ok}; };
struct OutputTransferStart   { TransferIdType transfer_id{}; };
struct OutputTransferData    { ApplicationErrorType error_code{ApplicationErrorType::Ok}; };
struct OutputTransferExit    { ApplicationErrorType error_code{ApplicationErrorType::Ok}; };
struct OutputRollback        { ApplicationErrorType error_code{ApplicationErrorType::Ok}; };
struct OutputRevert          { ApplicationErrorType error_code{ApplicationErrorType::Ok}; };
struct OutputTransferVehiclePackage { TransferIdType transfer_id{}; };

using CM_UpgradeResultType = uint8_t;
using UpgradeResultVectorType = std::vector<CM_UpgradeResultType>;

enum class ActionType : uint8_t { kInstall = 0 };
enum class ResultType : uint8_t { kSuccess = 0 };
enum class CampaignFailureType : uint8_t { kNone = 0 };
enum class SoftwarePackageStepType : uint8_t { kNone = 0 };

struct UCMStepErrorType {
    std::string Id;
    SoftwarePackageStepType SoftwarePackageStep{SoftwarePackageStepType::kNone};
    std::string ReturnedError;
};

struct CampaignErrorType {
    CampaignFailureType CampaignFailure{CampaignFailureType::kNone};
    UCMStepErrorType UCMStepError;
};

struct GetHistoryType {
    std::string Time;
    std::string Name;
    std::string Version;
    ActionType Action{ActionType::kInstall};
    ResultType Resolution{ResultType::kSuccess};
    std::string FailureError;
};

using GetHistoryVectorType = std::vector<GetHistoryType>;

struct HistoryVectorType {
    std::string Id;
    GetHistoryVectorType HistoryVector;
};

struct CampaignHistoryType {
    CampaignErrorType CampaignError;
    HistoryVectorType HistoryVector;
};

struct OutputGetUpgradeResult { UpgradeResultVectorType result; };
struct OutputGetCampaignHistory { CampaignHistoryType CampaignHistory; };

namespace proxy {

class VehiclePackageManagementProxyEvent {
public:
    using Handler = std::function<void()>;
    int SetReceiveHandler(Handler) { return 0; }
    int Subscribe(int) { return 0; }
    template <typename F>
    int GetNewSamples(F, int) { return 0; }
};

class VehiclePackageManagementProxy {
public:
    explicit VehiclePackageManagementProxy(int) {}
    VehiclePackageManagementProxyEvent RequestedPackage;
    VehiclePackageManagementProxyEvent TransferState;

    static bosch::bsw::ara::core::Result<std::vector<int>, bosch::bsw::ara::core::ErrorCode> FindService(const bosch::bsw::ara::com::InstanceIdentifier&) {
        bosch::bsw::ara::core::Result<std::vector<int>, bosch::bsw::ara::core::ErrorCode> r;
        r.has_value_ = true;
        r.value_ = {1};
        return r;
    }

    bosch::bsw::ara::core::Future<OutputActivate>               Activate()          { return {}; }
    bosch::bsw::ara::core::Future<OutputFinish>                  Finish()            { return {}; }
    bosch::bsw::ara::core::Future<OutputRevert>                  Revert()            { return {}; }
    bosch::bsw::ara::core::Future<OutputTransferStart>           TransferStart(const std::string&) { return {}; }
    bosch::bsw::ara::core::Future<OutputTransferData>            TransferData(const TransferIdType&, const ByteVectorType&, uint64_t) { return {}; }
    bosch::bsw::ara::core::Future<OutputTransferExit>            TransferExit(const TransferIdType&) { return {}; }
    bosch::bsw::ara::core::Future<OutputTransferVehiclePackage>  TransferVehiclePackage(uint64_t) { return {}; }
    bosch::bsw::ara::core::Future<OutputRollback>                Rollback()          { return {}; }
    bosch::bsw::ara::core::Future<OutputGetUpgradeResult>        GetUpgradeResult()  { return {}; }
    bosch::bsw::ara::core::Future<OutputGetCampaignHistory>      GetCampaignHistory(int, int) { return {}; }
};

}  // namespace proxy
}  // namespace vpkgmgr
}  // namespace ucm
}  // namespace ara

// ── swupdate framework ──────────────────────────────────────────────────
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
using DstEventId = UInt32;
static constexpr SeqId kNewSeqId = 0;

enum class EventId : UInt32 {
    EventFunctionManager = 1,
    EventDiagProvider = 2,
    EventStmRequester = 3,
    EventDaProvider = 4,
};

enum class MsgId : UInt16 {
    kError = 0,
    kFuncTransferVehiclePackage = 0x0010,
    kFuncTransferVehiclePackageData = 0x0011,
    kFuncTransferSoftwarePackageData = 0x0012,
    kFuncResetInd = 0x0013,
    kFuncActivate = 0x0014,
    kFuncFinish = 0x0015,
    kFuncCancelAsRevert = 0x0016,
    kFuncCancelAsRollback = 0x0017,
    kFuncGetCampaignHistory = 0x0018,
    kUcmmReset = 0x0019,
};

enum class MsgType : UInt8 { kPrcReq = 0, kPrcRes = 1, kPrcInd = 2 };

enum class ErrorCode : UInt16 {
    Ok = 0,
    WrongMessageType = 1,
    ProxyNotReady = 2,
    PkgInfoNull = 3,
    ProxyCallTimeout = 4,
    ActivationFailed = 5,
    CloneFailed = 6,
    RevertFailed = 7,
    RollbackFailed = 8,
    DeployFailed = 9,
    UpgradeTimeout = 10,
    RevertSucceed = 11,
    FileNotOpen = 12,
};

enum class UpgradeResultType : UInt8 {
    kIdle = 0,
    kInstalling = 1,
    kInstallSucceed = 2,
    kActivating = 3,
    kActivateFailed = 4,
    kCloning = 5,
    kCloneFailed = 6,
    kReverting = 7,
    kRevertSucceed = 8,
    kRevertFailed = 9,
    kRollbackSucceed = 10,
    kRollbackFailed = 11,
    kPreInstallFailed = 12,
    kOtherFailures = 13,
};

using UpgradeResultVectorType = std::vector<UpgradeResultType>;

inline UpgradeResultType calculateUpgradeResult(const UpgradeResultVectorType&) {
    return UpgradeResultType::kIdle;
}

inline std::ostream& operator<<(std::ostream& os, const UpgradeResultVectorType&) { return os; }

inline std::ostream& operator<<(std::ostream& os, ErrorCode) { return os; }
inline std::ostream& operator<<(std::ostream& os, UpgradeResultType) { return os; }

struct MessageInfo {
    MessageInfo(MsgType type, MsgId id) : msgType{type}, msgId{id} {}
    MsgType msgType;
    MsgId msgId;
};

class Message {
public:
    Message() = default;
    explicit Message(const MessageInfo& info, ErrorCode = ErrorCode::Ok) : m_info{info} {}
    virtual ~Message() = default;
    SeqId getSeqId() const { return m_seqId; }
    MsgId getMsgId() const { return m_info.msgId; }
    UInt32 getSrcId() const { return m_srcId; }
protected:
    MessageInfo m_info{MsgType::kPrcReq, MsgId::kError};
    SeqId m_seqId{0};
    UInt32 m_srcId{0};
};

class Event {
public:
    using Ptr = std::shared_ptr<Event>;
    bool setMsgId(const Message&) { return true; }
    void sendEvent(EventId, std::unique_ptr<Message>) {}
    void sendEvent(SeqId, UInt32, std::unique_ptr<Message>) {}
    void sendEvent(SeqId, EventId, std::unique_ptr<Message>) {}
};

// OTA-specific com types for type conversion
enum class OTASoftwarePackageStepType : uint8_t { kNone = 0 };
enum class OTACampaignFailureType : uint8_t { kNone = 0 };
enum class OTAActionType : uint8_t { kInstall = 0 };
enum class OTAResultType : uint8_t { kSuccess = 0 };

struct OTAUCMStepErrorType {
    std::string Id;
    OTASoftwarePackageStepType SoftwarePackageStep{OTASoftwarePackageStepType::kNone};
    std::string ReturnedError;
};

struct OTACampaignErrorType {
    OTACampaignFailureType CampaignFailure{OTACampaignFailureType::kNone};
    OTAUCMStepErrorType UCMStepError;
};

struct OTAGetHistoryType {
    std::string Time;
    std::string Name;
    std::string Version;
    OTAActionType Action{OTAActionType::kInstall};
    OTAResultType Resolution{OTAResultType::kSuccess};
    std::string FailureError;
};

using OTAGetHistoryVectorType = std::vector<OTAGetHistoryType>;

struct OTAHistoryVectorType {
    std::string Id;
    OTAGetHistoryVectorType HistoryVector;
};

struct OTACampaignHistoryType {
    OTACampaignErrorType CampaignError;
    OTAHistoryVectorType HistoryVector;
};

inline UpgradeResultType cmUpgradeResultType2UpgradeResultType(uint8_t v) {
    return static_cast<UpgradeResultType>(v);
}

}  // namespace com

namespace app {

class EventService {
public:
    EventService(com::Event::Ptr ptr, const char*) : m_event(*ptr), m_eventPtr(ptr) {}
    virtual ~EventService() = default;
    virtual void start() {}
    virtual void stop() { m_endflag = true; }
    virtual void init() {}
    using Callback = std::function<void(com::Message&)>;
    void registerEventCallback(com::MsgId, Callback) {}
    com::Event& getEvent() { return m_event; }
protected:
    com::Event& m_event;
    com::Event::Ptr m_eventPtr;
    bool m_endflag{false};
};

template <typename ProxyType>
class RequesterBase {
public:
    RequesterBase(swupdate::log::Logger::Ptr&, const String&) {}
    bool waitForProxyReady(Int32) { return g_stub_proxy_ready; }
    bool checkProxyReady() { return g_stub_proxy_ready; }
    void unregisterService() {}
protected:
    std::shared_ptr<ProxyType> m_araproxy;
};

}  // namespace app

namespace utl {
struct ThreadHelper {
    static void setThreadName(const String&) {}
    static void setThreadName(const char*) {}
};
template <typename From, typename To>
To enumTypeConvert(From f) { return static_cast<To>(static_cast<uint8_t>(f)); }
template <typename FromVec, typename ToVec, typename Converter>
ToVec vectorTypeConvert(const FromVec& source, Converter converter) {
    ToVec target;
    for (const auto& it : source) {
        target.push_back(converter(it));
    }
    return target;
}
}  // namespace utl

}  // namespace swupdate

// ── otaclient types ─────────────────────────────────────────────────────
namespace otaclient {

using swupdate::app::EventService;
using swupdate::app::RequesterBase;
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

using TransferIdType      = ara::ucm::vpkgmgr::TransferIdType;
using ByteVectorType      = ara::ucm::vpkgmgr::ByteVectorType;
using TransferStateType   = ara::ucm::vpkgmgr::TransferStateType;
using ApplicationErrorType = ara::ucm::vpkgmgr::ApplicationErrorType;
using CM_UpgradeResultType = ara::ucm::vpkgmgr::CM_UpgradeResultType;
using UpgradeResultVectorType = ara::ucm::vpkgmgr::UpgradeResultVectorType;
using GetHistoryType       = ara::ucm::vpkgmgr::GetHistoryType;
using GetHistoryVectorType = ara::ucm::vpkgmgr::GetHistoryVectorType;
using CampaignHistoryType  = ara::ucm::vpkgmgr::CampaignHistoryType;
using CampaignErrorType    = ara::ucm::vpkgmgr::CampaignErrorType;
using UCMStepErrorType     = ara::ucm::vpkgmgr::UCMStepErrorType;
using HistoryVectorType    = ara::ucm::vpkgmgr::HistoryVectorType;
using ActionType           = ara::ucm::vpkgmgr::ActionType;
using ResultType           = ara::ucm::vpkgmgr::ResultType;
using CampaignFailureType  = ara::ucm::vpkgmgr::CampaignFailureType;
using SoftwarePackageStepType = ara::ucm::vpkgmgr::SoftwarePackageStepType;
using SwNameVersionType    = ara::ucm::vpkgmgr::SwNameVersionType;

class PkgInfo {
public:
    using Ptr = std::shared_ptr<PkgInfo>;
    std::string getPackageName() const { return name_; }
    std::string getPackageFullPath() const { return path_; }
    UInt64 packageSize() const { return size_; }
    UInt32 read(ByteVectorType&, UInt32) { return 0; }
    std::string name_{"pkg"};
    std::string path_{"/tmp/pkg"};
    UInt64 size_{0};
};

class DataMgr {
public:
    using Ptr = std::shared_ptr<DataMgr>;
    enum class Step { kExtract, kTransfer, kUcmmProcess };
    void setUpgradeResult(swupdate::com::UpgradeResultType r) { result_ = r; }
    swupdate::com::UpgradeResultType getUpgradeResult() const { return result_; }
    void setProgress(Step, Percent p) { progress_ = p; }
    Percent getProgress() const { return progress_; }
    void setUpgradeErrorCode(swupdate::com::ErrorCode c) { errorCode_ = c; }
    swupdate::com::ErrorCode getUpgradeErrorCode() const { return errorCode_; }
    void setUpgradeDetailInfo(const String& s) { detailInfo_ = s; }
    String getUpgradeDetailInfo() const { return detailInfo_; }
private:
    swupdate::com::UpgradeResultType result_{swupdate::com::UpgradeResultType::kIdle};
    Percent progress_{0};
    swupdate::com::ErrorCode errorCode_{swupdate::com::ErrorCode::Ok};
    String detailInfo_;
};

struct ComponentParameterRef {
    ComponentParameterRef(Logger::Ptr& log, Persistence::Ptr& per, DataMgr::Ptr& dm)
        : log{log}, persistence{per}, dataMgr{dm} {}
    Logger::Ptr& log;
    Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};

struct OtaPersistence {
    static void setEnableRollbackFlag(const Persistence::Ptr&, bool) {}
    static bool getEnableRollbackFlag(const Persistence::Ptr&, bool d) { return d; }
    static void setStartUpdateFlag(const Persistence::Ptr&, bool) {}
    static bool getStartUpdateFlag(const Persistence::Ptr&, bool d) { return d; }
    static void setStartActivateFlag(const Persistence::Ptr&, bool) {}
    static bool getStartActivateFlag(const Persistence::Ptr&, bool d) { return d; }
    static void setProgrammingDependencyCheckCounter(const Persistence::Ptr&, UInt32) {}
    static UInt32 getProgrammingDependencyCheckCounter(const Persistence::Ptr&, UInt32 d) { return d; }
    static bool getNeedNotifyResultFlag(const Persistence::Ptr&, bool d) { return d; }
    static bool getRebootIndependentlyAfterUpdateFlag(const Persistence::Ptr&, bool d) { return d; }
};

namespace ota_const {
inline constexpr const char* UCMM_PROXY_NAME = "UCMMProxy";
inline constexpr UInt32 INIT_BLOCK_COUNTER = 1;
}

// ── Message types ───────────────────────────────────────────────────────

class FuncActivateReq : public Message {
public:
    FuncActivateReq() : Message{MessageInfo(MsgType::kPrcReq, MsgId::kFuncActivate)} {}
};
class FuncActivateRes : public Message {
public:
    enum class ActivateResult { kSucceed, kFailed };
    explicit FuncActivateRes(ActivateResult) : Message{MessageInfo(MsgType::kPrcRes, MsgId::kFuncActivate)} {}
};

class FuncFinishReq : public Message {
public:
    FuncFinishReq() : Message{MessageInfo(MsgType::kPrcReq, MsgId::kFuncFinish)} {}
};
class FuncFinishRes : public Message {
public:
    enum class FinishResult { kSucceed, kFailed };
    explicit FuncFinishRes(FinishResult) : Message{MessageInfo(MsgType::kPrcRes, MsgId::kFuncFinish)} {}
};

class FuncTransferVehiclePackageReq : public Message {
public:
    FuncTransferVehiclePackageReq() : Message{MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferVehiclePackage)} {}
    PkgInfo::Ptr getPkgInfoPtr() const { return pkgInfo_; }
    bool getEnableRollback() const { return enableRollback_; }
    PkgInfo::Ptr pkgInfo_;
    bool enableRollback_{false};
};
class FuncTransferVehiclePackageRes : public Message {
public:
    explicit FuncTransferVehiclePackageRes(const TransferIdType&) : Message{MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferVehiclePackage)} {}
};

class FuncTransferVehiclePackageDataReq : public Message {
public:
    FuncTransferVehiclePackageDataReq() : Message{MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferVehiclePackageData)} {}
    PkgInfo::Ptr getPkgInfoPtr() const { return pkgInfo_; }
    PkgInfo::Ptr pkgInfo_;
};
class FuncTransferVehiclePackageDataRes : public Message {
public:
    FuncTransferVehiclePackageDataRes() : Message{MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferVehiclePackageData)} {}
};

class FuncTransferSoftwarePackageDataReq : public Message {
public:
    using Ptr = std::shared_ptr<FuncTransferSoftwarePackageDataReq>;
    FuncTransferSoftwarePackageDataReq() : Message{MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferSoftwarePackageData)} {}
    PkgInfo::Ptr getPkgInfoPtr() const { return pkgInfo_; }
    UInt64 getSwpkgTotalSize() const { return totalSize_; }
    PkgInfo::Ptr pkgInfo_;
    UInt64 totalSize_{0};
};
class FuncTransferSoftwarePackageDataRes : public Message {
public:
    explicit FuncTransferSoftwarePackageDataRes(PkgInfo::Ptr) : Message{MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferSoftwarePackageData)} {}
};

class FuncCancelAsRevertReq : public Message {
public:
    FuncCancelAsRevertReq() : Message{MessageInfo(MsgType::kPrcReq, MsgId::kFuncCancelAsRevert)} {}
};
class FuncCancelAsRevertRes : public Message {
public:
    explicit FuncCancelAsRevertRes(bool) : Message{MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRevert)} {}
};

class FuncCancelAsRollbackReq : public Message {
public:
    FuncCancelAsRollbackReq() : Message{MessageInfo(MsgType::kPrcReq, MsgId::kFuncCancelAsRollback)} {}
};
class FuncCancelAsRollbackRes : public Message {
public:
    explicit FuncCancelAsRollbackRes(bool) : Message{MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRollback)} {}
};

class FuncGetCampaignHistoryReq : public Message {
public:
    FuncGetCampaignHistoryReq() : Message{MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetCampaignHistory)} {}
};
class FuncGetCampaignHistoryRes : public Message {
public:
    explicit FuncGetCampaignHistoryRes(swupdate::com::OTACampaignHistoryType) : Message{MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetCampaignHistory)} {}
};

class FuncResetInd : public Message {
public:
    FuncResetInd() : Message{MessageInfo(MsgType::kPrcInd, MsgId::kFuncResetInd)} {}
};

class FuncSystemRebootReq : public Message {};
class FuncSystemModeChangeReq : public Message {
public:
    enum class SystemModeType { kSWUpdate, kNormal, kUnknown };
};

class StmEnterUpdateModeReq : public Message {};

class UcmmSoftwarePackageTransferReq : public Message {
public:
    explicit UcmmSoftwarePackageTransferReq(const std::string&) {}
};
class UcmmVehiclePackageTransferReq : public Message {};
class UcmmStartUpdatingReq : public Message {};
class UcmmCancellingUpdateReq : public Message {};
class UcmmUpdateFinishReq : public Message {
public:
    explicit UcmmUpdateFinishReq(bool, bool = false) {}
};
class UcmmCancelAsRevertInd : public Message {};

class DiagGetResultInd : public Message {
public:
    enum class DiagGetResultDef : uint8_t { kIdle = 0, kInstalling = 1 };
    DiagGetResultInd(DiagGetResultDef, Percent) {}
    static const char* str(DiagGetResultDef) { return "stub"; }
};

inline DiagGetResultInd::DiagGetResultDef upgradeResultType2DiagResult(
    swupdate::com::UpgradeResultType, bool, bool) {
    return DiagGetResultInd::DiagGetResultDef::kIdle;
}

// ── UCMMRequester counter ───────────────────────────────────────────────
struct UcmmReqCounter {
    std::atomic<UInt64> transferDataCnt{0};
    std::atomic<UInt64> upgradeResultCnt{0};
    void incTransferDataCnt() { transferDataCnt++; }
    void incUpgradeResultCnt() { upgradeResultCnt++; }
};

// ── UCMMRequester class ─────────────────────────────────────────────────
class UCMMRequester : public EventService, public RequesterBase<ara::ucm::vpkgmgr::proxy::VehiclePackageManagementProxy> {
public:
    using Ptr = std::unique_ptr<UCMMRequester>;

    UCMMRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr, Int32 payloadSize);
    ~UCMMRequester() override;

    void start() override;
    void stop() override;

    UCMMRequester(const UCMMRequester&) = delete;
    UCMMRequester(UCMMRequester&&) noexcept = delete;
    UCMMRequester& operator=(const UCMMRequester&) = delete;
    UCMMRequester& operator=(UCMMRequester&&) = delete;

protected:
    void init() override;

private:
    void requestedPackageEventReceived();
    void transferStateEventReceived();

    void transferVehiclePackageHeaderReq(Message& msg);
    void transferVehiclePackageDataReq(Message& msg);
    void transferSoftwarePackageDataReq(Message& msg);
    void activateReq(Message& msg);
    void finishReq(Message& msg);
    void resetInd(const Message& msg);
    void cancelAsRevertReq(Message& msg);
    void cancelAsRollbackReq(Message& msg);
    void getCampaignHistoryReq(Message& msg);

    void transferSoftwarePackageData(FuncTransferSoftwarePackageDataReq::Ptr msg);
    ara::core::Future<ara::ucm::vpkgmgr::OutputTransferData> tryTransferData(
        const TransferIdType&, const ByteVectorType&, UInt64, const String&, UInt16);

    void startCheckCampaignFinishedThread(const std::chrono::steady_clock::time_point&, Int64);
    void checkCampaignFinished(const std::chrono::steady_clock::time_point&, Int64);
    void notifyProgress();

    void incTransferDataCnt() { m_reqCounter.incTransferDataCnt(); }
    void incUpgradeResultCnt() { m_reqCounter.incUpgradeResultCnt(); }
    void logCnt();
    void stopQueryThread();

    void executeFinishInBackground(swupdate::com::SeqId seqId);
    void executeRevertInBackground(swupdate::com::SeqId seqId);
    inline const Char* logComponentName() const { return "UCMMRequester"; }

    void sendError(swupdate::com::MsgId, swupdate::com::SeqId, swupdate::com::DstEventId, swupdate::com::ErrorCode);
    void sendError(swupdate::com::MsgId msgId, swupdate::com::SeqId seqId, swupdate::com::EventId dstId, swupdate::com::ErrorCode code) {
        sendError(msgId, seqId, static_cast<swupdate::com::DstEventId>(dstId), code);
    }

private:
    using Lock = std::lock_guard<std::mutex>;
    std::mutex m_mutex{};
    ComponentParameterRef& m_paraRef;
    TransferStateType m_transferStatus;
    TransferIdType m_vpkgTransferId{};
    std::atomic<Bool> m_endCheckCampaignFlag;
    Int32 m_payloadSize;
    std::atomic<UInt64> m_transferedSize;
    Bool m_enableRollback{false};
    UcmmReqCounter m_reqCounter{};
    std::thread m_queryThread{};

    std::atomic<bool> m_finishActive{false};
    std::atomic<bool> m_finishDone{false};
    std::atomic<bool> m_finishRevert{false};
    std::atomic<bool> m_revertDone{false};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

using TransferIdType      = bosch::bsw::otaclient::TransferIdType;
using ByteVectorType      = bosch::bsw::otaclient::ByteVectorType;
using TransferStateType   = bosch::bsw::otaclient::TransferStateType;
using ApplicationErrorType = bosch::bsw::otaclient::ApplicationErrorType;
using CM_UpgradeResultType = bosch::bsw::otaclient::CM_UpgradeResultType;
using UpgradeResultVectorType = bosch::bsw::otaclient::UpgradeResultVectorType;
using GetHistoryType       = bosch::bsw::otaclient::GetHistoryType;
using GetHistoryVectorType = bosch::bsw::otaclient::GetHistoryVectorType;
using CampaignHistoryType  = bosch::bsw::otaclient::CampaignHistoryType;
using CampaignErrorType    = bosch::bsw::otaclient::CampaignErrorType;
using UCMStepErrorType     = bosch::bsw::otaclient::UCMStepErrorType;
using HistoryVectorType    = bosch::bsw::otaclient::HistoryVectorType;
using ActionType           = bosch::bsw::otaclient::ActionType;
using ResultType           = bosch::bsw::otaclient::ResultType;
using CampaignFailureType  = bosch::bsw::otaclient::CampaignFailureType;
using SoftwarePackageStepType = bosch::bsw::otaclient::SoftwarePackageStepType;
using SwNameVersionType    = bosch::bsw::otaclient::SwNameVersionType;
using PkgInfo              = bosch::bsw::otaclient::PkgInfo;

#endif  // UCMMREQUESTER_HPP
