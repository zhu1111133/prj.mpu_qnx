#ifndef LOGGING_FILE_HPP_INCLUDED
#define LOGGING_FILE_HPP_INCLUDED

#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <mutex>

#include "logging.hpp"
#define LOGFILE_PATH "/tmp/STM.traces"

namespace stm
{

class LogToFile final
{
public:
    LogToFile(const LogToFile&) = delete;
    LogToFile& operator=(const LogToFile&) = delete;

    static LogToFile& getInstance()
    {
        std::call_once(initInstanceFlag, &LogToFile::initInstance);
        return *instance;
    }

    void setOutputFile()
    {
        m_ostream = &m_fileStream;
    }

    int64_t getTimeString() const
    {
        const auto now = std::chrono::steady_clock::now();

        const auto duration = now.time_since_epoch();

        const auto nanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(duration).count();
        return nanoseconds;
    }

    void writeLog(stm::Context f_context, stm::CLogger::LogLevel f_level, const std::string& f_message)
    {
        std::string contextString = "[STM] ";
        contextString += "[" + Context_Enum_To_String(f_context) + "] ";

        const char* levelString = nullptr;
        switch (f_level)
        {
        case stm::CLogger::LogLevel::Fatal:
        {
            levelString = "FATAL:   ";
        }
        break;
        case stm::CLogger::LogLevel::Error:
        {
            levelString = "ERROR:   ";
        }
        break;
        case stm::CLogger::LogLevel::Warn:
        {
            levelString = "WARNING:   ";
        }
        break;
        case stm::CLogger::LogLevel::Info:
        {
            levelString = "INFO:   ";
        }
        break;
        case stm::CLogger::LogLevel::Debug:
        {
            levelString = "DEBUG:   ";
        }
        break;
        case stm::CLogger::LogLevel::Verbose:
        {
            levelString = "VERBOSE:   ";
        }
        break;
        default:
        {
            levelString = "unknown:   ";
        }
        break;
        }

        const std::lock_guard<std::mutex> guard{m_mutex};
        *m_ostream << getTimeString() << contextString << levelString << f_message << std::endl;
        static_cast<void>(m_ostream->flush());
    }

private:

    static void initInstance()
    {
        instance = new LogToFile();
    }

    LogToFile() = default;
    ~LogToFile() = default;

    std::ostream* m_ostream{&std::cout};
    std::ofstream m_fileStream{std::ofstream(LOGFILE_PATH, std::ios::out | std::ios::trunc)};   /*PRQA S 2045 ++ #RB_DEVIATION_PJ-W3_qacpp_2045*/
    std::mutex    m_mutex{};
    static LogToFile*      instance;
    static std::once_flag  initInstanceFlag;
};

LogToFile* LogToFile::instance = nullptr;
std::once_flag LogToFile::initInstanceFlag;

}

#endif //LOGGING_FILE_HPP_INCLUDED
