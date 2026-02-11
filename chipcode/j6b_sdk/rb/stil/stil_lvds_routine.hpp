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

/// @file		stil_lvds_routine.hpp
/// @brief		STIL LVDS routine application
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version	1.0
/// @remarks

/// ==============================================================================
/// Includes and declarations
#ifndef STIL_LVDS_ROUTINE_HPP
#define STIL_LVDS_ROUTINE_HPP

#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <getopt.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <list>
#include <string>

#define ROUTINE_NAME            "stil_lvds_routine"
#define ROUTINE_ID              0x51
#define ROUTINE_VERSION_MAJOR   0
#define ROUTINE_VERSION_MINOR   0
#define ROUTINE_VERSION_PATCH   1
#define ROUTINE_COMMIT_ID       "5d137a4a"
#define ROUTINE_TIMEOUT_MS      10000   // 10 seconds  

/// Macros
#define pr_fmt(fmt)		    "[" ROUTINE_NAME "] " fmt
#define pr_raw(fmt, ...)	fprintf(stdout, fmt, ##__VA_ARGS__)
#define pr_info(fmt, ...)	fprintf(stdout, pr_fmt(fmt), ##__VA_ARGS__)
#define pr_err(fmt, ...)	fprintf(stderr, pr_fmt(fmt), ##__VA_ARGS__)

#define pr_r(fmt)		    "response:" fmt
#define pr_resp(fmt, ...)	fprintf(stdout, pr_r(fmt), ##__VA_ARGS__)

char response_buffer[4096] = {0};   // ToDo: make dynamic

volatile bool keep_running = true;
uint8_t service_id;
char* request;
uint32_t request_len;
char* response = response_buffer;
uint32_t response_len;

// service object
class StilService {

    public:

    uint8_t id;
    std::string description;
    const char* request;
    size_t equest_len;
    char* response;
    size_t response_len;
    bool* result;
    
    void (*handler)(const char* request, uint32_t request_len, char* response, uint32_t* response_len, bool* result);

};


void service_0x01(const char* request, uint32_t request_len, char* response, uint32_t* response_len, bool* result);

std::vector<StilService> services = {
    // ADD SERVICES HERE
    StilService{.id = 0x01, .handler = service_0x01},
    StilService{.id = 0x02},
    StilService{.id = 0x03}
};

struct request_t {
    uint8_t id;
    uint8_t* parameters;
};

#endif // STIL_LVDS_ROUTINE_HPP
