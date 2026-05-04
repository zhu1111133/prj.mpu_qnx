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
void slog2Init()
{   
    slog2_buffer_set_config_t buffer_config;
    buffer_config.buffer_set_name = "stil";
    buffer_config.num_buffers = 1;
    buffer_config.verbosity_level = SLOG2_DEBUG1;
    buffer_config.buffer_config[0].buffer_name = "stil";
    buffer_config.buffer_config[0].num_pages = 8;

    if (slog2_register(&buffer_config, &slog2_buff, 0) == -1) {
        pr_slog2_err("Error registering slogger2 buffer set!");
    }
}

timespec getTime() {
    timespec ts = {0, 0};
    clock_gettime(CLOCK_REALTIME, &ts);
    return ts;
}

timespec getFutureTime(uint32_t timeout_ms) {
    timespec ts = {0, 0};
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += timeout_ms / 1000;
    ts.tv_nsec += (timeout_ms % 1000) * 1000000;
    // Handle overflow
    ts.tv_sec += ts.tv_nsec / 1000000000;
    ts.tv_nsec %= 1000000000;
    return ts;
}

uint8_t* getShmBuff(const char* name, size_t size) {
    
    uint8_t* ptr = nullptr;
    // init shared memory with the given name and size
    SharedMemory shm(name, size);
    
    // open the shared memory
    if (!shm.open()) {
        pr_slog2_err("Failed to open shared memory: %s", name);
        return nullptr;
    }
    ptr = (uint8_t*)shm.get_address();
    
    // Closed and unlinked by the creator of the shared memory, do not close or unlink here to keep the data available
    return ptr;
}

bool readFile2Buffer(const std::string& filename, uint8_t* data, size_t* size) {
    // Null pointer check
    if (data == nullptr || size == nullptr) {
        pr_slog2_err("Error: nullptr pointer parameter!");
        return false;
    }
    
    // Open file in binary mode
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    
    if (!file.is_open()) {
        pr_slog2_err("Failed to open file!(%s)", filename);
        return false;
    }
    
    // Get file size
    std::streamsize fileSize = file.tellg();
    file.seekg(0, std::ios::beg);
    
    if (fileSize <= 0) {
        pr_slog2_err("Empty file or size determination error!(%s)", filename);
        file.close();
        return false;
    }
 
    // Read data
    if (!file.read(reinterpret_cast<char*>(data), fileSize)) {
        pr_slog2_err("Error reading file!(%s)", filename);
        *size = 0;
        file.close();
        return false;
    }
    
    *size = static_cast<size_t>(fileSize);
    file.close();
    return true;
}

// Write byte array to file using uint8_t* pointer
bool writeBuffer2File(const std::string& filename, const uint8_t* data, size_t size) {
    // Null pointer check
    if (data == nullptr) {
        pr_slog2_err("Error: nullptr pointer parameter!");
        return false;
    }
    
    // Open file in binary write mode
    std::ofstream file(filename, std::ios::binary | std::ios::trunc);
    
    if (!file.is_open()) {
        pr_slog2_err("Failed to open file for writing!(%s)",filename);
        return false;
    }
    
    // Empty array check
    if (size == 0) {
        pr_slog2_err("Warning: Writing empty array!");
        file.close();
        return true;
    }
    
    // Write data
    if (!file.write(reinterpret_cast<const char*>(data), size)) {
        pr_slog2_err("Error writing to file!(%s)", filename);
        file.close();
        return false;
    }
    
    file.close();
    return true;
}
