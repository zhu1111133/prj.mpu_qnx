//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
#include "bosch/vrte/saf/watchdog/WatchdogImpl.hpp"

#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <unistd.h>

#include "bosch/vrte/saf/logging/Logging_ISafetyLogger.hpp"
#include "bosch/vrte/saf/timers/OsClockInterface.hpp"
#include "bosch/vrte/saf/watchdog/DeviceIf.hpp"

#ifndef __QNXNTO__
#    include <linux/watchdog.h>
#else
namespace
{
// Options for watchdog device interaction with ioctl.
// For QNX, these constants are not defined in a dedicated header file so we need to define them manually.
// For Linux, these constants are defined in linux/watchdog.h - we use the same naming here.
// Note that there are slight differences in the datatype of these constants for QNX compared to linux.
constexpr char WATCHDOG_IOCTL_BASE = 'W';
constexpr std::int32_t WDIOS_ENABLECARD = 0x0002;
constexpr std::int32_t WDIOS_DISABLECARD = 0x0001;

// RULECHECKER_comment(0:4, 15:0, check_bitop_recast, "Takeover from linux header", true_no_defect)
// RULECHECKER_comment(0:4, 14:0, check_bitop_type, "Takeover from linux header", true_no_defect)
// RULECHECKER_comment(0:4, 13:0, check_c_style_cast, "Takeover from linux header", true_no_defect)
// RULECHECKER_comment(0:4, 12:0, check_underlying_narrowing_conversion, "Takeover from linux header", true_no_defect)
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_SETOPTIONS =
    _IOW(WATCHDOG_IOCTL_BASE, 4, int32_t);
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_KEEPALIVE =
    _IOR(WATCHDOG_IOCTL_BASE, 5, int32_t);
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_SETTIMEOUT =
    _IOWR(WATCHDOG_IOCTL_BASE, 6, int32_t);
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_GETTIMEOUT =
    _IOR(WATCHDOG_IOCTL_BASE, 7, int32_t);
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_GETTIMELEFT =
    _IOR(WATCHDOG_IOCTL_BASE, 10, int32_t);
}  // namespace
#endif

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace watchdog
{

namespace
{
constexpr char const* kMagicCloseChar{"V"};
#ifndef __QNXNTO__
template <typename T>
T msToSec(const T f_timeout)
{
    return f_timeout / 1000U /*ms per seconds*/;
}
template <typename T>
T secToMs(const T f_timeout)
{
    assert(f_timeout < std::numeric_limits<T>::max() / 1000);
    return f_timeout * 1000 /*ms per seconds*/;
}
#endif
}  // namespace

/* RULECHECKER_comment(0:0,3:0, check_expensive_to_copy_in_parameter, "Move only types cannot be passed by const ref",true_no_defect) */
/* RULECHECKER_comment(0:0,9:0, check_min_instructions, "Constructor with empty body is valid", true_no_defect) */
WatchdogImpl::WatchdogImpl() noexcept :
    IWatchdogIf(),
    watchdogDevices(),
    state(ELibState::idle),
    logger{logging::ISafetyLogger::getInstance(logging::ELoggerName::softwareWatchdog)}
{
}

bool WatchdogImpl::init(std::int64_t f_cycleTimeInNs, const IDeviceConfigFactory& f_configFactory) noexcept
{
    bool isSuccess{true};
    try
    {
        const auto configurations = f_configFactory.getDeviceConfigurations();
        if (!configurations)
        {
            logger.logMessage(logging::ELogType::error,
                              "Watchdog: Invalid watchdog device configuration. Watchdog initialization failed.");
            isSuccess = false;
        }

        if (isSuccess)
        {
            watchdogDevices.reserve(configurations->size());

            for (auto& config : *configurations)
            {
                if (!configureDevice(config, f_cycleTimeInNs))
                {
                    logger.logMessage(logging::ELogType::error, "Watchdog: Error when configuring watchdog device " +
                                                                    config.fileName +
                                                                    ". Watchdog initialization failed.");
                    isSuccess = false;
                }
            }
        }
    }
    catch (const std::exception& e)
    {
        isSuccess = false;
        watchdogDevices.clear();
        logger.logMessage(logging::ELogType::error,
                          "Watchdog: Watchdog initialization failed: " + ara::core::String(e.what()));
    }
    return isSuccess;
}

bool WatchdogImpl::configureDevice(const DeviceConfig& f_config_r, std::int64_t f_cycleTimeInNs) noexcept
{
    if (state != ELibState::idle)
    {
        return false;
    }

    if (!isValidDeviceConfig(f_config_r, f_cycleTimeInNs))
    {
        return false;
    }

    WatchdogDevice watchdogdevice{f_config_r};
    // Space was reserved during init(), will not throw
    watchdogDevices.push_back(watchdogdevice);
    return true;
}

bool WatchdogImpl::enable() noexcept
{
    if (state != ELibState::idle)
    {
        return false;
    }

    bool result = true;
    for (auto& watchdogDevice : watchdogDevices)
    {
        const auto wasEnabled = enableDevice(watchdogDevice);
        if (wasEnabled)
        {
            state = ELibState::activated;
        }
        result = result && wasEnabled;
    }
    return result;
}

void WatchdogImpl::disable() noexcept
{
    if (state != ELibState::activated)
    {
        return;
    }
    bool allDisabled = true;
    for (auto& watchdogDevice : watchdogDevices)
    {
        const bool wasDisabled = disableDevice(watchdogDevice);
        allDisabled = allDisabled && wasDisabled;
    }
    if (allDisabled)
    {
        state = ELibState::idle;
    }
}

void WatchdogImpl::serviceWatchdog() noexcept
{
    if (state != ELibState::activated)
    {
        return;
    }

    for (auto& watchdogDevice : watchdogDevices)
    {
        if (watchdogDevice.fileDescriptor >= 0)
        {
            // save to ignore return value here. If keepalive does not work, watchdog will eventually fire
            /* RULECHECKER_comment(1:0,5:0, check_bitop_recast, "Linux-only constant from external interface", true_no_defect) */
            /* RULECHECKER_comment(1:0,4:0, check_bitop_type, "Linux-only constant from external interface", true_no_defect) */
            /* RULECHECKER_comment(1:0,3:0, check_plain_char_operator, "Linux-only constant from external interface", true_no_defect) */
            /* RULECHECKER_comment(1:0,2:0, check_underlying_signedness_conversion, "Linux-only constant from external interface", true_no_defect) */
            (void)DeviceIf::ioctl(watchdogDevice.fileDescriptor,
                                  static_cast<DeviceIf::IoctlRequestType>(WDIOC_KEEPALIVE), nullptr);
        }
    }
}

void WatchdogImpl::fireWatchdogReaction() noexcept
{
    if (state != ELibState::activated)
    {
        return;
    }

    state = ELibState::react;
    for (auto& watchdogDevice : watchdogDevices)
    {
        if (watchdogDevice.fileDescriptor >= 0)
        {
            std::uint16_t timeout = 0U;
            // Save to ignore return value here. If keepalive does not work, watchdog will eventually fire
            (void)setTimeout(watchdogDevice.fileDescriptor, timeout);
        }
    }

    waitForever();
}

bool WatchdogImpl::setEnableCardOption(std::int32_t f_fd) noexcept
{
    std::int32_t options = WDIOS_ENABLECARD;
    /* RULECHECKER_comment(1:0,4:0, check_bitop_recast, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,3:0, check_bitop_type, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,2:0, check_plain_char_operator, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,1:0, check_underlying_signedness_conversion, "Linux-only constant from external interface", true_no_defect) */
    std::int32_t result = DeviceIf::ioctl(f_fd, static_cast<DeviceIf::IoctlRequestType>(WDIOC_SETOPTIONS), &options);
    return (result >= 0);
}

std::int32_t WatchdogImpl::getConfiguredTimeout(std::int32_t &f_configuredTimeout_r, std::int32_t f_fd) noexcept
{
    f_configuredTimeout_r = -1;

    /* RULECHECKER_comment(1:0,5:0, check_bitop_recast, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,4:0, check_bitop_type, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,3:0, check_plain_char_operator, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,2:0, check_underlying_signedness_conversion, "Linux-only constant from external interface", true_no_defect) */
    std::int32_t result =
        DeviceIf::ioctl(f_fd, static_cast<DeviceIf::IoctlRequestType>(WDIOC_GETTIMEOUT), &f_configuredTimeout_r);
    if (result < 0)
    {
        return -1;
    }

#ifndef __QNXNTO__
    f_configuredTimeout_r = secToMs(f_configuredTimeout_r);
#endif

    return 0;
}

std::int32_t WatchdogImpl::getRemainingTime(std::int32_t &f_remainingTime_r, std::int32_t f_fd) noexcept
{
    f_remainingTime_r = -1;
    /* RULECHECKER_comment(1:0,5:0, check_bitop_recast, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,4:0, check_bitop_type, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,3:0, check_plain_char_operator, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,2:0, check_underlying_signedness_conversion, "Linux-only constant from external interface", true_no_defect) */
    std::int32_t result =
        DeviceIf::ioctl(f_fd, static_cast<DeviceIf::IoctlRequestType>(WDIOC_GETTIMELEFT), &f_remainingTime_r);
    if (result < 0)
    {
        return -1;
    }

#ifndef __QNXNTO__
    f_remainingTime_r = secToMs(f_remainingTime_r);
#endif
    return 0;
}

bool WatchdogImpl::setTimeout(std::int32_t f_fd, std::uint16_t f_timeoutInMs) const noexcept
{
#ifndef __QNXNTO__
    std::int32_t timeout = static_cast<std::int32_t>(msToSec(f_timeoutInMs));
    std::int32_t timeoutBefore = timeout;
    /* RULECHECKER_comment(1:0,4:0, check_bitop_recast, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,3:0, check_bitop_type, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,2:0, check_plain_char_operator, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,1:0, check_underlying_signedness_conversion, "Linux-only constant from external interface", true_no_defect) */
    std::int32_t result = DeviceIf::ioctl(f_fd, static_cast<DeviceIf::IoctlRequestType>(WDIOC_SETTIMEOUT), &timeout);
    timeout = secToMs(timeout);
    timeoutBefore = secToMs(timeoutBefore);
#else
    // cast is save since int32 is bigger than uint16
    std::int32_t timeout = static_cast<std::int32_t>(f_timeoutInMs);
    std::int32_t timeoutBefore = timeout;
    std::int32_t result = DeviceIf::ioctl(f_fd, WDIOC_SETTIMEOUT, &timeout);
#endif
    // The timeout value may have been altered to the nearest timeout that is supported,
    // if the given timeout is not supported.
    const bool isSuccessful = ((result >= 0) && (timeoutBefore == timeout));
    if (!isSuccessful)
    {
        const ara::core::String msg =
            "Watchdog: Setting watchdog timeout value failed. Wanted timeout: " + std::to_string(timeoutBefore) +
            "ms, returned timeout: " + std::to_string(timeout) + "ms, ioctl result: " + std::to_string(result);
        logger.logMessage(logging::ELogType::debug, msg);
    }
    return isSuccessful;
}

bool WatchdogImpl::enableDevice(WatchdogDevice& f_state_r) const noexcept
{
    assert(f_state_r.fileDescriptor == -1);  // this should always be true
    f_state_r.fileDescriptor = DeviceIf::open(f_state_r.config.fileName.c_str(), O_WRONLY);
    bool isSuccess{true};

    if (f_state_r.fileDescriptor >= 0)
    {
        std::int32_t configuredTimeout;
        std::int32_t result = getConfiguredTimeout(configuredTimeout, f_state_r.fileDescriptor);
        ara::core::String statusMessage;

        if (result >= 0)
        {
            statusMessage = "Watchdog: Current watchdog (" + f_state_r.config.fileName +
                                ") timeout is " + ara::core::to_string(configuredTimeout) + "ms";
            logger.logMessage(logging::ELogType::inform, statusMessage);
        }
        else
        {
            logger.logMessage(logging::ELogType::error, "Watchdog: Getting watchdog (" + f_state_r.config.fileName +
                                                                ") timeout failed.");
            isSuccess = false;
        }

        if (isSuccess)
        {
            isSuccess = updateTimeout(f_state_r, configuredTimeout);
        }

        if (isSuccess)
        {
            if (!setEnableCardOption(f_state_r.fileDescriptor))
            {
                logger.logMessage(logging::ELogType::error,
                        "Watchdog: Enabling watchdog (" + f_state_r.config.fileName +
                        ") with option WDIOS_ENABLECARD failed.");
                isSuccess = false;
            }
        }
    }
    else
    {
        isSuccess = false;
    }
    return isSuccess;
}

bool WatchdogImpl::updateTimeout(WatchdogDevice& f_state_r, std::int32_t f_configuredTimeoutOld) const noexcept
{
    bool isSetTimeout{true};
    bool isSuccess{true};
    ara::core::String statusMessage;

    if (f_configuredTimeoutOld != static_cast<int32_t>(f_state_r.config.timeoutMax))
    {
        std::int32_t remainingTime;
        std::int32_t result;
        result = getRemainingTime(remainingTime, f_state_r.fileDescriptor);
        if (result >= 0)
        {
            statusMessage = "Watchdog: Remaining time for watchdog (" + f_state_r.config.fileName + ") is " +
                                ara::core::to_string(remainingTime) + "ms";
            logger.logMessage(logging::ELogType::inform, statusMessage);
        }
        else
        {
            logger.logMessage(logging::ELogType::error, 
                        "Watchdog: Getting remaining time for watchdog (" + f_state_r.config.fileName + ") failed.");
            isSuccess = false;
        }
    }
    else
    {
        logger.logMessage(logging::ELogType::inform, 
                        "Watchdog: Provided and current watchdog (" + f_state_r.config.fileName +
                        ") timeouts are same.");
        isSetTimeout = false;
    }

    if (isSuccess && isSetTimeout)
    {
        if (setTimeout(f_state_r.fileDescriptor, f_state_r.config.timeoutMax))
        {
            statusMessage.clear();
            statusMessage = "Watchdog: Watchdog (" + f_state_r.config.fileName + ") is configured with timeout = " +
                                ara::core::to_string<unsigned>(
                                static_cast<uint32_t>(f_state_r.config.timeoutMax)) + "ms";
            logger.logMessage(logging::ELogType::inform, statusMessage);
        }
        else
        {
            logger.logMessage(logging::ELogType::error, "Watchdog: Setting watchdog (" + f_state_r.config.fileName +
                            ") timeout failed.");
            isSuccess = false;
        }
    }
    return isSuccess;
}

bool WatchdogImpl::disableDevice(WatchdogDevice& f_watchdogDevice_r) noexcept
{
    if ((f_watchdogDevice_r.fileDescriptor < 0) || (!f_watchdogDevice_r.config.canBeDeactivated))
    {
        return false;
    }

    if (f_watchdogDevice_r.config.needsMagicClose)
    {
        (void)DeviceIf::write(f_watchdogDevice_r.fileDescriptor, kMagicCloseChar, static_cast<size_t>(2));
    }
    std::int32_t option = WDIOS_DISABLECARD;
    /* RULECHECKER_comment(1:0,5:0, check_bitop_recast, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,4:0, check_bitop_type, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,3:0, check_plain_char_operator, "Linux-only constant from external interface", true_no_defect) */
    /* RULECHECKER_comment(1:0,2:0, check_underlying_signedness_conversion, "Linux-only constant from external interface", true_no_defect) */
    (void)DeviceIf::ioctl(f_watchdogDevice_r.fileDescriptor, static_cast<DeviceIf::IoctlRequestType>(WDIOC_SETOPTIONS),
                          &option);
    (void)DeviceIf::close(f_watchdogDevice_r.fileDescriptor);
    f_watchdogDevice_r.fileDescriptor = -1;
    return true;
}

bool WatchdogImpl::hasValidTimeout(const DeviceConfig& f_config_r) noexcept
{
    const bool validRange =
        (f_config_r.timeoutMax >= kTimeoutMinMillis) && (f_config_r.timeoutMax <= kTimeoutMaxMillis);
    const bool validResolution = (f_config_r.timeoutMax % kTimeoutResolution == 0U);
    return validRange && validResolution;
}

bool WatchdogImpl::deviceAlreadyConfigured(const DeviceConfig& f_config_r) const noexcept
{
    for (const auto& device : watchdogDevices)
    {
        if (device.config.fileName == f_config_r.fileName)
        {
            return true;
        }
    }
    return false;
}

bool WatchdogImpl::isValidDeviceConfig(const DeviceConfig& f_config_r, std::int64_t f_cycleTimeInNs) const noexcept
{
    if (deviceAlreadyConfigured(f_config_r))
    {
        return false;
    }

    if (!hasValidTimeout(f_config_r))
    {
        ara::core::String errMsg = "Watchdog: Invalid timeout configuration of [" +
                                   std::to_string(static_cast<unsigned>(f_config_r.timeoutMin)) + "," +
                                   std::to_string(static_cast<unsigned>(f_config_r.timeoutMax)) + "]\n" +
                                   " Valid interval range is [" +
                                   std::to_string(static_cast<unsigned>(kTimeoutMinMillis)) + "," +
                                   std::to_string(static_cast<unsigned>(kTimeoutMaxMillis)) + "]";
        logger.logMessage(logging::ELogType::error, errMsg);
        return false;
    }

    if (!validateTimeoutWithCycleTime(f_cycleTimeInNs, f_config_r))
    {
        ara::core::String errMsg = "Watchdog: The watchdog device " + f_config_r.fileName +
                                   " cannot be triggered in time with a configured cycle time of " +
                                   std::to_string(f_cycleTimeInNs) + "ns";
        logger.logMessage(logging::ELogType::error, errMsg);
        return false;
    }

    return true;
}

bool WatchdogImpl::validateTimeoutWithCycleTime(std::int64_t f_cycleTimeInNs, const DeviceConfig& f_config_r) noexcept
{
    return (static_cast<int64_t>(f_config_r.timeoutMax) >= (f_cycleTimeInNs / 1000000 /*ns per ms*/));
}

#ifdef __CTC__
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ANNOTATION This function cannot be covered in tests as it implements an infinite loop.
#    pragma CTC SKIP
#endif
/* RULECHECKER_comment(1:0,1:0, check_member_function_missing_static, "Intentionally not static for testing", true_no_defect) */
void WatchdogImpl::waitForever() const noexcept
{
    // This code cannot be covered in tests, as it blocks execution forever
    const timers::OsClockInterface clock;
    struct timespec sleeptime;
    sleeptime.tv_sec = 1;
    sleeptime.tv_nsec = 0;
    while (true)
    {
        (void)clock.clockNanosleep(CLOCK_MONOTONIC, 0, &sleeptime, NULL);
    }
}
#ifdef __CTC__
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ENDSKIP
#endif
}  // namespace watchdog
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
