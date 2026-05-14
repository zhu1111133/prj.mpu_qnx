#ifndef FV_APP_EXECUTABLE_EXE_TYPES_HPP
#define FV_APP_EXECUTABLE_EXE_TYPES_HPP

#include <atomic>
#include <cstdint>
#include <functional>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

namespace ara
{
namespace com
{
class InstanceIdentifier;
enum class MethodCallProcessingMode : std::uint8_t;
}  // namespace com

namespace exec
{
class ExecutionClient;
}  // namespace exec
}  // namespace ara

namespace Executable
{
inline std::atomic<bool> stopMain{false};
}

namespace bosch
{
namespace bsw
{
using Bool = bool;
using Char = char;
using Int16 = std::int16_t;
using Int32 = std::int32_t;
using UInt8 = std::uint8_t;
using UInt16 = std::uint16_t;
using UInt32 = std::uint32_t;
using UInt64 = std::uint64_t;
using String = std::string;

namespace ota_paths
{
inline const String BASE_DIR{"/tmp"};
inline const String LOG_DIR{"/tmp"};
inline const String ERROR_LOG_LOCK_FILE{"/tmp/err.lock"};
inline const String ERROR_LOG_FILE{"/tmp/err.log"};
}  // namespace ota_paths

namespace swupdate
{
namespace com
{
enum class EventId : UInt32
{
    EventFunctionManager = 1U,
    EventUcmProvider = 2U,
    EventDriveUpdaterProvider = 3U,
    EventUcmRequesterMgr = 6U,
    EventVdaProvider = 10U,
    EventUcmmProvider = 11U,
    EventVsmProvider = 12U,
};

class Event
{
public:
    explicit Event(EventId)
    {
    }
};
}  // namespace com

namespace log
{
enum class LogLevel : UInt16
{
    LInfo = 0U,
    LDebug = 1U,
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

inline LogSink Log_Error(const std::shared_ptr<class Logger>&)
{
    return LogSink{};
}

inline LogSink Log_Info(const std::shared_ptr<class Logger>&)
{
    return LogSink{};
}

class AsyncLogWriter
{
public:
    using Ptr = std::shared_ptr<AsyncLogWriter>;
};

class ConsoleChannel
{
public:
    using Ptr = std::shared_ptr<ConsoleChannel>;

    ConsoleChannel(const String&, LogLevel)
    {
    }
};

class FileChannel
{
public:
    using Ptr = std::shared_ptr<FileChannel>;

    FileChannel(const String&, const String&, LogLevel)
    {
    }
};

class MPFileChannel
{
public:
    using Ptr = std::shared_ptr<MPFileChannel>;

    MPFileChannel(const String&, const String&, const String&, const String&)
    {
    }
};

class AralogChannel
{
public:
    using Ptr = std::shared_ptr<AralogChannel>;

    AralogChannel(const String&, const String&, LogLevel)
    {
    }
};

class Logger
{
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

namespace per
{
class Persistence
{
public:
    using Ptr = std::shared_ptr<Persistence>;

    virtual ~Persistence() = default;

    virtual void save(std::ostringstream&) const
    {
    }
};

class JsonPersistence : public Persistence
{
public:
    using Ptr = std::shared_ptr<JsonPersistence>;

    explicit JsonPersistence(const String&)
    {
    }
};
}  // namespace per

namespace option
{
class CmdLine
{
public:
    CmdLine(Int32, Char**)
    {
        if (g_stub_ctor_throw_std) {
            throw std::runtime_error("cmdline-std");
        }
        if (g_stub_ctor_throw_nonstd) {
            throw 7;
        }
    }

    String getInstanceId() const
    {
        return g_stub_instance_id;
    }

    String getName() const
    {
        return g_stub_name;
    }

    Int32 getUcmNumber() const
    {
        return g_stub_ucm_number;
    }

    static inline bool g_stub_ctor_throw_std{false};
    static inline bool g_stub_ctor_throw_nonstd{false};
    static inline String g_stub_instance_id{"stub/instance"};
    static inline String g_stub_name{"stub-app"};
    static inline Int32 g_stub_ucm_number{1};
};
}  // namespace option

namespace utl
{
class ThreadHelper
{
public:
    static void setThreadName(const String&)
    {
    }
};

class LifeCycleCounter
{
public:
    static LifeCycleCounter& Instance()
    {
        static LifeCycleCounter instance;
        return instance;
    }

