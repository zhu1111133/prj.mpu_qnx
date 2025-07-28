// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef COM_UTILS_LOGGER_HPP
#define COM_UTILS_LOGGER_HPP

#include "ara/log/logger.h"

namespace com
{
namespace utils
{
/**
 * @brief Simple support class to create a logging instance singleton
 *
 * @TODO: This creates a single instance per process. Does the user know it will get a logger object? Is it configurable?
 */
class Logger
{
public:
    /**
     * @brief Construct a new Logger object
     */
    Logger(ara::core::StringView ctxId, ara::core::StringView ctxDescription);

    /**
     * @brief Returns the Com logger.
     */
    ara::log::Logger& get();

    /**
     * @brief Static call to get a single static logger instance, which is instantiated once.
     *
     * @param ctxId             Context ID
     * @param ctxDescription    Context description
     * @return ara::log::Logger& A usable Logger instance.
     */
    static ara::log::Logger& GetInstance(
        ara::core::StringView ctxId          = ara::core::StringView("COM"),
        ara::core::StringView ctxDescription = ara::core::StringView("Logger for COM Libraries"));

private:
    /** @brief Com logger. */
    ara::log::Logger& comLogger_;
};

} // namespace utils
} // namespace com

#endif // COM_UTILS_LOGGER_HPP
