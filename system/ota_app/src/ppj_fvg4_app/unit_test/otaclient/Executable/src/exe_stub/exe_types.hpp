#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <tuple>

#define Log_Debug(logger) if (false) std::cerr
#define Log_Info(logger)  if (false) std::cerr
#define Log_Error(logger) if (false) std::cerr
#define Log_Warn(logger)  if (false) std::cerr

inline bool g_stub_initialize_has_value = true;
inline bool g_stub_runtime_throw_std = false;
inline bool g_stub_runtime_throw_nonstd = false;
inline bool g_stub_components_start_throw_std = false;
inline bool g_stub_components_start_throw_nonstd = false;

namespace ara {
namespace core {

class ErrorCode {
public:
    const char* Message() const { return "stub"; }
    std::int32_t SupportData() const { return 0; }
};

template <typename T = void>
class Result {
public:
    bool HasValue() const { return has_value_; }
    ErrorCode Error() const { return {}; }
    bool has_value_{true};
};

inline Result<void> Initialize()
{
    Result<void> result;
    result.has_value_ = g_stub_initialize_has_value;
    return result;
}

inline Result<void> Deinitialize()
{
    return {};
}

}  // namespace core

namespace exec {

enum class ExecutionState : std::uint8_t { kRunning = 1 };

class ExecutionClient {
public:
    ara::core::Result<void> ReportExecutionState(ExecutionState)
    {
        return {};
    }
};

}  // namespace exec

class Runtime {
public:
    static Runtime& GetInstance(const std::string&)
    {
        if (g_stub_runtime_throw_nonstd) {
            throw 1;
        }
        if (g_stub_runtime_throw_std) {
            throw std::runtime_error("runtime stub exception");
        }
        static Runtime instance;
        return instance;
    }
};

}  // namespace ara

namespace bosch {
namespace bsw {

using Char = char;
using Int16 = std::int16_t;
using Int32 = std::int32_t;
using String = std::string;
using UInt16 = std::uint16_t;
using UInt32 = std::uint32_t;

namespace swupdate {

namespace log {

enum class LogLevel : UInt16 {
    LTrace = 0,
    LDebug = 1,
    LInfo = 2,
};

class AsyncLogWriter {
public:
    using Ptr = std::shared_ptr<AsyncLogWriter>;
};

class AralogChannel {
public:
    using Ptr = std::shared_ptr<AralogChannel>;
    AralogChannel(const std::string&, const std::string&, LogLevel) {}
};

class ConsoleChannel {
public:
    using Ptr = std::shared_ptr<ConsoleChannel>;
    ConsoleChannel(const String&, LogLevel) {}
};

class FileChannel {
public:
    using Ptr = std::shared_ptr<FileChannel>;
    FileChannel(const String&, const std::string&, LogLevel) {}
};

class MPFileChannel {
public:
    using Ptr = std::shared_ptr<MPFileChannel>;
    MPFileChannel(const std::string&, const String&, const String&, const std::string&) {}
};

class Logger {
public:
    using Ptr = std::shared_ptr<Logger>;

    static Ptr get()
    {
        static Ptr instance = std::make_shared<Logger>();
        return instance;
    }

    template <typename T>
    void add(const std::shared_ptr<T>&)
    {
    }

    void setWriter(const AsyncLogWriter::Ptr&)
    {
    }

    void setLevel(LogLevel)
    {
    }

    void fini()
    {
    }
};

}  // namespace log

namespace per {

class Persistence {
public:
    using Ptr = std::shared_ptr<Persistence>;
    virtual ~Persistence() = default;

    virtual void save(std::ostringstream& os)
    {
        os << "{}";
    }
};

class JsonPersistence : public Persistence {
public:
    explicit JsonPersistence(const std::string&)
    {
    }
};

}  // namespace per

namespace com {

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
    explicit Event(EventId)
    {
    }
};

}  // namespace com

namespace utl {

class LifeCycleCounter {
public:
    static LifeCycleCounter& Instance()
    {
        static LifeCycleCounter instance;
        return instance;
    }

    UInt32 readLifeCycleCounter() const
    {
        return 0;
    }
};

class ThreadHelper {
public:
    static void setThreadName(const char*)
    {
    }
};

inline void printFile(std::stringstream& ss, const std::string&)
{
    ss << "stub";
}

}  // namespace utl

}  // namespace swupdate

namespace ota_paths {

inline const std::string LOG_DIR = "/tmp";
inline const std::string ERROR_LOG_LOCK_FILE = "/tmp/otaclient.lock";
inline const std::string ERROR_LOG_FILE = "/tmp/otaclient.err";
inline const std::string BASE_DIR = "/tmp";

}  // namespace ota_paths

namespace otaclient {

using swupdate::com::Event;
using swupdate::log::Logger;
using swupdate::per::Persistence;

inline std::string project_buildid()
{
    return "buildid-stub";
}

inline std::string commitid_string()
{
    return "commit-stub";
}

class DataMgr {
public:
    using Ptr = std::shared_ptr<DataMgr>;

    DataMgr(Logger::Ptr, Persistence::Ptr)
    {
    }
};

struct ComponentParameterRef {
    ComponentParameterRef(Logger::Ptr& inLog, Persistence::Ptr& inPersistence, DataMgr::Ptr& inDataMgr)
        : log(inLog), persistence(inPersistence), dataMgr(inDataMgr)
    {
    }

    Logger::Ptr& log;
    Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};

class FunctionManager {
public:
    using Ptr = std::unique_ptr<FunctionManager>;
    FunctionManager(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class DiagProvider {
public:
    using Ptr = std::shared_ptr<DiagProvider>;
    DiagProvider(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class StmRequester {
public:
    using Ptr = std::unique_ptr<StmRequester>;
    StmRequester(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class UCMMRequester {
public:
    using Ptr = std::unique_ptr<UCMMRequester>;
    UCMMRequester(ComponentParameterRef&, std::unique_ptr<Event>, Int32 = 0) {}
};

class VehicleDataRequester {
public:
    using Ptr = std::unique_ptr<VehicleDataRequester>;
    VehicleDataRequester(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class VdaRequester {
public:
    using Ptr = std::unique_ptr<VdaRequester>;
    VdaRequester(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class VsmRequester {
public:
    using Ptr = std::unique_ptr<VsmRequester>;
    VsmRequester(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class BootChainProvider {
public:
    using Ptr = std::unique_ptr<BootChainProvider>;
    BootChainProvider(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class SecRequester {
public:
    using Ptr = std::unique_ptr<SecRequester>;
    SecRequester(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class McuCanFlash {
public:
    using Ptr = std::unique_ptr<McuCanFlash>;
    McuCanFlash(ComponentParameterRef&, std::unique_ptr<Event>) {}
};

class OtaPersistence {
public:
    static UInt16 getLogLevel(const Persistence::Ptr&, UInt16 defaultLevel)
    {
        return defaultLevel;
    }
};

class ComponentsManager {
public:
    ComponentsManager(std::unique_ptr<::ara::exec::ExecutionClient>, ComponentParameterRef&)
    {
    }

    template <typename... Args>
    void start(Args&&...)
    {
        if (g_stub_components_start_throw_nonstd) {
            throw 2;
        }
        if (g_stub_components_start_throw_std) {
            throw std::runtime_error("components start stub exception");
        }
    }

    void stop() const
    {
    }
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

namespace Executable {

inline std::atomic<bool> stopMain{false};

}  // namespace Executable