    UInt32 readLifeCycleCounter() const
    {
        return m_counter;
    }

    UInt32 increaseLifeCycleCounter()
    {
        return ++m_counter;
    }

private:
    UInt32 m_counter{0U};
};

inline void printFile(std::stringstream&, const String&)
{
}
}  // namespace utl
}  // namespace swupdate

namespace ucm
{
struct DataMgr
{
    using Ptr = std::shared_ptr<DataMgr>;

    DataMgr(const swupdate::log::Logger::Ptr&, const swupdate::per::Persistence::Ptr&)
    {
    }
};

struct OtaPersistence
{
    static UInt16 getLogLevel(const swupdate::per::Persistence::Ptr&, UInt16 level)
    {
        return level;
    }
};

inline const char* project_buildid()
{
    return "buildid";
}

inline const char* commitid_string()
{
    return "commitid";
}

struct Executable
{
    static inline std::atomic<bool>& stopMain = ::Executable::stopMain;
};

struct ComponentParameterRef
{
    ComponentParameterRef(swupdate::log::Logger::Ptr loggerIn,
                          swupdate::per::Persistence::Ptr persistenceIn,
                          DataMgr::Ptr dataMgrIn)
        : log(std::move(loggerIn))
        , persistence(std::move(persistenceIn))
        , dataMgr(std::move(dataMgrIn))
    {
    }

    swupdate::log::Logger::Ptr log;
    swupdate::per::Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
};

class FunctionManager
{
public:
    using Ptr = std::unique_ptr<FunctionManager>;

    FunctionManager(ComponentParameterRef&, std::unique_ptr<swupdate::com::Event>)
    {
    }
};

class UCMProvider
{
public:
    using Ptr = std::unique_ptr<UCMProvider>;

    UCMProvider(ComponentParameterRef&,
                std::unique_ptr<swupdate::com::Event>,
                const ara::com::InstanceIdentifier&,
                const String&,
                ara::com::MethodCallProcessingMode)
    {
    }
};

class DriveUpdaterProvider
{
public:
    using Ptr = std::unique_ptr<DriveUpdaterProvider>;

    DriveUpdaterProvider(ComponentParameterRef&, std::unique_ptr<swupdate::com::Event>)
    {
    }
};

class ComponentsManager
{
public:
    using Ptr = std::unique_ptr<ComponentsManager>;

    ComponentsManager(std::unique_ptr<ara::exec::ExecutionClient>, ComponentParameterRef&)
    {
    }

    void start(FunctionManager::Ptr,
               UCMProvider::Ptr,
               DriveUpdaterProvider::Ptr)
    {
        if (g_stub_start_throw_std) {
            throw std::runtime_error("ucm-start-std");
        }
        if (g_stub_start_throw_nonstd) {
            throw 9;
        }
    }

    void stop() const
    {
    }

    static inline bool g_stub_start_throw_std{false};
    static inline bool g_stub_start_throw_nonstd{false};
};
}  // namespace ucm

namespace ucmm
{
struct DataMgr
{
    using Ptr = std::shared_ptr<DataMgr>;

    explicit DataMgr(const swupdate::log::Logger::Ptr&)
    {
    }
};

struct OtaPersistence
{
    static UInt16 getLogLevel(const swupdate::per::Persistence::Ptr&, UInt16 level)
    {
        return level;
    }
};

inline const char* project_buildid()
{
    return "buildid";
}

inline const char* commitid_string()
{
    return "commitid";
}

struct Executable
{
    static inline std::atomic<bool>& stopMain = ::Executable::stopMain;
};

struct ComponentParameterRef
{
    ComponentParameterRef(swupdate::log::Logger::Ptr loggerIn,
                          swupdate::per::Persistence::Ptr persistenceIn,
                          DataMgr::Ptr dataMgrIn)
        : log(std::move(loggerIn))
        , persistence(std::move(persistenceIn))
        , dataMgr(std::move(dataMgrIn))
    {
    }

    swupdate::log::Logger::Ptr log;
    swupdate::per::Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
};

class FunctionManager
{
public:
    using Ptr = std::unique_ptr<FunctionManager>;

    FunctionManager(ComponentParameterRef&, std::unique_ptr<swupdate::com::Event>)
    {
    }
};

class UCMMProvider
{
public:
    using Ptr = std::unique_ptr<UCMMProvider>;

