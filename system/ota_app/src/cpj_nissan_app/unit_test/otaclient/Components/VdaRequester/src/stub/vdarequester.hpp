#ifndef VDAREQUESTER_HPP
#define VDAREQUESTER_HPP

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <functional>
#include <iostream>
#include <map>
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

// ── ara at global scope (source uses ::ara::) ───────────────────────────
namespace ara {
namespace com {

class InstanceIdentifier {
public:
    explicit InstanceIdentifier(const char*) {}
    std::string ToString() const { return "6829"; }
    bool operator==(const InstanceIdentifier&) const { return true; }
};

namespace internal {
template <typename T>
class SamplePtr {
public:
    T* operator->() const { return ptr_; }
    T& operator*() const { return *ptr_; }
    T* ptr_{nullptr};
};
}  // namespace internal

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
namespace pkgmgr {
namespace vdi {

enum class SafetyStatesType : uint8_t {
    Safe = 0, NotSafe = 1, NotSupported = 2
};

enum class CampaignStateType : uint8_t {
    kIdle = 0,
    kSyncing = 1,
    kVehiclePackageTransferring = 2,
    kTransferApproving = 3,
    kTransferring = 4,
    kProcessApproving = 5,
    kProcessing = 6,
    kActivateApproving = 7,
    kActivating = 8,
    kVehicleChecking = 9,
    kRollingBack = 10,
};

using SafetyConditionsVectorType = std::vector<std::string>;
using SafetyStatesVectorType = std::vector<SafetyStatesType>;

struct OutputGetSwProcessProgress {
    uint16_t progress{0};
};

class InstanceHandle {
public:
    ara::com::InstanceIdentifier GetInstanceId() const { return ara::com::InstanceIdentifier("6829"); }
};

struct DriverApprovalResult {
    ara::core::future_status wait_for(std::chrono::seconds) {
        return ara::core::future_status::ready;
    }
};

namespace proxy {

class VehicleDriverApplicationProxyEvent {
public:
    using Handler = std::function<void()>;
    int SetReceiveHandler(Handler) { return 0; }
    int Subscribe(int) { return 0; }
    template <typename F>
    int GetNewSamples(F, int) { return 0; }
};

class VehicleDriverApplicationProxy {
public:
    explicit VehicleDriverApplicationProxy(const InstanceHandle&) {}
    VehicleDriverApplicationProxyEvent ApprovalRequired;
    VehicleDriverApplicationProxyEvent CampaignState;
    VehicleDriverApplicationProxyEvent SafetyConditions;
    VehicleDriverApplicationProxyEvent SafetyState;

    static ara::core::Result<std::vector<InstanceHandle>, ara::core::ErrorCode> FindService(const ara::com::InstanceIdentifier&) {
        ara::core::Result<std::vector<InstanceHandle>, ara::core::ErrorCode> r;
        r.has_value_ = true;
        r.value_ = {InstanceHandle{}};
        return r;
    }

    ara::core::Future<OutputGetSwProcessProgress> GetSwProcessProgress() { return {}; }
    DriverApprovalResult DriverApproval(bool, const SafetyStatesVectorType&) { return {}; }
};

}  // namespace proxy
}  // namespace vdi
}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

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
template <typename K, typename V> using Map = std::map<K, V>;
using Thread = std::thread;
using Percent = UInt8;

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
    EventMcuCanFlash = 5,
};

enum class MsgId : UInt16 {
    kError = 0,
    kFuncGetCampaignState = 0x0030,
    kFuncSwProcessProgressInd = 0x0031,
    kFuncResetInd = 0x0013,
};

enum class MsgType : UInt8 { kPrcReq = 0, kPrcRes = 1, kPrcInd = 2 };

enum class ErrorCode : UInt16 {
    Ok = 0,
    WrongMessageType = 1,
    ProxyNotReady = 2,
};

enum class UpgradeResultType : UInt8 {
    kIdle = 0,
    kInstalling = 1,
    kInstallSucceed = 2,
};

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
    template <typename F>
    void registerEventCallback(com::MsgId, F) {}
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

using CampaignStateType = ::ara::ucm::pkgmgr::vdi::CampaignStateType;
using SafetyStatesType = ::ara::ucm::pkgmgr::vdi::SafetyStatesType;
using SafetyConditionsVectorType = ::ara::ucm::pkgmgr::vdi::SafetyConditionsVectorType;
using SafetyStatesVectorType = ::ara::ucm::pkgmgr::vdi::SafetyStatesVectorType;

using VdaCampaignStateType = CampaignStateType;

class DataMgr {
public:
    using Ptr = std::shared_ptr<DataMgr>;
    enum class Step { kExtract, kTransfer, kUcmmProcess };
    void setUpgradeResult(swupdate::com::UpgradeResultType r) { result_ = r; }
    swupdate::com::UpgradeResultType getUpgradeResult() const { return result_; }
    void setProgress(Step, Percent p) { progress_ = p; }
    void incProgress(Step, Percent p) { progress_ = p; }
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
    static void setStartActivateFlag(const Persistence::Ptr&, bool) {}
    static bool getStartActivateFlag(const Persistence::Ptr&, bool d) { return d; }
    static bool getNeedNotifyResultFlag(const Persistence::Ptr&, bool d) { return d; }
};

namespace ota_const {
inline constexpr const char* VDA_PROXY_NAME = "VDAProxy";
}

// ── Message types ───────────────────────────────────────────────────────

class FuncGetCampaignStateRes : public Message {
public:
    explicit FuncGetCampaignStateRes(VdaCampaignStateType) : Message{MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetCampaignState)} {}
};

