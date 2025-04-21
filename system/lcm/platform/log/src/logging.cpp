#include <pthread.h>
#include "logging.hpp"

#include <cstring>  // std::strrchr()
#include <iostream>

namespace stm
{

CLogger::callback_t g_callback    = nullptr;
CLogger::LogLevel   g_minLogLevel = CLogger::LogLevel::Verbose;
std::mutex          g_callbackMutex;

std::string quote(const std::string& f_message)
{
    return "\"" + f_message + "\"";
}

std::string quote(const char* f_message)
{
    return quote(std::string(f_message));
}

void CLogger::Init(callback_t f_callback, LogLevel f_min)   /*PRQA S 2009*/
{
    const std::lock_guard<std::mutex> lock(g_callbackMutex);
    g_callback    = f_callback;
    g_minLogLevel = f_min;
}

CLogger::callback_t CLogger::GetCallback()
{
    const std::lock_guard<std::mutex> lock(g_callbackMutex);
    return g_callback;
}

CLogger::LogLevel CLogger::GetMinLogLevel()
{
    const std::lock_guard<std::mutex> lock(g_callbackMutex);
    return g_minLogLevel;
}

CLogger::CLogger(LogLevel f_level, Context f_context, const char* f_file, int f_line, const char* f_func)   /*PRQA S 2427*/
    : m_context(f_context)
    , m_level(f_level)
    , m_stream()
    , m_appendix()
{
    // Strip path from file name.
    const char* filename = nullptr;
    if (f_file != nullptr)
    {
        filename = std::strrchr(f_file, '/');   /*PRQA S 5029,2839*/
        if (filename != nullptr)
        {
            filename = filename + 1;    /*PRQA S 3705*/
        }
        else
        {
            filename = f_file;
        }
    }
    
    m_appendix =
        std::string("(")
        + (filename != nullptr ? filename : "none")
        + ":"
        + std::to_string(f_line)
        + ","
        + (f_func != nullptr ? f_func : "none")
        + ")";
}

std::stringstream& CLogger::getStream() noexcept
{
    return m_stream;    /*PRQA S 4024*/
}

CLogger::~CLogger() noexcept
{

    try {
        m_stream << m_appendix; /*PRQA S 4632 */

        const std::lock_guard<std::mutex> lock(g_callbackMutex); /*PRQA S 4632 */
        if (g_callback != nullptr && m_level <= g_minLogLevel)
        {
            g_callback(m_context, m_level, m_stream.str()); /*PRQA S 4632 */
        }
        // Add the previously calculated appendix.
    }
    catch (const std::exception& e) {
        //std::cerr << e.what() << '\n';
    }
    catch (...) {
        //std::cerr << "Unknown exception caught in destructor.'\n'";
    }
}

void log_callback_stdout(std::ostream&      f_stream,
                         Context   f_context,
                         CLogger::LogLevel  f_level,
                         const std::string& f_message)
{
    std::string prefix = "[" + Context_Enum_To_String(f_context, "???") + "] ";

    switch (f_level)
    {
    case CLogger::LogLevel::Fatal:
    {
        prefix += (std::string("\033") + std::string("[41mFATAL:   ") + std::string("\033") + std::string("[0m"));
    }
    break;
    case CLogger::LogLevel::Error:
    {
        prefix += (std::string("\033") + std::string("[41mERROR:   ") + std::string("\033") + std::string("[0m"));
    }
    break;
    case CLogger::LogLevel::Warn:
    {
        prefix += (std::string("\033") + std::string("[43mWARNING: ") + std::string("\033") + std::string("[0m"));
    }
    break;
    case CLogger::LogLevel::Info:
    {
        prefix += (std::string("\033") + std::string("[46mINFO:    ") + std::string("\033") + std::string("[0m"));
    }
    break;
    case CLogger::LogLevel::Debug:
    {
        prefix += "DEBUG:   ";
    }
    break;
    case CLogger::LogLevel::Verbose:
    {
        prefix += "VERBOSE: ";
    }
    break;
    default:
    {
        prefix += "<unknown>: ";
    }
    break;
    }

    {
        // Protect write to f_stream by a mutex.
        const std::lock_guard<std::mutex> guard(g_callbackMutex);
        f_stream << prefix << f_message << std::endl;
    }
}

}  // namespace stm
