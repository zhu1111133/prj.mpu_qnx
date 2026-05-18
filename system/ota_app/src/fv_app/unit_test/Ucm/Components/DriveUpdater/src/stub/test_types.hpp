#ifndef DRIVEUPDATER_TEST_TYPES_HPP
#define DRIVEUPDATER_TEST_TYPES_HPP

#include <cerrno>
#include <cstdio>
#include <cstdint>
#include <fstream>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <sys/stat.h>
#include <sys/types.h>
#include <thread>
#include <tuple>
#include <type_traits>
#include <unistd.h>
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
using String = std::string;

namespace swupdate
{
namespace com
{
using SeqId = UInt32;
constexpr SeqId kNewSeqId = 0U;

enum class EventId : UInt32
{
    EventFunctionManager = 1U,
    EventUcmProvider = 2U,
    EventVmStateRequester = 3U,
};

enum class ErrorCode : UInt32
{
    Ok = 0U,
    DeployFailed,
    SetNextBootChainFailed,
    SetDefaultBootChainFailed,
    ExchangeBootChainFailed,
    CloneFailed,
};

enum class UpgradeResultType : UInt32
{
    kIdle = 0U,
    kSuccess,
    kFailed,
};

class Message
{
public:
    explicit Message(SeqId seqId = kNewSeqId, UInt32 msgId = 0U)
        : m_seqId{seqId}
        , m_msgId{msgId}
    {
    }

    virtual ~Message() = default;

    SeqId getSeqId() const
    {
        return m_seqId;
    }

    UInt32 getMsgId() const
    {
        return m_msgId;
    }

private:
    SeqId m_seqId;
    UInt32 m_msgId;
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

    void sendEvent(SeqId seqId, EventId eventId, std::unique_ptr<Message> message)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        sentEvents.push_back(SentEvent{seqId, eventId, std::move(message)});
    }

    void sendEvent(EventId eventId, std::unique_ptr<Message> message)
    {
        sendEvent(kNewSeqId, eventId, std::move(message));
    }

    std::vector<SentEvent> sentEvents;
    std::mutex m_mutex;
};

}  // namespace com

namespace log
{
class Logger
{
public:
    using Ptr = std::shared_ptr<Logger>;

    void pushMessage(const std::string& message)
    {
        messages.push_back(message);
    }

    std::vector<std::string> messages;
};

class LogSink
{
public:
    explicit LogSink(const Logger::Ptr& loggerPtr)
        : logger{loggerPtr}
    {
    }

    LogSink(LogSink&& other) noexcept
        : logger{std::move(other.logger)}
        , stream{std::move(other.stream)}
    {
    }

    LogSink& operator=(LogSink&& other) noexcept
    {
        if (this != &other) {
            logger = std::move(other.logger);
            stream.str(other.stream.str());
            stream.clear();
        }
        return *this;
    }

    LogSink(const LogSink&) = delete;
    LogSink& operator=(const LogSink&) = delete;

    ~LogSink()
    {
        if (logger != nullptr) {
            logger->pushMessage(stream.str());
        }
    }

    template <typename T>
    LogSink& operator<<(const T& value)
    {
        stream << value;
        return *this;
    }

private:
    Logger::Ptr logger;
    std::ostringstream stream;
};

inline LogSink WriteLevel(const Logger::Ptr& logger)
{
    return LogSink(logger);
}

}  // namespace log

namespace per
{
class Persistence
{
public:
    using Ptr = std::shared_ptr<Persistence>;

    UInt16 deployChain{0U};
    UInt16 enableClone{0U};
    UInt16 enableRollback{0U};
    UInt16 deployFailedForTestFlag{0U};
    UInt16 setNextBootChainFailedForTestFlag{0U};
    UInt16 activateFailedForTestFlag{0U};
    UInt16 setDefaultBootChainFailedForTestFlag{0U};
    UInt16 cloneFailedForTestFlag{0U};
    UInt16 revertFailedForTestFlag{0U};
    UInt16 rollbackFailedForTestFlag{0U};
};

}  // namespace per

namespace utl
{

class Thread
{
public:
    template<typename F, typename... Args>
    explicit Thread(F&& f, Args&&... args)
        : m_thread(std::forward<F>(f), std::forward<Args>(args)...) {}

    Thread(Thread&& other) noexcept : m_thread(std::move(other.m_thread)) {}
    Thread& operator=(Thread&& other) noexcept { m_thread = std::move(other.m_thread); return *this; }
    ~Thread() = default;

