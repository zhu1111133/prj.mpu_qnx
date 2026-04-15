#ifndef STUB_TYPES_HPP
#define STUB_TYPES_HPP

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

extern bool g_stub_report_has_value;
extern int  g_stub_start_count;
extern int  g_stub_stop_count;

// ── ara types ────────────────────────────────────────────────────────────

namespace ara {
namespace core {

class ErrorCode {
public:
    int32_t Value() const { return 0; }
};

template <typename T = void>
class Result {
public:
    bool HasValue() const { return has_value_; }
    ErrorCode Error() const { return {}; }
    bool has_value_{true};
};

}  // namespace core

namespace exec {

enum class ExecutionState : uint8_t { kRunning = 1 };

class ExecutionClient {
public:
    ara::core::Result<void> ReportExecutionState(ExecutionState) {
        ara::core::Result<void> r;
        r.has_value_ = g_stub_report_has_value;
        return r;
    }
};

}  // namespace exec
}  // namespace ara

// ── Basic types ──────────────────────────────────────────────────────────

namespace bosch {
namespace bsw {

using Bool   = bool;
using Char   = char;
using UInt8  = std::uint8_t;
using UInt16 = std::uint16_t;
using UInt32 = std::uint32_t;
using UInt64 = std::uint64_t;
using Int16  = std::int16_t;
using Int32  = std::int32_t;
using String = std::string;
template <typename T> using Vector = std::vector<T>;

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
    EventStmRequester = 3,
    EventUcmmRequester = 4,
    EventVehicleDataRequester = 5,
    EventVdaRequester = 6,
    EventVsmRequester = 7,
    EventBootChainProvider = 8,
    EventSecRequester = 9,
    EventMcuCanFlash = 10,
};

class Event {
public:
    using Ptr = std::shared_ptr<Event>;
    Event() = default;
    explicit Event(EventId) {}
};

}  // namespace com

namespace utl {
class TimeHelper {
public:
    static TimeHelper& Instance() { static TimeHelper t; return t; }
    void stopTimeThread() {}
};
}  // namespace utl

}  // namespace swupdate

// ── otaclient types ──────────────────────────────────────────────────────
namespace otaclient {

using swupdate::log::Logger;
using swupdate::per::Persistence;
using swupdate::com::Event;
using swupdate::com::EventId;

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

class StubComponent {
public:
    virtual ~StubComponent() = default;
    virtual void start() { g_stub_start_count++; }
    virtual void stop() { g_stub_stop_count++; }
};

class FunctionManager : public StubComponent {
public:
    using Ptr = std::unique_ptr<FunctionManager>;
    FunctionManager(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class DiagProvider : public StubComponent {
public:
    using Ptr = std::shared_ptr<DiagProvider>;
    DiagProvider(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class StmRequester : public StubComponent {
public:
    using Ptr = std::unique_ptr<StmRequester>;
    StmRequester(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class UCMMRequester : public StubComponent {
public:
    using Ptr = std::unique_ptr<UCMMRequester>;
    UCMMRequester(ComponentParameterRef&, std::unique_ptr<Event>, int = 0) {}
};

class VehicleDataRequester : public StubComponent {
public:
    using Ptr = std::unique_ptr<VehicleDataRequester>;
    VehicleDataRequester(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class VdaRequester : public StubComponent {
public:
    using Ptr = std::unique_ptr<VdaRequester>;
    VdaRequester(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class VsmRequester : public StubComponent {
public:
    using Ptr = std::unique_ptr<VsmRequester>;
    VsmRequester(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class BootChainProvider : public StubComponent {
public:
    using Ptr = std::unique_ptr<BootChainProvider>;
    BootChainProvider(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class SecRequester : public StubComponent {
public:
    using Ptr = std::unique_ptr<SecRequester>;
    SecRequester(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class McuCanFlash : public StubComponent {
public:
    using Ptr = std::unique_ptr<McuCanFlash>;
    McuCanFlash(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // STUB_TYPES_HPP
