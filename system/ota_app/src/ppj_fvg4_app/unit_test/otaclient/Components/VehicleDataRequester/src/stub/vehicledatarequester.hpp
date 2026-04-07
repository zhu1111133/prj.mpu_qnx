#ifndef VEHICLEDATAREQUESTER_HPP
#define VEHICLEDATAREQUESTER_HPP

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <future>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <unistd.h>
#include <variant>
#include <vector>

#define Log_Debug(logger) if (false) std::cerr
#define Log_Info(logger)  if (false) std::cerr
#define Log_Error(logger) if (false) std::cerr
#define Log_Warn(logger)  if (false) std::cerr
#define Log_Trace(logger) if (false) std::cerr
#define STUB ((void)0)

// ── IPC HAL stubs ───────────────────────────────────────────────────────
#define IPCF_HAL_E_TIMEOUT 110

struct ipcfhal_chan_t { int dummy; };

extern int g_stub_ipcfhal_getchan_ret;
extern int g_stub_ipcfhal_init_ret;
extern int g_stub_ipcfhal_config_ret;
extern int g_stub_ipcfhal_send_ret;
extern int g_stub_ipcfhal_recv_ret;
extern std::vector<uint8_t> g_stub_recv_data;

inline int hb_ipcfhal_getchan_byjson(const char*, ipcfhal_chan_t*, const char*) {
    return g_stub_ipcfhal_getchan_ret;
}
inline int hb_ipcfhal_init(ipcfhal_chan_t*) {
    return g_stub_ipcfhal_init_ret;
}
inline int hb_ipcfhal_config(ipcfhal_chan_t*) {
    return g_stub_ipcfhal_config_ret;
}
inline void hb_ipcfhal_deinit(ipcfhal_chan_t*) {}
inline int hb_ipcfhal_send(const uint8_t*, int len, ipcfhal_chan_t*) {
    if (g_stub_ipcfhal_send_ret < 0) return g_stub_ipcfhal_send_ret;
    return len;
}
inline int hb_ipcfhal_recv(uint8_t* buf, uint32_t bufsize, int, ipcfhal_chan_t*) {
    if (g_stub_ipcfhal_recv_ret < 0) return g_stub_ipcfhal_recv_ret;
    size_t copy_len = std::min(static_cast<size_t>(g_stub_recv_data.size()), static_cast<size_t>(bufsize));
    if (copy_len > 0) std::memcpy(buf, g_stub_recv_data.data(), copy_len);
    return static_cast<int>(copy_len);
}

// ── Basic types ─────────────────────────────────────────────────────────
namespace bosch {
namespace bsw {

using Bool    = bool;
using Char    = char;
using UInt8   = std::uint8_t;
using UInt16  = std::uint16_t;
using UInt32  = std::uint32_t;
using UInt64  = std::uint64_t;
using Int8    = std::int8_t;
using Int16   = std::int16_t;
using Int32   = std::int32_t;
using Int64   = std::int64_t;
using FLoat   = float;
using Double  = double;
using String  = std::string;
template <typename T> using Vector = std::vector<T>;
template <typename K, typename V> using Map = std::map<K, V>;
using Thread  = std::thread;
using Percent = UInt8;

template <typename... Ts>
using Variant = std::variant<Ts...>;

template <typename T>
using Promise = std::promise<T>;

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
};
}  // namespace per

