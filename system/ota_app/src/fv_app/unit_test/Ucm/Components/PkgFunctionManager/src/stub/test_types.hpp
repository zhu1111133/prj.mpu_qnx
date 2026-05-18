#ifndef PKGFUNCTIONMANAGER_TEST_TYPES_HPP
#define PKGFUNCTIONMANAGER_TEST_TYPES_HPP

#include <cstdint>
#include <functional>
#include <chrono>
#include <algorithm>
#include <map>
#include <memory>
#include <atomic>
#include <cmath>
#include <mutex>
#include <future>
#include <sstream>
#include <string>
#include <thread>
#include <queue>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>

namespace bosch
{
namespace bsw
{
using Bool = bool;
using Char = char;
using Int32 = std::int32_t;
using UInt8 = std::uint8_t;
using UInt16 = std::uint16_t;
using UInt32 = std::uint32_t;
using UInt64 = std::uint64_t;
using Double = double;
using String = std::string;
using StrongRevisionLabelString = std::string;
using Mutex = std::mutex;

template <typename K, typename V>
using Map = std::map<K, V>;

template <typename T>
using Vector = std::vector<T>;

namespace swupdate
{
namespace com
{
using SeqId = UInt32;
using Percent = UInt8;
constexpr SeqId kNewSeqId = 0U;

enum class MsgType : UInt8
{
    kError = 0U,
    kPrcReq = 1U,
    kPrcRes = 2U,
    kEvtReq = 3U,
    kEvtInd = 4U,
};

enum class MsgId : UInt32
{
    kError = 0U,
    kFuncStartActivating,
    kFuncStartFinishing,
    kFuncStartUpdating,
    kFuncUpdateResult,
    kFuncCancelAsRevert,
    kFuncCancelAsRollback,
    kPmTransferStart,
    kPmTransferData,
    kPmTransferExit,
    kPmProcessSwPackage,
    kPmGetUpgradeResult,
    kPmActivate,
    kPmFinish,
    kPmRevertProcessedSwPackages,
    kPmRollback,
    kPmGetSwClusterInfo,
    kPmGetSwClusterChangeInfo,
    kPmGetSwPackages,
    kPmDeleteTransfer,
    kPmGetSwProcessProgress,
    kPmCancel,
    kPmGetHistory,
    kPmCurrentStatus,
    kVpmSwPackageInventory,
    kVpmGetSwClusterInfo,
    kVpmTransferVehiclePackage,
    kVpmTransferStart,
    kVpmTransferData,
    kVpmTransferExit,
    kVpmDeleteTransfer,
    kVpmCancel,
    kVpmTransferState,
    kVpmSafetyConditions,
    kVpmRequestedPackage,
    kVsmSafetyState,
    kVsmVehicleCheck,
    kVsmSafetyConditions,
    kVpmGetUpgradeResult,
    kVpmActivate,
    kVpmFinish,
    kVpmRevert,
    kVpmRollback,
    kVpmGetCampaignHistory,
    kCampaignCmpVp,
    kCheckVPackage,
    kVdaCancelCampaign,
    kVdaAllowCampaign,
    kVdaDriverApproval,
    kVdaGetCampaignHistory,
    kVdaGetSwClusterDescription,
    kVdaGetSwPackageDescription,
    kVdaGetSwTransferProgress,
    kVdaGetSwProcessProgress,
    kVdaApprovalRequired,
    kVdaCampaignState,
    kVdaSafetyConditions,
    // Compatibility aliases for VpkgFunctionManager production headers
    kCancelAsRevert = kFuncCancelAsRevert,
    kCancelAsRollback = kFuncCancelAsRollback,
    kAllStepDone = kFuncUpdateResult,
    kActivateDone = kVpmActivate,
    kRollbackDone = kVpmRollback,
    kVehicleCheckDone = kVdaAllowCampaign,
};

enum class EventId : UInt32
{
    EventFunctionManager = 1U,
    EventUcmProvider = 2U,
    EventDriveUpdaterProvider = 3U,
    EventParameterUpdaterProvider = 4U,
    EventStmRequester = 5U,
    EventUcmRequester1 = 6U,
    EventUcmRequesterMgr = 6U,
    EventUcmRequester2 = 7U,
    EventUcmRequester3 = 8U,
    EventError = 9U,
    EventVdaProvider = 10U,
    EventUcmmProvider = 11U,
    EventVsmProvider = 11U,
};

using DstEventId = EventId;

inline std::ostringstream& operator<<(std::ostringstream& out, const EventId& eventId)
{
    out << static_cast<UInt32>(eventId);
    return out;
}

inline std::ostringstream& operator<<(std::ostringstream& out, const MsgType& msgType)
{
    out << static_cast<UInt32>(msgType);
    return out;
}

inline std::ostringstream& operator<<(std::ostringstream& out, const MsgId& msgId)
{
    out << static_cast<UInt32>(msgId);
    return out;
}

enum class ErrorCode : UInt32
{
    Ok = 0U,
    WrongMessageType,
    ProxyNotReady,
    ProxyCallTimeout,
    OperationNotPermitted,
    PackageNotExist,
    InvalidPackageManifest,
    InsufficientSpace,
    InsufficientMemory,
    ExtractPackageFailed,
    CloneFailed,
    CreateFolderFailed,
    FilePathInvalid,
    TransferFailed,
    UnexpectedPackage,
    InvalidTransferId,
    IncorrectBlock,
    IncorrectSize,
    RevertFailed,
    RollbackFailed,
    ProcessedSoftwarePackageInconsistent,
    ActivationFailed,
    // Compatibility aliases for VpkgFunctionManager production sources
    NotAbleToRevertPackages = RevertFailed,
    NotAbleToRollback = RollbackFailed,
};

struct MessageInfo
{
    MessageInfo(MsgType type, MsgId id)
        : msgType(type)
        , msgId(id)
    {
    }

