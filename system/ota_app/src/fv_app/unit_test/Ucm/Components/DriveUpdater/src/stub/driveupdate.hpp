#ifndef DRIVEUPDATE_HPP
#define DRIVEUPDATE_HPP

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

typedef int slog2_log_t;

typedef struct {
    unsigned int num_buffers;
} slog2_log_info_t;

typedef struct {
    int unused;
} slog2_packet_info_t;

typedef struct {
    int unused;
    std::size_t buffer_size;
    const char* buffer_name;
} slog2_buffer_info_t;

typedef int (*slog2_parse_callback_t)(slog2_packet_info_t* info, void* payload, void* param);

namespace bosch
{
namespace bsw
{
using Bool = bool;
using Char = char;
using UInt8 = std::uint8_t;
using UInt32 = std::uint32_t;
using UInt64 = std::uint64_t;

namespace swupdate
{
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
}  // namespace swupdate

namespace ucm
{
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

class DriveUpdate final
{
public:
    explicit DriveUpdate(ComponentParameterRef& paraRef)
        : m_paraRef{paraRef}
    {
    }

    void printRemoteLogThroughSlogger2();
    static int printSlogger2LogCallback(slog2_packet_info_t* info, void* payload, void* param);
    void printPayload(const std::string& message) const;
    void findRemoteLogFile();

    ComponentParameterRef& m_paraRef;
    std::atomic<Bool> m_readingLog{false};
    std::string m_remoteLogFile{};
    std::string m_remoteLogProcess{};
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#define Log_Info(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Error(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Warn(logger) bosch::bsw::swupdate::log::WriteLevel(logger)

#define SLOG2_LOG_INFO_INIT {0}
#define SLOG2_PACKET_INFO_INIT {0}
#define SLOG2_BUFFER_INFO_INIT {0, 0U, nullptr}

extern "C" {
int slog2_open_log(const char* path);
int slog2_get_log_info(slog2_log_t log, slog2_log_info_t* info);
int slog2_get_buffer_info(slog2_log_t log, unsigned int buffer_index, slog2_buffer_info_t* info);
int slog2_parse_static_buffer(slog2_log_t log,
                              unsigned int buffer_index,
                              slog2_packet_info_t* packet_info,
                              slog2_parse_callback_t callback,
                              void* param);
int slog2_close_log(slog2_log_t log);
}

#endif