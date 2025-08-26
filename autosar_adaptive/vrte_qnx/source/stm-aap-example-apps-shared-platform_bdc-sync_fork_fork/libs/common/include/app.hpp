//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      app.hpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#ifndef APP_HPP_INCLUDED
#define APP_HPP_INCLUDED

#include <chrono>
#include <functional>
#include <string>

/// @brief Text-Application Helper Class
///
/// This class collects all tasks, that an STM test application has to perform
/// on startup and shutdown.
class CApp
{
public:
    /// @brief Constructor
    ///
    /// The application name is used in ara::Runtime::GetInstance() and is prefixed
    /// to all traces of init() and deinit().
    ///
    /// @param f_name     Application name
    /// @param f_traceId  Application ID for DLT traces
    CApp(const std::string& f_name, const std::string& f_traceId);

    /// @brief Initialize application
    ///
    /// @return         true on success
    bool init();

    /// @brief Wait for SIGTERM to arrive at this process.
    void waitForSigterm();

    /// @brief Call function until SIGTERM is received.
    ///
    /// @param f_function       Function to call in a loop
    /// @param f_sleep          Time to wait between function calls
    void execUntilSigterm(std::function<void(void)> f_function, std::chrono::milliseconds f_sleep);

    /// @brief De-initialize application.
    ///
    /// @return         EXIT_FAILURE or EXIT_SUCCESS
    int deinit();

private:
    std::string m_name;
    std::string m_traceId;
};

#endif  // APP_HPP_INCLUDED