    Thread(const Thread&) = delete;
    Thread& operator=(const Thread&) = delete;

    void detach()
    {
        if (m_thread.joinable()) {
            m_thread.join();
        }
    }
    void join()   { m_thread.join(); }
    bool joinable() const { return m_thread.joinable(); }

    static void join_all_detached()
    {
        for (auto& t : stored()) {
            if (t.joinable()) { t.join(); }
        }
        stored().clear();
    }

private:
    std::thread m_thread;
    static std::vector<std::thread>& stored()
    {
        static std::vector<std::thread> threads;
        return threads;
    }
};

struct ThreadHelper
{
    static void setThreadName(const char*)
    {
    }
};

inline bool fileExists(const std::string& path)
{
    struct stat pathStat;
    return stat(path.c_str(), &pathStat) == 0;
}

inline bool& createPathForceFailure()
{
    static bool value = false;
    return value;
}

inline bool createPath(const char* path)
{
    if (createPathForceFailure()) {
        return false;
    }
    if (path == nullptr || *path == '\0') {
        return true;
    }

    std::string fullPath{path};
    const std::string::size_type lastSlash = fullPath.find_last_of('/');
    if (lastSlash == std::string::npos) {
        return true;
    }

    std::string directory = fullPath.substr(0, lastSlash);
    if (directory.empty()) {
        return true;
    }

    std::string current;
    if (directory[0] == '/') {
        current = "/";
    }

    std::stringstream stream(directory);
    std::string token;
    while (std::getline(stream, token, '/')) {
        if (token.empty()) {
            continue;
        }
        if (!current.empty() && current.back() != '/') {
            current += '/';
        }
        current += token;

        if (mkdir(current.c_str(), 0777) != 0 && errno != EEXIST) {
            return false;
        }
    }

    return true;
}

inline bool deleteFile(const std::string& path)
{
    return std::remove(path.c_str()) == 0 || !fileExists(path);
}

}  // namespace utl
}  // namespace swupdate

namespace ara
{
namespace core
{
template <typename... Types>
class Variant
{
public:
    Variant() = default;

    template <typename T,
              typename = typename std::enable_if<!std::is_same<typename std::decay<T>::type, Variant>::value>::type>
    Variant(T&&)
    {
    }
};
}  // namespace core
}  // namespace ara

namespace ucm
{
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using Thread = swupdate::utl::Thread;

template <typename T>
class Promise
{
};

template <typename Key, typename Value>
using Map = std::map<Key, Value>;

enum MsgId : UInt32
{
    kFuncStartUpdating = 1U,
    kFuncStartActivating,
    kFuncStartFinishing,
    kFuncCancelAsRevert,
    kFuncCancelAsRollback,
};

using ArtifactType = UInt32;

struct Artifact
{
    ArtifactType artifactType{0U};
};

class DataMgr
{
public:
    using Ptr = std::shared_ptr<DataMgr>;

    enum class Step : UInt32
    {
        kUcmInstall = 1U,
    };

    void setProgress(Step, UInt8 value)
    {
        progress = value;
    }

    UInt8 getProgress() const
    {
        return progress;
    }

    void setUpgradeResult(swupdate::com::UpgradeResultType value)
    {
        upgradeResult = value;
    }

    swupdate::com::UpgradeResultType getUpgradeResult() const
    {
        return upgradeResult;
    }

    void setErrorCode(swupdate::com::ErrorCode value)
    {
        errorCode = value;
    }

    swupdate::com::ErrorCode getErrorCode() const
    {
        return errorCode;
    }

private:
    UInt8 progress{0U};
    swupdate::com::UpgradeResultType upgradeResult{swupdate::com::UpgradeResultType::kIdle};
    swupdate::com::ErrorCode errorCode{swupdate::com::ErrorCode::Ok};
};

using DummyDataMgr = DataMgr;
using DummyPersistence = swupdate::per::Persistence;

struct ComponentParameterRef
{
    ComponentParameterRef(Logger::Ptr& logger,
                          DummyPersistence::Ptr& persistenceRef,
                          DummyDataMgr::Ptr& dataMgrRef)
        : log{logger}
        , persistence{persistenceRef}
        , dataMgr{dataMgrRef}
    {
    }

