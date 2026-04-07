#ifndef VSMREQUESTER_HPP
#define VSMREQUESTER_HPP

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
#include <vector>

#define Log_Debug(logger) if (false) std::cerr
#define Log_Info(logger)  if (false) std::cerr
#define Log_Error(logger) if (false) std::cerr
#define Log_Warn(logger)  if (false) std::cerr
#define Log_Trace(logger) if (false) std::cerr
#define InfoL              if (false) std::cerr
#define STUB ((void)0)

extern bool g_stub_proxy_ready;
extern bool g_stub_find_service_has_value;
extern bool g_stub_find_service_empty;
extern bool g_stub_instance_match;
extern bool g_stub_safety_state_ready;

// ── ara at global scope ─────────────────────────────────────────────────
namespace ara {
namespace com {

class InstanceIdentifier {
public:
    explicit InstanceIdentifier(const char*) {}
    std::string ToString() const { return "6230"; }
    bool operator==(const InstanceIdentifier&) const { return g_stub_instance_match; }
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

}  // namespace com

namespace core {

enum class future_status { ready, timeout };

using String = std::string;
template <typename K, typename V> using Map = std::map<K, V>;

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
    Result<T, ErrorCode> result_{};
};

}  // namespace core

namespace ucm {
namespace pkgmgr {

enum class SafetyStatesType : uint8_t {
    Safe = 0, NotSafe = 1, NotSupported = 2
};

using SafetyConditionsVectorType = std::vector<std::string>;
using SafetyStatesVectorType = std::vector<SafetyStatesType>;

class InstanceHandle {
public:
    ara::com::InstanceIdentifier GetInstanceId() const { return ara::com::InstanceIdentifier("6230"); }
};

struct SafetyStateResult {
    ara::core::future_status wait_for(std::chrono::seconds) {
        return return_ready_ ? ara::core::future_status::ready : ara::core::future_status::timeout;
    }
    bool return_ready_{true};
};

namespace proxy {

class VehicleStateManagerProxyEvent {
public:
    using Handler = std::function<void()>;
    int SetReceiveHandler(Handler) { return 0; }
    int Subscribe(int) { return 0; }
    template <typename F>
    int GetNewSamples(F func, int) {
        if (sample_data_) {
            ::ara::com::internal::SamplePtr<SafetyConditionsVectorType const> sp;
            sp.ptr_ = sample_data_;
            func(sp);
        }
        return 0;
    }
    const SafetyConditionsVectorType* sample_data_{nullptr};
};

class VehicleStateManagerProxy {
public:
    explicit VehicleStateManagerProxy(const InstanceHandle&) {}
    VehicleStateManagerProxyEvent SafetyConditions;

    static ara::core::Result<std::vector<InstanceHandle>, ara::core::ErrorCode> FindService(const ara::com::InstanceIdentifier&) {
        ara::core::Result<std::vector<InstanceHandle>, ara::core::ErrorCode> r;
        r.has_value_ = g_stub_find_service_has_value;
        if (g_stub_find_service_has_value && !g_stub_find_service_empty) {
            r.value_ = {InstanceHandle{}};
        }
        return r;
    }

    SafetyStateResult SafetyState(const SafetyStatesVectorType&) {
        SafetyStateResult sr;
        sr.return_ready_ = g_stub_safety_state_ready;
        return sr;
    }
};

}  // namespace proxy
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
using String = std::string;
template <typename T> using Vector = std::vector<T>;
using Thread = std::thread;
using Percent = UInt8;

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
};

enum class MsgId : UInt16 { kError = 0 };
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
    virtual void init() {}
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
}  // namespace swupdate

// ── otaclient types ─────────────────────────────────────────────────────
namespace otaclient {

using swupdate::app::EventService;
using swupdate::app::RequesterBase;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

using SafetyStatesType = ::ara::ucm::pkgmgr::SafetyStatesType;
using SafetyConditionsVectorType = ::ara::ucm::pkgmgr::SafetyConditionsVectorType;
using SafetyStatesVectorType = ::ara::ucm::pkgmgr::SafetyStatesVectorType;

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

namespace ota_const {
inline constexpr const char* VSM_PROXY_NAME = "VSMProxy";
}

ara::core::String ToString(const SafetyConditionsVectorType& conditions);
ara::core::String ToString(const SafetyStatesVectorType& states);

class VsmRequester : public EventService, public RequesterBase<::ara::ucm::pkgmgr::proxy::VehicleStateManagerProxy> {
public:
    using Ptr = std::unique_ptr<VsmRequester>;

    VsmRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);
    ~VsmRequester() override = default;

    void start() override;
    void stop() override;

    VsmRequester(const VsmRequester&) = delete;
    VsmRequester(VsmRequester&&) noexcept = delete;
    VsmRequester& operator=(const VsmRequester&) = delete;
    VsmRequester& operator=(VsmRequester&&) = delete;

protected:
    void init() override;

private:
    void safetyConditionsSubscription();
    void sendSafetyState() const;

    inline const Char* logComponentName() const { return "VsmRequester"; }

private:
    mutable std::mutex mutex{};
    SafetyConditionsVectorType m_safetyConditions{{""}}; 
    SafetyStatesVectorType m_safetyState;
    bool m_vehicleCheck{false};
    ComponentParameterRef& m_paraRef;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

using SafetyStatesType = ::ara::ucm::pkgmgr::SafetyStatesType;
using SafetyConditionsVectorType = ::ara::ucm::pkgmgr::SafetyConditionsVectorType;
using SafetyStatesVectorType = ::ara::ucm::pkgmgr::SafetyStatesVectorType;

#endif  // VSMREQUESTER_HPP
