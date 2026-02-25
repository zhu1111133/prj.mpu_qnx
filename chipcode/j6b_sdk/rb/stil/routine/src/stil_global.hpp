/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2026 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file		stil_global.hpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version	1.0
/// @remarks

/// ==============================================================================
/// Includes and declarations
#ifndef STIL_GLOBAL_HPP
#define STIL_GLOBAL_HPP

#include <sys/slog2.h>
#include <ctime>
#include <cstdint>
#include <string>
#include "shared_memory.hpp"

// Print macros
#define pr_fmt(fmt)         "[stil_routine] " fmt
#define pr_raw(fmt, ...)	fprintf(stdout, fmt, ##__VA_ARGS__)
#define pr_info(fmt, ...)	fprintf(stdout, pr_fmt(fmt), ##__VA_ARGS__)

// Slog2 macros
extern slog2_buffer_t slog2_buff;  // slogger2 buffer declared in the cpp
#define SLOG2_BUFFER_SIZE 1024
#define pr_slog(code, sev, fmt, ...) \
    do { \
        char __buf[SLOG2_BUFFER_SIZE]; \
        snprintf(__buf, SLOG2_BUFFER_SIZE, pr_fmt(fmt), ##__VA_ARGS__); \
        slog2f(slog2_buff, code, sev, __buf); \
    } while (0)

#define pr_slog2_info(fmt, ...)	pr_slog(0, SLOG2_INFO, fmt, ##__VA_ARGS__)
#define pr_slog2_err(fmt, ...)	pr_slog(0, SLOG2_ERROR, fmt, ##__VA_ARGS__)
#define pr_slog2_warn(fmt, ...)	pr_slog(0, SLOG2_WARNING, fmt, ##__VA_ARGS__)
#define pr_slog2_debug(fmt, ...)	pr_slog(0, SLOG2_DEBUG1, fmt, ##__VA_ARGS__)

void slog2_init();
timespec get_future_time(uint32_t timeout_ms);
timespec get_time();
uint8_t* get_shm_buff(const char* name, size_t size);

struct buffer{
    uint8_t* data;
    uint32_t len; 
};

struct version_info {
    uint8_t major;
    uint8_t minor;
    uint8_t patch;
    std::string commit_id;
};

#endif // STIL_GLOBAL_HPP
