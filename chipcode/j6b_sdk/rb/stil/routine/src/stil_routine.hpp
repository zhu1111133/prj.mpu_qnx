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

/// @file		stil_routine.hpp
/// @brief		STIL routine
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version	1.0
/// @remarks

#ifndef STIL_ROUTINE_HPP
#define STIL_ROUTINE_HPP

#include "stil_global_errors.hpp"
#include "shared_memory.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cerrno> // For ETIMEDOUT, EOK
#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <getopt.h>
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/slog2.h>

#define DEFAULT_SHM_REQ_BUFFER_NAME "/stil_req_buffer"
#define DEFAULT_SHM_RES_BUFFER_NAME "/stil_res_buffer"
#define DEFAULT_SHM_BUFFER_SIZE (size_t)1024*5  // 5kB
#define DEFAULT_TIMEOUT_MS 5000  // 5 seconds

// Print macros
#define pr_fmt(fmt)         "[stil_routine] " fmt
#define pr_raw(fmt, ...)	fprintf(stdout, fmt, ##__VA_ARGS__)
#define pr_info(fmt, ...)	fprintf(stdout, pr_fmt(fmt), ##__VA_ARGS__)


// Slog2 macros
slog2_buffer_t slog2_buff;  // slogger2 buffer 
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

class StilRequest {
public:
    StilRequest();
    void init(uint8_t* buffer, uint32_t buffer_len = DEFAULT_SHM_BUFFER_SIZE); 
    uint8_t     serviceId;
    buffer      params;
private:
    uint8_t*    rawData;
    uint32_t    rawDataLen;
};

class StilResponse {
public:
    StilResponse();
    void init(uint8_t* buffer, uint32_t buffer_len = DEFAULT_SHM_BUFFER_SIZE);    
    void set_status_code(StilGlobalErrors code);
    void append_params(buffer params);
    StilGlobalErrors statusCode;
    buffer      params;
private:
    uint8_t*    rawData;
    uint32_t    rawDataLen;
    uint32_t    rawDataMaxLen;
};

// Service object
class StilService {
public:    

    #pragma pack(push, 1)
    struct reqParams_t{
        uint32_t dataLen;
        uint8_t data[1];
    } reqParams;

    struct resParams_t{
        uint32_t dataLen;
        uint8_t data[1];
    } resParams;
    #pragma pack(pop)

    uint8_t id;   
    std::string description;
    StilGlobalErrors statusCode;
    
    void run(const StilRequest* req, StilResponse* res);

private:
    bool getReqParams(const StilRequest* req, buffer* rawData = nullptr);
    bool setResParams(StilResponse* res, buffer* pr_raw = nullptr);
};

// Thread argument structure
struct thread_args {
    StilService* service_ptr;
    StilRequest* req;
    StilResponse* res;
};


// StilRoutine class
class StilRoutine {

public:
    StilRoutine();
    int run(int argc, char* argv[]);
    std::vector<StilService> services;

    // Parameters
    std::string name = "<routine name>";
    uint8_t id = 0x00;
    version_info version = {0, 0, 0, "<commit id>"};
    uint32_t timeout_ms = DEFAULT_TIMEOUT_MS;
    StilRequest request;
    StilResponse response;
    
private:
    // Base methods
    void print_usage();
    void print_version_info();
    bool parse_options(int32_t argc, char *argv[]);

    // Static callback methods
    static void signal_handler(int signum);
    static void* service_wrapper(void* arg);

    // Variables
    const char* req_buff_name = DEFAULT_SHM_REQ_BUFFER_NAME;
    const char* res_buff_name = DEFAULT_SHM_RES_BUFFER_NAME;
    uint32_t req_buff_size = DEFAULT_SHM_BUFFER_SIZE;
    uint32_t res_buff_size = DEFAULT_SHM_BUFFER_SIZE;
    uint8_t service_id;
    
    static volatile bool keep_running;
    static StilRoutine* routine_instance;
};

#endif // STIL_ROUTINE_HPP