    Logger::Ptr& log;
    DummyPersistence::Ptr& persistence;
    DummyDataMgr::Ptr& dataMgr;
};

class OtaPersistence
{
public:
    enum class UCM_State : UInt32
    {
        kActivateSucceed = 1U,
        kOther = 2U,
    };

    static UInt16 getDeployChain(const DummyPersistence::Ptr& persistence, UInt16 defaultValue)
    {
        return persistence ? persistence->deployChain : defaultValue;
    }

    static void setDeployChain(const DummyPersistence::Ptr& persistence, UInt16 value)
    {
        if (persistence) {
            persistence->deployChain = value;
        }
    }

    static UInt16 getEnableClone(const DummyPersistence::Ptr& persistence, UInt16 defaultValue)
    {
        return persistence ? persistence->enableClone : defaultValue;
    }

    static UInt16 getEnableRollback(const DummyPersistence::Ptr& persistence, UInt16 defaultValue)
    {
        return persistence ? persistence->enableRollback : defaultValue;
    }

    static UInt16 getDeployFailedForTestFlag(const DummyPersistence::Ptr& persistence, UInt16 defaultValue)
    {
        return persistence ? persistence->deployFailedForTestFlag : defaultValue;
    }

    static UInt16 getSetNextBootChainFailedForTestFlag(const DummyPersistence::Ptr& persistence, UInt16 defaultValue)
    {
        return persistence ? persistence->setNextBootChainFailedForTestFlag : defaultValue;
    }

    static UInt16 getActivateFailedForTestFlag(const DummyPersistence::Ptr& persistence, UInt16 defaultValue)
    {
        return persistence ? persistence->activateFailedForTestFlag : defaultValue;
    }

    static UInt16 getSetDefaultBootChainFailedForTestFlag(const DummyPersistence::Ptr& persistence, UInt16 defaultValue)
    {
        return persistence ? persistence->setDefaultBootChainFailedForTestFlag : defaultValue;
    }

    static UInt16 getCloneFailedForTestFlag(const DummyPersistence::Ptr& persistence, UInt16 defaultValue)
    {
        return persistence ? persistence->cloneFailedForTestFlag : defaultValue;
    }

    static UInt16 getRevertFailedForTestFlag(const DummyPersistence::Ptr& persistence, UInt16 defaultValue)
    {
        return persistence ? persistence->revertFailedForTestFlag : defaultValue;
    }

    static UInt16 getRollbackFailedForTestFlag(const DummyPersistence::Ptr& persistence, UInt16 defaultValue)
    {
        return persistence ? persistence->rollbackFailedForTestFlag : defaultValue;
    }
};

class FuncStartUpdatingReq : public Message
{
public:
    FuncStartUpdatingReq(SeqId seqId, ArtifactType artifactType, String zipPath)
        : Message(seqId, static_cast<UInt32>(MsgId::kFuncStartUpdating))
        , artifact{artifactType}
        , paraZipPath{std::move(zipPath)}
    {
    }

    const Artifact& getArtifact() const
    {
        return artifact;
    }

    const String& getParaZipPath() const
    {
        return paraZipPath;
    }

private:
    Artifact artifact;
    String paraZipPath;
};

class FuncStartUpdatingRes : public Message
{
public:
    FuncStartUpdatingRes(SeqId seqId, ArtifactType artifactType, Bool result)
        : Message(seqId)
        , artifact{artifactType}
        , success{result}
    {
    }

    void setErrCode(swupdate::com::ErrorCode value)
    {
        errCode = value;
    }

    Artifact artifact;
    Bool success;
    swupdate::com::ErrorCode errCode{swupdate::com::ErrorCode::Ok};
};

class FuncStartActivatingReq : public Message
{
public:
    FuncStartActivatingReq(SeqId seqId, ArtifactType artifactType)
        : Message(seqId, static_cast<UInt32>(MsgId::kFuncStartActivating))
        , artifact{artifactType}
    {
    }

    const Artifact& getArtifact() const
    {
        return artifact;
    }

private:
    Artifact artifact;
};

class FuncStartActivatingRes : public Message
{
public:
    FuncStartActivatingRes(ArtifactType artifactType, Bool result)
        : artifact{artifactType}
        , success{result}
    {
    }

    void setErrCode(swupdate::com::ErrorCode value)
    {
        errCode = value;
    }

