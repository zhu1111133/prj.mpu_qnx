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

/// @file		stil_main_service.hpp
/// @brief		STIL main service application
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version	1.0
/// @remarks

/// ==============================================================================
/// Includes and declarations
#ifndef STIL_MAIN_SERVICE_HPP
#define STIL_MAIN_SERVICE_HPP

#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <getopt.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <future>
#include <iostream>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <vector>
#include <sstream>
#include <sys/stat.h>
#include <array>
#include <thread>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <iomanip>

#include "camera_gpio.h"
#include "camera_i2c.h"

#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"

#include "shared_memory.hpp"

#define DEFAULT_SHM_REQ_BUFFER_NAME "/stil_req_buffer"
#define DEFAULT_SHM_RES_BUFFER_NAME "/stil_res_buffer"
#define DEFAULT_SHM_BUFFER_SIZE (size_t)1024*5  // 5kB

// start message struct
typedef struct __attribute__((packed))
{
    uint32_t    length;
    uint32_t    crc32;
    uint8_t     payload[1];
} ipc_start_msg_t;



#endif // STIL_MAIN_SERVICE_HPP
