//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// This file is property of ETAS GmbH and DENSO CORPORATION. Any unauthorized copy,
// use or distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=================================================================================

#include <csignal>
#include <thread>
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
// Logging for QNX
#if (defined(__QNX__) || defined(__QNXNTO__))
#include <sys/slog2.h>

volatile std::atomic<bool> gSignalStatus{false};
void signal_handler( int signal ) { gSignalStatus = ( signal == SIGTERM ); }

#elif __linux__
#include <syslog.h>
#else
#error Underlying platform not specified
#endif  // (defined(__QNX__) || defined(__QNXNTO__))


extern char *__progname;

int main(int argc, char** argv)
{
    (void)argc;
    (void)argv;

#ifdef __linux__
    openlog(__progname, LOG_CONS | LOG_NDELAY, LOG_DAEMON);
#else
    slog2_buffer_set_config_t buffer_config;
    slog2_buffer_t buffer_handle[2];

    buffer_config.buffer_set_name = __progname;
    buffer_config.num_buffers = 2;
    buffer_config.verbosity_level = SLOG2_INFO;
    buffer_config.buffer_config[0].buffer_name = "hi_rate_logging";
    buffer_config.buffer_config[0].num_pages = 7;
    buffer_config.buffer_config[1].buffer_name = "lo_rate_logging";
    buffer_config.buffer_config[1].num_pages = 1;

    if (-1 == slog2_register( &buffer_config, buffer_handle, 0))
    {
        std::cerr << "Error registering slogger2 buffer!" << "\n";
        return EXIT_FAILURE;
    }
#endif

#ifdef __linux__
    syslog(LOG_INFO, "This is system log info.");
    syslog(LOG_NOTICE, "This is system log notice.");
#else
    slog2c(buffer_handle[0], 0, SLOG2_INFO, "This is system log info.");
    slog2c(buffer_handle[1], 0, SLOG2_NOTICE, "This is system log notice.");
#endif

    // pause system logger application. Pytest will resume the application later.
    getc(stdin);

#ifdef __linux__
    syslog(LOG_INFO, "This is system log info [AFTER pause].");
    syslog(LOG_NOTICE, "This is system log notice [AFTER pause].");
#else
    slog2c(buffer_handle[0], 0, SLOG2_INFO, "This is system log info [AFTER pause].");
    slog2c(buffer_handle[1], 0, SLOG2_NOTICE, "This is system log notice [AFTER pause].");
#endif

    return 0;
}