    MsgType msgType;
    MsgId msgId;
};

enum class UpgradeResultType : UInt32
{
    kIdle = 0U,
    kTransferring,
    kTransferSucceed,
    kTransferFailed,
    kPreInstalling,
    kPreInstallFailed,
    kInstalling,
    kInstallFailed,
    kInstallSucceed,
    kActivating,
    kActivateSucceed,
    kActivateFailed,
    kReverting,
    kRevertSucceed,
    kRevertFailed,
    kRollbacking,
    kRollbackSucceed,
    kRollbackFailed,
    kCloning,
    kCloneSucceed,
    kCloneFailed,
};

enum class InstallPercent : UInt8
{
    kIdle = 0U,
    kAllDone = 100U,
};

class Message
{
public:
    explicit Message(MsgId msgId = MsgId::kError, SeqId seqId = 0U)
        : m_msgType(MsgType::kPrcReq)
        , m_msgId(msgId)
        , m_seqId(seqId)
        , m_srcId(EventId::EventFunctionManager)
    {
    }

    Message(MsgType msgType, MsgId msgId, SeqId seqId = 0U)
        : m_msgType(msgType)
        , m_msgId(msgId)
        , m_seqId(seqId)
        , m_srcId(EventId::EventFunctionManager)
    {
    }

    Message(MessageInfo info,
            ErrorCode,
            EventId srcId = EventId::EventFunctionManager,
            SeqId seqId = kNewSeqId)
        : m_msgType(info.msgType)
        , m_msgId(info.msgId)
        , m_seqId(seqId)
        , m_srcId(srcId)
    {
    }

    virtual ~Message() = default;