    Artifact artifact;
    Bool success;
    swupdate::com::ErrorCode errCode{swupdate::com::ErrorCode::Ok};
};

class FuncStartFinishingReq : public Message
{
public:
    FuncStartFinishingReq(SeqId seqId, ArtifactType artifactType)
        : Message(seqId, static_cast<UInt32>(MsgId::kFuncStartFinishing))
        , artifact{artifactType}
    {
    }

    const Artifact& getArtifact() const
    {
        return artifact;
    }

private:
    Artifact artifact;
};

class FuncStartFinishingRes : public Message
{
public:
    FuncStartFinishingRes(ArtifactType artifactType, Bool result)
        : artifact{artifactType}
        , success{result}
    {
    }

    void setErrCode(swupdate::com::ErrorCode value)
    {
        errCode = value;
    }

    Artifact artifact;
    Bool success;
    swupdate::com::ErrorCode errCode{swupdate::com::ErrorCode::Ok};
};

class FuncCancelAsRevertReq : public Message
{
public:
    FuncCancelAsRevertReq(SeqId seqId, ArtifactType artifactType)
        : Message(seqId, static_cast<UInt32>(MsgId::kFuncCancelAsRevert))
        , artifact{artifactType}
    {
    }

    const Artifact& getArtifact() const
    {
        return artifact;
    }

private:
    Artifact artifact;
};

class FuncCancelAsRevertRes : public Message
{
public:
    enum class RevertResultType : UInt32
    {
        kSucceed = 0U,
        kSetNextBootChainError,
        kCloneError,
    };

    FuncCancelAsRevertRes(ArtifactType artifactType, RevertResultType result)
        : artifact{artifactType}
        , revertResult{result}
    {
    }

    Artifact artifact;
    RevertResultType revertResult;
};

class FuncCancelAsRollbackReq : public Message
{
public:
    FuncCancelAsRollbackReq(SeqId seqId, ArtifactType artifactType, OtaPersistence::UCM_State state)
        : Message(seqId, static_cast<UInt32>(MsgId::kFuncCancelAsRollback))
        , artifact{artifactType}
        , lastUcmState{state}
    {
    }

    const Artifact& getArtifact() const
    {
        return artifact;
    }

    OtaPersistence::UCM_State getLastUcmState() const
    {
        return lastUcmState;
    }

private:
    Artifact artifact;
    OtaPersistence::UCM_State lastUcmState;
};

class FuncCancelAsRollbackRes : public Message
{
public:
    enum class RollbackResultType : UInt32
    {
        kSucceed = 0U,
        kSetNextBootChainError,
        kRollbackNorFlashError,
    };

    FuncCancelAsRollbackRes(ArtifactType artifactType, RollbackResultType result)
        : artifact{artifactType}
        , rollbackResult{result}
    {
    }

    Artifact artifact;
    RollbackResultType rollbackResult;
};

class UcmUpgradeResultNotify : public Message
{
public:
    UcmUpgradeResultNotify(swupdate::com::UpgradeResultType result,
                           swupdate::com::ErrorCode errorCode,
                           UInt8 progress)
        : upgradeResult{result}
        , errorCode{errorCode}
        , progress{progress}
    {
    }

    swupdate::com::UpgradeResultType upgradeResult;
    swupdate::com::ErrorCode errorCode;
    UInt8 progress;
};

namespace ota_paths
{
static const String CLONE_ZIP{"/tmp/clone.zip"};
static const String INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE{"/tmp/driveupdater_inactive_bootchain_unavailable.flag"};
}  // namespace ota_paths

}  // namespace ucm

namespace swupdate
{
namespace app
{
class EventService
{
public:
    using Callback = std::function<void(com::Message&)>;

    EventService(com::Event::Ptr eventPtr, const String&)
        : m_event{eventPtr ? *eventPtr : m_eventStorage}
    {
    }

    virtual ~EventService() = default;

    virtual void start()
    {
        started = true;
    }

    virtual void stop()
    {
        started = false;
    }

    void registerEventCallback(ucm::MsgId msgId, Callback callback)
    {
        callbacks[msgId] = std::move(callback);
    }

    com::Event& getEvent()
    {
        return m_event;
    }

    bool started{false};
    std::map<ucm::MsgId, Callback> callbacks;

protected:
    com::Event m_eventStorage{};
    com::Event& m_event;
};

}  // namespace app
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#define Log_Info(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Error(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Warn(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Debug(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Trace(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define STUB do {} while (false)

#endif
