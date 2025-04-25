#ifndef INCLUDE_PM_ISHUTDOWN_STATE_RECEIVER_HPP
#define INCLUDE_PM_ISHUTDOWN_STATE_RECEIVER_HPP

#include <map>
#include <sstream>
#include <mutex>
#include <array>
#include <string>

namespace stm
{
namespace pm
{
enum class ShutdownType : uint8_t
 {
    IDLE = 0,
    APP_SHUTDOWN_START,
    BSW_SHUTDOWN_START,
    MACHINE_FG_SHUTDOWN_START,
    MACHINE_FG_SHUTDOWN_END,
    P2_SHUTDOWN_START,
    COUNT
};

constexpr std::array<const char*, static_cast<size_t>(ShutdownType::COUNT)> strCodeArray = {{
    "IDLE",
    "APP_SHUTDOWN_START",
    "BSW_SHUTDOWN_START",
    "MACHINE_FG_SHUTDOWN_START",
    "MACHINE_FG_SHUTDOWN_END",
    "P2_SHUTDOWN_START"
}};


inline std::ostream& operator<<(std::ostream& out, const ShutdownType& value)
{
    if (static_cast<size_t>(value) < strCodeArray.size())
    {
        out << strCodeArray[static_cast<size_t>(value)];
    }
    else
    {
        out << "Unknown ShutdownType: " << static_cast<int>(value);
    }

    return out;
}

/// @brief used to receive shutdown request, like from MCU / GPIO
class IShutdownSignalReceiver
{
public:
    virtual void ShutdownSignalReceived() = 0;
    virtual ~IShutdownSignalReceiver() noexcept = default;
};

/// @brief apps registered are all reported or timeout
class IAppShutdownStateReceiver
{
public:
    virtual void AppShutdownPhaseFinished() = 0;
    virtual ~IAppShutdownStateReceiver() noexcept = default;
};

/// @brief base software registered are all reported or timeout
class IBSWShutdownStateReceiver
{
public:
    virtual void BSWShutdownPhaseFinished() = 0;
    virtual ~IBSWShutdownStateReceiver() noexcept = default;
};

/// @brief ready to enter os shutdown phase, no response from here
class IMachineFgShutdownStateReceiver
{
public:
    virtual void MachineFgShutdownPhaseFinished() = 0;
    virtual ~IMachineFgShutdownStateReceiver() noexcept = default;
};

}  // namespace pm
}  // namespace stm
#endif /* INCLUDE_PM_ISHUTDOWN_STATE_RECEIVER_HPP */
