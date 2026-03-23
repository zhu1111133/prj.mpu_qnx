#ifndef SECREQUESTER_HPP
#define SECREQUESTER_HPP

#include <cstdint>
#include <chrono>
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
};

}  // namespace per

namespace com {

using SeqId = UInt32;

enum class EventId : UInt32 {
    EventFunctionManager = 1,
    EventDiagProvider = 2,
};

enum class MsgId : UInt16 {
    kError = 0,
    kDiagVerifyCheck = 0x0062,
};

enum class MsgType : UInt8 {
    kPrcReq = 0,
    kPrcRes = 1,
};

struct MessageInfo {
    MessageInfo(MsgType type, MsgId id) : msgType{type}, msgId{id} {}
    MsgType msgType;
    MsgId msgId;
};

class Message {
public:
    Message() = default;
    explicit Message(const MessageInfo& info) : m_info{info} {}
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
}  // namespace swupdate

namespace otaclient {

using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::MsgId;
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

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#include "security_otacontainer_signatureverify.hpp"
#include "security_otacontainer_decrypt.hpp"

namespace bosch {
namespace bsw {
namespace otaclient {

class SecRequester : public EventService {
public:
    using Ptr = std::unique_ptr<SecRequester>;

    SecRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);
    ~SecRequester() override = default;

    void start() override;
    void stop() override;
    void init();

    ComponentParameterRef& m_paraRef;

private:
    void SignatureVerification(const Message& msg);
    inline const Char* logComponentName() const { return "SecRequester"; }

private:
    std::mutex m_mutex{};
    std::thread m_queryThread{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // SECREQUESTER_HPP