    MsgId getMsgId() const { return m_msgId; }
    SeqId getSeqId() const { return m_seqId; }
    void setSeqId(SeqId seqId) { m_seqId = seqId; }
    MsgType getMsgType() const { return m_msgType; }
    EventId getSrcId() const { return m_srcId; }
    bool isError() const { return m_errorCode != ErrorCode::Ok; }
    ErrorCode getErrCode() const { return m_errorCode; }
    void setErrCode(ErrorCode code) { m_errorCode = code; }

private:
    MsgType m_msgType;
    MsgId m_msgId;
    SeqId m_seqId;
    EventId m_srcId;
    ErrorCode m_errorCode{ErrorCode::Ok};
};

struct SentEvent
{
    SeqId seqId;
    EventId eventId;
    std::unique_ptr<Message> message;
};

class Event
{
public:
    using Ptr = std::shared_ptr<Event>;

    Event() = default;

    explicit Event(EventId srcId)
        : m_srcId(srcId)
    {
    }

    void sendEvent(SeqId seqId, EventId eventId, std::unique_ptr<Message> message) const
    {
        sentEvents.push_back(SentEvent{seqId, eventId, std::move(message)});
    }

    void sendEvent(EventId eventId, std::unique_ptr<Message> message)
    {
        sendEvent(0U, eventId, std::move(message));
    }

    SeqId setMsgId(Message& msg)
    {
        ++m_lastSeqId;
        msg.setSeqId(m_lastSeqId);
        return m_lastSeqId;
    }

    std::queue<std::unique_ptr<Message>> recvQueue{};
    std::function<void()> onRecvEmpty{};

    std::unique_ptr<Message> recv()
    {
        if (!recvQueue.empty()) {
            auto msg = std::move(recvQueue.front());
            recvQueue.pop();
            return msg;
        }
        if (onRecvEmpty) {
            onRecvEmpty();
        }
        return nullptr;
    }

    EventId getSrcId() const
    {
        return m_srcId;
    }

    mutable std::vector<SentEvent> sentEvents;

private:
    SeqId m_lastSeqId{0U};
    EventId m_srcId{EventId::EventFunctionManager};
};

}  // namespace com

namespace log
{
class Logger
{
public:
    using Ptr = std::shared_ptr<Logger>;
};

class LogSink
{
public:
    template <typename T>
    LogSink& operator<<(const T&)
    {
        return *this;
    }
};

inline int& g_logThrowMode()
{
    static int mode = 0;
    return mode;
}

inline LogSink WriteLevel(const Logger::Ptr&)
{
    if (g_logThrowMode() == 1) {
        throw std::runtime_error("test: forced log throw");
    }
    if (g_logThrowMode() == 2) {
        throw 42; // NOLINT
    }
    return LogSink{};
}
}  // namespace log

namespace per
{
class Persistence
{
public:
    using Ptr = std::shared_ptr<Persistence>;

    bool StoreValue(const char* key, const String& value)
    {
        m_stringStore[String{key}] = value;
        return true;
    }

    bool StoreValue(const String& key, const String& value)
    {
        m_stringStore[key] = value;
        return true;
    }

    bool StoreValue(const String& key, UInt16 value)
    {
        m_uint16Store[key] = value;
        return true;
    }

    String GetValue(const String& key, const String& defaultValue) const
    {
        auto it = m_stringStore.find(key);
        return (it != m_stringStore.end()) ? it->second : defaultValue;
    }

