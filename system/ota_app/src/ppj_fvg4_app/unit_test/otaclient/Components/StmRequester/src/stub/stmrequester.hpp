#ifndef STMREQUESTER_HPP
#define STMREQUESTER_HPP

#include <cstdint>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#define Log_Debug(logger) if (false) std::cerr
#define Log_Info(logger)  if (false) std::cerr
#define Log_Error(logger) if (false) std::cerr
#define Log_Warn(logger)  if (false) std::cerr
#define STUB ((void)0)

namespace bosch {
namespace bsw {

using Bool = bool;
using Char = char;
using UInt8 = std::uint8_t;
using UInt16 = std::uint16_t;
using UInt32 = std::uint32_t;
using UInt64 = std::uint64_t;
using Int32 = std::int32_t;
using String = std::string;
template <typename T>
using Vector = std::vector<T>;
using Thread = std::thread;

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
    EventStmRequester = 3
};

enum class MsgId : UInt16 {
    kError = 0,
    kFuncChangeSystemMode = 0x0014,
    kFuncSystemReboot = 0x0028,
    kStmEnterUpdateMode = 0x0050,
    kStmExitUpdateMode = 0x0051,
    kDiagVerifyCheck = 0x0062,
};

enum class MsgType : UInt8 {
    kPrcReq = 0,
    kPrcRes = 1,
    kPrcInd = 2
};

enum class ErrorCode : UInt16 {
    RequestToStmEnterFailed = 1,
    RequestToStmExitFailed = 2,
    RequestToStmRebootFailed = 3,
};

struct MessageInfo {
    MessageInfo(MsgType type, MsgId id) : msgType{type}, msgId{id} {}
    MsgType msgType;
    MsgId msgId;
};

class Message {
public:
    Message() = default;
    explicit Message(const MessageInfo& info, ErrorCode = ErrorCode{}) : m_info{info} {}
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

namespace utl {

struct ThreadHelper {
    static void setThreadName(const char*) {}
};

}  // namespace utl
}  // namespace swupdate

namespace otaclient {

using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::com::ErrorCode;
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

class OtaPersistence {
public:
    static void setSystemMode(const Persistence::Ptr&, UInt8) {}
    static UInt8 getSystemMode(const Persistence::Ptr&, UInt8 defaultValue) { return defaultValue; }
};

using StmSystemMode = enum class SystemMode : uint8_t {
    kIdle = 0x00U,
    kSyncing = 0x01U,
    kUpdate = 0x02U,
    kNormal = 0x03U,
    kError = 0x04U,
};

class StmEnterUpdateModeReq : public Message {
public:
    explicit StmEnterUpdateModeReq(StmSystemMode mode = StmSystemMode::kUpdate)
        : Message{MessageInfo(MsgType::kPrcReq, MsgId::kStmEnterUpdateMode)}
        , m_mode{mode} {}
    StmSystemMode getSystemMode() const { return m_mode; }
private:
    StmSystemMode m_mode;
};

class StmExitUpdateModeReq : public Message {
public:
    explicit StmExitUpdateModeReq(StmSystemMode mode = StmSystemMode::kNormal)
        : Message{MessageInfo(MsgType::kPrcReq, MsgId::kStmExitUpdateMode)}
        , m_mode{mode} {}
    StmSystemMode getSystemMode() const { return m_mode; }
private:
    StmSystemMode m_mode;
};

class FuncSystemModeChangeReq : public Message {
public:
    enum class SystemModeType { kSWUpdate, kNormal, kUnknown };
    SystemModeType getsysMode() const { return m_sysMode; }
    void setSysMode(SystemModeType mode) { m_sysMode = mode; }
private:
    SystemModeType m_sysMode{SystemModeType::kUnknown};
};

class FuncSystemModeChangeRes : public Message {};

class StmRequester : public EventService {
public:
    enum class ECUId : UInt8 {
        ECUMaster_SOC = 0,
        ECUMaster_MCU = 1,
        ECU_NUM = 2,
    };

    enum class ModeType : UInt8 {
        kUpdate = 0,
        kNormal = 1,
        kInvalid = 0xFF,
    };

    using Ptr = std::unique_ptr<StmRequester>;

    StmRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);
    ~StmRequester() override = default;

    void start() override;
    void stop() override;
    void init();

private:
    void querySystemUpdateMode();
    void funcSystemModeChangeReq(Message& msg);
    void funcSystemRebootReq(const Message& msg);
    void stmEnterUpdateModeReq(StmSystemMode mode = StmSystemMode::kUpdate);
    void stmExitUpdateModeReq(StmSystemMode mode = StmSystemMode::kNormal);
    bool isUpdateMode();
    bool isNormalMode();
    void stopQueryThread();
    inline const Char* logComponentName() const { return "StmRequester"; }

private:
    ComponentParameterRef& m_paraRef;
    std::mutex m_mutex{};
    Vector<ModeType> m_modeType{};
    std::thread m_queryThread{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // STMREQUESTER_HPP
