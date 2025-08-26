/*
 * CryptoLog.hpp
 *
 *  Created on: Nov 14, 2019
 *      Author: silvi
 */

#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_UTIL_CRYPTOLOG_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_UTIL_CRYPTOLOG_HPP_

#include <chrono>
#include <cstring>
#include <iostream>
#include <sstream>
#include <thread>

#include "BytesUtil.hpp"
#include "ara/core/string_view.h"

#ifndef __UT__

namespace api
{
namespace utils
{
inline const char* Filename(ara::core::StringView filepath)
{
    const auto n = ara::core::StringView::npos;
    auto first = filepath.find_last_of('/');
    if (first == n)
    {
        return filepath.data();
    }
    auto second = filepath.find_last_of('/', first - 1U);
    if (second == n)
    {
        return filepath.data() + first + 1;
    }
    return filepath.data() + second + 1;
}
} // namespace utils
} // namespace api
#endif

#ifdef __UT__
    #define __FILENAME__ "none"
#else
    #define __FILENAME__ api::utils::Filename(ara::core::StringView{__FILE__})
#endif

// Before using LOG_INFO and LOG_ERROR in a function add this DEF_FUN_TRACE
#define DEF_FUN_LOG api::utils::CryptoLog Log;

#define CLOG(level, fmt, ...)                                     \
    static_cast<void>(printf(level "|%zx|%s:%d|" fmt "\n",        \
                             static_cast<size_t>(pthread_self()), \
                             __FILENAME__,                        \
                             __LINE__,                            \
                             ##__VA_ARGS__))

#ifdef RELEASE_PRINT
    #define LOG_INFO(...)
    #define CLOG_INFO(...)
    #define CLOG_HEX(...)
#else
    #define LOG_INFO(...) Log.logInfo(__LINE__, __FILENAME__, __VA_ARGS__)

    #define CLOG_INFO(fmt, ...) CLOG("INFO", fmt, ##__VA_ARGS__)
    #define CLOG_HEX(ptr, len) \
        CLOG_INFO("hexdump: %zu, %s", len, api::utils::bytes::toHex(ptr, len).c_str())
#endif

#define LOG_ERROR(...) Log.logError(__LINE__, __FILENAME__, __VA_ARGS__)
#define CLOG_ERROR(fmt, ...) CLOG("ERROR", fmt, ##__VA_ARGS__)

namespace api
{
namespace utils
{
/*
 * Logging the output
 * For the time being this is pushed into standard output,
 * but it can be rerouted into a file
 * How to use:
 * Set the macro DEF_FUN_LOG at the beginning of the function and start using
 * LOG_INFO or LOG_ERROR
 * TODO:
 * - to use its own thread for logging with lower priority
 * - Log level implementation
 */
class CryptoLog
{
public:
    template<typename... Args>
    void logInfo(int line, const char* fileName, Args&&... args)
    {
        log("INFO", line, fileName, std::forward<Args>(args)...);
    }

    template<typename... Args>
    void logError(int line, const char* fileName, Args&&... args)
    {
        log("ERROR", line, fileName, std::forward<Args>(args)...);
    }

private:
    static void logArgs()
    {
    }

    template<typename First, typename... Rest>
    void logArgs(First&& first, Rest&&... rest)
    {
        std::cout << std::forward<First>(first);
        logArgs(std::forward<Rest>(rest)...);
    }

    template<typename... Args>
    void log(const char* type, int line, const char* fileName, Args&&... args)
    {
        std::cout << type << "|" << std::hex << std::this_thread::get_id() << std::dec << "|"
                  << fileName << ":" << line << "|";
        logArgs(std::forward<Args>(args)...);
        std::cout << '\n';
    }
};

} // namespace utils
} // namespace api

#endif /* LIBS_SRC_CRYPTO_API_INCLUDE_UTIL_CRYPTOLOG_HPP_ */
