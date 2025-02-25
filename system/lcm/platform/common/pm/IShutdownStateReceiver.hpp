#ifndef INCLUDE_PM_ISHUTDOWN_STATE_RECEIVER_HPP
#define INCLUDE_PM_ISHUTDOWN_STATE_RECEIVER_HPP

#include <map>
#include <sstream>
#include <mutex>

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
    P2_SHUTDOWN_START
};

inline std::map<ShutdownType, std::string>& getShutdownTypeMap() {
    static std::once_flag initFlag;
    static std::map<ShutdownType, std::string> strCodeMap;

    std::call_once(initFlag, []() {
        strCodeMap[ShutdownType::IDLE] = "IDLE";
        strCodeMap[ShutdownType::APP_SHUTDOWN_START] = "APP_SHUTDOWN_START";
        strCodeMap[ShutdownType::BSW_SHUTDOWN_START] = "BSW_SHUTDOWN_START";
        strCodeMap[ShutdownType::MACHINE_FG_SHUTDOWN_START] = "MACHINE_FG_SHUTDOWN_START";
        strCodeMap[ShutdownType::MACHINE_FG_SHUTDOWN_END] = "MACHINE_FG_SHUTDOWN_END";
        strCodeMap[ShutdownType::P2_SHUTDOWN_START] = "P2_SHUTDOWN_START";
    });

    return strCodeMap;
}

inline std::ostream& operator<<(std::ostream& out, const ShutdownType& value) {
    const auto& strCodeMap = getShutdownTypeMap();

    if (strCodeMap.count(value) == 0UL) {
        out << "Unknown ShutdownType: " << static_cast<int>(value);
    } else {
        out << strCodeMap.at(value);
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
