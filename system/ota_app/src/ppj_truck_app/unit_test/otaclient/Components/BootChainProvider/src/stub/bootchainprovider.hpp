#ifndef BOOTCHAINPROVIDER_HPP
#define BOOTCHAINPROVIDER_HPP

#include <chrono>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <thread>
#include <utility>
#include <vector>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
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

inline LogSink WriteLevel(const Logger::Ptr&)
{
    return {};
}

}  // namespace log

namespace com
{
using SeqId = std::uint32_t;

enum class EventId : std::uint32_t {
    EventFunctionManager = 1,
    EventDaProvider = 2,
    EventDiagProvider = 3,
    EventBootChainProvider = 4
};

class Message
{
public:
    virtual ~Message() = default;

    SeqId getSeqId() const
    {
        return seqId;
    }

    std::uint32_t getMsgId() const
    {
        return msgId;
    }

    std::uint32_t getSrcId() const
    {
        return srcId;
    }

protected:
    SeqId seqId{0};
    std::uint32_t msgId{0};
    std::uint32_t srcId{0};
};

class Event
{
public:
    using Ptr = std::shared_ptr<Event>;

    struct SentEvent {
        SeqId seqId;
        EventId eventId;
        std::unique_ptr<Message> message;
    };

    void sendEvent(EventId eventId, std::unique_ptr<Message> msg)
    {
        record(nextSeqId_++, eventId, std::move(msg));
    }

    void sendEvent(SeqId seq, EventId eventId, std::unique_ptr<Message> msg)
    {
        if (seq == 0) {
            seq = nextSeqId_++;
        }
        record(seq, eventId, std::move(msg));
    }

    std::vector<SentEvent> sentEvents;

private:
    void record(SeqId seq, EventId eventId, std::unique_ptr<Message> msg)
    {
        sentEvents.push_back(SentEvent{seq, eventId, std::move(msg)});
    }

    SeqId nextSeqId_{1};
};

}  // namespace com

namespace per
{
class Persistence
{
public:
    using Ptr = std::shared_ptr<Persistence>;
};
}  // namespace per

namespace app
{
class EventService
{
public:
    EventService(com::Event::Ptr event, const char*)
        : m_event(*event)
    {
    }

    virtual ~EventService() = default;

    virtual void start() {}
    virtual void stop() {}

protected:
    using Callback = std::function<void(com::Message&)>;

    template <typename IdType>
    void registerEventCallback(IdType id, Callback callback)
    {
        callbacks[static_cast<std::uint32_t>(id)] = std::move(callback);
    }

    com::Event& m_event;
    std::map<std::uint32_t, Callback> callbacks;
};

}  // namespace app
}  // namespace swupdate

namespace otaclient
{
using Bool = bool;
using Char = char;
using Int32 = std::int32_t;
using UInt8 = std::uint8_t;
using UInt32 = std::uint32_t;
using String = std::string;

struct DummyPersistence
{
    using Ptr = std::shared_ptr<DummyPersistence>;
};

struct DummyDataMgr
{
    using Ptr = std::shared_ptr<DummyDataMgr>;
};

struct ComponentParameterRef
{
    ComponentParameterRef(swupdate::log::Logger::Ptr& logger,
                          DummyPersistence::Ptr& persistenceRef,
                          DummyDataMgr::Ptr& dataMgrRef)
        : log{logger}
        , persistence{persistenceRef}
        , dataMgr{dataMgrRef}
    {
    }

    swupdate::log::Logger::Ptr& log;
    DummyPersistence::Ptr& persistence;
    DummyDataMgr::Ptr& dataMgr;
};

constexpr UInt8 BootChain_A = 0;
constexpr UInt8 BootChain_B = 1;
constexpr UInt8 BootChain_INVALID_ID = 64;

enum class MsgId : std::uint32_t {
    kFuncGetActiveBootChain = 1,
    kDaGetActiveBootChain = 2,
    kDiagGetActiveBootChain = 3,
    kFuncChangeBootChain = 4,
    kDiagChangeBootChain = 5,
    kFuncRestoreBootChain = 6
};

class BootChainProvider : public swupdate::app::EventService, public std::enable_shared_from_this<BootChainProvider>
{
public:
    BootChainProvider(ComponentParameterRef& paraRef, swupdate::com::Event::Ptr eventPtr);
    ~BootChainProvider() override = default;

    BootChainProvider(const BootChainProvider&) = delete;
    BootChainProvider(BootChainProvider&&) noexcept = delete;
    BootChainProvider& operator=(const BootChainProvider&) = delete;
    BootChainProvider& operator=(BootChainProvider&&) = delete;

    void start() override;
    void stop() override;

private:
    void funcGetActiveBootChain(swupdate::com::Message& msg) const;
    void daGetActiveBootChain(swupdate::com::Message& msg) const;
    void diagGetActiveBootChain(swupdate::com::Message& msg) const;
    void changeBootChain(swupdate::com::Message& msg) const;
    void restoreBootChain(swupdate::com::Message& msg) const;
    void diagChangeBootChain(swupdate::com::Message& msg) const;

    String getActiveBootChain() const;
    Bool tryGetActiveBootChain(UInt8& bootChain) const;
    Bool trySetBootChain(UInt8 bootChain) const;
    Bool toggleBootChain(UInt8& targetBootChain) const;

    ComponentParameterRef& m_paraRef;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#define Log_Debug(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Error(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Info(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define STUB ((void)0)

#endif