namespace com {

using SeqId = UInt32;
static constexpr SeqId kNewSeqId = 0;

enum class EventId : UInt32 {
    EventFunctionManager = 1,
    EventDiagProvider = 2,
};

enum class MsgId : UInt16 {
    kError = 0,
    kFuncGetVehicleStatus = 0x0040,
    kFuncStartQueryVehicleStatus = 0x0041,
    kFuncStopQueryVehicleStatus = 0x0042,
};

enum class MsgType : UInt8 { kPrcReq = 0, kPrcRes = 1, kPrcInd = 2 };

enum class ErrorCode : UInt16 { Ok = 0 };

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
    template <typename F>
    void registerEventCallback(com::MsgId, F) {}
    com::Event& getEvent() { return m_event; }
protected:
    com::Event& m_event;
    com::Event::Ptr m_eventPtr;
    bool m_endflag{false};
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

struct VehicleDataItem {
    String key;
    String value;
};
using VectorVehicleData = Vector<VehicleDataItem>;

class DataMgr {
public:
    using Ptr = std::shared_ptr<DataMgr>;
    void updateVehicleStatus(const String&, const String&) {}
};

struct ComponentParameterRef {
    ComponentParameterRef(Logger::Ptr& log, Persistence::Ptr& per, DataMgr::Ptr& dm)
        : log{log}, persistence{per}, dataMgr{dm} {}
    Logger::Ptr& log;
    Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};

namespace ota_const {
inline constexpr const char* VEHICLE_DATA_PROXY_NAME = "VehicleDataProxy";
}

// ── Message types ───────────────────────────────────────────────────────

class FuncGetVehicleStatusReq : public Message {
public:
    FuncGetVehicleStatusReq() : Message{MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetVehicleStatus)} {}
};

class FuncGetVehicleStatusRes : public Message {
public:
    explicit FuncGetVehicleStatusRes(const VectorVehicleData&) : Message{MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVehicleStatus)} {}
};

// enums defined in the header
enum class IPCRequesID : UInt8 {
    NotRequest = 0x00,
    VehicleSpeed = 0x01,
    PowerMode = 0x02,
    McuSoftwareVersion = 0x03,
};

using ActualGearEnum = enum class ActualGearEnumType : UInt8 {
    UNDEFINED = 0x00, ///< Undefined position
    GearP = 0x01,     ///< Park
    GearN = 0x02,     ///< Neutral
    GearR = 0x03,     ///< Reverse
    GearD = 0x04,     ///< Drive
    GearE = 0x06,     ///< Eco
    GearS = 0x07      ///< Sport
};

const FLoat g_vehicleSpeed_factor_f32 = 0.01f;
const UInt32 g_signal_ErrorValue_u32 = 0xFFFFFFFE;
const UInt8 g_signal_ErrorValue_u8 = 0xFE;

// ── VehicleDataRequester class ──────────────────────────────────────────
class VehicleDataRequester : public EventService, public std::enable_shared_from_this<VehicleDataRequester> {
public:
    using Ptr = std::unique_ptr<VehicleDataRequester>;
    using DoPromiseType = Variant<Promise<VectorVehicleData>>;

    VehicleDataRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);
    ~VehicleDataRequester() override = default;

    void start() override;
    void stop() override;

    VehicleDataRequester(const VehicleDataRequester&) = delete;
    VehicleDataRequester(VehicleDataRequester&&) noexcept = delete;
    VehicleDataRequester& operator=(const VehicleDataRequester&) = delete;
    VehicleDataRequester& operator=(VehicleDataRequester&&) = delete;

private:
    void init();

    void queryMcuVehicleData();
    UInt32 reqVehicleSpeed();
    UInt8 reqPowerMode();
    void reqMcuSoftwareVersion();
    void processVehicleData(const Vector<UInt8>& data);

    Bool initialize_ipc();
    void cleanup_ipc();
    Int32 ipc_request_response(const Vector<UInt8>& request_msg, Vector<UInt8>& response_msg);
    void write_int32(UInt8* s, int num);
    Int32 ipcfhal_send(ipcfhal_chan_t* channel, const UInt8* data, int len);

    inline const Char* logComponentName() const { return "VehicleReq"; }
    void funcGetVehicleStatusReq(Message& msg);
    void stopQueryReq(const Message& msg);
    void startQueryReq(const Message& msg);
    void startQueryThread();
    void stopQueryThread();

private:
    using Lock = std::lock_guard<std::mutex>;
    ComponentParameterRef& m_paraRef;
    std::atomic<UInt16> m_reqID{0};
    Bool m_stopQuery{false};
    std::atomic<Bool> m_reqByOutside{false};
    std::atomic<UInt16> m_outsideReqID{0};
    std::thread m_queryThread{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // VEHICLEDATAREQUESTER_HPP
