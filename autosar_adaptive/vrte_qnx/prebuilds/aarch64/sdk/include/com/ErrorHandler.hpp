/// Copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef COM_ERRORHANDLER_HPP
#define COM_ERRORHANDLER_HPP

#include "ara/core/abort.h"
#include "ara/core/error_code.h"

#include <iostream>

namespace com
{
/**
 * @brief Class to receive errors and act upon them.
 *
 * This is a (first) wrapper to decide an action to be taken, once
 * an error has been detected. It is currently used to exit the
 * program in case of critical errors in normal code.
 */
class ErrorHandler
{
public:
    /**
     * @brief Callback for a critical error.
     *
     * The intent of this function is to have a hook for handling
     * critical errors. We currently print a description message and then
     * shut down the process.
     *
     * @param description Some textual description of ther error.
     */
    [[noreturn]] static void CriticalError(const char* description)
    {
        ara::core::Abort(description);
    }

    /**
     * @brief Callback for a critical error that takes an error code.
     *
     * @param errorCode Code describing the error.
     */
    [[noreturn]] static void CriticalError(ara::core::ErrorCode errorCode)
    {
        CriticalError(errorCode.Domain().Message(errorCode.Value()));
    }
};

} // namespace com

#endif // COM_ERRORHANDLER_HPP
