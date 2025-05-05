#pragma once
#include <cstdio>
#include <ctime>
#include <cstdarg>

enum LogLevel
{
    LOG_DEBUG,
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR
};

#define CURRENT_LOG_LEVEL LOG_DEBUG

#define ENABLE_LOGGING    0 // Set to 0 to disable logging, 1 to enable

inline const char* getCurrentTime()
{
    static char buffer[64];
    std::time_t now = std::time(nullptr);
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return buffer;
}

#define LOG(level, format, ...)                                                                                        \
    do                                                                                                                 \
    {                                                                                                                  \
        if (ENABLE_LOGGING && (level >= CURRENT_LOG_LEVEL))                                                            \
        {                                                                                                              \
            const char* levelStr = "";                                                                                 \
            switch (level)                                                                                             \
            {                                                                                                          \
            case LOG_DEBUG:                                                                                            \
                levelStr = "DEBUG";                                                                                    \
                break;                                                                                                 \
            case LOG_INFO:                                                                                             \
                levelStr = "INFO";                                                                                     \
                break;                                                                                                 \
            case LOG_WARN:                                                                                             \
                levelStr = "WARN";                                                                                     \
                break;                                                                                                 \
            case LOG_ERROR:                                                                                            \
                levelStr = "ERROR";                                                                                    \
                break;                                                                                                 \
            default:                                                                                                   \
                levelStr = "UNKNOWN";                                                                                  \
                break;                                                                                                 \
            }                                                                                                          \
            fprintf(stderr, "[%s] [%s] " format "\n", getCurrentTime(), levelStr, ##__VA_ARGS__);                      \
        }                                                                                                              \
    } while (0)

#define LOG_DEBUG(format, ...) LOG(LOG_DEBUG, format, ##__VA_ARGS__)
#define LOG_INFO(format, ...) LOG(LOG_INFO, format, ##__VA_ARGS__)
#define LOG_WARN(format, ...) LOG(LOG_WARN, format, ##__VA_ARGS__)
#define LOG_ERROR(format, ...) LOG(LOG_ERROR, format, ##__VA_ARGS__)
