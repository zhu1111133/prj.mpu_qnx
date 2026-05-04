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
#include <iostream>
#include <fstream>
#include <vector>
#include "shared_memory.hpp"

#define DEFAULT_SHM_REQ_BUFFER_NAME "/stil_req_buffer"
#define DEFAULT_SHM_RES_BUFFER_NAME "/stil_res_buffer"
#define DEFAULT_SHM_BUFFER_SIZE (size_t)1024*12000  // 12MB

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

#define pr_slog2_info(fmt, ...)	    pr_slog(0, SLOG2_INFO, fmt, ##__VA_ARGS__)
#define pr_slog2_err(fmt, ...)	    pr_slog(0, SLOG2_ERROR, fmt, ##__VA_ARGS__)
#define pr_slog2_warn(fmt, ...)	    pr_slog(0, SLOG2_WARNING, fmt, ##__VA_ARGS__)
#define pr_slog2_debug(fmt, ...)    pr_slog(0, SLOG2_DEBUG1, fmt, ##__VA_ARGS__)

void slog2Init();
timespec getFutureTime(uint32_t timeout_ms);
timespec getTime();
uint8_t* getShmBuff(const char* name, size_t size);
bool readFile2Buffer(const std::string& filename, uint8_t* data, size_t* size);
bool writeBuffer2File(const std::string& filename, const uint8_t* data, size_t size);

struct buffer{
    uint8_t* data;
    uint32_t len; 
};

struct version_info{
    uint8_t major;
    uint8_t minor;
    uint8_t patch;
    std::string commitId;
    std::string compDate;
    std::string compTime;
};

struct variant_info{
    std::string hardware;
    std::string soc;
};
#endif // STIL_GLOBAL_HPP