class FuncSwProcessProgressInd : public Message {
public:
    FuncSwProcessProgressInd() : Message{MessageInfo(MsgType::kPrcInd, MsgId::kFuncSwProcessProgressInd)} {}
};

class DiagGetResultInd : public Message {
public:
    enum class DiagGetResultDef : uint8_t { kIdle = 0, kInstalling = 1 };
    DiagGetResultInd(DiagGetResultDef, Percent) {}
    static const char* str(DiagGetResultDef) { return "stub"; }
    void setErrCode(ErrorCode) {}
};

inline DiagGetResultInd::DiagGetResultDef upgradeResultType2DiagResult(
    swupdate::com::UpgradeResultType, bool, bool) {
    return DiagGetResultInd::DiagGetResultDef::kIdle;
}

// ── VdaRequester counter ────────────────────────────────────────────────
struct VdaReqCounter {
    std::atomic<UInt64> swProcessProgressCnt{0};
    void incSwProcessProgressCnt() { swProcessProgressCnt++; }
};

// ── VdaRequester class ──────────────────────────────────────────────────
class VdaRequester : public EventService, public RequesterBase<::ara::ucm::pkgmgr::vdi::proxy::VehicleDriverApplicationProxy> {
public:
    using Ptr = std::unique_ptr<VdaRequester>;

    VdaRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);
    ~VdaRequester() override;

    void start() override;
    void stop() override;

    VdaRequester(const VdaRequester&) = delete;
    VdaRequester(VdaRequester&&) noexcept = delete;
    VdaRequester& operator=(const VdaRequester&) = delete;
    VdaRequester& operator=(VdaRequester&&) = delete;

protected:
    void init() override;

private:
    void approvalRequiredEventReceived();
    void handleApprovalRequiredSample(bool value);
    void campaignStateEventReceived();
    void handleCampaignStateSample(CampaignStateType value);
    void safetyConditionsEventReceived();
    void handleSafetyConditionsSample(const SafetyConditionsVectorType& value);
    void safetyStateEventReceived();
    void handleSafetyStateSample(const SafetyStatesVectorType& value);

    void sendDriverApproval() const;
    void getApprovalFromDriver();
    void funcGetCampaignStateReq(const Message& msg);
    void swProcessProgressInd(Message& msg);
    void resetInd(const Message& msg);
    void stopQueryThread();
    void getSwProcessProgress();
    void notifyProgress();

    void incSwProcessProgressCnt() { m_reqCounter.incSwProcessProgressCnt(); }
    void logCnt();

    inline const Char* logComponentName() const { return "VdaRequester"; }

private:
    mutable std::mutex mutex{};
    bool m_approvalRequired;
    bool m_driverApproved;
    CampaignStateType m_campaignStatus{};
    SafetyConditionsVectorType m_safetyConditions;
    SafetyStatesVectorType m_safetyState{};
    ComponentParameterRef& m_paraRef;
    std::atomic<Bool> m_endSwProgressFlag;
    VdaReqCounter m_reqCounter{};
    std::thread m_queryThread{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

using SafetyStatesType = ::ara::ucm::pkgmgr::vdi::SafetyStatesType;
using CampaignStateType = ::ara::ucm::pkgmgr::vdi::CampaignStateType;
using SafetyConditionsVectorType = ::ara::ucm::pkgmgr::vdi::SafetyConditionsVectorType;
using SafetyStatesVectorType = ::ara::ucm::pkgmgr::vdi::SafetyStatesVectorType;

#endif  // VDAREQUESTER_HPP
