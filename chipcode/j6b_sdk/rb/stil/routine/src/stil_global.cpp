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

/// @file		stil_global.cpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version	1.0
/// @remarks

#include "stil_global.hpp"

slog2_buffer_t slog2_buff = nullptr;
/// @brief Initialize the slogger2 buffer set for this routine
void slog2_init()
{   
    slog2_buffer_set_config_t buffer_config;

    buffer_config.buffer_set_name = "stil_routine";
    buffer_config.num_buffers = 1;
    buffer_config.verbosity_level = SLOG2_DEBUG1;
    buffer_config.buffer_config[0].buffer_name = "debug_info";
    buffer_config.buffer_config[0].num_pages = 8;

    if (slog2_register(&buffer_config, &slog2_buff, 0) == -1) {
        pr_info("Error registering slogger2 buffer set!\n");
    }
}

timespec get_time() {
    timespec ts = {0, 0};
    clock_gettime(CLOCK_REALTIME, &ts);
    return ts;
}

timespec get_future_time(uint32_t timeout_ms) {
    timespec ts = {0, 0};
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += timeout_ms / 1000;
    ts.tv_nsec += (timeout_ms % 1000) * 1000000;
    // Handle overflow
    ts.tv_sec += ts.tv_nsec / 1000000000;
    ts.tv_nsec %= 1000000000;
    return ts;
}

/// @brief Get the shared memory buffer address by name
/// @param name  The name of the shared memory buffer
/// @param size  The size of the shared memory buffer
/// @return  The pointer to the shared memory buffer, or nullptr if failed
uint8_t* get_shm_buff(const char* name, size_t size) {
    
    uint8_t* ptr = nullptr;
    // init shared memory with the given name and size
    SharedMemory shm(name, size);
    
    // open the shared memory
    if (!shm.open()) {
        pr_info("failed to open shared memory: %s\n", name);
        return nullptr;
    }
    ptr = (uint8_t*)shm.get_address();
    
    // Closed and unlinked by the creator of the shared memory, do not close or unlink here to keep the data available
    return ptr;
}
