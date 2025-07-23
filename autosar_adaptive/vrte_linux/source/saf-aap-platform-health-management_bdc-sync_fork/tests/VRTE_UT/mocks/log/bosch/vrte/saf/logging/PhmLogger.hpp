//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef PHMLOGGER_HPP_INCLUDED
#define PHMLOGGER_HPP_INCLUDED

#include "ara/core/string_view.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace logging
{

class Stream
{
public:
    template <typename T>
    Stream& operator<<(const T* value) noexcept
    {
        std::cout << " " << value;
        return *this;
    }

    template <typename T>
    Stream& operator<<(const T& value) noexcept
    {
        std::cout << " " << value;
        return *this;
    }

    ~Stream()
    {
        std::cout << std::endl;
    }
};

class Logger
{
public:
    Stream LogFatal() noexcept
    {
        stream << "FATAL:   ";
        return stream;
    }

    Stream LogError() noexcept
    {
        stream << "ERROR:   ";
        return stream;
    }

    Stream LogWarn() noexcept
    {
        stream << "WARNING: ";
        return stream;
    }

    Stream LogInfo() noexcept
    {
        stream << "INFO:    ";
        return stream;
    }

    Stream LogDebug() noexcept
    {
        stream << "DEBUG:   ";
        return stream;
    }

    Stream LogVerbose() noexcept
    {
        stream << "VERBOSE: ";
        return stream;
    }

private:
    Stream stream;
};

class PhmLogger
{
public:
    enum class EContext : uint8_t
    {
        factory = 0,
        supervision = 1,
        recovery = 2,
        watchdog = 3
    };

    static PhmLogger& getLogger(const EContext f_context) noexcept(true);

    Stream LogFatal() noexcept;

    Stream LogError() noexcept;

    Stream LogWarn() noexcept;

    Stream LogInfo() noexcept;

    Stream LogDebug() noexcept;

    Stream LogVerbose() noexcept;

protected:
    PhmLogger(ara::core::StringView f_context, ara::core::StringView f_description) noexcept(true);
    PhmLogger(PhmLogger&&) = delete;
    PhmLogger& operator=(PhmLogger&&) = delete;
    PhmLogger(const PhmLogger&) = delete;
    PhmLogger& operator=(const PhmLogger&) = delete;
    virtual ~PhmLogger() = default;

private:
    Logger& logger_r;
};

}  // namespace logging
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