    UInt16 GetValue(const String& key, UInt16 defaultValue) const
    {
        auto it = m_uint16Store.find(key);
        return (it != m_uint16Store.end()) ? it->second : defaultValue;
    }

private:
    std::map<String, String> m_stringStore;
    std::map<String, UInt16> m_uint16Store;
};
}  // namespace per

namespace utl
{
inline String fileGetName(const String& path)
{
    const auto pos = path.find_last_of('/');
    return pos == String::npos ? path : path.substr(pos + 1U);
}

class ThreadHelper
{
public:
    static void setThreadName(const String&)
    {
    }
};

template <typename Src, typename Dst, typename Conv>
Dst vectorTypeConvert(const Src& src, Conv conv)
{
    Dst dst;
    for (const auto& item : src) {
        dst.push_back(conv(item));
    }
    return dst;
}

template <typename Src, typename Dst>
Dst vectorTypeConvert(const Src& src)
{
    return Dst(src.begin(), src.end());
}

template <typename Src, typename Dst>
Dst enumTypeConvert(Src src)
{
    return static_cast<Dst>(src);
}
}  // namespace utl

}  // namespace swupdate

namespace ucm
{
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::com::MessageInfo;
using swupdate::com::EventId;

enum class ArtifactType : UInt32
{
    kUnknown = 0U,
    kMasterSoc = 1U,
    kSlaveSoc = 2U,
    kMasterSocParameter = 3U,
    kSlaveSocParameter = 4U,
};

enum class ProcessResult : UInt8
{
    kProcessing = 0U,
    kSucceed,
    kFailed,
};

struct Artifact
{
    ArtifactType artifactType{ArtifactType::kMasterSoc};
    String artifactPath{};
};

struct ArtifactProcessResult
{
    ProcessResult processResult{ProcessResult::kProcessing};
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
};

class OtaPersistence
{
public:
    using UCM_State = swupdate::com::UpgradeResultType;

    static UCM_State getUcmState(const swupdate::per::Persistence::Ptr&, UCM_State defaultValue)
    {
        return defaultValue;
    }

    static void setUcmState(const swupdate::per::Persistence::Ptr&, UCM_State)
    {
    }

    static inline Bool autoDeployTestFlag_{false};

    static Bool getAutoDeployTestFlag(const swupdate::per::Persistence::Ptr&, Bool)
    {
        return autoDeployTestFlag_;
    }

    static void setEnableClone(const swupdate::per::Persistence::Ptr&, UInt16)
    {
    }

    static void setEnableRollback(const swupdate::per::Persistence::Ptr&, UInt16)
    {
    }

    static UInt16 getEnableRollback(const swupdate::per::Persistence::Ptr&, UInt16 defaultValue)
    {
        return defaultValue;
    }
};

}  // namespace ucm

namespace ara
{
namespace core
{
using String = bosch::bsw::String;

template <typename T>
using Vector = ::bosch::bsw::Vector<T>;

template <typename K, typename V>
using Map = ::bosch::bsw::Map<K, V>;

class ErrorCode
{
public:
    ErrorCode() = default;
    explicit ErrorCode(Int32 value)
        : m_value(value)
    {
    }

    Int32 Value() const { return m_value; }

    operator Int32() const
    {
        return m_value;
    }

private:
    Int32 m_value{0};
};

enum class future_status : UInt8
{
    ready = 0U,
    timeout,
};

template <typename T, typename E = ErrorCode>
class Result
{
public:
    Result()
        : m_hasValue(true)
        , m_value{}
        , m_error{}
    {
    }

    explicit Result(const T& value)
        : m_hasValue(true)
        , m_value(value)
        , m_error{}
    {
    }

    explicit Result(T&& value)
        : m_hasValue(true)
        , m_value(std::move(value))
        , m_error{}
    {
    }

    static Result FromError(const E& error)
    {
        Result ret;
        ret.m_hasValue = false;
        ret.m_error = error;
        return ret;
    }

    bool HasValue() const { return m_hasValue; }
    const T& Value() const { return m_value; }
    T& Value() { return m_value; }
    const E& Error() const { return m_error; }

private:
    bool m_hasValue{true};
    T m_value{};
    E m_error{};
};

class StringView
{
public:
    constexpr StringView(const char* s)
        : m_data(s)
    {
    }

    const char* data() const
    {
        return m_data;
    }

private:
    const char* m_data;
};

inline bool& stubFutureSimulateTimeout()
{
    static bool flag = false;
    return flag;
}

template <typename T, typename E = ErrorCode>
class Future
{
public:
    Future() = default;
    explicit Future(std::shared_future<T> f)
        : m_future(std::move(f))
    {
    }

    void wait() const
    {
        // no-op in unit-test stub to avoid blocking on asynchronous production flows
    }

