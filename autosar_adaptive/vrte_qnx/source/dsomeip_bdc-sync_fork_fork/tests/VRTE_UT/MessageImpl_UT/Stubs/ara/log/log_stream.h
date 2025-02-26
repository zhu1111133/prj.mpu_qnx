#ifndef ARA_LOG_LOGSTREAM_H_INCLUDED
#define ARA_LOG_LOGSTREAM_H_INCLUDED

#include <type_traits>

#include <ara/core/string_view.h>
#include <ara/core/string.h>

#include <ara/log/common.h>

namespace ara {
namespace log {

class Logger
{
  public:
    Logger() {}
};

struct LogRawBuffer {
    const void* const buffer;
    uint16_t size; // max. allowed size of the back-end
};

struct LogHex8  { uint8_t  value; };
struct LogHex16 { uint16_t value; };
struct LogHex32 { uint32_t value; };
struct LogHex64 { uint64_t value; };
struct LogBin8  { uint8_t  value; };
struct LogBin16 { uint16_t value; };
struct LogBin32 { uint32_t value; };
struct LogBin64 { uint64_t value; };

class LogStream final
{
  public:
    LogStream() = delete;
    
    LogStream(LogLevel logLevel, Logger& logger) noexcept {}
    ~LogStream() {}

    LogStream(const LogStream&) = delete;
    LogStream& operator=(const LogStream&) = delete;
    LogStream(LogStream&&);
    LogStream& operator=(LogStream&&) = delete;

    void Flush() noexcept;
    LogStream& operator<<(bool value) noexcept;
    LogStream& operator<<(uint8_t value) noexcept
    {
        str += std::to_string(value);
        return *this;
    }
    LogStream& operator<<(uint16_t value) noexcept
    {
        str += std::to_string(value);
        return *this;
    }
    LogStream& operator<<(uint32_t value) noexcept
    {
        str += std::to_string(value);
        return *this;
    }
    LogStream& operator<<(uint64_t value) noexcept
    {
        str += std::to_string(value);
        return *this;
    }
    LogStream& operator<<(int8_t value) noexcept;
    LogStream& operator<<(int16_t value) noexcept;
    LogStream& operator<<(int32_t value) noexcept;
    LogStream& operator<<(int64_t value) noexcept;
    LogStream& operator<<(float value) noexcept;
    LogStream& operator<<(double value) noexcept;
    LogStream& operator<<(const char* const value) noexcept
    {
        std::string to_str(value);
        str += (to_str);
        return *this;
    }

    LogStream& operator<<(const LogRawBuffer& value) noexcept;
    LogStream& operator<<(const LogHex8& value) noexcept;
    LogStream& operator<<(const LogHex16& value) noexcept;
    LogStream& operator<<(const LogHex32& value) noexcept;
    LogStream& operator<<(const LogHex64& value) noexcept;
    LogStream& operator<<(const LogBin8& value) noexcept;
    LogStream& operator<<(const LogBin16& value) noexcept;
    LogStream& operator<<(const LogBin32& value) noexcept;
    LogStream& operator<<(const LogBin64& value) noexcept;
    LogStream& operator<<(const ara::core::StringView value) noexcept
    {
        std::string to_str = {value.begin(), value.end()};
        str += (to_str);
        return *this;
    }
    LogStream& WithLocation(core::StringView file, int line) noexcept;

    std::string str;
};

template <typename T>
LogStream& operator<<(LogStream&& out, T&& value)  noexcept
{
    return (out << std::forward<T>(value));
}

template <typename T = void,
          typename std::enable_if<((!std::is_same<long long, int64_t>::value) &&
                                     (sizeof(long long) == sizeof(int64_t))), T>::type* = nullptr>
inline LogStream& operator<<(LogStream& out, long long value) noexcept
{
    return (out << static_cast<int64_t>(value));
}

template <typename T = void,
          typename std::enable_if<((!std::is_same<long, int32_t>::value) &&
                                     (sizeof(long) == sizeof(int32_t))), T>::type* = nullptr>
inline LogStream& operator<<(LogStream& out, long value) noexcept
{
    return (out << static_cast<int32_t>(value));
}

template <typename T = void,
          typename std::enable_if<((!std::is_same<unsigned long long, uint64_t>::value) &&
                                     (sizeof(unsigned long long) == sizeof(uint64_t))), T>::type* = nullptr>
inline LogStream& operator<<(LogStream& out, unsigned long long value) noexcept
{
    return (out << static_cast<uint64_t>(value));
}

template <typename T = void,
          typename std::enable_if<((!std::is_same<unsigned long, uint32_t>::value) &&
                                     (sizeof(unsigned long) == sizeof(uint32_t))), T>::type* = nullptr>
inline LogStream& operator<<(LogStream& out, unsigned long value) noexcept
{
    return (out << static_cast<uint32_t>(value));
}

LogStream& operator<<(LogStream& out, LogLevel value) noexcept;

constexpr LogHex32 loghex(uint32_t val) noexcept { return LogHex32{val}; }
constexpr LogHex64 loghex(uint64_t val) noexcept { return LogHex64{val}; }

inline LogStream& operator<<(LogStream& out, const void* const value) noexcept
{
    return (out << loghex(reinterpret_cast<std::uintptr_t>(value)));
}

inline LogStream& operator<<(LogStream& out, const std::string& value) noexcept
{
    return (out << value.c_str());
}

} // namespace log
} // namespace ara

#endif // ARA_LOG_LOGSTREAM_H_INCLUDED