    UCMMProvider(ComponentParameterRef&,
                 std::unique_ptr<swupdate::com::Event>,
                 const ara::com::InstanceIdentifier&,
                 ara::com::MethodCallProcessingMode)
    {
    }
};

class VdaProvider
{
public:
    using Ptr = std::unique_ptr<VdaProvider>;

    VdaProvider(ComponentParameterRef&,
                std::unique_ptr<swupdate::com::Event>,
                const ara::com::InstanceIdentifier&,
                ara::com::MethodCallProcessingMode)
    {
    }
};

class VsmProvider
{
public:
    using Ptr = std::unique_ptr<VsmProvider>;

    VsmProvider(ComponentParameterRef&,
                std::unique_ptr<swupdate::com::Event>,
                const ara::com::InstanceIdentifier&,
                ara::com::MethodCallProcessingMode)
    {
    }
};

class UCMRequesterMgr
{
public:
    using Ptr = std::unique_ptr<UCMRequesterMgr>;

    UCMRequesterMgr(ComponentParameterRef&, std::unique_ptr<swupdate::com::Event>, Int32)
    {
    }
};

class ComponentsManager
{
public:
    using Ptr = std::unique_ptr<ComponentsManager>;

    ComponentsManager(std::unique_ptr<ara::exec::ExecutionClient>, ComponentParameterRef&)
    {
    }

    void start(FunctionManager::Ptr,
               UCMMProvider::Ptr,
               VdaProvider::Ptr,
               VsmProvider::Ptr,
               UCMRequesterMgr::Ptr)
    {
        if (g_stub_start_throw_std) {
            throw std::runtime_error("ucmm-start-std");
        }
        if (g_stub_start_throw_nonstd) {
            throw 10;
        }
    }

    void stop() const
    {
    }

    static inline bool g_stub_start_throw_std{false};
    static inline bool g_stub_start_throw_nonstd{false};
};
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

namespace ara
{
namespace core
{
class ErrorCode
{
public:
    std::string Message() const
    {
        return "stub-error";
    }

    std::uint32_t SupportData() const
    {
        return 0U;
    }
};

template <typename T>
class Result
{
public:
    Result() = default;

    explicit Result(T value)
        : m_value(std::move(value))
        , m_hasValue(true)
    {
    }

    bool HasValue() const
    {
        return m_hasValue;
    }

    T Value() const
    {
        return m_value;
    }

    ErrorCode Error() const
    {
        return {};
    }

private:
    T m_value{};
    bool m_hasValue{false};
};

template <>
class Result<void>
{
public:
    Result() = default;

    explicit Result(bool hasValue)
        : m_hasValue(hasValue)
    {
    }

    bool HasValue() const
    {
        return m_hasValue;
    }

    ErrorCode Error() const
    {
        return {};
    }

private:
    bool m_hasValue{false};
};

inline bool g_stub_initialize_has_value{true};

inline Result<void> Initialize()
{
    return Result<void>(g_stub_initialize_has_value);
}

inline Result<void> Deinitialize()
{
    return Result<void>(true);
}
}  // namespace core

namespace com
{
class InstanceIdentifier
{
public:
    explicit InstanceIdentifier(const std::string&)
    {
    }
};

enum class MethodCallProcessingMode : std::uint8_t
{
    kEvent = 0U,
    kPoll,
};
}  // namespace com

namespace exec
{
enum class ExecutionState : std::uint8_t
{
    kRunning = 0U,
};

class ExecutionClient
{
public:
    ExecutionClient() = default;

    core::Result<void> ReportExecutionState(ExecutionState)
    {
        return core::Result<void>(true);
    }
};

class Runtime
{
public:
    static inline bool g_stub_throw_std{false};
    static inline bool g_stub_throw_nonstd{false};
};
}  // namespace exec

class Runtime
{
public:
    static Runtime& GetInstance(const std::string&)
    {
        if (exec::Runtime::g_stub_throw_std) {
            throw std::runtime_error("runtime-std");
        }
        if (exec::Runtime::g_stub_throw_nonstd) {
            throw 12;
        }

        static Runtime instance;
        return instance;
    }
};
}  // namespace ara

extern "C" inline unsigned int exe_stub_sleep(unsigned int)
{
    return 0U;
}

#define Log_Error(logger) ::bosch::bsw::swupdate::log::Log_Error(logger)
#define Log_Info(logger) ::bosch::bsw::swupdate::log::Log_Info(logger)

#endif