    template <typename Rep, typename Period>
    future_status wait_for(const std::chrono::duration<Rep, Period>&) const
    {
        return stubFutureSimulateTimeout() ? future_status::timeout : future_status::ready;
    }

    T get()
    {
        if (m_future.valid()) {
            return m_future.get();
        }
        return m_result.Value();
    }

    Result<T, E> GetResult() const
    {
        return m_result;
    }

    explicit Future(const Result<T, E>& result)
        : m_result(result)
    {
    }

private:
    std::shared_future<T> m_future{};
    Result<T, E> m_result{};
};

template <typename T, typename E = ErrorCode>
class Promise
{
public:
    Future<T, E> get_future()
    {
        return Future<T, E>(m_result);
    }

    void set_value(const T& value)
    {
        m_result = Result<T, E>(value);
    }

    void set_value(T&& value)
    {
        m_result = Result<T, E>(std::move(value));
    }

    void SetError(E)
    {
        m_result = Result<T, E>::FromError(E{});
    }

    template <typename AnyError>
    void SetError(AnyError)
    {
        m_result = Result<T, E>::FromError(E{});
    }

private:
    Result<T, E> m_result{};
};

template <typename... Ts>
class Variant
{
private:
    struct HolderBase
    {
        virtual ~HolderBase() = default;
        virtual const std::type_info& type() const = 0;
    };

    template <typename T>
    struct Holder final : HolderBase
    {
        explicit Holder(T&& v)
            : value(std::forward<T>(v))
        {
        }

        const std::type_info& type() const override
        {
            return typeid(T);
        }

        T value;
    };

public:
    Variant() = default;
    ~Variant() = default;

    Variant(const Variant&) = delete;
    Variant& operator=(const Variant&) = delete;
    Variant(Variant&&) noexcept = default;
    Variant& operator=(Variant&&) noexcept = default;

    template <typename T>
    Variant(T&& value)
    {
        using StoredT = typename std::decay<T>::type;
        m_holder.reset(new Holder<StoredT>(std::forward<T>(value)));
    }

    template <typename T>
    Variant& operator=(T&& value)
    {
        using StoredT = typename std::decay<T>::type;
        m_holder.reset(new Holder<StoredT>(std::forward<T>(value)));
        return *this;
    }

    template <typename T>
    T* get_if()
    {
        if ((m_holder != nullptr) && (m_holder->type() == typeid(T))) {
            auto* holder = static_cast<Holder<T>*>(m_holder.get());
            return &(holder->value);
        }
        return nullptr;
    }

    template <typename T>
    const T* get_if() const
    {
        if ((m_holder != nullptr) && (m_holder->type() == typeid(T))) {
            const auto* holder = static_cast<const Holder<T>*>(m_holder.get());
            return &(holder->value);
        }
        return nullptr;
    }

private:
    std::unique_ptr<HolderBase> m_holder{};
};

template <typename T, typename... Ts>
T& get(Variant<Ts...>& v)
{
    auto* ptr = v.template get_if<T>();
    if (ptr == nullptr) {
        throw std::bad_cast();
    }
    return *ptr;
}

template <typename T, typename... Ts>
const T& get(const Variant<Ts...>& v)
{
    auto* ptr = v.template get_if<T>();
    if (ptr == nullptr) {
        throw std::bad_cast();
    }
    return *ptr;
}
}  // namespace core

namespace com
{
class InstanceIdentifier
{
public:
    InstanceIdentifier() = default;
    explicit InstanceIdentifier(const String& id)
        : m_id(id)
    {
    }

    String ToString() const { return m_id; }
    UInt32 getInstanceId() const { return 1U; }

private:
    String m_id{"1"};
};

enum class MethodCallProcessingMode : UInt8
{
    kEvent = 0U,
};
}  // namespace com
}  // namespace ara

}  // namespace bsw
}  // namespace bosch

#define Log_Info(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Error(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Warn(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Debug(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Trace(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define STUB do {} while (false)

#endif
