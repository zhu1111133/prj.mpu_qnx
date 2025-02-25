/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_logcat.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks

#include "threadhelper.hpp"
#include <iostream>
#include <thread>
#include <atomic>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>
#include <algorithm>

using namespace std;

std::atomic<bool> g_readingLog{false};
std::thread g_remoteLogThread{};

void printRemoteLog()
{
    // Define the logger_entry structure inside the function
    struct logger_entry
    {
        uint16_t len;    // Length of the payload
        uint16_t __pad;  // 2 bytes of padding
        int32_t pid;     // Process ID
        int32_t tid;     // Thread ID
        int32_t sec;     // Seconds since Epoch
        int32_t nsec;    // Nanoseconds
        char msg[0];     // Payload (log message)
    };
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("OTALog");
    g_readingLog.store(true);

    std::cout << "------------- START OF OTA LOG -------------" << std::endl;
    const char* log_device = "/dev/log_main";
    int fd = open(log_device, O_RDONLY | O_NONBLOCK);

    if (fd < 0) {
        std::cerr << "Failed to open " << log_device << ": " << strerror(errno) << std::endl;
        return;
    }

    while (g_readingLog.load()) {
        // Create a buffer large enough to hold the maximum possible log entry
        char buffer[5 * 1024];
        ssize_t bytesRead = read(fd, buffer, sizeof(buffer));
        if (bytesRead < 0) {
            // interrupted system call or resource temporarily unavailable, break this while loop and try select loop again
            if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK) {
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                std::cerr << "george XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX errorno " << log_device << ": " << strerror(errno) << std::endl;
                continue;
            }
            else {
                std::cerr << "Error reading from " << log_device << ": " << strerror(errno) << std::endl;
                break;
            }
        }
        else if (bytesRead == 0) {
            // log_main should never have EOF
            std::cerr << "Error reading from " << log_device << ": Unexpected EOF!" << std::endl;
            break;
        }
        else {
            // Cast the buffer to a logger_entry structure
            logger_entry* entry = reinterpret_cast<logger_entry*>(buffer);
            // Ensure that we only print valid entries
            if (static_cast<uint64_t>(bytesRead) < sizeof(logger_entry) || static_cast<uint64_t>(bytesRead) < entry->len + sizeof(logger_entry)) {
                std::cerr << "Invalid log entry received! " << log_device << std::endl;
                break;
            }
            // Convert the message to a string for checking
            std::string message(entry->msg, entry->len);
            // Check if the message contains "[OTA_", for example "[OTA_INFO]" "[OTA_DEBUG]" etc.
            if (message.find("[OTA_") != std::string::npos) {
                // Remove all non-printable characters
                message.erase(std::remove_if(message.begin(), message.end(), [](unsigned char c) { return !std::isprint(c); }),
                              message.end());
                // Remove trailing newline characters
                if (!message.empty() && (message.back() == '\n' || message.back() == '\r')) {
                    message.erase(message.size() - 1);  // Remove '\n' or '\r'
                }
                std::cout << message << std::endl;
            }
        }
    }
    close(fd);
    std::cout << "------------- END OF OTA LOG -------------" << std::endl;
}

void startRemoteLogThread()
{
    if (g_readingLog.load()) {
        std::cout << "reading log thread is running" << std::endl;
        return;
    }
    g_remoteLogThread = std::thread(&printRemoteLog);
}

void stopRemoteLogThread()
{
    std::cout << "Stopping OTA LOG thread" << std::endl;
    g_readingLog.store(false);
    if (g_remoteLogThread.joinable()) {
        g_remoteLogThread.join();
    }
    std::cout << "Stop OTA LOG thread done" << std::endl;
}

int main(int argc, char* argv[])
{
    int seconds = std::stoi(argv[1]);
    startRemoteLogThread();
    sleep(seconds);
    stopRemoteLogThread();
    return 0;
}